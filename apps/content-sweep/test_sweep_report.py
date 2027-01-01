#!/usr/bin/env python3
"""Tests of sweep_report.py with planted faults. No server needed: python apps/content-sweep/test_sweep_report.py"""
import contextlib
import copy
import io
import json
import tempfile
import time
import unittest
from pathlib import Path

import night_job
import sweep_report as sweep

GENERATOR = night_job.load_runner(Path(__file__).resolve().parent.parent / "gameplay-test/gen_boss_scenarios.py")

DAY = 86400
T0 = sweep.stamp("2026-12-29 23:30:00")


def fight(index, label, **changes):
    """A fight step as GameplayTestSteps.cpp writes it, by default without a fault."""
    values = {"found": 1, "not_attackable_at_start": 0, "seconds": 64, "casts": ["122740 x3"], "auras_on_actor": [],
              "attackers": ["62980 x120"], "damage_taken": 5000000, "damage_per_second": 78000, "evades": 0,
              "damage_largest_tick": 90000, "actor_deaths": 0, "refused_damage": 0, "targets": 1, "targets_alive": 0,
              "loot_items": 3, "encounters_done": index}
    step = {"index": index, "action": "fight", "label": label, "result": "pass", "started_ms": index * 70000,
            "duration_ms": 64000, "values": values}
    step.update({key: value for key, value in changes.items() if key in ("result", "message")})
    values.update({key: value for key, value in changes.items() if key not in ("result", "message")})
    return step


def tour(day, steps, name="heart-of-fear", **changes):
    started = T0 + day * DAY
    return {"schema": 1, "run_id": f"{time.strftime('%Y%m%d-%H%M%S', time.localtime(started))}-1-dc-boss-tour-{name}",
            "scenario": f"dc-boss-tour-{name}.json", "result": "pass", "started_unix": started,
            "started_at": time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(started)), "steps": steps, **changes}


CLEAN = [fight(1, "Zor'lok"), fight(2, "Ta'yak"), fight(3, "Garalon"), fight(4, "Mel'jarak")]


def run_lines(at, number, name, mode, end, notes=(), leader="Muna", map_id=349):
    """The log lines of one bot run. mode "+8" is a keystone run; end None = cut off."""
    def line(seconds, text):
        return f"{time.strftime('%Y-%m-%d %H:%M:%S', time.localtime(at + seconds))} Bot run #{number}{text}"

    lines = [line(0, f" (automatic) forming: {name} {mode} (map {map_id}, levels 46-58), 5 bots led by {leader}, "
                     "cleared by mod-dungeon-clear."), line(5, f": {name} {mode} under way."),
             line(6, ": mod-dungeon-clear started.")]
    lines += [line(600 + i, f": {note}") for i, note in enumerate(notes)]
    return lines + ([line(1500, f" ({name} {mode}) ended after 1500s: {end}.")] if end else [])


CLEARED = "the dungeon is cleared (bosses left 0, skipped 0, restarts 0)"
STUCK = "no progress for 600 seconds (bosses left 2, skipped 0, restarts 0)"
AT_PTAH = ["120s without progress: tank in the dungeon at (-519.7, -385.3, 156.5) heading for boss 39428, 0 member(s) "
           "brought to it; clear: heading for Earthrager Ptah"]


