#!/usr/bin/env python3
"""Content sweep report: what broke since the last report, what is still broken, what is repaired.

Reads results that exist anyway and writes only below its own data folder:

    bosses    the harness reports of the scenarios dc-boss-tour-*.json (apps/gameplay-test, step "fight")
    dungeons  the "Bot run #" lines of Playerbots.log and the [mythic.run] lines of dcsystem.log, live and packed (.zst)
    raids     as dungeons
    server    starts and crashes (starts.tsv of the log archive, coredumpctl)

    sweep_report.py                  collect, print the report since the last daily one, change nothing else
    sweep_report.py --daily          the same, saved as reports/<date>.txt and latest.txt; the next report starts here
    sweep_report.py --since 2026-12-30T07:00
    sweep_report.py --show "Halls of Origination"     every observation of one subject

Every tested boss and every finished bot run becomes one line in observations.jsonl. The report is worked out from these
lines each time, so a changed rule or a new line in known.json also changes the past. Rules:

- A finding belongs to a subject ("boss|heart-of-fear|Garalon", "run|Pit of Saron|heroic") and has a code ("no_loot").
- It is closed only by an observation that got far enough to see it: a boss that did not fight says nothing about loot.
- Bots stumble. A five-man finding is "seen once" until a second run shows it, and it is closed after two clean runs in a
  row. Bosses, raids and quests need one test for either.
- A closed finding that returns within 14 days "comes and goes" and is not new.
- Checked by a person: known.json. "ok" hides a finding (with its reason), "fault" marks it as confirmed, "repaired" says
  that a repair is live since "checked": the finding waits for its next test, and is broken again if that test shows it.
"""
import argparse
import fnmatch
import json
import os
import re
import shutil
import subprocess
import sys
import time
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
HOME = Path.home()
RETURN_DAYS = 14
OLD_DAYS = 14                     # a subject that nothing has tested for this long is listed as old
MAX_LINES = 12                    # per section of the report; full.txt has all

# How far a test has to get before it can see a finding of this code.
STAGE = {
    "missing": 0, "no_fight": 1, "silent": 2, "stands": 2, "no_loot": 3, "no_credit": 3,     # bosses
    "enter": 0, "start": 1, "stuck": 2, "wipes": 2, "key_failed": 2, "boss_left": 3,         # bot runs
}


def needed(kind, code, opening):
    """How many tests open or close a finding."""
    if kind != "dungeon":
        return 1
    if opening:
        return {"enter": 3, "start": 3, "boss_left": 1}.get(code, 2)
    return 2


GROUPS = [("boss", "Bosses"), ("dungeon", "Dungeons"), ("raid", "Raids"), ("quest", "Quests")]


def stamp(text):
    """Seconds of a local time such as 2026-12-31 07:12:08."""
    return time.mktime(time.strptime(text[:19].replace("T", " "), "%Y-%m-%d %H:%M:%S"))


def when(seconds):
    return time.strftime("%m-%d %H:%M", time.localtime(seconds))


# ----------------------------------------------------------------------------------------------------------------------
# Collect: bosses
# ----------------------------------------------------------------------------------------------------------------------

