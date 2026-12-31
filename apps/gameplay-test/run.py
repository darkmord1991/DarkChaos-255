#!/usr/bin/env python3
"""Drive the in-process gameplay test harness (.dca test ...) over SOAP.

    python apps/gameplay-test/run.py validate apps/gameplay-test/scenarios/*.json
    python apps/gameplay-test/run.py run harness-smoke.json dc-item-upgrade-stats.json \
        --report-dir K:/Dark-Chaos/Server/gameplay-tests/reports
    python apps/gameplay-test/run.py run --suite smoke --report-dir ...
    python apps/gameplay-test/run.py list | status [RUN_ID] | abort
    python apps/gameplay-test/run.py suites [-v] | check-schema

`suites` and `check-schema` are offline too: the first lists the named scenario sets of
suites.json, the second compares the action and metric tables below with the server
source and the README.

`validate` is offline: it checks scenario files against the same rules the server
applies (minus the game-data lookups: spell, item, quest, creature and map ids are
checked by the server's `.dca test validate`). Everything else talks to a running
worldserver through SOAP, using SOAP.Enabled/SOAP.IP/SOAP.Port from the worldserver
config and the credentials in DC_SOAP_USER / DC_SOAP_PASSWORD. Credentials are never
printed or written anywhere.

Exit code: 0 every run passed, 1 a run failed or errored, 2 the runner could not do
its job (SOAP unreachable, invalid scenario, timeout).

The schema lives in README.md next to this file; the server-side validator is
src/server/scripts/DC/GameplayTest/GameplayTestSteps.cpp. Keep the three in step.
"""

import argparse
import base64
import fnmatch
import json
import os
import re
import shutil
import sys
import time
import urllib.error
import urllib.request
import xml.etree.ElementTree as ET
from pathlib import Path

HERE = Path(__file__).resolve().parent
DEFAULT_CONFIG = Path("K:/Dark-Chaos/Server/configs/worldserver.conf")

EXIT_PASS = 0
EXIT_FAIL = 1
EXIT_INFRA = 2

# action -> keys it needs besides "action" (GameplayTestSteps.cpp: Actions()).
ACTIONS = {
    "teleport": [], "world_phase": [], "set_difficulty": [], "clear_instances": [], "fight": ["entries", "stages"],
    "set_level": ["level"], "learn": ["spell"], "unlearn": ["spell"],
    "add_item": ["item"], "remove_item": ["item"], "equip": ["item"], "unequip": ["slot"],
    "set_rest_bonus": ["value"], "set_xp_gain": ["enabled"], "set_skill": ["skill", "value"], "cast": ["spell"],
    "add_aura": ["spell", "target"], "remove_aura": ["spell", "target"],
    "spawn": ["id", "entry"], "spawn_object": ["id", "entry"], "despawn": ["target"],
    "kill": ["target"], "talk": ["target"], "use_object": ["target"], "revive": [], "accept_resurrect": [],
    "set_health": ["target"],
    "set_power": ["target", "value"], "set_money": ["copper"], "quest_add": ["quest"],
    "quest_complete": ["quest"], "quest_remove": ["quest"], "item_upgrade": ["slot"],
    "prestige": [], "wait": [], "assert": ["metric"], "snapshot": ["metric", "save_as"],
    "log": ["message"], "skill_up": ["skill"], "order_post": ["spell"], "order_fill": ["order"],
    "order_cancel": ["order"], "order_bot_fill": ["order"], "order_expire": ["order"],
    "force_masterwork": ["enabled"], "force_kit": ["enabled"], "clear_mail": [],
    "reset_achievements": [],
    "pet_create": ["entry"], "pet_tame": ["target"], "pet_dismiss": [], "pet_call": [], "pet_attack": ["target"],
    "pet_stable_give": ["entry"], "pet_stable_store": [], "pet_stable_open": [], "pet_stable_take": ["stable"],
    "pet_stable_release": ["stable"], "pet_favourite": ["stable"], "pet_call_favourite": ["stable"],
    "pet_set": [], "pet_reroll": [], "pet_as_bot": ["enabled"], "pet_move_to": ["x", "y", "z"],
    "pet_feed": ["item"], "pet_set_name": ["name"], "pet_set_glow": ["enabled"],
    "pet_spend_talents": [], "pet_learn_talent": ["talent"], "pet_autocast": ["spell"],
    "board_ship": ["entry"], "leave_ship": [],
}

# metric -> extra key it needs (GameplayTestSteps.cpp: Metrics()).
METRICS = {
    "health": "", "max_health": "", "health_pct": "", "power": "", "max_power": "", "level": "",
    "alive": "", "in_combat": "", "display_id": "", "native_display_id": "", "phase_mask": "",
    "map_id": "", "zone_id": "", "exists": "", "creature_alive": "", "aura": "spell",
    "aura_stacks": "spell", "aura_charges": "spell", "aura_duration_ms": "spell", "aura_amount": "spell",
    "aura_count": "spells", "spell_cooldown_ms": "spell", "stat": "stat",
    "knows_spell": "spell", "item_count": "item", "equipped_item": "slot", "quest_status": "quest",
    "quest_rewarded": "quest", "quest_available": "quest", "money": "", "distance": "target",
    "resurrect_requested": "",
    "mplus_active": "", "mplus_keystone_level": "", "mplus_run_deaths": "",
    "mplus_can_activate": "target", "mplus_activation_error": "target", "battle_res_charges": "",
    "prestige_level": "", "prestige_refusal": "", "prestige_restart_level": "",
    "item_upgrade_level": "slot", "upgrade_currency": "currency",
    "rating": "rating", "rating_pct": "rating", "crit_pct": "attack", "attack_power": "",
    "spell_power": "", "armor": "", "speed_rate": "move", "xp": "", "rest_bonus": "",
    "skill": "skill", "skill_max": "skill", "has_title": "title", "has_achievement": "achievement",
    "mail_count": "", "mail_items": "item", "mail_money": "", "orders_open": "", "order_open": "order",
    "masterworks": "", "prof_week": "board",
    "log_count": "", "threat": "target", "pets_stabled": "", "pets_dismissed": "", "pet_rows": "",
    "pets_without_traits": "",
    "pet_nature": "", "pet_quirk": "", "pet_quirk2": "", "pet_size_pct": "", "pet_identity_rows": "", "scale": "",
    "pet_food": "", "pet_bond": "", "pet_bond_level": "", "pet_kills": "", "pet_talent_points": "",
    "pet_talents_spent": "", "pet_named": "name", "pet_autocast": "spell",
    "pet_variant": "", "pet_lines": "mood", "stand_state": "", "pet_stance": "",
    "weapon_damage": "", "attack_time_ms": "", "cast_speed": "", "damage_taken_pct": "school", "melee_crit_pct": "",
    "spell_mod": "spell",
}