class Bed(unittest.TestCase):
    """A data folder, a log folder and a report folder that a test fills night by night."""

    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        for name in ("logs", "reports", "data"):
            (self.root / name).mkdir()
        self.known = []

    def add_tour(self, report):
        (self.root / "reports" / f"{report['run_id']}.json").write_text(json.dumps(report), encoding="utf-8")

    def add_log(self, lines, name="Playerbots.log"):
        with open(self.root / "logs" / name, "a", encoding="utf-8") as log:
            log.write("\n".join(lines) + "\n")

    def morning(self, day, *options):
        """The daily report of 06:50 after night number day."""
        (self.root / "known.json").write_text(json.dumps({"known": self.known}), encoding="utf-8")
        until = time.strftime("%Y-%m-%dT%H:%M:%S", time.localtime(T0 + day * DAY + 7 * 3600 + 1200))
        with contextlib.redirect_stdout(io.StringIO()) as out:
            sweep.main(["--data", str(self.root / "data"), "--logs", str(self.root / "logs"), "--reports",
                        str(self.root / "reports"), "--known", str(self.root / "known.json"), "--starts", "none",
                        "--until", until, "--daily", *options])
        return self.sections(out.getvalue())

    @staticmethod
    def sections(text):
        """{heading: [findings]}"""
        found, heading = {}, None
        for line in text.splitlines():
            if line[:1].isupper() and line.endswith(")") and "(" in line:
                heading = line[:line.rindex(" (")]
                found[heading] = []
            elif not line.strip():
                heading = None
            elif heading and line[:4].strip().rstrip(".").isdigit():
                found[heading].append(line.split(". ", 1)[1])
        found["text"] = text
        return found


class Bosses(Bed):
    PLANTED = {
        "Zor'lok": dict(loot_items=0),
        "Ta'yak": dict(result="fail", message="no fight any more in stage 1, 2 evade(s), 0 target(s) could not be attacked at "
                                              "the start", evades=2, targets_alive=1, loot_items=0, encounters_done=1),
        "Garalon": dict(result="fail", message="none of the creatures is there and alive"),
        "Mel'jarak": dict(encounters_done=1),
    }

    def planted(self):
        steps = [fight(i, name, **self.PLANTED[name]) for i, name in enumerate(self.PLANTED, 1)]
        steps[2]["values"] = {}
        return steps

    def test_a_boss_who_gives_up_is_beaten_only_with_the_credit(self):
        gives_up = dict(result="fail", message="1 of 1 still stand at the end", targets_alive=1, loot_items=0)
        self.add_tour(tour(0, [fight(1, "Wise Mari", **gives_up), fight(2, "Liu", encounters_done=1, **gives_up)], "jade"))
        found = "\n".join(self.morning(0)["NEW"])
        self.assertNotIn("Wise Mari", found)
        self.assertIn("Liu (jade): 1 of 1 cannot be killed", found)

    def test_bosses_that_were_only_marked_as_done_give_no_credit(self):
        def marked(index, label, number):
            return {"index": index, "action": "wait", "label": GENERATOR.OPENING.format(label, number), "result": "pass"}
        self.add_tour(tour(0, [marked(1, "Durumu", 6), fight(2, "Durumu", encounters_done=6),
                               marked(3, "Primordius", 7), fight(4, "Primordius", encounters_done=8)], "throne-of-thunder-2"))
        found = "\n".join(self.morning(0)["NEW"])
        self.assertIn("Durumu (throne-of-thunder): gives no encounter credit", found)
        self.assertNotIn("Primordius", found)

    def test_planted_faults_are_named_and_then_repaired(self):
        self.add_tour(tour(0, CLEAN))
        first = self.morning(0)
        self.assertEqual((first["NEW"], first["STILL BROKEN"], first["REPAIRED"]), ([], [], []))

        self.add_tour(tour(1, self.planted()))
        new = "\n".join(self.morning(1)["NEW"])
        for text in ("Zor'lok (heart-of-fear): leaves no loot", "Ta'yak (heart-of-fear): stops fighting in health step 2, "
                     "evades 2", "Garalon (heart-of-fear): is not there", "Mel'jarak (heart-of-fear): gives no encounter credit"):
            self.assertIn(text, new)
        self.assertEqual(len(new.splitlines()), 4)

        self.add_tour(tour(2, self.planted()))
        third = self.morning(2)
        self.assertEqual((third["NEW"], len(third["STILL BROKEN"])), ([], 4))

        self.add_tour(tour(3, CLEAN))
        fourth = self.morning(3)
        self.assertEqual((fourth["NEW"], fourth["STILL BROKEN"], len(fourth["REPAIRED"])), ([], [], 4))
        self.assertEqual(self.morning(4)["REPAIRED"], [])

    def test_two_unchanged_nights_are_quiet(self):
        for day in range(3):
            self.add_tour(tour(day, copy.deepcopy(self.planted())))
        self.morning(0)
        self.assertEqual(self.morning(1)["NEW"], [])
        self.assertEqual(self.morning(2)["NEW"], [])

    def test_a_boss_that_does_not_fight_says_nothing_about_loot(self):
        self.add_tour(tour(0, [fight(1, "Zor'lok", loot_items=0)]))
        self.morning(0)
        self.add_tour(tour(1, [fight(1, "Zor'lok", **self.PLANTED["Ta'yak"])]))
        second = self.morning(1)
        self.assertEqual(second["REPAIRED"], [])
        self.assertIn("leaves no loot", second["STILL BROKEN"][0])
        self.assertIn("stops fighting", second["NEW"][0])

    def test_a_tour_that_broke_off_is_no_clean_tour(self):
        self.add_tour(tour(0, self.planted()))
        self.morning(0)
        skipped = [{"index": i, "action": "fight", "label": name, "result": "skipped"} for i, name in enumerate(self.PLANTED)]
        self.add_tour(tour(1, skipped, result="error", error="actor is not in the world"))
        second = self.morning(1)
        self.assertEqual((second["REPAIRED"], len(second["STILL BROKEN"])), ([], 4))
        self.assertIn("4 fight(s) not done, actor is not in the world", second["text"])

    def test_damaged_report_is_a_problem_not_a_crash(self):
        (self.root / "reports" / "20261230-010101-1-dc-boss-tour-x.json").write_text("{", encoding="utf-8")
        self.assertIn("cannot be read", self.morning(0)["text"])