def boss_observations(report):
    """One observation per fight step of a harness report. Steps that never ran give none."""
    tour = re.sub(r"-\d+$", "", Path(report["scenario"]).stem.removeprefix("dc-boss-tour-"))
    started = report.get("started_unix") or stamp(report["started_at"])
    credited = 0
    for step in report.get("steps", []):
        # boss_tour.py has marked so many as done before this fight, they are no credit for a kill
        if marked := re.search(r": the bosses before \((\d+)\)$", step.get("label", "")):
            credited = max(credited, int(marked.group(1)))
        if step.get("action") != "fight" or step.get("result") not in ("pass", "fail"):
            continue
        values = step.get("values", {})
        message = step.get("message", "")
        findings = {}
        reached = 0

        if "none of the creatures" in message:
            findings["missing"] = {"text": "is not there"}
        else:
            reached = 1
            if "no fight any more" in message:
                stage = re.search(r"in stage (\d+)", message)
                text = f"stops fighting in health step {int(stage.group(1)) + 1 if stage else '?'}"
                if values.get("evades"):
                    text += f", evades {values['evades']} time(s)"
                if values.get("not_attackable_at_start"):
                    text += ", could not be attacked at the start"
                findings["no_fight"] = {"text": text}
            else:
                reached = 2
                if "nothing was cast" in message:
                    findings["silent"] = {"text": "casts nothing and hits nobody"}
                if values.get("targets_alive") and values.get("encounters_done", 0) > credited:
                    reached = 3                 # gives up instead of dying, the dungeon counts him as beaten
                elif values.get("targets_alive"):
                    findings["stands"] = {"text": f"{values['targets_alive']} of {values.get('targets', '?')} "
                                                  "cannot be killed"}
                else:
                    reached = 3
                    if not values.get("loot_items"):
                        findings["no_loot"] = {"text": "leaves no loot"}
                    if values.get("encounters_done", 0) <= credited:
                        findings["no_credit"] = {"text": "gives no encounter credit"}
        credited = max(credited, values.get("encounters_done", 0))
        yield {"id": f"{report['run_id']}/{step['index']}", "t": started + step.get("started_ms", 0) / 1000,
               "kind": "boss", "subject": f"boss|{tour}|{step.get('label', step['index'])}", "reached": reached,
               "findings": findings}


def collect_bosses(folder, seen, problems):
    for path in sorted(Path(folder).glob("*-dc-boss-tour-*.json")):
        if path.stem in seen:
            continue
        try:
            report = json.loads(path.read_text(encoding="utf-8", errors="replace"))
            found = list(boss_observations(report))
        except (OSError, ValueError, KeyError) as error:
            problems.append(f"harness report {path.name} cannot be read: {error!r}")
            continue
        yield from found
        # The run itself, so that a tour that broke off does not look like a tour without findings
        skipped = sum(1 for step in report.get("steps", []) if step.get("action") == "fight"
                      and step.get("result") not in ("pass", "fail"))
        note = f"{Path(report['scenario']).stem}: {skipped} fight(s) not done, {report.get('error') or report['result']}"
        yield {"id": path.stem, "t": report.get("started_unix") or stamp(report["started_at"]), "kind": "tour",
               "note": note if skipped or not found else ""}


# ----------------------------------------------------------------------------------------------------------------------
# Collect: bot runs
# ----------------------------------------------------------------------------------------------------------------------

LINE = re.compile(r"^(\d{4}-\d\d-\d\d \d\d:\d\d:\d\d) (?:(?:FATAL|ERROR|WARN|INFO|DEBUG|TRACE) +)?(?:\[[\w.]+\] )?(.*)$")
FORMING = re.compile(r"Bot run #(\d+)(?: \(automatic\))? forming: (.+) \(map (\d+), levels (\d+)-(\d+)\), "
                     r"(\d+) bots led by (\w+)")
ENDED = re.compile(r"Bot run #(\d+) \((.+)\) ended after (\d+)s: (.*) \(bosses left (\d+|\?), skipped (\d+), "
                   r"restarts (\d+)\)\.")
NOTE = re.compile(r"Bot run #(\d+): (.*)$")
KEY_START = re.compile(r"Bot run activated by (\w+) on map (\d+) instance (\d+) at \+(\d+)")
KEY_END = re.compile(r"Mythic\+ run (completed|failed) for map (\d+) instance (\d+) ")


def target_of(text):
    """The place or event a line of the clear names, without the wording around it."""
    for pattern in (r"I can't progress the event at (.+?) on my own", r"Can't path to (.+?):",
                    r"heading for (.+?)(?: \(|$)", r"the clear spent \d+ minutes on (.+?)(?: with no skips left| and |$)"):
        match = re.search(pattern, text)
        if match:
            return match.group(1).strip(" .")
    return "a door that stays shut" if "door" in text else ""


def split_mode(text):
    name, _, mode = text.rpartition(" ")
    return name, "keystone" if mode.startswith("+") else mode