# "<actor>.pet" stands for the pet that actor has out (GameplayTestRunner.h: PET_REFERENCE).
PET_REFERENCE = ".pet"
# "<actor>.lured" is the beast that came to the lure of this hunter's quest (LURED_REFERENCE).
LURED_REFERENCE = ".lured"

COMPARATORS = ("equals", "not_equals", "min", "max", "contains", "not_contains")
STATS = ("strength", "agility", "stamina", "intellect", "spirit")
CURRENCIES = ("token", "essence", "sap")
MOVES = ("walk", "run", "run_back", "swim", "swim_back", "flight", "flight_back")
RATINGS = ("defense", "dodge", "parry", "block", "hit_melee", "hit_ranged", "hit_spell", "crit_melee",
           "crit_ranged", "crit_spell", "resilience", "haste_melee", "haste_ranged", "haste_spell",
           "expertise", "armor_penetration")
# Most severe first, as the core numbers them (LogLevel 1-5). A run captures one severity and everything worse.
LOG_LEVELS = ("fatal", "error", "warn", "info", "debug")
# The harness's own log category; a scenario's `log` steps write to MARK_CATEGORY, below it.
TEST_CATEGORY = "scripts.dc.test"
MARK_CATEGORY = TEST_CATEGORY + ".mark"
IDENT = re.compile(r"^[a-z0-9_-]{1,32}$")
SAFE_NAME = re.compile(r"^[A-Za-z0-9_./-]+\.json$")


# --------------------------------------------------------------------------
# Offline validation
# --------------------------------------------------------------------------

class ScenarioError(Exception):
    pass


def _no_duplicate_keys(pairs):
    seen = {}
    for key, value in pairs:
        if key in seen:
            raise ScenarioError(f"duplicate key \"{key}\"")
        seen[key] = value
    return seen


def load_scenario(path):
    try:
        text = Path(path).read_text(encoding="utf-8-sig")
    except OSError as exc:
        raise ScenarioError(f"cannot read: {exc}") from exc
    try:
        return json.loads(text, object_pairs_hook=_no_duplicate_keys)
    except json.JSONDecodeError as exc:
        raise ScenarioError(f"line {exc.lineno}, column {exc.colno}: {exc.msg}") from exc


def _is_number(value):
    return isinstance(value, (int, float)) and not isinstance(value, bool)


def _check_ref(ctx, step, key, actor_only):
    if key not in step:
        return
    ref = step[key]
    if not isinstance(ref, str):
        raise ScenarioError(f"\"{key}\" must be a string reference")
    if ref in ctx["actors"] or (not actor_only and ref in ctx["spawns"]):
        return
    if not actor_only and any(ref.endswith(suffix) and ref[:-len(suffix)] in ctx["actors"]
                              for suffix in (PET_REFERENCE, LURED_REFERENCE)):
        return
    kind = "actor" if actor_only else "reference"
    raise ScenarioError(f"\"{key}\": unknown {kind} '{ref}'")


