#!/usr/bin/env python3
"""Tests of gen_boss_scenarios.py. No server needed: python apps/gameplay-test/test_gen_boss_scenarios.py"""
import json
import unittest
from pathlib import Path
from unittest import mock

import gen_boss_scenarios as gen
import run

FILES = {path.name[13:-5]: run.load_scenario(path)
         for path in (Path(__file__).resolve().parent / "scenarios").glob("dc-boss-tour-*.json")}


def spawns():
    """A world in which everything of the table stands where it should."""
    return {(map_id, b.at): gen.Spawn(b.label, 1.0, 2.0, 3.0, 0.5, 15, 200)
            for _, map_id, _, bosses in gen.TOUR for b in bosses}


class Generator(unittest.TestCase):
    def test_the_files_are_those_of_the_table(self):
        fights = {name: [step["label"] for step in file["steps"] if step["action"] == "fight"] for name, file in FILES.items()}
        self.assertEqual(fights, {name: [b.label for b in bosses] for name, _, _, bosses in gen.TOUR})

    def test_every_file_is_valid_and_short_enough(self):
        for name, file in FILES.items():
            run.validate_scenario(file)
            fights = sum(1 for step in file["steps"] if step["action"] == "fight")
            waits = sum(step["ms"] for step in file["steps"] if step["action"] == "wait")
            self.assertLess(fights * 68000 + waits, file["timeout_ms"], name)

    def test_no_fight_begins_before_the_room_is_awake(self):
        for name, file in FILES.items():
            for before, step in zip(file["steps"], file["steps"][1:]):
                if step["action"] == "fight":
                    self.assertEqual(before["action"], "wait", name)
                    self.assertGreaterEqual(before["ms"], 2000, name)

    def test_one_boss_has_one_name_in_the_report(self):
        names = [(name.rstrip("-123"), b.label) for name, _, _, bosses in gen.TOUR for b in bosses]
        self.assertEqual(len(names), len(set(names)))

    def test_a_complete_table_has_no_problem(self):
        self.assertEqual(gen.problems(spawns()), [])

    def test_planted_mistakes_are_named(self):
        world = spawns()
        del world[1456, 91784]                                                  # gone from the database
        world[671, 45213] = world[671, 45213]._replace(mask=3)                  # not in the difficulty of the tour
        world[1456, 999001] = gen.Spawn("A new boss", 1, 2, 3, 0, 1, 200)       # forgotten boss
        world[3000, 999002] = gen.Spawn("A new dungeon", 1, 2, 3, 0, 1, 200)    # forgotten instance
        world[533, 15990] = gen.Spawn("Kel'Thuzad", 1, 2, 3, 0, 3, 80)          # the bot runs play the old ones
        self.assertEqual(sorted(gen.problems(world)), sorted([
            "eye-of-azshara: Warlord Parjesh (91784) is not spawned on map 1456",
            "bastion-of-twilight-2: Sinestra does not exist in difficulty 2",
            "no fight for A new boss (999001) on map 1456", "no scenario for map 3000"]))

    def test_a_forgotten_number_is_named(self):
        table = [("x-1", 720, 0, [gen.boss("A", 1), gen.boss("B", 2)])]
        with mock.patch.object(gen, "TOUR", table):
            self.assertIn("map 720: a number is missing, A, B", gen.problems({}))

    def test_level_and_spot_come_from_the_spawn(self):
        made = gen.scenario("x", 1, 2, [gen.boss("Golems", 7, 8, at=6, nr=3, wait=15)], {(1, 6): gen.Spawn("x", 1, 2, 3, 0, 4, 192)})
        self.assertEqual((made["actors"][0]["level"], made["steps"][1]["raid"]), (192, 2))
        way, pause, fight = made["steps"][3:6]
        self.assertEqual((way["z"], pause["before"], pause["ms"], fight["entries"]), (3.5, 3, 15000, [7, 8]))
        self.assertEqual(json.loads(json.dumps(made)), made)


if __name__ == "__main__":
    unittest.main()