def finish_run(run, key_result):
    """The observation of an ended run, or a note when it says nothing about the dungeon."""
    name, mode = split_mode(run["title"])
    kind = "raid" if mode == "raid" else "dungeon"
    obs = {"id": f"run/{run['t0']:.0f}/{run['number']}", "t": run["t1"], "kind": kind,
           "subject": f"run|{name}|{mode}", "seconds": run["seconds"], "findings": {}}
    reason = run["reason"]
    left = None if run["left"] == "?" else int(run["left"])
    behind = f", {left} boss(es) left" if left else ""

    if "stopped by a GM" in reason:
        return {**obs, "kind": "none", "note": "stopped by a GM"}
    if "could not enter" in reason:
        obs["reached"] = 0
        obs["findings"]["enter"] = {"text": "bots cannot enter (requirement or lockout)"}
        return obs
    if "clear did not start" in reason:
        obs["reached"] = 1
        obs["findings"]["start"] = {"text": reason}
        return obs

    # A skip in a run that still killed every boss says something about the bots' way, not about the dungeon
    obs["skips"], obs["left"] = run["skips"], left
    skipped = f", skipped {', '.join(run['skips'])}" if run["skips"] else ""
    if "dungeon is cleared" in reason or key_result == "completed":
        obs["reached"] = 3
        if left and "keystone" not in mode:       # a keystone run ends before its last boss is counted
            obs["findings"]["boss_left"] = {"text": f"ends with {left} boss(es) left{skipped}", "n": left}
        return obs

    obs["reached"] = 1
    target = target_of(reason) or run["target"]
    if "stopped early" in reason:
        obs["findings"]["wipes"] = {"text": f"the group died until it gave up{behind}", "n": left}
    elif "bosses were skipped" in reason:
        obs["reached"] = 3
        obs["findings"]["boss_left"] = {"text": f"ends with {left} boss(es) left{skipped}", "n": left}
    elif "keystone run is over" in reason:
        if key_result is None:
            return {**obs, "kind": "none", "note": "keystone run without a result line"}
        obs["findings"]["key_failed"] = {"text": f"keystone run failed{behind}{skipped}", "n": left}
    else:
        obs["findings"][f"stuck:{target or '?'}"] = {
            "text": f"stops at {target or 'an unknown place'}{behind}{skipped} ({reason})", "n": left}
    return obs


def run_observations(run_lines, key_lines):
    """run_lines: the "Bot run" lines in time order; key_lines: the [mythic.run] lines. A run without an end is cut off."""
    keys = []                                   # [start, leader, map, instance, result]
    for line in key_lines:
        match = LINE.match(line)
        if not match:
            continue
        at, text = stamp(match.group(1)), match.group(2)
        if found := KEY_START.search(text):
            keys.append([at, found.group(1), found.group(2), found.group(3), None])
        elif found := KEY_END.search(text):
            for key in reversed(keys):
                if key[2:4] == [found.group(2), found.group(3)] and key[4] is None and at >= key[0]:
                    key[4] = found.group(1)
                    break

    def key_result(run):
        for key in keys:
            if key[1] == run["leader"] and key[2] == run["map"] and run["t0"] - 2 <= key[0] <= run["t1"]:
                return key[4]
        return None

    def cut_off(run):
        name, mode = split_mode(run["title"])
        return {"id": f"run/{run['t0']:.0f}/{run['number']}", "t": run["t0"], "kind": "none",
                "subject": f"run|{name}|{mode}", "note": "cut off by a stop of the server"}

    open_runs = {}
    for line in run_lines:
        match = LINE.match(line.rstrip())
        if not match or not match.group(2).startswith("Bot run #"):
            continue
        at, text = stamp(match.group(1)), match.group(2)
        if found := FORMING.match(text):
            # Numbers start again with every start of the server
            if found.group(1) in open_runs:
                yield cut_off(open_runs[found.group(1)])
            open_runs[found.group(1)] = {"number": found.group(1), "t0": at, "title": found.group(2),
                                         "map": found.group(3), "leader": found.group(7), "skips": [], "target": ""}
        elif found := ENDED.match(text):
            run = open_runs.pop(found.group(1), None)
            if run is None or run["title"] != found.group(2):
                continue
            run.update(t1=at, seconds=int(found.group(3)), reason=found.group(4), left=found.group(5))
            yield finish_run(run, key_result(run))
        elif (found := NOTE.match(text)) and found.group(1) in open_runs:
            run, note = open_runs[found.group(1)], found.group(2)
            if skip := re.match(r"skipped (?!an objective)(.+) after \d+ minutes", note):
                run["skips"].append(skip.group(1))
            elif note.startswith("skipped an objective"):
                run["skips"].append(target_of(note) or run["target"] or "an objective")
            elif "resumed the clear" in note and "door" in note:
                run["skips"].append("a door that stays shut")
            elif "clear: " in note:
                run["target"] = target_of(note.split("clear: ", 1)[1]) or run["target"]

    for run in open_runs.values():
        yield {**cut_off(run), "open": True}