def _check_metric(ctx, spec, assertion):
    metric = spec.get("metric")
    if metric not in METRICS:
        raise ScenarioError(f"unknown metric '{metric}'")
    needed = METRICS[metric]
    if needed and needed not in spec:
        raise ScenarioError(f"metric '{metric}' needs \"{needed}\"")
    if metric == "stat" and spec.get("stat") not in STATS:
        raise ScenarioError("\"stat\" must be one of " + ", ".join(STATS))
    if metric == "upgrade_currency" and spec.get("currency") not in CURRENCIES:
        raise ScenarioError("\"currency\" must be one of " + ", ".join(CURRENCIES))
    if metric in ("rating", "rating_pct") and spec.get("rating") not in RATINGS:
        raise ScenarioError("\"rating\" must be one of " + ", ".join(RATINGS))
    if metric == "speed_rate" and spec.get("move") not in MOVES:
        raise ScenarioError("\"move\" must be one of " + ", ".join(MOVES))
    if metric == "crit_pct" and spec.get("attack") not in ("melee", "ranged", "spell"):
        raise ScenarioError("\"attack\" must be melee, ranged or spell")
    if metric == "attack_power" and "attack" in spec and spec["attack"] not in ("melee", "ranged"):
        raise ScenarioError("\"attack\" must be melee or ranged")
    if metric == "prof_week" and spec.get("board") not in ("crafts", "gathers", "orders"):
        raise ScenarioError("\"board\" must be crafts, gathers or orders")
    if metric == "order_open" and spec.get("order") not in ctx["vars"]:
        raise ScenarioError("\"order\" must name an order saved by an earlier order_post")
    if metric == "aura_amount" and "effect" in spec and (not _is_number(spec["effect"])
                                                          or not 0 <= spec["effect"] <= 2):
        raise ScenarioError("\"effect\" must be an effect index 0-2")
    if metric == "log_count":
        if not ctx["log_level"]:
            raise ScenarioError("log_count needs the run's log capture: \"log_capture\" must not be \"off\"")
        severity = spec.get("severity", "error")
        if severity not in LOG_LEVELS:
            raise ScenarioError("\"severity\" must be one of " + ", ".join(LOG_LEVELS))
        if LOG_LEVELS.index(severity) + 1 > ctx["log_level"]:
            raise ScenarioError(f"\"severity\": this run captures '{LOG_LEVELS[ctx['log_level'] - 1]}' lines and "
                                f"worse only; set the scenario's \"log_capture\" to \"{severity}\"")
        for key in ("category", "text"):
            if key in spec and (not isinstance(spec[key], str) or not spec[key]):
                raise ScenarioError(f"\"{key}\" must be a non-empty string")
        _check_ref(ctx, spec, "mentions", True)
    if metric == "aura_count":
        spells = spec["spells"]
        if not isinstance(spells, list) or not spells or not all(_is_number(s) for s in spells):
            raise ScenarioError("\"spells\" must be a non-empty array of spell ids")
    for key in ("unit", "target", "caster"):
        _check_ref(ctx, spec, key, False)
    for key in ("relative_to", "ratio_to"):
        if key in spec and spec[key] not in ctx["vars"]:
            raise ScenarioError(f"\"{key}\" must name a value saved by an earlier snapshot")
    if not assertion:
        return
    present = [key for key in COMPARATORS if key in spec]
    if not present:
        raise ScenarioError("an assertion needs one of " + ", ".join(COMPARATORS))
    for key in present:
        value = spec[key]
        if "contains" in key and not isinstance(value, str):
            raise ScenarioError(f"\"{key}\" must be a string")
        if key in ("min", "max") and not _is_number(value):
            raise ScenarioError(f"\"{key}\" must be a number")
        if key in ("equals", "not_equals") and not isinstance(value, (int, float, str, bool)):
            raise ScenarioError(f"\"{key}\" must be a number, string or boolean")


def _check_step(ctx, step):
    if not isinstance(step, dict):
        raise ScenarioError("a step must be an object")
    action = step.get("action")
    if action not in ACTIONS:
        raise ScenarioError(f"unknown action '{action}'")
    for key in ACTIONS[action]:
        if key not in step:
            raise ScenarioError(f"action '{action}' needs \"{key}\"")
    if "timeout_ms" in step and (not _is_number(step["timeout_ms"]) or step["timeout_ms"] < 0):
        raise ScenarioError("\"timeout_ms\" must be a non-negative number")
    _check_ref(ctx, step, "actor", True)

    if action in ("assert", "snapshot"):
        _check_metric(ctx, step, action == "assert")
        if action == "snapshot":
            if not IDENT.match(str(step.get("save_as", ""))):
                raise ScenarioError("\"save_as\" must be a lower-case identifier")
            ctx["vars"].add(step["save_as"])
        return

    if action == "wait":
        if "ms" not in step and "until" not in step:
            raise ScenarioError("wait needs \"ms\" or \"until\"")
        if "until" in step:
            if not isinstance(step["until"], dict):
                raise ScenarioError("\"until\" must be an assertion object")
            try:
                _check_metric(ctx, step["until"], True)
            except ScenarioError as exc:
                raise ScenarioError(f"until: {exc}") from exc
        return

    for key in ("target", "caster"):
        _check_ref(ctx, step, key, False)
    if "slot" in step and (not _is_number(step["slot"]) or not 0 <= step["slot"] <= 18):
        raise ScenarioError("slot must be an equipment slot 0-18")
    if "stable" in step and (not _is_number(step["stable"]) or not 1 <= step["stable"] <= 50):
        raise ScenarioError("stable must be a stable slot 1-50")

    if action == "fight":
        for key in ("entries", "stages"):
            values = step[key]
            if not isinstance(values, list) or not values or not all(_is_number(v) for v in values):
                raise ScenarioError(f"fight: \"{key}\" must be a non-empty array of numbers")
    elif action == "set_difficulty":
        if not 0 <= step.get("dungeon", 0) <= 2 or not 0 <= step.get("raid", 0) <= 3:
            raise ScenarioError("set_difficulty: \"dungeon\" must be 0-2 and \"raid\" 0-3")
    elif action == "teleport":
        if not all(k in step for k in ("map", "x", "y", "z")) and "to" not in step:
            raise ScenarioError("teleport needs map/x/y/z or \"to\"")
        _check_ref(ctx, step, "to", False)
    elif action in ("spawn", "spawn_object"):
        sid = step.get("id", "")
        if not IDENT.match(str(sid)) or sid in ctx["actors"] or sid in ctx["spawns"]:
            raise ScenarioError("\"id\" must be a new lower-case identifier")
        ctx["spawns"].add(sid)
        if step.get("scale_stats") and (action != "spawn" or not step.get("level")):
            raise ScenarioError("\"scale_stats\" needs a creature spawn with \"level\"")
    elif action in ("add_item", "remove_item"):
        count = step.get("count", 1)
        if not _is_number(count) or not 1 <= count <= 1000:
            raise ScenarioError("count must be 1-1000")
    elif action == "prestige" and not ctx["destructive"]:
        raise ScenarioError("prestige changes persistent progression; mark the scenario \"destructive\": true")
    elif action == "set_health" and "pct" not in step and "value" not in step:
        raise ScenarioError("set_health needs \"pct\" or \"value\"")
    elif action == "log" and step.get("severity", "info") not in LOG_LEVELS[1:]:
        raise ScenarioError("\"severity\" must be one of " + ", ".join(LOG_LEVELS[1:]))
    elif action == "set_skill":
        value, top = step["value"], step.get("max", step["value"])
        if not _is_number(value) or not _is_number(top) or not 1 <= value <= top <= 0xFFFF:
            raise ScenarioError("set_skill needs 1 <= value <= max <= 65535")
    elif action == "skill_up":
        points = step.get("points", 1)
        if not _is_number(points) or not 1 <= points <= 100:
            raise ScenarioError("\"points\" must be 1-100")
    elif action.startswith("order_"):
        if "expect" in step and not isinstance(step["expect"], str):
            raise ScenarioError("\"expect\" must be a result code (\"ok\", \"reagents\", \"board\", ...)")
        if action == "order_post":
            if "save_as" in step:
                if not isinstance(step["save_as"], str) or not IDENT.match(step["save_as"]):
                    raise ScenarioError("\"save_as\" must be a lower-case identifier")
                ctx["vars"].add(step["save_as"])
        elif step.get("order") not in ctx["vars"]:
            raise ScenarioError("\"order\" must name an order saved by an earlier order_post")


