#!/usr/bin/env python3
"""Tests of boss_tour.py with a stand-in for the harness. No server needed: python apps/content-sweep/test_boss_tour.py"""
import contextlib
import io
import json
import tempfile
import time
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

import boss_tour
import night_job
import sweep_report

RUNNER = night_job.load_runner(Path(__file__).resolve().parent.parent / "gameplay-test/run.py")
FOLDER = Path(__file__).resolve().parent.parent / "gameplay-test/scenarios"


class Harness:
    """Answers like the server, every status call is one step further. Crashes at the fight with the boss in crash_at."""

    def __init__(self, bed):
        self.bed, self.step, self.steps, self.started, self.crash_at = bed, 0, [], [], None
        self.done, self.done_at_fight, self.refuses_states = [], {}, False

    def command(self, text):
        if text.startswith(".dca test run"):
            name = text.split()[-1]
            self.steps = json.loads((self.bed.target / name).read_text(encoding="utf-8"))["steps"]
            self.started.append(name)
            self.step, self.done = 0, []
            return True, [f"GAMEPLAYTEST run_id=run{len(self.started)} state=started"]
        if text.startswith(".instance setbossstate"):
            if self.refuses_states:
                return False, ["Map is not a dungeon."]
            assert self.steps[self.step - 1]["action"] == "wait", "only in the pause before a fight"
            number, state, actor = text.split()[2:]
            assert (state, actor) == ("3", "Gtwarrior")
            self.done.append(int(number))
            return True, [""]
        self.step += 1
        if self.step > len(self.steps):
            return True, ["GAMEPLAYTEST run_id=run1 state=finished result=pass passed=9 failed=0"]
        now = self.steps[self.step - 1]
        if now["action"] == "fight":
            self.done_at_fight[now["label"]] = sorted(set(self.done))
            self.bed.written.append((now["label"], night_job.read(self.bed.tour.file, {})["running"]["label"]))
            if now["label"] == self.crash_at:
                self.bed.pid = 0
                raise RUNNER.InfraError("cannot reach SOAP")
        return True, [f"GAMEPLAYTEST run_id=run1 state=running step={self.step}/{len(self.steps)} elapsed_ms=1 name=\"x\""]


class TourTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.data, self.target = Path(folder.name) / "data", Path(folder.name) / "target"
        self.scenarios = Path(folder.name) / "scenarios"
        for path in (self.data, self.target, self.scenarios):
            path.mkdir()
        for name in ("heart-of-fear", "stormstout-brewery"):
            text = (FOLDER / f"dc-boss-tour-{name}.json").read_text(encoding="utf-8")
            (self.scenarios / f"dc-boss-tour-{name}.json").write_text(text, encoding="utf-8")
        self.pid, self.written, self.clock = 77, [], time.time()
        self.harness = Harness(self)
        for name, value in (("sleep", self.sleep), ("time", lambda: self.clock)):
            patch = mock.patch.object(boss_tour.time, name, value)
            patch.start()
            self.addCleanup(patch.stop)
        self.make()

    def sleep(self, seconds):
        self.clock += seconds

    def make(self, obstacle="", hours=5, skip=()):
        """A new process: it knows only what stands in the files."""
        server = SimpleNamespace(data=self.data, pid=lambda: self.pid, root=self.data, log=self.data / "Server.log")
        self.tour = boss_tour.Tour(server, self.harness, RUNNER, self.scenarios, self.target, self.clock + hours * 3600,
                                   skip)
        self.tour.obstacle = lambda: obstacle

    def go(self):
        with contextlib.redirect_stdout(io.StringIO()) as out:
            code = self.tour.go()
        return code, out.getvalue()

    def test_all_bosses_are_fought_and_nothing_is_left_behind(self):
        code, text = self.go()
        self.assertEqual((code, len(self.harness.started), len(self.written)), (0, 2, 8), text)
        self.assertEqual(list(self.target.iterdir()), [])
        self.assertIsNone(self.tour.state["running"])

    def test_each_boss_is_written_down_before_its_fight(self):
        self.go()
        for fought, written in self.written:
            self.assertEqual(fought, written)

    def test_the_bosses_before_a_raid_boss_are_done_when_his_fight_begins(self):
        self.go()
        expected = {"Zor'lok": 0, "Ta'yak": 1, "Garalon": 2, "Mel'jarak": 3, "Un'sok": 4, "Shek'zeer": 5, "Ook-Ook": 0, "Hoptallus": 0}
        self.assertEqual(self.harness.done_at_fight, {label: list(range(n)) for label, n in expected.items()})

    def test_bosses_that_are_skipped_this_time(self):
        self.make(skip=["Garalon", "Ook-Ook", "Hoptallus"])
        code, text = self.go()
        self.assertEqual((code, [fought for fought, _ in self.written], self.tour.left_out),
                         (0, ["Zor'lok", "Ta'yak", "Mel'jarak", "Un'sok", "Shek'zeer"], []), text)
        self.assertEqual(self.harness.done_at_fight["Mel'jarak"], [0, 1, 2])
        self.make(skip=["Garrosh"])
        with self.assertRaisesRegex(SystemExit, "no boss of this name: Garrosh"):
            self.go()

    def test_a_planned_stop_leaves_no_boss_out(self):
        self.harness.crash_at = "Garalon"
        (self.data / "Server.log").write_text("Halting process...\n", encoding="utf-8")
        code, text = self.go()
        self.assertEqual((code, self.tour.left_out, self.tour.state["running"], self.tour.crashed_tonight()), (0, [], None, False))
        self.assertIn("the server was stopped, the tour ends, 2 scenarios wait for the next night", text)

    def test_a_refused_boss_state_is_told_and_the_fights_go_on(self):
        self.harness.refuses_states = True
        code, text = self.go()
        self.assertEqual((code, len(self.written)), (0, 8), text)
        self.assertIn("Ta'yak: the bosses before (1): number 0 could not be set: Map is not a dungeon.", text)

    def test_a_crash_ends_the_night_and_leaves_the_boss_out(self):
        scenario = json.loads((self.scenarios / "dc-boss-tour-heart-of-fear.json").read_text(encoding="utf-8"))
        third = boss_tour.fights(scenario)[2]
        self.harness.crash_at = third
        code, text = self.go()
        self.assertEqual((code, len(self.harness.started)), (1, 1), text)
        self.assertEqual([entry["label"] for entry in self.tour.left_out], [third])
        self.assertEqual(list(self.target.iterdir()), [])

        self.pid = 78                                           # started again, the same night
        self.make()
        self.assertEqual(self.go()[0], 1)
        self.assertEqual(len(self.harness.started), 1)

        self.clock += 86400                                     # the next night
        self.written.clear()
        self.make()
        self.assertEqual(self.go()[0], 0)
        self.assertEqual(len(self.written), 7)
        self.assertNotIn(third, [fought for fought, _ in self.written])

        with contextlib.redirect_stdout(io.StringIO()) as out:
            sweep_report.main(["--data", str(self.data), "--logs", str(self.data), "--reports", str(self.data), "--starts", "x"])
        self.assertIn("LEFT OUT AFTER A CRASH (1)", out.getvalue())
        self.assertIn(third, out.getvalue())

    def test_no_fight_after_any_crash_of_the_night(self):
        (self.data / "guard.json").write_text(json.dumps({"restarts": [self.clock - 60]}), encoding="utf-8")
        self.assertEqual((self.go()[0], self.harness.started, self.tour.left_out), (1, [], []))

    def test_a_tour_that_died_with_the_server(self):
        self.tour.running(scenario="dc-boss-tour-stormstout-brewery.json", label="Ook-Ook", at=self.clock, pid=70)
        self.make()
        self.assertEqual(self.go()[0], 1)
        self.assertEqual((self.tour.left_out[0]["label"], self.harness.started), ("Ook-Ook", []))

    def test_a_server_that_hangs_counts_as_gone(self):
        def silent(text):
            if "status" in text:
                raise RUNNER.InfraError("timed out")
            return Harness.command(self.harness, text)
        self.tour.soap = SimpleNamespace(command=silent)
        code, text = self.go()
        self.assertEqual(code, 1)
        self.assertIn("did not answer any more", text)

    def test_a_refused_scenario_is_named_and_the_rest_is_fought(self):
        def refuses(text):
            if "test run dc-boss-tour-heart" in text:
                return False, ["unknown action 'fight'"]
            return self.harness.command(text)
        self.tour.soap = SimpleNamespace(command=refuses)
        code, text = self.go()
        self.assertEqual((code, len(self.harness.started)), (0, 1), text)
        self.assertIn("1 of 2 scenarios fought, NOT STARTED: dc-boss-tour-heart-of-fear.json", text)
        self.assertIsNone(self.tour.state["running"])

    def test_no_answer_to_the_start_is_no_crash(self):
        def silent(text):
            if "test run" in text:
                raise RUNNER.InfraError("timed out")
            return self.harness.command(text)
        self.tour.soap = SimpleNamespace(command=silent)
        code, text = self.go()
        self.assertEqual((code, self.tour.left_out), (0, []), text)
        self.assertIn("0 of 2 scenarios fought", text)

    def test_no_answer_between_two_scenarios_makes_it_wait(self):
        def silent(text):
            raise RUNNER.InfraError("timed out")
        self.tour.soap = SimpleNamespace(command=silent)
        self.tour.server.others = lambda: []
        answers = {"ps": "9999", "mysql": "0", "pgrep": "", "head": ""}
        with mock.patch.object(boss_tour, "output", lambda *command: answers[command[0]]), \
                mock.patch.object(night_job, "output", lambda *command: answers[command[0]]):
            self.assertEqual(boss_tour.Tour.obstacle(self.tour), "the server does not answer")

    def test_it_waits_and_gives_up_in_time(self):
        self.make(obstacle="1 real player(s) online", hours=1)
        code, text = self.go()
        self.assertEqual((code, self.harness.started), (0, []))
        self.assertEqual(text.count("waits: 1 real player(s) online"), 1)
        self.assertIn("2 scenarios wait for the next night", text)
        self.assertLess(self.clock, self.tour.until)

    def test_the_next_night_begins_with_what_was_not_fought(self):
        def morning_after_the_first():
            if not self.harness.started:
                return ""
            self.tour.until = self.clock
            return "the morning"
        self.tour.obstacle = morning_after_the_first
        self.go()
        first = list(self.harness.started)
        self.make()
        self.go()
        self.assertEqual(len(first), 1)
        self.assertNotEqual(self.harness.started[1], first[0])


if __name__ == "__main__":
    unittest.main()
