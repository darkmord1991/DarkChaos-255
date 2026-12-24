#!/usr/bin/env python3
"""Does anybody else use the hub's numbers? Compares the keys that sql/Dalaran* writes with every other staged SQL file.

    LEGION_STAGE=<hub stage> python h_ids.py        lines "table key: files"; the zones' own rows that the hub adds to are not keys here
"""
import collections
import glob
import os
import re

from legion_common import STAGE

TABLES = {"creature_template": 1, "gameobject_template": 1, "npc_text": 1, "gossip_menu": 1, "points_of_interest": 1, "quest_template": 1, "creature": 1, "gameobject": 1,
          "waypoint_data": 1, "dc_teleporter": 1, "dungeon_access_template": 1, "conditions": 0}
OTHERS = ["K:/tmp/legion_step1/sql/**/*.sql", "K:/tmp/legion_step3/*/stage/sql/**/*.sql", "K:/tmp/legion_step3/dungeons/**/sql/**/*.sql",
          "K:/tmp/legion_step3/*/sql/**/*.sql"]


def keys(path):
    table, out = None, set()
    with open(path, encoding="utf-8", errors="replace") as fh:
        for line in fh:
            if line.startswith(("INSERT", "REPLACE", "DELETE", "UPDATE")):
                m = re.match(r"(?:INSERT(?: IGNORE)?|REPLACE) INTO `(\w+)`", line)
                table = m[1] if m and TABLES.get(m[1]) else None
            elif table and (m := re.match(r"\((\d+)\s*,", line)):
                out.add((table, int(m[1])))
    return out


def main():
    mine = set()
    for f in glob.glob(STAGE + "/sql/Dalaran*/[0-9]*.sql"):
        if "_revert" not in f:
            mine |= keys(f)
    files = {os.path.realpath(f).replace("\\", "/") for p in OTHERS for f in glob.glob(p, recursive=True) if "_revert" not in f and "undo" not in f}
    files = [f for f in files if "/sql/Dalaran" not in f]
    hits = collections.defaultdict(set)
    for f in files:
        for k in keys(f) & mine:
            hits[k].add(f.replace("K:/tmp/", ""))
    for (t, k), fs in sorted(hits.items()):
        print(t, k, ":", sorted(fs)[:4])
    print("%d keys of the hub, %d other files read, %d keys used twice" % (len(mine), len(files), len(hits)))


if __name__ == "__main__":
    main()
