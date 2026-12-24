#!/usr/bin/env python3
"""Legion Assaults of the Broken Isles: the zone files a_<zone>.py and the zones' staged rows -> staged SQL.

    python a_common.py snapshot        first: copies of the newest staged SQL of the zones and the world quests
    python a_build.py [--places]       -> <stage>/sql/LegionAssaults/01..06, <stage>/out/review_<zone>.txt, <stage>/looks_needed.csv
                                       --places: work all places out again instead of taking the kept ones (work/places.json)

What it makes: four game events (247-250), own copies at 253-255 in phase bit 18 bound to them, the quests with texts, map areas, conditions,
phase rules and rewards, the battle's controller with its groups (creature_summon_groups), and the quests' rows of dc_world_quest.
Numbers come from the place in the zone file, so they stay when texts change. Shapes and numbers of the tiers: q_build.py (world quests),
whose method this copies. Rules and reasons: 15_LEGION_ASSAULTS.md.
"""
import collections
import csv
import hashlib
import importlib
import json
import math
import os
import re
import sys

import a_common as A
import a_words as W
import legion_band as LB
from a_common import AREA, DALARAN, ENTRY, EVENT, GUID, MAP, NICE, ORDER, PHASE, SCOUT, STAGE

FIRST_START = "2026-12-01 18:00:00"                        # Azsuna; the others 18.5 hours after each other
LENGTH, DISTANCE = 360, 1110                               # minutes: how long one lasts, from one start to the next
STARTS = ("2026-12-01 18:00:00", "2026-12-02 12:30:00", "2026-12-03 07:00:00", "2026-12-04 01:30:00")
ZONE_ENTRY, ZONE_GUID, PER_QUEST, PER_GUID = 2000, 1000, 60, 60
LOOT = {0: ENTRY + 21, 1: ENTRY + 22, 2: ENTRY + 23}       # by rank
CHANCE = {0: (1.2, 0.1), 1: (6.0, 0.3), 2: (35.0, 3.0)}    # gear 805-813, world epic 821: as the world quests
FACTION = {"Azsuna": 1900, "Valsharah": 1883, "Highmountain": 1828, "Stormheim": 1948}
KIRIN_TOR = 1090
WMA = {"Azsuna": 1227, "Stormheim": 1228, "Valsharah": 1229, "Highmountain": 1231}
KIND = {"field": 3, "elite": 4, "battle": 5, "wrapper": 6}                                   # dc_world_quest.kind
MONEY = {"field": 388000, "elite": 776000, "wrapper": 776000, "battle": 1164000}
REPUTE = {"field": (5, 4), "elite": (6, 5), "wrapper": (6, 5), "battle": (7, 6)}             # zone, Kirin Tor
NEEDED = 4                                                  # what the wrapper counts
# health (times a player's), damage (share of a player's health a swing takes), rank, levels, respawn
TIER = {"normal": (2.5, 0.045, 0, 253, 255, 90), "minus": (0.6, 0.030, 0, 253, 255, 75), "named": (5.0, 0.055, 0, 255, 255, 120),
        "big": (5.0, 0.060, 1, 254, 255, 120), "danger": (25.0, 0.110, 2, 255, 255, 300),
        "portal": (7.0, 0.0, 0, 255, 255, 0), "captain": (12.0, 0.075, 1, 255, 255, 0), "commander": (85.0, 0.090, 1, 255, 255, 0),
        "ally": (60.0, 0.100, 1, 255, 255, 0), "helper": (15.0, 0.060, 0, 255, 255, 0)}
SUBNAME = {"danger": "Legion Assault", "commander": "Commander of the Assault"}
HOSTILE, FRIEND, ESCORT = 14, 35, 250                       # 250: fights demons, friendly to both sides' players
UNIT_KEEP = 0xFFFFFFFF & ~(0x2 | 0x100 | 0x200 | 0x1000 | 0x20000 | 0x40000 | 0x2000000 | 0x8 | 0x80000 | 0x4000000)       # the last: "can be skinned", from a corpse
BOSS_IMMUNE = -273                                          # stuns, fears, slows and the like; interrupts and taunts work
LOW = (2, 0, 30, 0, 0)
KITS = {"brute": (((0, 6000, 9000, 9000, 13000), 28168, 2, "Arcing Smash"), ((0, 14000, 18000, 19000, 25000), 37592, 2, "Knockdown"), (LOW, 8599, 1, "Enrage")),
        "warrior": (((0, 5000, 8000, 7000, 11000), 15496, 2, "Cleave"), ((0, 10000, 14000, 14000, 18000), 13737, 2, "Mortal Strike"), (LOW, 8599, 1, "Enrage"))}
NEVER = {80576: "does not exist", 178753: "nothing", 202833: "0.62 of a player's health in 12 seconds", 183872: "0.62 in 6 seconds", 216843: "0.68, 60 yards round",
         209470: "summons an eye that stays", 209263: "does nothing here", 218625: "0.19 every second for 8 seconds", 219367: "0.41 every second for ever",
         223621: "0.45 at once", 22665: "0.93 at once, 30 yards round", 169030: "1.39 in 30 seconds", 222157: "1.4 in 8 seconds, in front", 203373: "a flight time as speed", 223648: "summons"}       # spells of the lenders that no copy gets (a_spells.py)
WRONG = {18271, 1126, 11686}                                # in Legion's records as a look, but an ethereal and two invisible ones
SAFE_EVENTS, SAFE_ACTIONS = {0, 2, 4, 9, 13, 14, 16}, {1, 11, 25}
FROM_WQ, FROM_NPC, FROM_GRAVE = 45, 60, 85                  # yards: no spawn of ours nearer to a world quest's spawn, to somebody one talks to, to a graveyard
FIELD_ROOM, FIELD_LEAST = 60, 90
RING = 26.0                                                 # the battle's portals round the middle
G_PORTALS, G_WAVE, G_COMMANDER, G_GUARDS, G_ALLIES, G_PACK = 1, 2, 4, 5, 7, 11               # groups; the C++ names them the same way
TALK = ("muster", "portals", "waves", "won", "lost")        # creature_text groups 0.. of the controller
CORPSE_TIMED, MANUAL = 6, 8


def text(s):
    return "'" + s.replace("\\", "\\\\").replace("'", "''") + "'"


def lit(v):
    if v is None:
        return "NULL"
    if isinstance(v, str):
        return text(v)
    if isinstance(v, float):
        s = ("%.6f" % v).rstrip("0").rstrip(".")
        return s if s not in ("", "-0") else "0"
    return str(v)


class Sql:
    """one file: DELETE before INSERT, one row a line"""

    def __init__(self, name, title):
        self.name, self.parts = name, ["-- Broken Isles, Legion Assaults (level 255): " + title,
                                       "-- Generated by BrokenIsles/tools/a_build.py; run it again instead of editing this file.", ""]

    def rows(self, table, where, rows, note=""):
        if note:
            self.parts.append("-- " + note)
        self.parts += ["DELETE FROM `%s` WHERE %s;" % (table, w) for w in ([where] if isinstance(where, str) else where)]
        if rows:
            cols = list(rows[0])
            assert all(list(r) == cols for r in rows), table
            self.parts.append("INSERT INTO `%s` (%s) VALUES" % (table, ", ".join("`%s`" % c for c in cols)))
            self.parts.append(",\n".join("(" + ", ".join(lit(v) for v in r.values()) + ")" for r in rows) + ";")
        self.parts.append("")

    def write(self):
        with open("%s/sql/%s/%s" % (STAGE, A.FOLDER, self.name), "w", encoding="utf-8", newline="\n") as fh:
            fh.write("\n".join(self.parts).rstrip("\n") + "\n")


