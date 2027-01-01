#!/usr/bin/env python3
"""Tests of dungeon_rotation.py with a stand-in for the server. None is needed: python apps/content-sweep/test_dungeon_rotation.py"""
import contextlib
import io
import json
import os
import struct
import tempfile
import time
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

import dungeon_rotation
import night_job

RUNNER = night_job.load_runner(Path(__file__).resolve().parent.parent / "gameplay-test/run.py")
LIST = ["Supported test dungeons (.dc test start <token> [heroic]):",
        "  pos              Pit of Saron (map 658, level 80, heroic 80)",
        "  msm              Scarlet Monastery (Pandaria) (map 1004, level 210)",
        "  bwd              Blackwing Descent (map 669, level 190)",
        "  kara-chess       Karazhan: Chess (map 532, level 70, scenario of kara)"]
SETTINGS = ('Playerbots.DCMythicBots.ClearMaxRunMinutes = 60\n'
            'Playerbots.DCMythicBots.ClearMaxRunMinutesByMap = "669:240,1004:90"\n'
            'Playerbots.DCMythicBots.AutoExtraDungeons = "823"\n')
MAPS = {532: ("Karazhan", 2), 658: ("Pit of Saron", 1), 669: ("Blackwing Descent", 2), 823: ("Crescent Grove", 1),
        1004: ("Scarlet Monastery", 1)}
ENDS = {"clean": "the dungeon is cleared (bosses left 0, skipped 0, restarts 0)",
        "wipes": "the clear stopped early 4 times (bosses left 2, skipped 0, restarts 3)"}


def map_dbc():
    texts, rows = b"\0", b""
    for map_id, (name, kind) in MAPS.items():
        rows += struct.pack("<6I", map_id, 0, kind, 0, 0, len(texts))
        texts += name.encode() + b"\0"
    return b"WDBC" + struct.pack("<4I", len(MAPS), 6, 24, len(texts)) + rows + texts


class Worldserver:
    """Runs take two looks. Mythic does not exist here, and ends says how the runs of a dungeon end, one after another."""

    def __init__(self, bed):
        self.bed, self.number, self.runs, self.started, self.most = bed, 0, {}, [], 0
        self.ends, self.slots, self.no_bots, self.crash_at = {}, 10, (), 0

    def line(self, text):
        with open(self.bed.log, "a", encoding="utf-8", newline="\n") as log:
            log.write(time.strftime("%Y-%m-%d %H:%M:%S ", time.localtime(self.bed.clock)) + text + "\n")

    def command(self, text):
        if text == ".dc test list":
            return True, LIST
        if text == ".playerbots dungeon status":
            for number, run in list(self.runs.items()):
                run["looks"] += 1
                if run["looks"] > 2:
                    ends = self.ends.get(run["title"], [])
                    self.line(f"Bot run #{number} ({run['title']}) ended after 900s: {ENDS[ends.pop(0) if ends else 'clean']}.")
                    del self.runs[number]
            return True, [f"Bot run #{n}: {r['title']} (map 1 instance 1) - x" for n, r in self.runs.items()] or ["No bot run is active."]
        _, _, _, token, mode = text.split()
        name = {"pos": "Pit of Saron", "msm": "Scarlet Monastery (Pandaria)", "bwd": "Blackwing Descent", "823": "Crescent Grove"}[token]
        if len(self.runs) >= self.slots:
            return True, ["10 bot run(s) already active (Playerbots.DCMythicBots.MaxConcurrentRuns)."]
        if mode == "mythic":
            return True, [f"No mythic bot run for '{token}'. Tokens and map ids come from mod-dungeon-clear's catalogue."]
        title = f"{name} {'raid' if token == 'bwd' else mode}"
        if title in self.no_bots:
            return True, [f"Not enough idle level 78-90 random bots of one faction that can enter {title}: Alliance 0/0/0"]
        self.number += 1
        self.runs[self.number] = {"title": title, "looks": 0}
        self.started.append(title)
        self.most = max(self.most, len(self.runs))
        self.line(f"Bot run #{self.number} forming: {title} (map 658, levels 78-90), 5 bots led by Tankina, cleared.")
        if self.number == self.crash_at:
            self.bed.pid = 0
        return True, [f"Bot run #{self.number} forming: {title} (map 658, levels 78-90), 5 bots led by Tankina, cleared."]


class RotationTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        self.log, self.data = self.root / "logs/Playerbots.log", self.root / "sweep"
        for path in ("logs", "sweep", "etc/modules", "data/dbc", "gameplay-tests/reports", "perf-data/keep/logs"):
            (self.root / path).mkdir(parents=True)
        (self.root / "etc/modules/playerbots.conf").write_text(SETTINGS, encoding="utf-8")
        (self.root / "data/dbc/Map.dbc").write_bytes(map_dbc())
        self.pid, self.clock, self.reason = 77, time.time(), ""
        self.content, self.resets = {"658": "1", "669": "1", "823": "1", "1004": "1"}, []
        self.world = Worldserver(self)
        for target, name, value in ((time, "sleep", self.sleep), (time, "time", lambda: self.clock),
                                    (dungeon_rotation, "output", self.mysql)):
            patch = mock.patch.object(target, name, value)
            patch.start()
            self.addCleanup(patch.stop)
        self.make()

    def sleep(self, seconds):
        self.clock += seconds

    def mysql(self, *command):
        rows = self.content.items() if "acore_world" in command else self.resets
        return "".join("\t".join(map(str, row)) + "\n" for row in rows)

    def make(self, hours=7, **settings):
        """A new night."""
        server = SimpleNamespace(data=self.data, root=self.root, home=self.root, log=self.root / "logs/Server.log",
                                 pid=lambda: self.pid)
        self.rotation = dungeon_rotation.Rotation(server, self.world, RUNNER, self.clock + hours * 3600, **settings)
        self.rotation.obstacle = lambda: self.reason
        self.world.started.clear()

    def go(self):
        with contextlib.redirect_stdout(io.StringIO()) as out:
            code = self.rotation.go()
        return code, out.getvalue()

    def plan(self):
        with contextlib.redirect_stdout(io.StringIO()):
            self.rotation.read_settings()
            self.rotation.note_changes()
            return [(place.subject.split("|", 1)[1], reason) for place, reason in self.rotation.plan()]

    def ran(self, title, days_ago, end="clean"):
        """A run of an earlier day."""
        now, self.clock = self.clock, self.clock - days_ago * 86400
        self.world.line(f"Bot run #9 (automatic) forming: {title} (map 1, levels 1-2), 5 bots led by Tankina, cleared.")
        self.world.line(f"Bot run #9 ({title}) ended after 900s: {ENDS[end]}.")
        self.clock = now

    def test_everything_runs_once_two_dungeons_and_a_raid_at_a_time(self):
        code, text = self.go()
        self.assertEqual(code, 0, text)
        self.assertEqual(sorted(self.world.started), [
            "Blackwing Descent raid", "Crescent Grove heroic", "Crescent Grove normal", "Pit of Saron heroic", "Pit of Saron normal",
            "Scarlet Monastery (Pandaria) heroic", "Scarlet Monastery (Pandaria) normal"])
        self.assertEqual((self.world.most, self.rotation.state["running"]), (3, {}))
        self.assertIn("Pit of Saron normal: clean", text)

    def test_the_order(self):
        for title, days in (("Pit of Saron normal", 1), ("Crescent Grove normal", 9), ("Scarlet Monastery (Pandaria) normal", 2),
                            ("Crescent Grove heroic", 3), ("Scarlet Monastery (Pandaria) heroic", 4)):
            self.ran(title, days)
        self.ran("Blackwing Descent raid", 0.5)
        self.ran("Scarlet Monastery (Pandaria) heroic", 0.4, "wipes")
        self.plan()                                                 # the first night only notes the content
        self.content["823"] = "2"
        self.make()
        plan = [entry for entry in self.plan() if "mythic" not in entry[0]]
        self.assertEqual(plan, [
            ("Crescent Grove|normal", 0), ("Crescent Grove|heroic", 0), ("Scarlet Monastery (Pandaria)|heroic", 1),
            ("Pit of Saron|heroic", 2), ("Scarlet Monastery (Pandaria)|normal", 3), ("Pit of Saron|normal", 3),
            ("Blackwing Descent|raid", 3)])
        self.go()                                                   # once tested, the change is done with
        self.make()
        self.assertEqual([entry for entry in self.plan() if entry[1] != 3],
                         [("Scarlet Monastery (Pandaria)|heroic", 1)])      # after a failure two clean runs are needed

    def test_a_line_of_first_txt(self):
        self.ran("Pit of Saron normal", 1)
        (self.data / "first.txt").write_text("# wanted\nsaron\n669\n", encoding="utf-8")
        os.utime(self.data / "first.txt", (self.clock, self.clock))
        self.assertEqual({name for name, reason in self.plan() if reason == 0},
                         {"Pit of Saron|normal", "Pit of Saron|heroic", "Pit of Saron|mythic", "Blackwing Descent|raid"})

    def test_what_the_settings_keep_out(self):
        conf = self.root / "etc/modules/playerbots.conf"
        conf.write_text(SETTINGS + 'Playerbots.DCMythicBots.AutoExcludeDungeons = "2296, 823,pos"\n', encoding="utf-8")
        (self.data / "first.txt").write_text("658\n", encoding="utf-8")
        code, text = self.go()
        self.assertEqual(code, 0, text)
        self.assertEqual(sorted(self.world.started), ["Blackwing Descent raid", "Scarlet Monastery (Pandaria) heroic",
                                                      "Scarlet Monastery (Pandaria) normal"])
        self.assertIn("kept out by playerbots.conf: 2296, 823, pos", text)

    def test_a_dungeon_that_fails_runs_once_more(self):
        self.world.ends = {"Pit of Saron normal": ["wipes", "wipes", "wipes"], "Blackwing Descent raid": ["wipes"]}
        _, text = self.go()
        self.assertEqual(self.world.started.count("Pit of Saron normal"), 2)
        self.assertEqual(self.world.started.count("Blackwing Descent raid"), 1)
        self.assertIn("Pit of Saron normal: the group died until it gave up, 2 boss(es) left", text)

    def test_full_slots_are_asked_again(self):
        self.world.slots = 1
        self.go()
        self.assertEqual((self.world.most, len(self.world.started)), (1, 7))

    def test_missing_bots_and_modes(self):
        self.world.no_bots = ("Pit of Saron heroic",)
        _, text = self.go()
        self.assertEqual(text.count("Pit of Saron heroic: not enough idle bots of its level"), 1)
        self.assertEqual(len(self.world.started), 6)
        self.make()
        self.assertNotIn("Pit of Saron|mythic", [name for name, _ in self.plan()])
        self.pid = 78                                               # a new start of the server may have new modes
        self.assertIn("Pit of Saron|mythic", [name for name, _ in self.plan()])

        with contextlib.redirect_stdout(io.StringIO()) as out:
            dungeon_rotation.sweep_report.main(["--data", str(self.data), "--logs", str(self.root / "logs"), "--starts", "x",
                                                "--reports", str(self.data)])
        self.assertIn("each mode counted: 10, never tested 4, of these 1 for want of bots", out.getvalue())

    def test_a_crash_ends_the_night_and_names_what_ran(self):
        self.world.crash_at = 2
        code, text = self.go()
        self.assertEqual(code, 1, text)
        left = json.loads((self.data / "left_out_dungeons.json").read_text(encoding="utf-8"))
        self.assertEqual([entry["label"] for entry in left], ["run|" + title.replace(" normal", "|normal").replace(" heroic", "|heroic")
                                                              .replace(" raid", "|raid") for title in self.world.started])
        self.pid = 78
        self.make()
        self.assertEqual((self.go()[0], self.world.started), (1, []))
        self.clock += 86400
        self.make()
        self.assertEqual(self.go()[0], 0)
        self.assertEqual(len(self.world.started), 7 - len(left))

    def test_a_planned_stop_leaves_nothing_out(self):
        self.world.crash_at = 2
        (self.root / "logs/Server.log").write_text("Halting process...\n", encoding="utf-8")
        code, text = self.go()
        self.assertEqual((code, self.rotation.left_out, self.rotation.crashed_tonight()), (0, [], False), text)

    def test_a_server_that_hangs(self):
        answers = self.world.command

        def silent(text):
            if self.world.started:
                raise RUNNER.InfraError("timed out")
            return answers(text)
        self.rotation.soap = SimpleNamespace(command=silent)
        code, text = self.go()
        self.assertEqual((code, len(self.rotation.left_out)), (1, 1), text)
        self.assertIn("did not answer any more", text)

    def test_nothing_starts_with_a_player_online_or_late(self):
        self.reason = "1 real player(s) online"
        self.assertEqual((self.go()[0], self.world.started), (0, []))
        self.reason = ""
        self.make(hours=1)
        _, text = self.go()
        self.assertNotIn("Blackwing Descent raid", self.world.started)      # 240 minutes at most, so two hours at least
        self.assertIn("Pit of Saron normal", self.world.started)

    def test_a_reset_during_the_run(self):
        self.resets = [(658, 1, int(self.clock + 1800)), (669, 0, int(self.clock + 5 * 3600)), (823, 1, int(self.clock - 60))]
        self.make(hours=1)
        self.go()
        self.assertNotIn("Pit of Saron heroic", self.world.started)
        self.assertIn("Crescent Grove heroic", self.world.started)


if __name__ == "__main__":
    unittest.main()
