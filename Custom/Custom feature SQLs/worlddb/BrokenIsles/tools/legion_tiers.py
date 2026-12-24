#!/usr/bin/env python3
"""Broken Isles: a proposal for the story tiers of a zone (reads only). The table itself is hand-made: zones/tiers_<zone>.py.

    .venv/Scripts/python.exe -B -X utf8 legion_tiers.py 7558 [zone ...] </dev/null      -> <stage>/out/p2_tiers_<zone>.md / .json

Pandaria's p2_zone_tiers.py on Legion's data: the play order comes from Blizzard's quest lines of build 7.3.5 (wago QuestLine,
QuestLineXQuest), the chains from the converted database, the area names from the 7.3.5 AreaTable. The number of tiers is the
one of legion_band.TIER_BASE.
"""
import json
import os
import sys

import legion_setup as LS  # (first: it patches pandaria_common)
import legion_band
import p2_zone_tiers as T

LC, PC = LS.LC, LS.PC


def lines():
    names = {int(r["ID"]): r["Name_lang"] for r in LC.wago("QuestLine")}
    got = {}
    for r in LC.wago("QuestLineXQuest"):
        got.setdefault(int(r["QuestLineID"]), []).append((int(r["OrderIndex"]), int(r["QuestID"])))
    path = LS.OUT + "/questlines_735.json"
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump({"lines": {str(k): {"name": names.get(k, ""), "quests": [q for _o, q in sorted(v)]} for k, v in got.items()}}, fh)
    return path


def main():
    area = {int(r["ID"]): r["AreaName_lang"] for r in LC.wago("AreaTable")}
    T.LINES_JSON, T.area_names, T.qm.quests = lines(), lambda: lambda a: area.get(a, "?"), lambda: {}
    T.MOP_LEVELS = PC.MOP_LEVELS
    for z in [a for a in sys.argv[1:] if a.isdigit()]:
        n = len(legion_band.TIER_BASE[int(z)])
        T.main([z, "--tiers", str(n)])
        os.replace("%s/p2_tiers_%s.md" % (LS.OUT, z), "%s/tiers_proposal_%s.md" % (LS.OUT, z))


if __name__ == "__main__":
    main()