def load_zones():
    """{zone: its module}, every quest with its numbers"""
    out, seen = {}, set()
    for zi, z in enumerate(ORDER):
        try:
            m = importlib.import_module("a_" + z.lower())
        except ModuleNotFoundError:
            continue
        assert m.ZONE == z and len(m.FIELDS) == 5 and len(m.ELITES) == 4, z
        m.QUESTS = m.FIELDS + m.ELITES + [m.WRAPPER, m.BATTLE]
        for s, q in enumerate(m.QUESTS):
            assert q["id"] not in seen, q["id"]
            seen.add(q["id"])
            q.update(zone=z, zi=zi, slot=s, cast=m.CAST, entry=ENTRY + 100 + zi * ZONE_ENTRY + s * PER_QUEST, guid=GUID + 1 + zi * ZONE_GUID + s * PER_GUID)
        m.BATTLE["entry"] = ENTRY + 1100 + zi * ZONE_ENTRY        # +0 the portal, +1 the commander, +2 the controller: known to the C++
        out[z] = m
    return out


def credit(zi):
    """the creature a wrapper counts: one per zone"""
    return ENTRY + 11 + zi


class Builder:
    def __init__(self, fresh):
        import a_looks
        self.z, self.lg, self.cls = A.Zones(), A.Legion(), {}
        self.looks, self.displays = a_looks.Looks(self.z), a_looks.displays
        for r in A.live("SELECT level, class, basehp2, damage_exp2 FROM creature_classlevelstats WHERE level IN (254, 255)"):
            self.cls[int(r[0]), int(r[1])] = float(r[2]), float(r[3])
        self.keep_file = A.WORK + "/places.json"
        self.keep = {} if fresh or not os.path.exists(self.keep_file) else json.load(open(self.keep_file, encoding="utf-8"))
        self.areas = {int(r["ID"]): r["AreaName_lang"] for r in A.wago("AreaTable")}
        self.out, self.wanted = collections.defaultdict(list), {}
        self.wq = [(r["x"], r["y"], r["z"]) for r in self.z.q(
            "SELECT position_x x, position_y y, position_z z FROM creature WHERE phaseMask = ? AND guid BETWEEN 6080000 AND 6089999 UNION ALL "
            "SELECT position_x, position_y, position_z FROM gameobject WHERE phaseMask = ? AND guid BETWEEN 6080000 AND 6089999", PHASE, PHASE)]
        self.people = [(r["x"], r["y"], r["z"]) for r in self.z.q(
            "SELECT c.position_x x, c.position_y y, c.position_z z FROM creature c JOIN creature_template t ON t.entry = c.id WHERE c.map = ? AND "
            "c.phaseMask & 1 AND (t.npcflag & 0x13082 OR c.id IN (SELECT id FROM creature_queststarter) OR c.id IN (SELECT id FROM creature_questender))", MAP)]
        self.graves = A.graveyards()
        self.others = [(r["x"], r["y"], r["z"]) for r in self.z.q(
            "SELECT c.position_x x, c.position_y y, c.position_z z FROM creature c JOIN creature_template t ON t.entry = c.id WHERE c.map = ? AND "
            "NOT t.flags_extra & 0x80", MAP)]
        self.gear3, self.gear4 = self.gear_sets(3), self.gear_sets(4)

    # ---- places ---------------------------------------------------------------------------------------------------
    def good(self, p):
        """away from the world quests' copies and from everybody one talks to"""
        near = lambda q, r: math.dist(p[:2], q[:2]) < r and abs(p[2] - q[2]) < 60  # noqa: E731
        return (not any(near(q, FROM_WQ) for q in self.wq) and not any(near(q, FROM_NPC) for q in self.people) and
                not any(near(q, FROM_GRAVE) for q in self.graves))

    def center(self, q):
        """the middle of the field: where most of the spawns are"""
        pts = []
        for g in q["goals"]:
            if isinstance(g.get("at"), tuple):
                pts.append(g["at"][:3])
            for e in g["entries"]:
                pts += [(p["x"], p["y"], p["z"]) for p in self.lg.spawns(e)] if e else []
        assert pts, q["title"]
        best = max(pts, key=lambda p: (sum(math.dist(p[:2], o[:2]) < 130 for o in pts), -sum(min(math.dist(p[:2], o[:2]), 400) for o in pts)))
        return best, pts

    def places(self, q):
        key = hashlib.md5(json.dumps([[sorted((str(k), v) for k, v in g["entries"].items()), g.get("at"), g["kind"], bool(g.get("still"))] for g in q["goals"]] + [
            3, len(self.wq), round(sum(p[0] for p in self.wq), 1), len(self.people), len(self.others)]).encode()).hexdigest()
        old = self.keep.get(str(q["id"]))
        if old and old["key"] == key:
            return old["goals"]
        import a_places
        mid, pts = self.center(q)
        far = max(math.dist(mid[:2], p[:2]) for p in pts if math.dist(mid[:2], p[:2]) < 260)
        room = a_places.Places(mid, max(far, 60) + 90, self.others + self.wq)
        out = []
        for g in q["goals"]:
            rows, at = [], g.get("at")
            for e, n in g["entries"].items():
                if isinstance(at, tuple) and len(at) == 4:
                    spots = [dict(x=p[0], y=p[1], z=p[2], o=round((i * 2.4) % 6.283, 3), how="made") for i, p in enumerate(room.around(
                        at[:3], at[3], n, good=self.good))]
                    assert len(spots) == n, ("no room", q["title"], e, len(spots), n)
                else:
                    src = [dict(x=at[0], y=at[1], z=at[2], o=0.0)] if isinstance(at, tuple) else self.lg.spawns(at or e) if e or at else []
                    if not src and at is None:
                        src = [p for k in g["entries"] for p in self.lg.spawns(k)]
                    assert src, ("Legion has no spawn", q["title"], e)
                    if g["kind"] == "one" and not self.good((src[0]["x"], src[0]["y"], src[0]["z"])):    # his own place is somebody else's: the nearest free one
                        p = room.around((src[0]["x"], src[0]["y"], src[0]["z"]), 120, 1, good=self.good)[0]
                        src = [dict(x=p[0], y=p[1], z=p[2], o=src[0]["o"])]
                        room.used.pop()
                    src = [p for p in src if g["kind"] == "one" or (math.dist(mid[:2], (p["x"], p["y"])) < 260 and self.good((p["x"], p["y"], p["z"])))]
                    src.sort(key=lambda p: math.dist(mid[:2], (p["x"], p["y"])))
                    got = []
                    for gap in (9, 5, 2):
                        for p in src:
                            if len(got) < n and p not in got and all(math.dist((p["x"], p["y"], p["z"]), (o["x"], o["y"], o["z"])) >= gap for o in got):
                                got.append(p)
                    assert got, ("every spawn is too near to somebody", q["title"], e)
                    k = 0
                    while len(got) < n:                   # fewer originals than copies: another one beside them
                        got.append(dict(got[k]))
                        k += 1
                    spots = []
                    for p in got:
                        x, y, z, how = room.own((p["x"], p["y"], p["z"]), ground=g["kind"] in ("use", "talk") or bool(g.get("still")))
                        spots.append(dict(x=x, y=y, z=z, o=p["o"], how=how))
                rows += [dict(s, e=e, area=room.area(s["x"], s["y"])) for s in spots]
            out.append(rows)
        self.keep[str(q["id"])] = dict(key=key, goals=out)
        with open(self.keep_file, "w", encoding="utf-8") as fh:
            json.dump(self.keep, fh)
        return out

    # ---- the copies -----------------------------------------------------------------------------------------------
    def creature(self, q, entry, key, tier, goal=0, talk=None, still=False):
        """one template of ours: who stands in the zone's CAST under key"""
        z, w = self.z, q["cast"][key]
        t = z.one("creature_template", "entry", w["base"])
        assert t, ("no staged template", w["base"], w["name"])
        hp, dmg, rank, lo, hi, respawn = TIER[tier]
        lv = 254 if lo < 255 else 255
        base_hp, base_dmg = self.cls[lv, t["unit_class"]]
        player = 13134 + (lv - 80) * 515
        rich = {0: 1}.get(rank, 2.5)
        t = dict(t, entry=entry, difficulty_entry_1=0, difficulty_entry_2=0, difficulty_entry_3=0, KillCredit1=goal if goal != entry else 0, KillCredit2=0,
                 name=w["name"], subname=SUBNAME.get(tier, None), IconName=None, gossip_menu_id=0, minlevel=lo, maxlevel=hi, exp=2, faction=HOSTILE, npcflag=0,
                 rank=rank, unit_flags=t["unit_flags"] & UNIT_KEEP, dynamicflags=0, type_flags=t["type_flags"] & ~(0x1 | 0x4), lootid=LOOT[rank], pickpocketloot=0,
                 VehicleId=0, MovementType=0, ScriptName="", AIName="", RegenHealth=1, RacialLeader=0, ExperienceModifier=1.0, PetSpellDataId=0,
                 mingold=round(255 * 100 * rich), maxgold=round(255 * 180 * rich), HealthModifier=round(hp * LB.health_factor(lv) * player / base_hp, 2),
                 DamageModifier=round(dmg * player / (base_dmg * 1.25), 2), CreatureImmunitiesId=BOSS_IMMUNE if tier == "commander" else 0,
                 flags_extra=t["flags_extra"] & ~(0x2 | 0x80 | 0x400 | 0x2000 | 0x8000 | 0x40000000), VerifiedBuild=1)
        if talk:
            t.update(faction=FRIEND, npcflag=1, unit_flags=0x300, rank=0, lootid=0, mingold=0, maxgold=0, HealthModifier=1.0, DamageModifier=1.0,
                     minlevel=255, maxlevel=255, flags_extra=2, AIName="SmartAI", skinloot=0, type_flags=0)
            respawn = 45
        if tier in ("ally", "helper"):
            t.update(faction=ESCORT, unit_flags=0, lootid=0, mingold=0, maxgold=0, skinloot=0)
        if tier == "portal":
            t.update(type=10, unit_class=1, lootid=0, mingold=0, maxgold=0, skinloot=0, DamageModifier=0.1, AIName="PassiveAI", CreatureImmunitiesId=-361,
                     HealthModifier=round(hp * LB.health_factor(lv) * player / self.cls[lv, 1][0], 2))
        if w["type"] or t["faction"] == HOSTILE and t["type"] == 7:
            t["type"] = w["type"] or 3
        models = z.q("SELECT * FROM creature_template_model WHERE CreatureID = ? ORDER BY Idx", w["base"])
        assert models, ("no look", w["base"])
        shown = self.look(q, key, w, models)
        if shown:
            models = [dict(models[0], Idx=i, CreatureDisplayID=d, DisplayScale=s, Probability=1.0) for i, (d, s) in enumerate(shown)]
        self.out["creature_template_model"] += [dict(m, CreatureID=entry, DisplayScale=round(m["DisplayScale"] * (1 if shown else w["scale"]), 3), VerifiedBuild=1) for m in models]
        a = z.one("creature_template_addon", "entry", w["base"])
        if a and not w["display"] and not still:
            state = (a["bytes1"] or 0) & 0xFF
            self.out["creature_template_addon"].append(dict(a, entry=entry, path_id=0, emote=0, bytes1=(a["bytes1"] or 0) - (state if state in (3, 7, 8) and not talk else 0)))
        for tab, col in (("creature_template_movement", "CreatureId"), ("creature_template_resistance", "CreatureID"), ("creature_equip_template", "CreatureID")):
            if tab in z.tables and (w["arms"] or tab != "creature_equip_template"):
                self.out[tab] += [dict(r, **{col: entry}) for r in z.q("SELECT * FROM `%s` WHERE `%s` = ?" % (tab, col), w["base"])]
        if talk:
            self.talker(q, talk, entry, goal)
        elif still or tier == "portal":
            t.update(AIName="PassiveAI", type=10 if t["type"] == 11 else t["type"], DamageModifier=0.1, lootid=0, mingold=0, maxgold=0,
                     flags_extra=t["flags_extra"] | 0x40)
            self.out["creature_template_movement"] = [r for r in self.out["creature_template_movement"] if r["CreatureId"] != entry]
            self.out["creature_template_movement"].append(dict(CreatureId=entry, Ground=0, Swim=0, Flight=0, Rooted=1, Chase=0, Random=0, InteractionPauseTimer=0))
        else:
            self.fight(q, entry, w, t)
            casts = {r["action_param1"] for r in self.out["smart_scripts"] if r["entryorguid"] == entry and r["action_type"] == 11}
            if tier in ("danger", "captain") and len(casts) < 2:
                self.kit(q, entry, KITS[w["kit"] or "warrior"])
                t["AIName"] = "SmartAI"
        self.out["creature_template"].append(t)
        return respawn, t

    def look(self, q, key, w, models):
        """[(display, size)]: the creature's own looks as soon as we have them, else the stand-in of the zone file ([]: the lender's) and a row of looks_needed.csv"""
        stand_in = [(w["display"], w["scale"])] if w["display"] else []
        own = [d for d in self.displays(self.lg, key) if d not in WRONG]
        named = self.lg.q("bfa", "SELECT name n FROM creature_template WHERE entry = ?", key)
        if not own or not named or named[0]["n"].lower() != w["name"].lower().replace("fel commander xeritas", "xeritas"):
            return stand_in                               # a kind of our own
        have = [d for d in dict.fromkeys(map(self.looks.usable, own)) if d]
        if have:
            return [] if set(have) & {m["CreatureDisplayID"] for m in models} and not w["display"] else [(d, 1.0) for d in have[:4]]
        self.wanted[own[0], key] = (own[0], w["name"], w["display"] or models[0]["CreatureDisplayID"], q["id"], q["title"])
        return stand_in

    def smart(self, entry, i, link, ev, act, target, comment, flags=0):
        pad = lambda v, n: list(v) + [0] * (n - len(v))  # noqa: E731
        ev, act, target = pad(ev, 7), pad(act, 7), pad(target, 5)
        row = dict(entryorguid=entry, source_type=0, id=i, link=link, event_type=ev[0], event_phase_mask=0, event_chance=100, event_flags=flags)
        row.update({"event_param%d" % (k + 1): ev[k + 1] for k in range(6)})
        row["action_type"] = act[0]
        row.update({"action_param%d" % (k + 1): act[k + 1] for k in range(6)})
        row["target_type"] = target[0]
        row.update({"target_param%d" % (k + 1): target[k + 1] for k in range(4)})
        row.update(target_x=0.0, target_y=0.0, target_z=0.0, target_o=0.0, comment=comment)
        self.out["smart_scripts"].append(row)

    def kit(self, q, entry, spells):
        n = sum(1 for r in self.out["smart_scripts"] if r["entryorguid"] == entry)
        for ev, spell, target, words in spells:
            self.smart(entry, n, 0, ev, [11, spell], [target], "Legion Assault %d - %s - cast %s" % (q["id"], "at 30% health" if ev == LOW else "in combat", words),
                       flags=1 if ev == LOW else 0)
            n += 1

    def talker(self, q, g, entry, first):
        who = "Legion Assault %d - %s" % (q["id"], g["what"])
        self.smart(entry, 0, 1, [64], [33, first], [7], who + " - on gossip hello - give credit", flags=1)
        self.smart(entry, 1, 2, [61], [72], [7], who + " - linked - close the gossip window")
        self.smart(entry, 2, 3, [61], [1, 0], [7], who + " - linked - say what happens")
        self.smart(entry, 3, 0, [61], [41, 2500], [1], who + " - linked - leave after 2.5 seconds")
        self.say(entry, 0, g["say"], 16 if g.get("emote") else 12, who)
        self.condition(22, 1, entry, 9, q["id"], "only for who has the quest")

    def say(self, entry, group, words, kind, note):
        """kind: 12 say, 14 yell, 16 emote, 41 boss emote"""
        self.out["creature_text"].append(dict(CreatureID=entry, GroupID=group, ID=0, Text=words, Type=kind, Language=0, Probability=100.0, Emote=0, Duration=0,
                                              Sound=0, BroadcastTextId=0, TextRange=0, comment=note))

    def fight(self, q, entry, w, t):
        """the original's script as far as it is casting in a fight, and what the zone file adds"""
        base = w["base"]
        rows = self.z.q("SELECT * FROM smart_scripts WHERE source_type = 0 AND entryorguid = ? ORDER BY id", base)
        rows = [r for r in rows if r["event_type"] in SAFE_EVENTS and r["action_type"] in SAFE_ACTIONS - {1} and not r["event_phase_mask"] and not (
            r["action_type"] == 11 and (r["target_type"] not in (1, 2, 3, 4, 5, 6, 7) or r["action_param1"] in w["drop"] or r["action_param1"] in NEVER))]
        for i, r in enumerate(rows):
            words = re.sub(r"^.* - ", "", r["comment"] or "") or "cast %d" % r["action_param1"]
            self.out["smart_scripts"].append(dict(r, entryorguid=entry, id=i, link=0, comment="Legion Assault %d, as %d - %s" % (q["id"], base, words[:100])))
        for i, (a, b, c, d, spell, target, words) in enumerate(w["casts"]):
            self.smart(entry, len(rows) + i, 0, (0, a * 1000, b * 1000, c * 1000, d * 1000), [11, spell], [target], "Legion Assault %d - in combat - cast %s" % (q["id"], words))
        if rows or w["casts"]:
            t["AIName"] = "SmartAI"

    def condition(self, kind, group, entry, ctype, value, note):
        self.out["conditions"].append(dict(
            SourceTypeOrReferenceId=kind, SourceGroup=group, SourceEntry=entry, SourceId=0, ElseGroup=0, ConditionTypeOrReference=ctype, ConditionTarget=0,
            ConditionValue1=value, ConditionValue2=0, ConditionValue3=0, NegativeCondition=0, ErrorType=0, ErrorTextId=0, ScriptName="",
            Comment="Legion Assaults: " + note + " (DC)"))

    # ---- spawns ---------------------------------------------------------------------------------------------------
    def stand(self, q, guid, entry, p, respawn, wander=0.0):
        arms = {r["ID"] for r in self.out["creature_equip_template"] if r["CreatureID"] == entry}
        self.out["creature"].append(dict(
            guid=guid, id=entry, map=MAP, zoneId=AREA[q["zone"]], areaId=p["area"] or AREA[q["zone"]], spawnMask=1, phaseMask=PHASE, equipment_id=1 if arms else 0,
            position_x=p["x"], position_y=p["y"], position_z=p["z"], orientation=round(p["o"], 4), spawntimesecs=respawn, wander_distance=wander, currentwaypoint=0,
            curhealth=1, curmana=0, MovementType=1 if wander else 0, npcflag=0, unit_flags=0, dynamicflags=0, ScriptName="", VerifiedBuild=1, CreateObject=0,
            Comment="Legion Assault %d %s" % (q["id"], q["title"])))
        self.out["game_event_creature"].append(dict(eventEntry=EVENT[q["zone"]], guid=guid))

    def quest(self, q):
        """a field or an elite: templates and spawns"""
        e, guid, event = q["entry"], q["guid"], EVENT[q["zone"]]
        q["targets"], q["spots"], q["need"] = [], [], []
        for g, places in zip(q["goals"], self.places(q)):
            names = []
            if g["kind"] == "use":
                t = dict(entry=e, type=10, displayId=g["look"][1], name=g["look"][0], IconName="", castBarCaption="", unk1="", size=float(g["look"][2]))
                t.update({"Data%d" % k: 0 for k in range(24)})
                t.update(Data0=1691, Data1=q["id"], Data3=1, Data5=1, AIName="", ScriptName="", VerifiedBuild=1)
                self.out["gameobject_template"].append(t)
                for p in places:
                    self.out["gameobject"].append(dict(
                        guid=guid, id=e, map=MAP, zoneId=AREA[q["zone"]], areaId=p["area"] or AREA[q["zone"]], spawnMask=1, phaseMask=PHASE, position_x=p["x"],
                        position_y=p["y"], position_z=p["z"], orientation=round(p["o"], 4), rotation0=0.0, rotation1=0.0, rotation2=round(math.sin(p["o"] / 2), 6),
                        rotation3=round(math.cos(p["o"] / 2), 6), spawntimesecs=60, animprogress=100, state=1, ScriptName="", VerifiedBuild=1,
                        Comment="Legion Assault %d %s" % (q["id"], q["title"])))
                    self.out["game_event_gameobject"].append(dict(eventEntry=event, guid=guid))
                    guid += 1
                goal, names = -e, ["%s (object %d)" % (g["look"][0], e)]
                e += 1
            else:
                tier = g.get("tier") or ("named" if g["kind"] == "one" else "big" if g.get("big") else "minus" if g.get("minus") else "normal")
                goal, ids = e, {}
                for key in g["entries"]:
                    respawn, t = self.creature(q, e, key, "minus" if g.get("still") else tier, goal, g if g["kind"] == "talk" else None, bool(g.get("still")))
                    ids[key] = e
                    names.append("%s (%d as %d, %d stand, type %d, %s)" % (t["name"], e, q["cast"][key]["base"], g["entries"][key], t["type"], ", ".join(
                        str(r["action_param1"]) for r in self.out["smart_scripts"] if r["entryorguid"] == e and r["action_type"] == 11) or t["AIName"] or "no spells"))
                    if any(p["e"] == key and p["how"] == "air" for p in places):
                        self.fly(e)
                    e += 1
                for p in places:
                    wander = 5.0 if g["kind"] == "kill" and not g.get("still") and p["how"] != "same" else 0.0
                    self.stand(q, guid, ids[p["e"]], p, respawn, wander)
                    guid += 1
            assert guid <= q["guid"] + PER_GUID, ("too many spawns", q["title"], guid - q["guid"])
            q["need"].append((goal, g["n"]))
            q["targets"].append(names)
            q["spots"].append(places)
        assert e <= q["entry"] + PER_QUEST

    def fly(self, entry):
        """the core lets fly only who has a row for it"""
        row = next((r for r in self.out["creature_template_movement"] if r["CreatureId"] == entry), None)
        if row is None:
            self.out["creature_template_movement"].append(dict(CreatureId=entry, Ground=1, Swim=1, Flight=1, Rooted=0, Chase=0, Random=0, InteractionPauseTimer=None))
        else:
            row["Flight"] = 1

    # ---- the closing battle -----------------------------------------------------------------------------------------
    def battle(self, q):
        e, at = q["entry"], q["at"]
        portal, commander, control, extra = e, e + 1, e + 2, e + 10
        spots = self.battle_places(q)
        mid = spots["mid"]
        q["cast"] = dict(q["cast"], portal=W.who("Legion Portal", 110025, display=28287, scale=3.0, arms=False))
        ids, lines = {}, []

        def make(key, tier, entry=None):
            nonlocal extra
            if key in ids:
                return ids[key]
            ids[key] = entry or extra
            extra += entry is None
            _r, t = self.creature(q, ids[key], key, tier, 0)
            lines.append("%-10s %s (%d as %d, type %d, %s)" % (tier, t["name"], ids[key], q["cast"][key]["base"], t["type"], ", ".join(
                str(r["action_param1"]) for r in self.out["smart_scripts"] if r["entryorguid"] == ids[key] and r["action_type"] == 11) or t["AIName"] or "no spells"))
            return ids[key]

        make("portal", "portal", portal)
        make(q["commander"], "commander", commander)
        make(q["captain"], "captain")
        for k in q["lieutenants"]:
            make(k, "big")
        minions = lambda k: make(k, "normal")  # noqa: E731
        put = lambda group, entry, p, how=CORPSE_TIMED, stay=30000: self.out["creature_summon_groups"].append(dict(  # noqa: E731
            summonerId=control, summonerType=0, groupId=group, entry=entry, position_x=p[0], position_y=p[1], position_z=p[2],
            orientation=round(math.atan2(mid[1] - p[1], mid[0] - p[0]) % (2 * math.pi), 3), summonType=how, summonTime=stay,
            Comment="Legion Assault %d: %s" % (q["id"], {G_PORTALS: "portals", G_WAVE: "first wave", G_WAVE + 1: "second wave", G_COMMANDER: "commander", G_GUARDS: "help at 66%",
                                                         G_GUARDS + 1: "help at 33%", G_ALLIES: "allies"}.get(group, "out of portal %d" % (group - G_PACK + 1)))))
        for k, p in enumerate(spots["portals"]):
            put(G_PORTALS, portal, p)
            each = [key for key, n in q["portal"] for _ in range(n)]
            for j, key in enumerate(each):
                put(G_PACK + k, minions(key), spots["packs"][k][j])
        for w, wave in enumerate(q["waves"]):
            each = [key for key, n in wave for _ in range(n)] + ([q["captain"]] if w else [])
            for j, key in enumerate(each):
                put(G_WAVE + w, ids[key] if key in ids else minions(key), spots["waves"][w][j])
        put(G_COMMANDER, commander, spots["commander"], stay=60000)
        for h in range(2):
            each = [key for key, n in q["guards"] for _ in range(n * (h + 1))]
            for j, key in enumerate(each):
                put(G_GUARDS + h, minions(key), spots["waves"][1 - h][j])
        first = True
        for j, key in enumerate(key for key, n in q["allies"] for _ in range(n)):
            put(G_ALLIES, make(key, "ally" if first else "helper"), spots["allies"][j], MANUAL, 0)
            first = False
        # the controller: nobody sees it, it speaks to the zone and leads the battle (npc_legion_assault_battle)
        base = self.z.one("creature_template", "entry", 115684)
        t = dict(base, entry=control, KillCredit1=0, name=q["title"], subname=None, gossip_menu_id=0, minlevel=255, maxlevel=255, faction=FRIEND, npcflag=0, rank=0,
                 unit_flags=0x2000300, type_flags=0, type=10, lootid=0, pickpocketloot=0, skinloot=0, mingold=0, maxgold=0, AIName="",
                 ScriptName="npc_legion_assault_battle", MovementType=0, HealthModifier=1.0, DamageModifier=1.0, flags_extra=0x82, VerifiedBuild=1)
        self.out["creature_template"].append(t)
        self.blank_look(control)
        self.stand(q, q["guid"], control, dict(x=mid[0], y=mid[1], z=mid[2], o=0.0, area=spots["area"]), 60)
        for k, name in enumerate(TALK):
            self.say(control, k, q["says"][name], 41, "%s - %s" % (q["title"], name))
        self.say(commander, 0, q["says"]["commander"], 14, q["title"] + " - the commander comes")
        self.say(commander, 1, q["says"]["half"], 14, q["title"] + " - at 66% and 33% health")
        self.say(ids[q["allies"][0][0]], 0, q["says"]["ally"], 14, q["title"] + " - an ally joins")
        q["need"] = [(portal, len(spots["portals"])), (commander, 1)]
        q["targets"], q["spots"] = [lines], [[dict(x=p[0], y=p[1], z=p[2], how=p[3], area=spots["area"]) for p in spots["portals"]]]
        q["mid"] = mid

    def blank_look(self, entry):
        m = self.z.q("SELECT * FROM creature_template_model WHERE CreatureID = 115684 ORDER BY Idx")[0]
        self.out["creature_template_model"].append(dict(m, CreatureID=entry, Idx=0, CreatureDisplayID=11686, DisplayScale=1.0, Probability=1.0, VerifiedBuild=1))

    def battle_places(self, q):
        """the middle, four portals round it, places before each portal, two waves, the commander, the allies: all on level open ground"""
        size = dict(packs=sum(n for _k, n in q["portal"]), waves=max(sum(n for _k, n in w) for w in q["waves"]) + 1, allies=sum(n for _k, n in q["allies"]))
        key = hashlib.md5(json.dumps([q["at"], size, RING, q.get("ring"), len(self.others), 4]).encode()).hexdigest()
        old = self.keep.get(str(q["id"]))
        if old and old["key"] == key:
            return old["spots"]
        import a_places
        x0, y0, z0 = q["at"]
        room = a_places.Places(q["at"], 110, self.others)
        x0, y0, z0, how = room.own(q["at"], 0.8)
        r = room.near(x0, y0, 80)
        ring, best = q.get("ring", RING), None

        def seen(p):
            return not r.hits((x0, y0, z0 + 2.0), (p[0], p[1], p[2] + 2.0))

        def at(a, d, gap=4.0):
            """the nearest good place to this direction and distance that the middle can see"""
            for dd in (0, -3, 3, -6, 5):
                for da in (0, 0.12, -0.12, 0.25, -0.25, 0.4, -0.4):
                    x, y = x0 + (d + dd) * math.cos(a + da), y0 + (d + dd) * math.sin(a + da)
                    f = r.floor(x, y, z0, 0.35 * d + 1, 0.35 * d + 1)
                    if f is not None and not room.wet(x, y, f) and room.clear(x, y, f, gap) and room.near(x, y, 20).free(x, y, f, 0.8) and seen((x, y, f)):
                        return round(x, 3), round(y, 3), round(f + 0.05, 3), "made"
            return None

        def take(a, d, gap=4.0):
            p = at(a, d, gap)
            assert p, ("no room in the battle", q["title"], round(a, 2), d)
            room.used.append(p[:3])
            return p

        for k in range(24):                               # turn the cross of portals until all four stand well
            a = k * math.pi / 48
            four = [at(a + j * math.pi / 2, ring) for j in range(4)]
            if all(four):
                flat = sum(abs(p[2] - z0) for p in four)
                if best is None or flat < best[0]:
                    best = flat, a
        assert best, ("no place for four portals", q["title"])
        a = best[1]
        out = dict(mid=(x0, y0, z0, how), area=room.area(x0, y0))
        out["portals"] = [take(a + j * math.pi / 2, ring) for j in range(4)]
        out["packs"] = [[take(a + j * math.pi / 2 + (i - (size["packs"] - 1) / 2) * 0.22, ring - 7, 2.5) for i in range(size["packs"])] for j in range(4)]
        out["waves"] = [[take(a + math.pi / 4 + w * math.pi + (i - (size["waves"] - 1) / 2) * 0.2, ring + (i % 2) * 4, 2.5) for i in range(size["waves"])] for w in range(2)]
        out["commander"] = take(a + math.pi * 3 / 4, ring, 5.0)
        out["allies"] = [take(a + math.pi * 7 / 4 + (i - (size["allies"] - 1) / 2) * 0.7, 8, 2.5) for i in range(size["allies"])]
        self.keep[str(q["id"])] = dict(key=key, spots=out)
        with open(self.keep_file, "w", encoding="utf-8") as fh:
            json.dump(self.keep, fh)
        return out

    # ---- quest rows -------------------------------------------------------------------------------------------------
    def words_of(self, q):
        """the line of the quest log and the lines of the goals"""
        if q["kind"] == "wrapper":
            return "Finish %d assault quests in %s." % (NEEDED, NICE[q["zone"]]), ["Assault quests finished"]
        if q["kind"] == "battle":
            return "Close the Legion's portals and defeat %s %s." % (q["cast"][q["commander"]]["name"], q["place"]), ["Legion portals closed", ""]
        steps, objective = [], []
        for g, names in zip(q["goals"], q["targets"]):
            if g["kind"] == "one":
                verb, step = "kill", re.sub("^The ", "the ", names[0].split(" (")[0])
                objective.append("")
            else:
                verb, step = g["verb"].lower(), "%d %s" % (g["n"], g["what"])
                objective.append(g.get("done") or "%s %s" % (g["what"][0].upper() + g["what"][1:], W.PAST[g["verb"]]))
            if steps and steps[-1][0] == verb:
                steps[-1][1].append(step)
            else:
                steps.append((verb, [step]))
        steps = [v + " " + ", ".join(s[:-1]) + (" and " if len(s) > 1 else "") + s[-1] for v, s in steps]
        log = ", ".join(steps[:-1]) + (", and " if len(steps) > 2 or any(" and " in s for s in steps[:-1]) else " and " if len(steps) > 1 else "") + (
            steps[-1] + " " + q["place"] + ".")
        return log[0].upper() + log[1:], objective

    def quest_rows(self, q):
        z, kind, i = q["zone"], q["kind"], q["id"]
        if kind == "wrapper":
            q["need"], q["spots"], q["targets"] = [(credit(q["zi"]), NEEDED)], [], []
        q["log"], q["objective"] = self.words_of(q)
        choice = {"field": lambda: [], "elite": lambda: self.gear3[self.elite_gear[(q["zi"] * 4 + q["slot"] - 5) % len(self.elite_gear)]],
                  "wrapper": lambda: self.gear3[q["gear"]], "battle": lambda: self.gear4[q["gear"]]}[kind]()
        q["choice"] = choice
        r = self.blank("quest_template")
        r.update(ID=i, QuestType=2, QuestLevel=255, MinLevel=255, QuestSortID=AREA[z], QuestInfoID=1 if kind == "elite" else 0, SuggestedGroupNum=3 if kind == "elite" else 0,
                 RewardXPDifficulty=0, RewardMoney=MONEY[kind], Flags=8)
        for k in range(6):
            r["RewardChoiceItemID%d" % (k + 1)], r["RewardChoiceItemQuantity%d" % (k + 1)] = (choice[k], 1) if k < len(choice) else (0, 0)
        r.update(RewardFactionID1=FACTION[z], RewardFactionValue1=REPUTE[kind][0], RewardFactionID2=KIRIN_TOR, RewardFactionValue2=REPUTE[kind][1], LogTitle=q["title"],
                 LogDescription=q["log"], QuestDescription=q["offer"], AreaDescription="", QuestCompletionLog="Finish here, or report to the scout in %s or in Dalaran." % NICE[z])
        for k in range(4):
            r["RequiredNpcOrGo%d" % (k + 1)], r["RequiredNpcOrGoCount%d" % (k + 1)] = q["need"][k] if k < len(q["need"]) else (0, 0)
            r["ObjectiveText%d" % (k + 1)] = q["objective"][k] if k < len(q["objective"]) else ""
        r["VerifiedBuild"] = 1
        self.out["quest_template"].append(r)
        prev = self.wrapper_of[z] if kind == "battle" else 0
        self.out["quest_template_addon"].append(dict(self.blank("quest_template_addon"), ID=i, PrevQuestID=prev, SpecialFlags=0))
        self.out["quest_offer_reward"].append(dict(ID=i, Emote1=1, RewardText=q["reward"], VerifiedBuild=1))
        self.out["quest_request_items"].append(dict(ID=i, EmoteOnComplete=1, EmoteOnIncomplete=1, CompletionText=q["progress"], VerifiedBuild=1))
        for w in (SCOUT[z], DALARAN):
            self.out["creature_queststarter"].append(dict(id=w, quest=i))
            self.out["creature_questender"].append(dict(id=w, quest=i))
        self.condition(19, 0, i, 12, EVENT[z], "offered while %s is under attack" % NICE[z])
        self.out["dc_quest_phase"].append(dict(map=MAP, phase_mask=PHASE, quest=i, quest_status_mask=10, quest2=0, quest2_status_mask=0, team=0,
                                               comment="Legion Assault taken: " + q["title"][:60]))
        self.out["dc_quest_auto_complete"].append(dict(quest_id=i, enabled=1, comment="Legion Assault"))
        s = self.scout_at[z]
        self.poi(i, 0, -1, WMA[z], [(s["x"], s["y"])])
        if kind == "battle":
            for k in range(2):
                self.poi(i, k + 1, k, WMA[z], [(q["mid"][0], q["mid"][1])])
        for k, spots in enumerate(q["spots"] if kind != "battle" else ()):
            self.poi(i, k + 1, k, WMA[z], hull([(p["x"], p["y"]) for p in spots]))
        self.out["dc_world_quest"].append(self.world_quest(q))

    def world_quest(self, q):
        """the row the world quest system reads: kind, middle and radius of the field"""
        if q["kind"] == "wrapper":
            s = self.scout_at[q["zone"]]
            x, y, z, r = s["x"], s["y"], s["z"], 0
        elif q["kind"] == "battle":
            (x, y, z, _h), r = q["mid"], 120
        else:
            pts = [p for s in q["spots"] for p in s]
            x, y, r = circle([(p["x"], p["y"]) for p in pts])
            hs = [p["z"] for p in pts]
            z, r = (min(hs) + max(hs)) / 2, max(FIELD_LEAST, math.ceil(r + 0.2 + FIELD_ROOM))
        q["field"] = (x, y, z, r)
        return dict(quest=q["id"], kind=KIND[q["kind"]], map=MAP, x=round(x, 1), y=round(y, 1), z=round(z, 1), radius=float(r),
                    players=3 if q["kind"] in ("elite", "battle") else 1, comment="Legion Assault, %s: %s" % (NICE[q["zone"]], q["title"]))

    def blank(self, table):
        """every column of the table, empty"""
        r = self.z.q("SELECT * FROM `%s` WHERE ID = (SELECT MAX(ID) FROM `%s` WHERE ID < 39999)" % (table, table))[0]
        kinds = {c["name"]: c["type"] for c in self.z.q("PRAGMA table_info(`%s`)" % table)}
        return {k: "" if isinstance(v, str) or "CHAR" in kinds[k].upper() or "TEXT" in kinds[k].upper() else 0 for k, v in r.items()}

    def poi(self, i, k, objective, wma, points):
        self.out["quest_poi"].append(dict(QuestID=i, id=k, ObjectiveIndex=objective, MapID=MAP, WorldMapAreaId=wma, Floor=0, Priority=0,
                                          Flags=2 if objective < 0 else 0, VerifiedBuild=1))
        self.out["quest_poi_points"] += [dict(QuestID=i, Idx1=k, Idx2=n, X=round(x), Y=round(y), VerifiedBuild=1) for n, (x, y) in enumerate(points)]

    # ---- gear: the staged ladder's own pieces of band 255 (as q_build.py) --------------------------------------------
    def gear_sets(self, quality):
        rows = self.z.q("SELECT entry e, name n, class c, subclass s, InventoryType t, stat_type1 a, stat_type2 b, stat_type3 d, stat_type4 f FROM item_template "
                        "WHERE entry BETWEEN 446800 AND 447199 AND Quality = ? AND ItemLevel = ? ORDER BY entry", quality, 813 if quality == 3 else 821)
        assert len(rows) > 90, len(rows)

        def pick(sub, slots, stat, tank=False, nth=0, cls=4):
            got = [r for r in rows if r["c"] == cls and r["s"] in (sub if isinstance(sub, tuple) else (sub,)) and r["t"] in slots and stat in (
                r["a"], r["b"], r["d"]) and (12 in (r["d"], r["f"])) == tank]
            assert got, (quality, sub, slots, stat, tank)
            return got[nth % len(got)]["e"]

        out = {}
        for name, slots in (("head", (1,)), ("shoulder", (3,)), ("chest", (5, 20)), ("waist", (6,)), ("legs", (7,)), ("feet", (8,)), ("wrist", (9,)), ("hands", (10,))):
            out[name] = [pick(1, slots, 5), pick(2, slots, 3), pick(2, slots, 5), pick(3, slots, 3), pick(3, slots, 5), pick(4, slots, 4)]
            out[name + " 2"] = [pick(1, slots, 5, nth=1), pick(2, slots, 3), pick(3, slots, 3), pick(3, slots, 5, nth=1), pick(4, slots, 4, tank=True), pick(4, slots, 5)]
        if quality == 3:
            out["neck, cloak"] = [446867, 447016, 447017, 446869, 447028, 447029]
            out["ring, trinket"] = [446871, 447020, 447021, 446873, 447024, 447025]
            out["one hand"] = [446877, 447048, 447075, 446881, 447077, 447091]
            out["two hands"] = [446879, 447079, 447083, 446885, 447053, 446883]
            out["ranged, shield"] = [447085, 447087, 447089, 447093, 446865, 447033]
        have = {r["e"] for r in rows}
        assert all(len(set(v)) == 6 and set(v) <= have for v in out.values()), {k: v for k, v in out.items() if len(set(v)) != 6 or not set(v) <= have}
        return out

    # the sixteen elites: every slot twice, in an order that gives a zone four different slots
    elite_gear = ("head", "waist 2", "wrist", "chest 2", "legs", "shoulder 2", "feet", "hands 2", "chest", "head 2", "waist", "wrist 2", "shoulder", "legs 2", "hands", "feet 2")

    # ---- files ------------------------------------------------------------------------------------------------------
    def shared(self, zones):
        """what a wrapper counts, loot by rank"""
        base = self.z.one("creature_template", "entry", 115684)
        for z, m in zones.items():
            e = credit(m.WRAPPER["zi"])
            self.out["creature_template"].append(dict(
                base, entry=e, KillCredit1=0, name="Assault quest finished in " + NICE[z], subname=None, gossip_menu_id=0, minlevel=255, maxlevel=255, faction=FRIEND, npcflag=0,
                rank=0, unit_flags=0x2000300, type_flags=0, lootid=0, pickpocketloot=0, skinloot=0, mingold=0, maxgold=0, AIName="", ScriptName="", MovementType=0,
                HealthModifier=1.0, DamageModifier=1.0, flags_extra=0x82, VerifiedBuild=1))
            self.blank_look(e)
        for rank, e in LOOT.items():
            gear, epic = CHANCE[rank]
            for item, chance, note in ((880255, gear, "255 gear ladder"), (880755, epic, "255 world epic")):
                self.out["creature_loot_template"].append(dict(Entry=e, Item=item, Reference=item, Chance=chance, QuestRequired=0, LootMode=1, GroupId=0, MinCount=1,
                                                               MaxCount=1, Comment="Legion Assaults: " + note))

    def write(self, quests):
        ids = ",".join(str(i) for i in sorted(q["id"] for q in quests))
        between, guids = "BETWEEN %d AND %d" % (ENTRY, A.ENTRY_END), "BETWEEN %d AND %d" % (GUID, A.GUID_END)
        o = self.out
        f = Sql("01_events.sql", "the round of the four zones")
        f.rows("game_event", "`eventEntry` BETWEEN %d AND %d" % (A.FIRST_EVENT, A.FIRST_EVENT + 3), [dict(
            eventEntry=EVENT[z], start_time=STARTS[k], end_time="2037-12-30 06:00:00", occurence=DISTANCE * 4, length=LENGTH, holiday=0, holidayStage=0,
            description="Legion Assault on " + NICE[z], world_event=0, announce=0) for k, z in enumerate(ORDER) if any(q["zone"] == z for q in quests)],
            "%d hours each, the next zone 18.5 hours after the start of the last. To change: length and occurence (4 x distance) in minutes, starts apart by one distance." % (LENGTH / 60))
        f.write()
        f = Sql("02_templates.sql", "the copies at 255, the objects, their loot, what they say")
        for t, col in (("creature_template", "entry"), ("creature_template_model", "CreatureID"), ("creature_template_addon", "entry"),
                       ("creature_template_movement", "CreatureId"), ("creature_template_resistance", "CreatureID"), ("creature_equip_template", "CreatureID"),
                       ("gameobject_template", "entry"), ("creature_loot_template", "Entry"), ("creature_text", "CreatureID")):
            f.rows(t, "`%s` %s" % (col, between), o[t])
        f.write()
        f = Sql("03_spawns.sql", "where they stand: phase bit 18 of map 1220, each on its zone's event; the groups of the closing battles")
        for t in ("creature", "gameobject", "game_event_creature", "game_event_gameobject"):
            f.rows(t, "`guid` " + guids + ("" if "event" in t else " AND `id` " + between), o[t])
        f.rows("creature_summon_groups", "`summonerId` " + between, o["creature_summon_groups"], "Groups: 1 portals, 2 and 3 waves, 4 commander, 5 and 6 help, 7 allies, 11-14 out of a portal.")
        f.write()
        f = Sql("04_quests.sql", "the quests")
        for t, col in (("quest_template", "ID"), ("quest_template_addon", "ID"), ("quest_offer_reward", "ID"), ("quest_request_items", "ID"), ("quest_poi", "QuestID"),
                       ("quest_poi_points", "QuestID"), ("creature_queststarter", "quest"), ("creature_questender", "quest"), ("dc_quest_auto_complete", "quest_id"),
                       ("dc_quest_phase", "quest")):
            f.rows(t, "`%s` IN (%s)" % (col, ids), o[t])
        f.write()
        f = Sql("05_scripts.sql", "what the copies cast, who may take what")
        f.rows("smart_scripts", "`source_type` = 0 AND `entryorguid` " + between, o["smart_scripts"])
        f.rows("conditions", ["`SourceTypeOrReferenceId` = 19 AND `SourceEntry` IN (%s)" % ids, "`SourceTypeOrReferenceId` = 22 AND `SourceEntry` " + between], o["conditions"])
        f.write()
        f = Sql("06_assault_fields.sql", "the rows for the world quest window; needs the table of WorldQuests/06_world_quest_fields.sql")
        f.rows("dc_world_quest", "`quest` IN (%s)" % ids, o["dc_world_quest"], "Kinds: 3 assault field, 4 elite, 5 closing battle, 6 wrapper.")
        f.write()
        f = Sql("06_assault_fields_revert.sql", "undo of 06_assault_fields.sql (the other files: undo_step1.sql); run it before the undo of WorldQuests")
        f.parts.append("DELETE FROM `dc_world_quest` WHERE `quest` IN (%s);" % ids)
        f.write()

    def review(self, z, quests):
        s, lines = self.scout_at[z], []
        for q in quests:
            lines += ["", "# %d %s  [%s, entries %d.., guids %d..]" % (q["id"], q["title"], q["kind"], q["entry"], q["guid"]), "  offer:    " + q["offer"].replace("$B$B", " / "),
                      "  log:      " + q["log"], "  progress: " + q["progress"], "  reward:   " + q["reward"] + ("  choice %s" % q["choice"] if q["choice"] else "")]
            x, y, _z, r = q["field"]
            lines.append("  field:    (%.0f, %.0f) radius %d, %.0f yd from the scout, nearest world quest spawn %.0f yd, nearest talker %.0f yd" % (
                x, y, r, math.dist((x, y), (s["x"], s["y"])), min(math.dist((x, y), w[:2]) for w in self.wq), min(math.dist((x, y), w[:2]) for w in self.people)))
            for k, names in enumerate(q["targets"]):
                spots = q["spots"][k]
                how = collections.Counter(p["how"] for p in spots)
                areas = collections.Counter(self.areas.get(p["area"], str(p["area"])) for p in spots)
                g = q["goals"][k] if q["goals"] else dict(kind="battle", n=4)
                lines.append("  - %s x%d \"%s\": %s, areas %s, z %.0f to %.0f" % (g["kind"], g["n"], q["objective"][k], dict(how), dict(areas), min(p["z"] for p in spots), max(p["z"] for p in spots)))
                lines += ["      " + n for n in names]
        with open("%s/out/review_%s.txt" % (STAGE, z), "w", encoding="utf-8", newline="\n") as fh:
            fh.write("\n".join(lines).lstrip("\n") + "\n")