def read_lines(path, needles):
    """Lines of a log, plain or .zst, that hold one of the needles."""
    needles = [needle.encode() for needle in needles]
    process = None
    if path.suffix == ".zst":
        process = subprocess.Popen(["zstd", "-dcq", str(path)], stdout=subprocess.PIPE)
        stream = process.stdout
    else:
        stream = open(path, "rb")
    with stream:
        for line in stream:
            if any(needle in line for needle in needles):
                yield line.decode("utf-8", "replace").rstrip("\r\n")
    if process and process.wait():
        raise OSError(f"zstd ended with {process.returncode}")


def log_files(folders, name, after):
    """Live and finished logs called name, oldest first; a finished log that is also packed counts once."""
    found = {}
    for folder in folders:
        for path in Path(folder).glob(name + "*"):
            tail = path.name[len(name):].removesuffix(".zst").replace("_", " ").strip(". ")
            if tail and not re.match(r"20\d\d-\d\d-\d\d", tail):
                continue
            if path.stat().st_mtime >= after:
                found.setdefault(tail or "live", path)
    return [found[key] for key in sorted(found)]        # "live" sorts after every date


def collect_runs(folders, after, problems):
    lines = {"Playerbots.log": [], "dcsystem.log": []}
    for name, needles in (("Playerbots.log", ["Bot run #"]), ("dcsystem.log", ["Bot run activated", "Mythic+ run "])):
        for path in log_files(folders, name, after):
            try:
                lines[name].extend(read_lines(path, needles))
            except OSError as error:
                problems.append(f"log {path.name} cannot be read: {error}")
    return list(run_observations(lines["Playerbots.log"], lines["dcsystem.log"]))


# ----------------------------------------------------------------------------------------------------------------------
# Collect: the server
# ----------------------------------------------------------------------------------------------------------------------

def server_line(since, until, starts_file, restarts_file):
    starts = []
    if starts_file and starts_file.is_file():
        for line in starts_file.read_text().splitlines():
            at, _, program = line.partition(" ")
            if since < int(at) <= until and not (starts and int(at) - starts[-1][0] < 60):
                starts.append((int(at), program))
    text = f"{len(starts)} start(s)" if starts else "no restart"
    crashes = []
    if shutil.which("coredumpctl"):
        result = subprocess.run(["coredumpctl", "list", "worldserver", "--json=short", "--no-pager"], capture_output=True,
                                text=True, check=False)
        for dump in json.loads(result.stdout) if result.stdout.strip().startswith("[") else []:
            if since < dump["time"] / 1e6 <= until:
                crashes.append(when(dump["time"] / 1e6))
    text += f", CRASH at {', '.join(crashes)}" if crashes else ", no crash"
    if restarts_file and restarts_file.is_file():
        for line in restarts_file.read_text(encoding="utf-8").splitlines():
            entry = json.loads(line)
            if since < entry["t"] <= until:
                text += f"\n           {when(entry['t'])} {entry['text']}"
    return text


# ----------------------------------------------------------------------------------------------------------------------
# From observations to findings
# ----------------------------------------------------------------------------------------------------------------------