def validate_scenario(data, max_actors=5):
    if not isinstance(data, dict):
        raise ScenarioError("the scenario must be a JSON object")
    if data.get("schema") != 1:
        raise ScenarioError("\"schema\" must be 1")
    if not data.get("name"):
        raise ScenarioError("\"name\" is required")
    location = data.get("location")
    if location is not None and (not isinstance(location, dict) or
                                 not all(k in location for k in ("map", "x", "y", "z"))):
        raise ScenarioError("\"location\" needs map, x, y and z")

    actors = data.get("actors")
    if not isinstance(actors, list) or not actors:
        raise ScenarioError("\"actors\" must be a non-empty array")
    if len(actors) > max_actors:
        raise ScenarioError(f"more than {max_actors} actors (DC.GameplayTest.MaxActors default)")

    capture = data.get("log_capture", "error")
    if capture != "off" and capture not in LOG_LEVELS:
        raise ScenarioError("\"log_capture\" must be off, " + ", ".join(LOG_LEVELS))

    ctx = {"actors": set(), "spawns": set(), "vars": set(), "destructive": bool(data.get("destructive")),
           "log_level": 0 if capture == "off" else LOG_LEVELS.index(capture) + 1}
    names = set()
    for actor in actors:
        aid = actor.get("id", "") if isinstance(actor, dict) else ""
        if not IDENT.match(str(aid)) or aid in ctx["actors"]:
            raise ScenarioError("every actor needs a unique lower-case \"id\"")
        name = actor.get("name")
        if not name or name in names:
            raise ScenarioError(f"actor {aid}: every actor needs a unique character \"name\"")
        names.add(name)
        if actor.get("session", "auto") not in ("auto", "headless", "online"):
            raise ScenarioError(f"actor {aid}: \"session\" must be auto, headless or online")
        create = actor.get("create")
        if create is not None and (not isinstance(create, dict) or "race" not in create or "class" not in create):
            raise ScenarioError(f"actor {aid}: \"create\" needs race and class")
        ctx["actors"].add(aid)

    steps = data.get("steps")
    if not isinstance(steps, list) or not 1 <= len(steps) <= 500:
        raise ScenarioError("\"steps\" must be an array of 1-500 steps")
    for index, step in enumerate(steps):
        try:
            _check_step(ctx, step)
        except ScenarioError as exc:
            action = step.get("action", "?") if isinstance(step, dict) else "?"
            raise ScenarioError(f"step {index} ({action}): {exc}") from exc


# --------------------------------------------------------------------------
# SOAP
# --------------------------------------------------------------------------

class InfraError(Exception):
    pass


def read_conf(path):
    values = {}
    try:
        lines = Path(path).read_text(encoding="utf-8", errors="replace").splitlines()
    except OSError:
        return values
    for line in lines:
        line = line.strip()
        if not line or line.startswith("#") or "=" not in line:
            continue
        key, value = line.split("=", 1)
        values[key.strip()] = value.strip().strip('"')
    return values


