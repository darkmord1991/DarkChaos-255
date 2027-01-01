#!/usr/bin/env python3
"""Starts dungeons and raids as normal bot runs at night, the ones first that need a test. Runs on the server itself.

    dungeon_rotation.py --check            the order of this night, starts nothing
    dungeon_rotation.py --until 05:20      the night: two dungeons and one raid at a time

The server starts bot runs by itself all day, at random. This adds what chance leaves out, in this order:

    1  its content in the database changed since its last test, its repair was not tested yet, or a line of first.txt names
       it (a map number or a part of its name; counts until it was tested after the file was written)
    2  its last run failed or a finding needs one more clean run
    3  nothing has ever tested it
    4  the longest untested

A run is the ordinary `.playerbots dungeon start`: idle bots of the right level as they are, in one of the server's own run
slots. What playerbots.conf keeps out of the automatic runs (AutoExcludeDungeons) stays out here too, also if first.txt
names it. A dungeon that fails is started once more in the same night. The results are the server's log lines, which
sweep_report.py reads. If the server crashes, the night ends, and the dungeons that this script had under way go into
left_out_dungeons.json until somebody has looked. The file NO_TOUR in the data folder forbids the rotation as well.
"""
import re
import struct
import sys
import time
from collections import namedtuple
from pathlib import Path

import night_job
import sweep_report
from night_job import HERE, SILENCE, ServerGone, ServerStopped, output, read, say

LOOK = 10                       # seconds between two looks at the runs
RAID, REASONS = "raid", ("changed or repaired", "needs a second run", "never tested", "longest untested")
DIFFICULTY = {"normal": 0, "heroic": 1, "mythic": 2}
CONTENT = """SELECT map, BIT_XOR(part) FROM (
SELECT c.map, CRC32(CONCAT_WS('|', c.guid, c.id, c.spawnMask, c.phaseMask, ROUND(c.position_x), ROUND(c.position_y),
 ROUND(c.position_z), c.spawntimesecs, t.minlevel, t.maxlevel, t.faction, t.npcflag, t.unit_flags, t.unit_flags2, t.flags_extra,
 t.HealthModifier, t.ArmorModifier, t.DamageModifier, t.lootid, t.AIName, t.ScriptName, s.part)) part
FROM creature c JOIN instance_template i ON i.map = c.map JOIN creature_template t ON t.entry = c.id
LEFT JOIN (SELECT entryorguid, BIT_XOR(CRC32(CONCAT_WS('|', id, link, event_type, event_phase_mask, event_chance, event_flags,
 event_param1, event_param2, event_param3, event_param4, action_type, action_param1, action_param2, action_param3, target_type,
 target_param1, target_param2))) part FROM smart_scripts WHERE source_type = 0 GROUP BY entryorguid) s ON s.entryorguid = c.id
UNION ALL
SELECT g.map, CRC32(CONCAT_WS('|', g.guid, g.id, g.spawnMask, g.phaseMask, ROUND(g.position_x), ROUND(g.position_y),
 ROUND(g.position_z), g.state, t.type, t.ScriptName, t.AIName))
FROM gameobject g JOIN instance_template i ON i.map = g.map JOIN gameobject_template t ON t.entry = g.id) x GROUP BY map"""
ROW = re.compile(r"^\s*(\S+)\s+(.+) \(map (\d+), level (\d+)(?:, heroic (\d+))?(, scenario of .+)?\)$")

Place = namedtuple("Place", "subject token map mode")        # subject as in sweep_report.py: "run|Pit of Saron|heroic"


def maps(path):
    """{map: (name, kind)} of Map.dbc; kind 1 is a dungeon, 2 a raid."""
    data = path.read_bytes()
    rows, fields, size, _ = struct.unpack_from("<4I", data, 4)
    texts, found = 20 + rows * size, {}
    for row in range(rows):
        cols = struct.unpack_from(f"<{fields}I", data, 20 + row * size)
        found[cols[0]] = (data[texts + cols[5]:data.index(b"\0", texts + cols[5])].decode("utf-8", "replace"), cols[2])
    return found