def replay(observations):
    """{(subject, code): finding}. state: "once" (not enough tests yet), "open" or "closed"."""
    findings = {}
    tests = Counter()
    for obs in sorted((o for o in observations if o["kind"] not in ("none", "tour")), key=lambda o: o["t"]):
        subject, now = obs["subject"], obs["t"]
        tests[subject] += 1
        for code, detail in obs["findings"].items():
            finding = findings.get((subject, code))
            if finding is None or (finding["state"] == "closed" and now - finding["changed"] > RETURN_DAYS * 86400):
                findings[subject, code] = finding = {
                    "subject": subject, "code": code, "kind": obs["kind"], "state": "once", "opened": now,
                    "seen": 0, "row": 0, "clean": 0, "returned": False, "tests_before": tests[subject] - 1}
            elif finding["state"] == "closed":
                finding.update(state="open" if finding["was_open"] else "once", returned=finding["was_open"], row=0,
                               changed=now)
            finding.update(last=now, clean=0, seen=finding["seen"] + 1, row=finding["row"] + 1, text=detail["text"],
                           n=detail.get("n"))
            if finding["state"] == "once" and finding["row"] >= needed(obs["kind"], code.split(":")[0], True):
                finding.update(state="open", changed=now)

        for (other, code), finding in findings.items():
            if other != subject or finding["state"] == "closed" or code in obs["findings"]:
                continue
            # Far enough to see it, or a run that stopped only behind the boss where the other one stopped
            passed = finding["n"] is not None and obs.get("left") is not None and obs["left"] < finding["n"]
            if obs["reached"] < STAGE[code.split(":")[0]] and not passed:
                continue
            finding["clean"] += 1
            if finding["clean"] >= needed(obs["kind"], code.split(":")[0], False):
                finding.update(was_open=finding["state"] == "open", state="closed", changed=now)
    for (subject, _), finding in findings.items():
        finding["tests"] = tests[subject] - finding["tests_before"]
    return findings


def load_known(path):
    entries = json.loads(Path(path).read_text(encoding="utf-8"))["known"]
    for entry in entries:
        if entry.get("verdict") not in ("ok", "fault", "repaired") or not entry.get("reason") or not entry.get("checked"):
            raise SystemExit(f"known.json: verdict (ok, fault, repaired), reason and checked are needed: {entry}")
    return entries


def known_entry(finding, known):
    for entry in known:
        if fnmatch.fnmatchcase(finding["subject"], entry["subject"]) and fnmatch.fnmatchcase(finding["code"], entry["code"]) \
                and not (entry.get("max") is not None and (finding["n"] or 0) > entry["max"]):
            return entry
    return None


def sort_findings(findings, known, since):
    """The lists of the report. hidden = checked and no fault, waiting = repaired but not tested since."""
    lists = {"new": [], "still": [], "repaired": [], "waiting": [], "once": [], "hidden": []}
    for finding in sorted(findings.values(), key=lambda f: (f["kind"], f["subject"], f["code"])):
        finding["known"] = entry = known_entry(finding, known)
        verdict = entry and entry["verdict"]
        if finding["state"] == "closed":
            if finding["was_open"] and finding["changed"] > since and verdict != "ok":
                lists["repaired"].append(finding)
        elif verdict == "ok":
            lists["hidden"].append(finding)
        elif verdict == "repaired" and finding["last"] <= stamp(entry["checked"] + ":00"):
            lists["waiting"].append(finding)
        elif finding["state"] == "once":
            lists["once"].append(finding)
        elif finding["changed"] > since and not finding["returned"]:
            lists["new"].append(finding)
        else:
            lists["still"].append(finding)
    return lists


# ----------------------------------------------------------------------------------------------------------------------
# The report
# ----------------------------------------------------------------------------------------------------------------------

def title(finding):
    kind, place, detail = finding["subject"].split("|")
    return f"{detail} ({place})" if kind == "boss" else f"{place} {detail}"


def describe(finding, since):
    details = []
    if finding["tests"] > 1:
        details.append(f"{finding['seen']} of {finding['tests']} tests")
    details.append(f"since {when(finding['opened'])}")
    if finding["state"] == "closed":
        details = [f"was broken since {when(finding['opened'])}"]
    elif finding["returned"]:
        details.append("comes and goes")
    if finding["state"] != "closed":
        if finding["clean"]:
            details.append("last run clean, one more needed")
        elif finding["last"] <= since:
            details.append(f"not tested since {when(finding['last'])}")
    line = f"{title(finding)}: {finding['text']} [{', '.join(details)}]"
    entry = finding["known"]
    if entry and finding["state"] != "closed":
        if entry["verdict"] == "repaired" and finding["last"] > stamp(entry["checked"] + ":00"):
            line += f"\n      THE REPAIR OF {entry['checked']} DID NOT HELP: {entry['reason']}"
        else:
            line += f"\n      {entry['checked']}: {entry['reason']}"
    elif finding["state"] == "open":
        line += "\n      not checked by a person yet"
    return line