class Soap:
    ENVELOPE = (
        '<?xml version="1.0" encoding="utf-8"?>'
        '<SOAP-ENV:Envelope xmlns:SOAP-ENV="http://schemas.xmlsoap.org/soap/envelope/" xmlns:ns1="urn:AC">'
        "<SOAP-ENV:Body><ns1:executeCommand><command>{cmd}</command></ns1:executeCommand>"
        "</SOAP-ENV:Body></SOAP-ENV:Envelope>"
    )

    def __init__(self, args):
        conf = read_conf(args.config) if args.config else {}
        self.host = args.host or conf.get("SOAP.IP", "127.0.0.1")
        if self.host in ("0.0.0.0", ""):
            self.host = "127.0.0.1"
        self.port = int(args.port or conf.get("SOAP.Port", "7878"))
        self.enabled_in_conf = conf.get("SOAP.Enabled")
        self.user = os.environ.get("DC_SOAP_USER", "")
        self.password = os.environ.get("DC_SOAP_PASSWORD", "")
        if not self.user or not self.password:
            raise InfraError("set DC_SOAP_USER and DC_SOAP_PASSWORD (an administrator account) in the environment")

    def command(self, cmd):
        if any(c in cmd for c in "\r\n") or len(cmd) > 512:
            raise InfraError("refusing a malformed command")
        body = self.ENVELOPE.format(
            cmd=cmd.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")).encode("utf-8")
        request = urllib.request.Request(f"http://{self.host}:{self.port}/", data=body, method="POST")
        token = base64.b64encode(f"{self.user}:{self.password}".encode("utf-8")).decode("ascii")
        request.add_header("Authorization", f"Basic {token}")
        request.add_header("Content-Type", "text/xml; charset=utf-8")
        try:
            with urllib.request.urlopen(request, timeout=30) as response:
                status, payload = response.status, response.read()
        except urllib.error.HTTPError as exc:
            status, payload = exc.code, exc.read()
        except OSError as exc:
            hint = ""
            if self.enabled_in_conf == "0":
                hint = " (SOAP.Enabled = 0 in the config: enable it and restart the worldserver)"
            raise InfraError(f"cannot reach SOAP at {self.host}:{self.port}: {exc}{hint}") from exc

        if status == 401:
            raise InfraError("SOAP refused the credentials (401)")
        if status == 403:
            raise InfraError("the SOAP account is not an administrator (403)")
        result = self._text_of(payload, "result")
        if result is not None:
            return True, result.splitlines()
        fault = self._text_of(payload, "faultstring")
        if fault is not None:
            return False, fault.splitlines()
        raise InfraError(f"unexpected SOAP response (HTTP {status})")

    @staticmethod
    def _text_of(payload, name):
        try:
            root = ET.fromstring(payload)
        except ET.ParseError:
            return None
        for element in root.iter():
            if element.tag.rsplit("}", 1)[-1] == name:
                return element.text or ""
        return None


def parse_fields(line):
    fields = {}
    for match in re.finditer(r'(\w+)=("([^"]*)"|\S+)', line):
        fields[match.group(1)] = match.group(3) if match.group(3) is not None else match.group(2)
    return fields


def gameplay_lines(lines):
    return [line for line in lines if line.startswith("GAMEPLAYTEST")]


# --------------------------------------------------------------------------
# Suites
# --------------------------------------------------------------------------

def scenario_names(scenario_root):
    """Every scenario under the root, as the server names them (relative, forward slashes)."""
    root = Path(scenario_root)
    return sorted(path.relative_to(root).as_posix() for path in root.rglob("*.json"))


def load_suites(path):
    try:
        data = json.loads(Path(path).read_text(encoding="utf-8-sig"), object_pairs_hook=_no_duplicate_keys)
    except OSError as exc:
        raise InfraError(f"cannot read the suite file {path}: {exc}") from exc
    except (json.JSONDecodeError, ScenarioError) as exc:
        raise InfraError(f"suite file {path}: {exc}") from exc
    suites = data.get("suites") if isinstance(data, dict) else None
    if not isinstance(suites, dict) or not suites:
        raise InfraError(f"suite file {path}: \"suites\" must be a non-empty object")
    for name, suite in suites.items():
        if not isinstance(suite, dict):
            raise InfraError(f"suite {name}: must be an object")
        for key in ("include", "scenarios", "exclude"):
            value = suite.get(key, [])
            if not isinstance(value, list) or not all(isinstance(entry, str) for entry in value):
                raise InfraError(f"suite {name}: \"{key}\" must be an array of strings")
    return suites


def resolve_suite(suites, name, available, _stack=()):
    """Scenario names of a suite, in the order the suite lists them. Patterns are shell globs."""
    if name not in suites:
        raise InfraError(f"unknown suite '{name}' (known: {', '.join(sorted(suites))})")
    if name in _stack:
        raise InfraError(f"suite '{name}' includes itself ({' -> '.join(_stack + (name,))})")
    suite = suites[name]
    picked = []
    for other in suite.get("include", []):
        picked.extend(resolve_suite(suites, other, available, _stack + (name,)))
    for pattern in suite.get("scenarios", []):
        matches = [entry for entry in available if fnmatch.fnmatchcase(entry, pattern)]
        if not matches:
            raise InfraError(f"suite '{name}': \"{pattern}\" matches no scenario")
        picked.extend(matches)
    excluded = suite.get("exclude", [])
    unique = []
    for entry in picked:
        if entry not in unique and not any(fnmatch.fnmatchcase(entry, pattern) for pattern in excluded):
            unique.append(entry)
    return unique


def cmd_suites(args):
    root = Path(args.scenario_root)
    available = scenario_names(root)
    suites = load_suites(args.suites)
    covered = set()
    for name in suites:
        names = resolve_suite(suites, name, available)
        steps = 0
        for entry in names:
            try:
                steps += len(load_scenario(root / entry).get("steps", []))
            except (ScenarioError, AttributeError):
                pass
        covered.update(names)
        print(f"{name}: {len(names)} scenario(s), {steps} step(s) - {suites[name].get('description', '')}")
        if args.verbose:
            for entry in names:
                print(f"  {entry}")
    orphans = [entry for entry in available if entry not in covered]
    for entry in orphans:
        print(f"IN NO SUITE {entry}")
    return EXIT_FAIL if orphans else EXIT_PASS


# --------------------------------------------------------------------------
# Schema drift
# --------------------------------------------------------------------------

DEFAULT_CPP = HERE.parent.parent / "src" / "server" / "scripts" / "DC" / "GameplayTest" / "GameplayTestSteps.cpp"


def cpp_vocabulary(source):
    """The actions and metrics the server knows, read from the tables in GameplayTestSteps.cpp."""
    text = Path(source).read_text(encoding="utf-8", errors="replace")

    def table(function, closing):
        start = text.find(f"const& {function}()")
        end = text.find(closing, start)
        if start < 0 or end < 0:
            raise InfraError(f"{source}: cannot find the {function}() table")
        return text[start:end]

    actions = {}
    for name, keys in re.findall(r'\{\s*"(\w+)",\s*\{\s*\{([^{}]*)\}\s*\}\s*\}', table("Actions", "return actions;")):
        actions[name] = re.findall(r'"(\w+)"', keys)
    metrics = dict(re.findall(r'\{\s*"(\w+)",\s*"(\w*)"\s*\}', table("Metrics", "return metrics;")))
    if not actions or not metrics:
        raise InfraError(f"{source}: the Actions()/Metrics() tables did not parse")
    return actions, metrics


def schema_drift(source, readme):
    """Differences between the server's tables, this runner's tables and the README. Empty when in step."""
    actions, metrics = cpp_vocabulary(source)
    problems = []
    for kind, server, runner in (("action", actions, ACTIONS), ("metric", metrics, METRICS)):
        for name in sorted(set(server) - set(runner)):
            problems.append(f"{kind} '{name}' is in the server but not in run.py")
        for name in sorted(set(runner) - set(server)):
            problems.append(f"{kind} '{name}' is in run.py but not in the server")
    for name in sorted(set(actions) & set(ACTIONS)):
        if sorted(actions[name]) != sorted(ACTIONS[name]):
            problems.append(f"action '{name}' needs {sorted(actions[name])} on the server, "
                            f"{sorted(ACTIONS[name])} in run.py")
    for name in sorted(set(metrics) & set(METRICS)):
        if metrics[name] != METRICS[name]:
            problems.append(f"metric '{name}' needs \"{metrics[name]}\" on the server, "
                            f"\"{METRICS[name]}\" in run.py")
    if readme:
        documented = set(re.findall(r"`(\w+)`", Path(readme).read_text(encoding="utf-8", errors="replace")))
        for kind, names in (("action", actions), ("metric", metrics)):
            for name in sorted(set(names) - documented):
                problems.append(f"{kind} '{name}' is not described in {Path(readme).name}")
    return problems


def cmd_check_schema(args):
    problems = schema_drift(args.source, args.readme)
    for problem in problems:
        print(f"DRIFT {problem}")
    if not problems:
        actions, metrics = cpp_vocabulary(args.source)
        print(f"ok: {len(actions)} actions and {len(metrics)} metrics agree in the server, run.py and the README")
    return EXIT_FAIL if problems else EXIT_PASS


# --------------------------------------------------------------------------
# Commands
# --------------------------------------------------------------------------

def server_name(path_text, scenario_root):
    """Name the server knows the scenario by: its path relative to the scenario root."""
    path = Path(path_text)
    if path.exists():
        try:
            return path.resolve().relative_to(scenario_root.resolve()).as_posix()
        except ValueError:
            return path.name
    return path_text.replace("\\", "/")


def cmd_validate(args):
    bad = 0
    for item in args.scenarios:
        try:
            validate_scenario(load_scenario(item))
            print(f"ok      {item}")
        except ScenarioError as exc:
            bad += 1
            print(f"INVALID {item}: {exc}")
    return EXIT_INFRA if bad else EXIT_PASS


def write_json_atomic(path, data):
    """Readers (a watcher polling progress.json) never see a half-written file."""
    path = Path(path)
    temporary = path.with_name(path.name + ".tmp")
    temporary.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
    os.replace(temporary, path)


def _int(fields, key):
    try:
        return int(fields.get(key, ""))
    except ValueError:
        return None


def read_report(path):
    try:
        data = json.loads(Path(path).read_text(encoding="utf-8", errors="replace"))
    except (OSError, json.JSONDecodeError):
        return None
    return data if isinstance(data, dict) else None


def actor_error_lines(report):
    """Captured error lines that name one of the run's characters; a scenario's own markers do not count."""
    lines = (report.get("log") or {}).get("lines") or []
    return [line for line in lines
            if line.get("actor") and line.get("level") in ("fatal", "error")
            and not str(line.get("category", "")).startswith(TEST_CATEGORY)]


def format_log_line(line):
    where = f"step {line['step']}" if "step" in line else line.get("stage", "?")
    return f"[{where}, {line.get('ms', 0)} ms] {str(line.get('level', '')).upper()} {line.get('category', '')}: " \
           f"{line.get('text', '')}"


def run_one(soap, name, args, out_dir):
    """Runs one scenario and returns its entry for summary.json."""
    entry = {"scenario": name, "run_id": None, "result": "error"}

    ok, lines = soap.command(f".dca test validate {name}")
    if not ok:
        entry.update(result="invalid", error=" ".join(lines))
        print(f"  server refused {name}: {entry['error']}")
        return entry

    ok, lines = soap.command(f".dca test run {name}")
    started = parse_fields(" ".join(gameplay_lines(lines)))
    run_id = started.get("run_id")
    if not ok or not run_id:
        entry["error"] = " ".join(lines)
        print(f"  could not start {name}: {entry['error']}")
        return entry
    entry["run_id"] = run_id
    print(f"  run_id {run_id}")

    deadline = time.monotonic() + args.wait_timeout
    status_lines = []
    while True:
        time.sleep(args.poll)
        ok, status_lines = soap.command(f".dca test status {run_id}")
        head = gameplay_lines(status_lines)
        fields = parse_fields(head[0]) if head else {}
        if fields.get("state") == "finished":
            break
        if time.monotonic() > deadline:
            soap.command(".dca test abort")
            entry.update(result="timeout", error=f"no result after {args.wait_timeout} s, aborted")
            print(f"  {entry['error']}")
            return entry

    entry["result"] = fields.get("result", "error")
    for key in ("passed", "failed", "errors", "skipped", "duration_ms", "log_lines", "log_actor_lines"):
        value = _int(fields, key)
        if value is not None:
            entry[key] = value
    entry["steps"] = [line.strip() for line in status_lines[1:]]
    for line in entry["steps"]:
        print("  " + line)
        if line.startswith("error: "):
            entry["error"] = line[len("error: "):]

    report = None
    if args.report_dir:
        source = Path(args.report_dir) / f"{run_id}.json"
        if source.is_file():
            target = out_dir / source.name
            shutil.copyfile(source, target)
            entry["report"] = str(target)
            report = read_report(target)
        else:
            print(f"  report not found at {source}")
    elif fields.get("report", "none") != "none":
        print(f"  report (server side): {fields['report']}")

    # Server log lines the run captured. Without the report only the two counts are known.
    blamed = []
    if report and isinstance(report.get("log"), dict):
        log = report["log"]
        blamed = actor_error_lines(report)
        entry["log_lines"] = log.get("captured", entry.get("log_lines", 0))
        entry["log_actor_lines"] = log.get("actor_lines", entry.get("log_actor_lines", 0))
        entry["log"] = [format_log_line(line) for line in log.get("lines", []) if line.get("actor")][:50]
    if "log_lines" in entry:
        print(f"  server log: {entry['log_lines']} line(s) captured, {entry.get('log_actor_lines', 0)} name a "
              f"test character")
        for line in entry.get("log", [])[:10]:
            print("    " + line)

    if args.strict_log and entry["result"] == "pass":
        count = len(blamed) if report else entry.get("log_actor_lines", 0)
        if count:
            entry["result"] = "log"
            entry["error"] = f"{count} server log line(s) name a test character (--strict-log)"

    print(f"  -> {entry['result']}" + (f"  ({entry['report']})" if "report" in entry else ""))
    return entry


def _xml_text(text):
    """XML 1.0 has no escape for most control characters: drop them."""
    return "".join(c for c in str(text) if c in "\t\n\r" or ord(c) >= 0x20)


def write_junit(path, stamp, entries, elapsed_s):
    """One <testcase> per scenario, for CI systems and editors that read JUnit XML."""
    failures = sum(1 for entry in entries if entry["result"] in ("fail", "log"))
    skipped = sum(1 for entry in entries if entry["result"] == "skipped")
    errors = sum(1 for entry in entries if entry["result"] not in ("pass", "fail", "log", "skipped"))
    suite = ET.Element("testsuite", name="dc-gameplay-test", tests=str(len(entries)), failures=str(failures),
                       errors=str(errors), skipped=str(skipped), time=f"{elapsed_s:.3f}", timestamp=stamp)
    for entry in entries:
        case = ET.SubElement(suite, "testcase", classname="gameplay-test", name=entry["scenario"],
                             time=f"{entry.get('duration_ms', 0) / 1000:.3f}")
        steps = entry.get("steps", [])
        bad = [line for line in steps if ": fail" in line or ": error" in line]
        message = _xml_text(entry.get("error") or (bad[0] if bad else entry["result"]))
        if entry["result"] in ("fail", "log"):
            ET.SubElement(case, "failure", message=message).text = _xml_text("\n".join(bad))
        elif entry["result"] == "skipped":
            ET.SubElement(case, "skipped", message=message)
        elif entry["result"] != "pass":
            ET.SubElement(case, "error", message=message, type=entry["result"]).text = _xml_text("\n".join(bad))
        output = list(steps)
        if entry.get("log"):
            output.append("server log lines that name a test character:")
            output.extend(entry["log"])
        if output:
            ET.SubElement(case, "system-out").text = _xml_text("\n".join(output))
    ET.ElementTree(suite).write(path, encoding="utf-8", xml_declaration=True)


def plan_run(args, scenario_root):
    """What `run` will do with each scenario: [{item, name, skip?, invalid?}]. Local files are checked here."""
    items = []
    if args.suite:
        suites = load_suites(args.suites)
        available = scenario_names(scenario_root)
        for suite in args.suite:
            items.extend(str(scenario_root / entry) for entry in resolve_suite(suites, suite, available))
    items.extend(args.scenarios)
    if not items:
        raise InfraError("name scenarios or a --suite (run.py suites lists them)")

    plan = []
    seen = set()
    for item in items:
        entry = {"item": item, "name": server_name(item, scenario_root)}
        if entry["name"] in seen:
            continue
        seen.add(entry["name"])
        if not SAFE_NAME.match(entry["name"]) or ".." in entry["name"]:
            entry["invalid"] = "not a scenario name (letters, digits, - _ . / and .json)"
        elif Path(item).is_file():
            try:
                data = load_scenario(item)
                validate_scenario(data)
                if data.get("destructive") and not args.destructive:
                    entry["skip"] = "destructive (changes persistent progression): pass --destructive to run it"
            except ScenarioError as exc:
                entry["invalid"] = str(exc)
        plan.append(entry)
    return plan


def cmd_run(args):
    scenario_root = Path(args.scenario_root)
    plan = plan_run(args, scenario_root)

    invalid = [entry for entry in plan if "invalid" in entry]
    for entry in invalid:
        print(f"INVALID {entry['item']}: {entry['invalid']}")
    if invalid and not args.skip_invalid:
        print(f"{len(invalid)} invalid scenario(s), nothing was run (--skip-invalid runs the rest)")
        return EXIT_INFRA

    runnable = [entry for entry in plan if "invalid" not in entry and "skip" not in entry]
    if args.sync_to:
        target = Path(args.sync_to)
        synced = 0
        for entry in runnable:
            if Path(entry["item"]).is_file():
                destination = target / entry["name"]
                destination.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(entry["item"], destination)
                synced += 1
        print(f"synced {synced} scenario(s) to {target}")

    soap = Soap(args) if runnable else None
    stamp = time.strftime("%Y%m%d-%H%M%S")
    out_root = Path(args.out)
    out_dir = out_root / stamp
    out_dir.mkdir(parents=True, exist_ok=True)

    summary = []
    began = time.monotonic()

    def progress(state, current=None):
        document = {
            "state": state, "stamp": stamp, "dir": str(out_dir), "total": len(plan), "done": len(summary),
            "passed": sum(1 for entry in summary if entry["result"] == "pass"),
            "not_passed": [entry["scenario"] for entry in summary if entry["result"] not in ("pass", "skipped")],
            "current": current, "elapsed_s": round(time.monotonic() - began, 1),
        }
        write_json_atomic(out_dir / "progress.json", document)
        write_json_atomic(out_root / "latest.json", document)

    worst = EXIT_PASS
    for entry in plan:
        name = entry["name"]
        print(f"{name}")
        progress("running", name)
        if "invalid" in entry:
            result = {"scenario": name, "run_id": None, "result": "invalid", "error": entry["invalid"]}
            print("  -> invalid")
        elif "skip" in entry:
            result = {"scenario": name, "run_id": None, "result": "skipped", "error": entry["skip"]}
            print(f"  -> skipped: {entry['skip']}")
        else:
            result = run_one(soap, name, args, out_dir)
        summary.append(result)
        if result["result"] in ("invalid", "timeout"):
            worst = max(worst, EXIT_INFRA)
        elif result["result"] not in ("pass", "skipped"):
            worst = max(worst, EXIT_FAIL)

    write_json_atomic(out_dir / "summary.json", summary)
    write_junit(out_dir / "junit.xml", stamp, summary, time.monotonic() - began)
    if args.junit:
        shutil.copyfile(out_dir / "junit.xml", args.junit)
    progress("done")

    passed = sum(1 for entry in summary if entry["result"] == "pass")
    skipped = sum(1 for entry in summary if entry["result"] == "skipped")
    for entry in summary:
        if entry["result"] not in ("pass", "skipped"):
            print(f"NOT PASSED {entry['scenario']}: {entry['result']}" +
                  (f" - {entry['error']}" if entry.get("error") else ""))
    # Scripts wait for this line ("passed; summary"): keep its shape.
    if skipped:
        print(f"{skipped} skipped")
    print(f"{passed}/{len(summary) - skipped} passed; summary in {out_dir / 'summary.json'}")
    return worst


def cmd_simple(args, command):
    soap = Soap(args)
    ok, lines = soap.command(command)
    for line in lines:
        print(line)
    return EXIT_PASS if ok else EXIT_FAIL


def main(argv=None):
    # A log file or a pipe would otherwise get the output in blocks, long after each scenario finished.
    for stream in (sys.stdout, sys.stderr):
        if hasattr(stream, "reconfigure"):
            stream.reconfigure(line_buffering=True)

    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--config", default=os.environ.get("DC_WORLDSERVER_CONF", str(DEFAULT_CONFIG)),
                        help="worldserver.conf to read SOAP.Enabled/IP/Port from")
    parser.add_argument("--host", help="SOAP host (overrides the config)")
    parser.add_argument("--port", help="SOAP port (overrides the config)")
    sub = parser.add_subparsers(dest="command", required=True)

    p_validate = sub.add_parser("validate", help="offline schema check")
    p_validate.add_argument("scenarios", nargs="+")

    p_run = sub.add_parser("run", help="run scenarios on the server and collect reports")
    p_run.add_argument("scenarios", nargs="*",
                       help="scenario names inside DC.GameplayTest.ScenarioDir, or local files under --scenario-root")
    p_run.add_argument("--suite", action="append", default=[],
                       help="a named set from the suite file (repeatable); see `run.py suites`")
    p_run.add_argument("--suites", default=str(HERE / "suites.json"), help="the suite file")
    p_run.add_argument("--scenario-root", default=str(HERE / "scenarios"))
    p_run.add_argument("--sync-to", help="copy the local scenario files into this directory first "
                                         "(the server's DC.GameplayTest.ScenarioDir)")
    p_run.add_argument("--report-dir", help="the server's DC.GameplayTest.OutputDir, as seen from here")
    p_run.add_argument("--out", default=str(HERE / "results"))
    p_run.add_argument("--junit", help="also copy the JUnit XML result to this file")
    p_run.add_argument("--destructive", action="store_true",
                       help="run scenarios marked destructive instead of skipping them "
                            "(the server still needs DC.GameplayTest.AllowDestructive = 1)")
    p_run.add_argument("--skip-invalid", action="store_true",
                       help="run the valid scenarios when some local files are invalid (the result is still an error)")
    p_run.add_argument("--strict-log", action="store_true",
                       help="a passed scenario fails when the server logged an error that names one of its characters")
    p_run.add_argument("--wait-timeout", type=int, default=900, help="seconds to wait for one run")
    p_run.add_argument("--poll", type=float, default=1.0, help="seconds between status polls")

    p_suites = sub.add_parser("suites", help="the suites and what they hold (offline)")
    p_suites.add_argument("--suites", default=str(HERE / "suites.json"), help="the suite file")
    p_suites.add_argument("--scenario-root", default=str(HERE / "scenarios"))
    p_suites.add_argument("-v", "--verbose", action="store_true", help="list each suite's scenarios")

    p_schema = sub.add_parser("check-schema", help="compare this runner's action and metric tables with the "
                                                    "server source and the README (offline)")
    p_schema.add_argument("--source", default=str(DEFAULT_CPP), help="GameplayTestSteps.cpp")
    p_schema.add_argument("--readme", default=str(HERE / "README.md"))

    sub.add_parser("list", help="scenarios the server can see")
    p_status = sub.add_parser("status", help="active run or a finished run's result")
    p_status.add_argument("run_id", nargs="?")
    sub.add_parser("abort", help="abort the active run")

    args = parser.parse_args(argv)
    try:
        if args.command == "validate":
            return cmd_validate(args)
        if args.command == "run":
            return cmd_run(args)
        if args.command == "suites":
            return cmd_suites(args)
        if args.command == "check-schema":
            return cmd_check_schema(args)
        if args.command == "list":
            return cmd_simple(args, ".dca test list")
        if args.command == "status":
            return cmd_simple(args, ".dca test status" + (f" {args.run_id}" if args.run_id else ""))
        return cmd_simple(args, ".dca test abort")
    except InfraError as exc:
        print(f"error: {exc}", file=sys.stderr)
        return EXIT_INFRA


if __name__ == "__main__":
    sys.exit(main())