def setting(text, name, default=""):
    match = re.search(rf"^{re.escape(name)}\s*=\s*\"?([^\"\n]*)", text, re.M)
    return match.group(1).strip() if match else default


def table(database, query):
    return [line.split("\t") for line in output("mysql", "-N", "-B", database, "-e", query).splitlines()]


class Rotation(night_job.Job):
    name, left_out_name = "rotation", "left_out_dungeons.json"

    def __init__(self, server, soap, runner, until, at_once=2, raids=1):
        super().__init__(server, soap, runner, until)
        self.state = {"content": {}, "changed": {}, "places": [], "no_bots": {}, "running": {}, **self.state}
        self.at_once, self.raids = at_once, raids
        self.log = server.root / "logs" / "Playerbots.log"
        self.queue, self.all_places, self.starts = [], [], {}
        self.limits, self.resets, self.extra, self.excluded = {}, {}, [], set()
        self.answer = time.time()

    # ------------------------------------------------------------------------------------------------------------------
    # What there is
    # ------------------------------------------------------------------------------------------------------------------

    def read_settings(self):
        text = (self.server.root / "etc/modules/playerbots.conf").read_text(encoding="utf-8", errors="replace")
        prefix = "Playerbots.DCMythicBots."
        self.limits = {0: int(setting(text, prefix + "ClearMaxRunMinutes", "120"))}
        for pair in filter(None, setting(text, prefix + "ClearMaxRunMinutesByMap").split(",")):
            map_id, minutes = pair.split(":")
            self.limits[int(map_id)] = int(minutes)
        self.extra = [int(part) for part in setting(text, prefix + "AutoExtraDungeons").split(",") if part.strip()]
        self.excluded = {part.strip() for part in setting(text, prefix + "AutoExcludeDungeons").split(",") if part.strip()}
        for map_id, difficulty, at in table("acore_chars", "select mapid, difficulty, resettime from instance_reset"):
            self.resets[int(map_id), int(difficulty)] = int(at)

    def places(self):
        """Every dungeon and raid that the clear knows, in every mode. Whether a mode exists shows only when it starts."""
        known, found = maps(self.server.root / "data/dbc/Map.dbc"), []
        rows = [match.groups() for line in self.soap.command(".dc test list")[1] if (match := ROW.match(line))]
        listed = {int(row[2]) for row in rows}
        rows += [(str(map_id), known[map_id][0], str(map_id), 0, 0, None) for map_id in self.extra
                 if map_id in known and map_id not in listed]
        for token, name, map_id, _, _, scenario in rows:
            kind = known.get(int(map_id), ("", 0))[1]
            if scenario or kind not in (1, 2) or self.excluded & {token, map_id}:
                continue
            for mode in (RAID,) if kind == 2 else DIFFICULTY:
                found.append(Place(f"run|{name}|{mode}", token, int(map_id), mode))
        return found

    def note_changes(self):
        """Remembers when the content of a map was first seen changed."""
        content = {map_id: int(part) for map_id, part in table("acore_world", CONTENT)}
        if not content:
            say("the database does not tell what changed")
            return
        for map_id, part in content.items():
            if self.state["content"].get(map_id, part) != part:
                self.state["changed"][map_id] = time.time()
        self.save(content=content)

    # ------------------------------------------------------------------------------------------------------------------
    # The order
    # ------------------------------------------------------------------------------------------------------------------

    def observations(self):
        problems = []
        folders = [self.server.root / "logs", self.server.home / "perf-data/keep/logs"]
        found = sweep_report.gather(self.server.data, self.server.root / "gameplay-tests/reports", folders, problems)
        for problem in problems:
            say(f"problem: {problem}")
        return found

    def first(self):
        """(time, lines) of first.txt"""
        path = self.server.data / "first.txt"
        if not path.exists():
            return 0, []
        lines = [line.strip().lower() for line in path.read_text(encoding="utf-8").splitlines()]
        return path.stat().st_mtime, [line for line in lines if line and not line.startswith("#")]

    def plan(self):
        """[(Place, number in REASONS)] in the order of this night, without what is left out or known not to exist."""
        pid, places = self.server.pid(), self.places()
        observations = self.observations()
        known = sweep_report.load_known(HERE / "known.json")
        lists = sweep_report.sort_findings(sweep_report.replay(observations), known, 0)
        waiting = {finding["subject"] for finding in lists["waiting"]}
        again = {finding["subject"] for finding in lists["once"]}
        again |= {finding["subject"] for name in ("new", "still") for finding in lists[name] if finding["clean"]}
        last = {obs["subject"]: obs["t"] for obs in observations if obs["id"].startswith("run/") and obs["kind"] != "none"}
        written, wanted = self.first()
        left_out = {entry["label"] for entry in self.left_out}

        order = []
        for place in places:
            if place.subject in left_out or self.state.get("not_there", {}).get(place.subject) == pid:
                continue
            tested = last.get(place.subject, 0)
            changed = self.state["changed"].get(str(place.map), 0)
            if any(line == str(place.map) or (not line.isdigit() and line in place.subject.lower()) for line in wanted):
                changed = max(changed, written)
            if tested < changed or place.subject in waiting:
                reason = 0
            elif place.subject in again:
                reason = 1
            else:
                reason = 2 if not tested else 3
            order.append((reason, tested, place))
        self.save(places=sorted(place.subject for place in places
                                if self.state.get("not_there", {}).get(place.subject) != pid))
        return [(place, reason) for reason, _, place in sorted(order, key=lambda entry: entry[:2])]

    def fits(self, place):
        """Most runs take less than half of their limit, and one that is still under way in the morning harms nobody. But a
        reset of the instance throws the bots out, so there the whole limit has to fit, as for the server's own runs."""
        limit, now = self.limits.get(place.map, self.limits[0]) * 60, time.time()
        if place.mode == RAID:
            reset = min((at for (map_id, _), at in self.resets.items() if map_id == place.map), default=0)
        else:
            reset = self.resets.get((place.map, DIFFICULTY[place.mode]), 0)
        return now + limit / 2 <= self.until and (reset <= now or now + limit <= reset)

    # ------------------------------------------------------------------------------------------------------------------
    # The runs
    # ------------------------------------------------------------------------------------------------------------------

    def ask(self, command):
        """The answer of the server as one text, None if there is none."""
        try:
            lines = self.soap.command(command)[1]
            self.answer = time.time()
            return "\n".join(lines)
        except self.runner.InfraError:
            if time.time() - self.answer > SILENCE:
                raise ServerGone("the server did not answer any more") from None
            return None

    def start(self, place):
        """True: it runs. False: it cannot be started this night. None: no slot is free, ask again."""
        offset = self.log.stat().st_size if self.log.exists() else 0
        text = self.ask(f".playerbots dungeon start {place.token} {'normal' if place.mode == RAID else place.mode}")
        if text is None or "already active" in text or "is not ready" in text:
            return None
        title = place.subject.split("|", 1)[1].replace("|", " ")
        if run := re.search(r"Bot run #(\d+) forming: (.+) \(map ", text):
            self.starts[place.subject] = self.starts.get(place.subject, 0) + 1
            self.state["no_bots"].pop(place.subject, None)
            self.state["running"][run.group(1)] = {"subject": place.subject, "raid": place.mode == RAID, "offset": offset}
            self.save()
            say(f"#{run.group(1)} {title}")
            return True
        if re.match(r"No \w+ bot run for", text):
            self.state.setdefault("not_there", {})[place.subject] = self.server.pid()
        elif text.startswith("Not enough idle"):
            self.state["no_bots"][place.subject] = time.time()
            say(f"{title}: not enough idle bots of its level")
        else:
            say(f"{title}: not started: {text}")
        self.save()
        return False

    def result(self, number, run):
        """The observation of an ended run from the log, or None."""
        mark = f"Bot run #{number}".encode()
        with open(self.log, "rb") as log:
            log.seek(run["offset"])
            lines = [line.decode("utf-8", "replace").rstrip() for line in log if mark in line]
        found = [obs for obs in sweep_report.run_observations(lines, []) if obs.get("subject") == run["subject"]]
        return found[0] if found and not found[0].get("open") else None

    def look(self):
        """Takes the runs that have ended out of the list."""
        text = self.ask(".playerbots dungeon status")
        if text is None:
            return
        active = set(re.findall(r"^Bot run #(\d+)", text, re.M))
        for number, run in list(self.state["running"].items()):
            if number in active:
                continue
            del self.state["running"][number]
            obs, title = self.result(number, run), run["subject"].split("|", 1)[1].replace("|", " ")
            texts = [finding["text"] for finding in obs["findings"].values()] if obs else []
            say(f"  #{number} {title}: {'; '.join(texts) or (obs and obs.get('note')) or ('clean' if obs else 'no result')}")
            if texts and self.starts.get(run["subject"], 0) < 2 and not run["raid"]:
                place = next((p for p in self.all_places if p.subject == run["subject"]), None)
                if place:
                    self.queue.insert(0, (place, 1))
            self.save()

    def start_next(self, raid):
        """Starts the first of the queue that has the time. False if none is left for this night."""
        for entry in [entry for entry in self.queue if (entry[0].mode == RAID) == raid]:
            if not self.fits(entry[0]):
                continue
            started = self.start(entry[0])
            if started is None:
                return True
            self.queue.remove(entry)
            if started:
                return True
        return False

    def go(self):
        if self.crashed_tonight():
            say("the server crashed this night, no runs before the next one")
            return 1
        if not self.wait_until_free(1800):
            say("no time left")
            return 0
        self.save(running={})
        self.read_settings()
        self.note_changes()
        self.queue = self.plan()
        self.all_places = [place for place, _ in self.queue]
        counts = [f"{sum(1 for _, r in self.queue if r == reason)} {text}" for reason, text in enumerate(REASONS)]
        say(f"{len(self.queue)} dungeons, raids and modes: {', '.join(counts)}; {len(self.left_out)} left out")
        if self.excluded:
            say(f"kept out by playerbots.conf: {', '.join(sorted(self.excluded))}")
        pid, told, more = self.server.pid(), "", True
        try:
            while more or self.state["running"]:
                time.sleep(LOOK)
                self.check_alive(pid)
                self.look()
                more = False
                for raid, limit in ((False, self.at_once), (True, self.raids)):
                    if sum(1 for run in self.state["running"].values() if run["raid"] == raid) >= limit:
                        more = True
                        continue
                    if not any(self.fits(place) for place, _ in self.queue if (place.mode == RAID) == raid):
                        continue
                    if reason := self.obstacle():
                        if reason != told:
                            say(f"waits: {reason}")
                        told, more = reason, True
                        break
                    told = ""
                    more = self.start_next(raid) or more
                if time.time() >= self.until:
                    break
        except ServerStopped as stop:
            say(f"{stop}, the rotation ends")
            return 0
        except ServerGone as error:
            for run in self.state["running"].values():
                self.leave_out(run["subject"], f"{error} while it was under way")
            self.save(running={}, crash=time.time())
            return 1
        if self.state["running"]:
            say(f"the night is over, {len(self.state['running'])} run(s) end by themselves")
        say(f"rotation ended, {sum(self.starts.values())} runs started")
        self.save(running={})
        return 0


def make(server, soap, runner, until, options):
    return Rotation(server, soap, runner, until, options.at_once, options.raids)


def check(rotation):
    rotation.read_settings()
    rotation.note_changes()
    for number, (place, reason) in enumerate(rotation.plan(), 1):
        print(f"{number:4} {place.subject.split('|', 1)[1].replace('|', ' ')}: {REASONS[reason]}")
    print(f"kept out by playerbots.conf: {', '.join(sorted(rotation.excluded)) or 'nothing'}")


if __name__ == "__main__":
    sys.exit(night_job.run(Rotation, __doc__, make=make, check=check, arguments=[
        ("--at-once", {"type": int, "default": 2, "help": "dungeons at the same time (default 2)"}),
        ("--raids", {"type": int, "default": 1, "help": "raids at the same time (default 1, 0 = none)"})]))