def write_report(observations, known, since, until, server, problems, left_out, full=False, rotation=""):
    lists = sort_findings(replay([o for o in observations if o["t"] <= until]), known, since)
    period = [o for o in observations if since < o["t"] <= until]
    hours = (until - since) / 3600
    out = [f"CONTENT SWEEP {time.strftime('%A %Y-%m-%d %H:%M', time.localtime(until))}, the last "
           f"{f'{hours / 24:.0f} days' if hours > 48 else f'{hours:.0f} hours'}", "", f"Server     {server}"]

    out += ["", f"{'':10} {'tests':>6} {'new':>6} {'still broken':>14} {'repaired':>10}"]
    for kind, name in GROUPS:
        count = [sum(1 for f in lists[key] if f["kind"] == kind) for key in ("new", "still", "repaired")]
        tested = sum(1 for o in period if o["kind"] == kind)
        if not any(o["kind"] == kind for o in observations):
            out.append(f"{name:10} {'-':>6}   no results yet")
        else:
            out.append(f"{name:10} {tested:>6} {count[0]:>6} {count[1]:>14} {count[2]:>10}")

    for key, heading in (("new", "NEW"), ("still", "STILL BROKEN"), ("repaired", "REPAIRED"),
                         ("waiting", "REPAIR IS LIVE, NOT TESTED YET"), ("once", "SEEN ONCE, COUNTS WHEN IT HAPPENS AGAIN")):
        if key in ("waiting", "once") and not lists[key]:
            continue
        out += ["", f"{heading} ({len(lists[key])})"]
        shown = lists[key] if full else lists[key][:MAX_LINES]
        out += [f"  {number:2}. {describe(finding, since)}" for number, finding in enumerate(shown, 1)]
        if len(shown) < len(lists[key]):
            out.append(f"      ... and {len(lists[key]) - len(shown)} more in full.txt")
        if not lists[key]:
            out.append("  none")

    notes = Counter(o["note"] for o in period if o.get("note") and not o.get("open"))
    if notes or problems:
        out += ["", "WITHOUT A RESULT"]
        out += [f"  {count} x {note}" for note, count in notes.most_common()]
        out += [f"  problem: {problem}" for problem in problems]

    if left_out:
        out += ["", f"LEFT OUT AFTER A CRASH ({len(left_out)}), look at them and take them out of left_out*.json"]
        out += [f"  {entry['label'].removeprefix('run|').replace('|', ' ')}"
                f"{' (' + entry['scenario'] + ')' if entry.get('scenario') else ''}: {when(entry['at'])} {entry['reason']}"
                for entry in left_out]

    latest = {}
    for obs in observations:
        if obs["kind"] not in ("none", "tour") and obs["t"] <= until:
            latest[obs["subject"]] = max(latest.get(obs["subject"], 0), obs["t"])
    old = sorted(subject for subject, at in latest.items() if until - at > OLD_DAYS * 86400)
    out += ["", f"Hidden: {len(lists['hidden'])} finding(s) that were checked and are no fault (known.json). "
                f"{len(latest)} subjects known, {len(old)} not tested for {OLD_DAYS} days."]
    out += [rotation] if rotation else []
    if full:
        out += [f"  hidden: {describe(finding, since)}" for finding in lists["hidden"]]
        out += [f"  old: {' '.join(subject.split('|')[1:])}" for subject in old]
    return "\n".join(out) + "\n", lists


# ----------------------------------------------------------------------------------------------------------------------

def read_observations(path):
    if not path.is_file():
        return []
    return [json.loads(line) for line in path.read_text(encoding="utf-8").splitlines() if line.strip()]