def circle(points):
    """(x, y, radius) of the smallest circle round the points: walk towards the farthest one with ever smaller steps"""
    x, y, step = sum(p[0] for p in points) / len(points), sum(p[1] for p in points) / len(points), 0.5
    for _ in range(4000):
        far = max(points, key=lambda p: math.dist(p, (x, y)))
        x, y, step = x + (far[0] - x) * step, y + (far[1] - y) * step, step * 0.995
    return x, y, max(math.dist(p, (x, y)) for p in points)


def hull(points):
    """the convex hull, at most 12 points"""
    pts = sorted(set((round(x), round(y)) for x, y in points))
    if len(pts) < 3:
        return pts
    cross = lambda o, a, b: (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0])  # noqa: E731
    lo, up = [], []
    for line, seq in ((lo, pts), (up, pts[::-1])):
        for p in seq:
            while len(line) > 1 and cross(line[-2], line[-1], p) <= 0:
                line.pop()
            line.append(p)
    out = lo[:-1] + up[:-1]
    while len(out) > 12:
        k = min(range(len(out)), key=lambda i: abs(cross(out[i - 1], out[i], out[(i + 1) % len(out)])))
        out.pop(k)
    return out


def main():
    os.makedirs("%s/sql/%s" % (STAGE, A.FOLDER), exist_ok=True)
    zones = load_zones()
    b = Builder("--places" in sys.argv)
    b.scout_at = {z: b.z.q("SELECT position_x x, position_y y, position_z z FROM creature WHERE id = ? AND map = ?", SCOUT[z], MAP)[0] for z in zones}
    b.wrapper_of = {z: m.WRAPPER["id"] for z, m in zones.items()}
    quests = []
    for z, m in zones.items():
        for q in m.QUESTS:
            if q["kind"] in ("field", "elite"):
                b.quest(q)
            elif q["kind"] == "battle":
                b.battle(q)
            b.quest_rows(q)
        quests += m.QUESTS
    b.shared(zones)
    b.write(quests)
    for z, m in zones.items():
        b.review(z, m.QUESTS)
    with open(STAGE + "/looks_needed.csv", "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(("legion_display", "creature", "stand_in_display", "quest", "title"))
        w.writerows(sorted(b.wanted.values()))
    ev = collections.Counter(r["eventEntry"] for t in ("game_event_creature", "game_event_gameobject") for r in b.out[t])
    how = collections.Counter(p["how"] for q in quests for s in q["spots"] for p in s)
    print("quests %d; copies %d creature entries, %d objects; spawns per assault %s; battle groups %d rows; places %s; looks missing %d" % (
        len(quests), len(b.out["creature_template"]), len(b.out["gameobject_template"]), dict(ev), len(b.out["creature_summon_groups"]), dict(how), len(b.wanted)))


if __name__ == "__main__":
    main()