class Runs(Bed):
    HALLS = ("Halls of Origination", "normal")

    def test_one_bad_run_is_seen_once_and_two_are_new(self):
        self.add_log(run_lines(T0, 1, *self.HALLS, STUCK, AT_PTAH))
        first = self.morning(0)
        self.assertEqual(first["NEW"], [])
        self.assertIn("stops at Earthrager Ptah, 2 boss(es) left", first["SEEN ONCE, COUNTS WHEN IT HAPPENS AGAIN"][0])
        self.add_log(run_lines(T0 + DAY, 2, *self.HALLS, STUCK, AT_PTAH))
        self.assertIn("2 of 2 tests", self.morning(1)["NEW"][0])
        for number in (3, 4):
            self.add_log(run_lines(T0 + 2 * DAY + number * 2000, number, *self.HALLS, CLEARED))
        third = self.morning(2)
        self.assertEqual((third["STILL BROKEN"], len(third["REPAIRED"])), ([], 1))

    def test_comes_and_goes_is_not_new(self):
        for number, end in enumerate((STUCK, STUCK, CLEARED, CLEARED)):
            self.add_log(run_lines(T0 + number * 2000, number, *self.HALLS, end, AT_PTAH))
        self.morning(0)
        for number in (1, 2):
            self.add_log(run_lines(T0 + DAY + number * 2000, number, *self.HALLS, STUCK, AT_PTAH))
        second = self.morning(1)
        self.assertEqual(second["NEW"], [])
        self.assertIn("comes and goes", second["STILL BROKEN"][0])

    def test_a_raid_counts_at_once_and_a_later_boss_closes_the_earlier(self):
        ends = [f"the clear spent 60 minutes on {name} (bosses left {left}, skipped 0, restarts 0)"
                for name, left in (("Patchwerk", 6), ("Sapphiron", 2))]
        self.add_log(run_lines(T0, 1, "Naxxramas", "raid", ends[0]))
        self.assertIn("stops at Patchwerk", self.morning(0)["NEW"][0])
        self.add_log(run_lines(T0 + DAY, 1, "Naxxramas", "raid", ends[1]))
        second = self.morning(1)
        self.assertIn("stops at Sapphiron", second["NEW"][0])
        self.assertIn("stops at Patchwerk", second["REPAIRED"][0])

    def test_bosses_left_over_count_up_to_the_checked_number(self):
        self.known = [{"subject": "run|Maraudon|*", "code": "boss_left", "max": 1, "verdict": "ok", "checked": "2026-12-28 12:00",
                       "reason": "Rotgrip"}]
        self.add_log(run_lines(T0, 1, "Maraudon", "normal", CLEARED.replace("left 0", "left 1")))
        self.assertEqual(self.morning(0)["NEW"], [])
        self.add_log(run_lines(T0 + DAY, 2, "Maraudon", "normal", CLEARED.replace("left 0", "left 2")))
        self.assertIn("ends with 2 boss(es) left", "".join(self.morning(1)["STILL BROKEN"]))

    def test_a_repair_waits_for_its_test(self):
        waiting = "REPAIR IS LIVE, NOT TESTED YET"
        end = "the clear spent 60 minutes on Patchwerk (bosses left 6, skipped 0, restarts 0)"
        self.add_log(run_lines(T0, 1, "Naxxramas", "raid", end))
        self.known = [{"subject": "run|Naxxramas|raid", "code": "stuck:Patchwerk", "verdict": "repaired",
                       "checked": time.strftime("%Y-%m-%d %H:%M", time.localtime(T0 + 5 * 3600)), "reason": "merge 60"}]
        first = self.morning(0)
        self.assertEqual((first["NEW"], len(first[waiting])), ([], 1))
        self.add_log(run_lines(T0 + DAY, 1, "Naxxramas", "raid", end))
        second = self.morning(1)
        self.assertEqual((len(second["STILL BROKEN"]), waiting in second), (1, False))
        self.assertIn("DID NOT HELP", second["text"])

    def test_keystones_take_their_result_from_the_mythic_log(self):
        over = "the keystone run is over (completed or failed, see the mythic.run log) (bosses left 1, skipped 0, restarts 0)"
        for number, result in ((1, "completed"), (2, "failed"), (3, "failed")):
            at = T0 + number * 2000
            self.add_log(run_lines(at, number, "The Nexus", "+8", over, leader=f"Bot{number}", map_id=576))
            clock = [time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(at + s)) for s in (5, 1499)]
            self.add_log([f"{clock[0]} INFO [mythic.run] Bot run activated by Bot{number} on map 576 instance {number} at +8",
                          f"{clock[1]} INFO [mythic.run] Mythic+ run {result} for map 576 instance {number} (boss 0)"],
                         "dcsystem.log")
        self.assertIn("keystone run failed, 1 boss(es) left [2 of 2 tests", self.morning(0)["NEW"][0])

    def test_a_stop_of_the_server_gives_no_result(self):
        self.add_log(run_lines(T0, 1, *self.HALLS, None) + run_lines(T0 + 3000, 1, *self.HALLS, CLEARED))
        first = self.morning(0)
        self.assertIn("1 x cut off by a stop of the server", first["text"])
        self.assertEqual(first["NEW"], [])

    def test_a_run_that_is_still_going_is_read_again_when_it_has_ended(self):
        lines = run_lines(T0 + 7 * 3600, 1, "Naxxramas", "raid", "the clear spent 60 minutes on Patchwerk (bosses left 6, "
                          "skipped 0, restarts 0)")
        self.add_log(lines[:-1])
        self.assertNotIn("cut off", self.morning(0)["text"])
        self.add_log(lines[-1:])
        self.assertIn("stops at Patchwerk", self.morning(1)["NEW"][0])

    def test_nothing_is_counted_twice(self):
        self.add_log(run_lines(T0, 1, *self.HALLS, STUCK, AT_PTAH))
        self.morning(0)
        (self.root / "logs" / "Playerbots.log").rename(self.root / "logs" / "Playerbots.log.2026-12-30 08-00-00")
        self.add_log(run_lines(T0 + DAY, 1, "Uldaman", "normal", CLEARED))
        self.assertIn("SEEN ONCE, COUNTS WHEN IT HAPPENS AGAIN", self.morning(1))
        lines = (self.root / "data" / "observations.jsonl").read_text(encoding="utf-8").splitlines()
        self.assertEqual(len(lines), 2)


class Known(unittest.TestCase):
    def test_the_list_in_the_repository_is_valid(self):
        for entry in sweep.load_known(sweep.HERE / "known.json"):
            time.strptime(entry["checked"], "%Y-%m-%d %H:%M")


if __name__ == "__main__":
    unittest.main()