def gather(data, reports, folders, problems):
    """All observations: the saved ones and what the harness reports and the logs hold beyond them."""
    observations = [o for o in read_observations(data / "observations.jsonl") if not o.get("open")]
    seen = {o["id"] for o in observations}

    # Logs that ended more than two days before the newest known run hold nothing new
    runs = [o["t"] for o in observations if o["id"].startswith("run/")]
    after = max(runs) - 2 * 86400 if runs else 0
    for obs in [*collect_bosses(reports, seen, problems), *collect_runs(folders, after, problems)]:
        if obs["id"] not in seen:
            seen.add(obs["id"])
            observations.append(obs)
    return sorted(observations, key=lambda o: o["t"])


def rotation_line(path, observations):
    """What dungeon_rotation.py knows and nothing has ever tested."""
    if not path.is_file():
        return ""
    state = json.loads(path.read_text(encoding="utf-8"))
    tested = {o["subject"] for o in observations if o["id"].startswith("run/") and o["kind"] != "none"}
    untested = [subject for subject in state.get("places", []) if subject not in tested]
    bots = sum(1 for subject in untested if subject in state.get("no_bots", {}))
    return (f"Dungeons and raids, each mode counted: {len(state.get('places', []))}, never tested {len(untested)}"
            + (f", of these {bots} for want of bots of their level." if bots else ".")) if state.get("places") else ""


def write_atomic(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    part = path.with_suffix(path.suffix + ".part")
    part.write_text(text, encoding="utf-8", newline="\n")
    os.replace(part, path)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--data", type=Path, default=HOME / "content-sweep")
    parser.add_argument("--known", type=Path, default=HERE / "known.json")
    parser.add_argument("--logs", type=Path, action="append", help="log folders (default: the server's and the archive)")
    parser.add_argument("--reports", type=Path, default=HOME / "azeroth-server/gameplay-tests/reports")
    parser.add_argument("--starts", type=Path, default=HOME / "perf-data/keep/starts.tsv")
    parser.add_argument("--since", help="local time; default: the last daily report, or 24 hours")
    parser.add_argument("--until", help="local time; default: now")
    parser.add_argument("--daily", action="store_true", help="save the report; the next one starts here")
    parser.add_argument("--full", action="store_true", help="print every line")
    parser.add_argument("--show", help="print every observation of the subjects that hold this text")
    args = parser.parse_args(argv)

    folders = args.logs or [HOME / "azeroth-server/logs", HOME / "perf-data/keep/logs"]
    known = load_known(args.known)
    problems = []
    observations = gather(args.data, args.reports, folders, problems)

    if args.show:
        for obs in observations:
            if args.show.lower() in obs.get("subject", "").lower():
                result = "; ".join(d["text"] for d in obs.get("findings", {}).values()) or obs.get("note") or "clean"
                print(when(obs["t"]), " ".join(obs["subject"].split("|")[1:]) + ":", result)
        return 0

    until = stamp(args.until + ":00" if len(args.until) == 16 else args.until) if args.until else time.time()
    state_file = args.data / "state.json"
    state = json.loads(state_file.read_text(encoding="utf-8")) if state_file.is_file() else {}
    if args.since:
        since = stamp(args.since + ":00" if len(args.since) == 16 else args.since)
    else:
        since = state.get("last_daily", until - 86400)

    server = server_line(since, until, args.starts, args.data / "restarts.jsonl")
    left_out = [entry for path in sorted(args.data.glob("left_out*.json")) for entry in json.loads(path.read_text(encoding="utf-8"))]
    rotation = rotation_line(args.data / "rotation.json", observations)
    text, lists = write_report(observations, known, since, until, server, problems, left_out, args.full, rotation)
    print(text, end="")
    if args.daily:
        full, _ = write_report(observations, known, since, until, server, problems, left_out, True, rotation)
        write_atomic(args.data / "observations.jsonl", "".join(json.dumps(o, ensure_ascii=False) + "\n" for o in observations))
        write_atomic(args.data / "reports" / time.strftime("%Y-%m-%d.txt", time.localtime(until)), text)
        write_atomic(args.data / "full.txt", full)
        write_atomic(args.data / "latest.txt", text)
        write_atomic(state_file, json.dumps({"last_daily": until}) + "\n")
    return 1 if lists["new"] else 0


if __name__ == "__main__":
    sys.exit(main())
