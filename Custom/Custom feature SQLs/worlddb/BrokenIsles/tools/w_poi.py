#!/usr/bin/env python3
"""Broken Isles (map 1220): quest areas on the map window that the staged zones hang on a map we do not have. STAGE ONLY, seconds.

    python w_poi.py            after every new import of a zone; writes sql/W08_quest_poi.sql (+ _revert)

legion_setup.WMA_IDS gives Legion's maps of Thunder Totem (1235), Trueshot Lodge (1233) and the Dreamgrove (1234) numbers of their
own, but w_worldmap.py brings no picture for them (they are drawn on the zone's map), and Dalaran's city floor is floor 1, not 0.
Without this file the client draws no quest area there and logs nothing.
"""
import glob
import os

import w_common as C

SAME = {1233: 1231, 1235: 1231, 1234: 1229}      # our id of a map without a picture -> the zone's map
DALARAN = 1226
STAGES = ["K:/tmp/legion_step1/sql"]


def main():
    have = {int(r["ID"]) for r in C.staged("WorldMapArea")}
    rows, unknown = {}, {}
    for base in STAGES:
        for f in glob.glob(base + "/*/0[57]*.sql"):
            if "revert" in f:
                continue
            for r in C.table_rows(open(f, encoding="utf-8").read(), "quest_poi"):
                if r["MapID"] == C.MAP:
                    w = r["WorldMapAreaId"]
                    rows[r["QuestID"], r["id"]] = w, r["Floor"]
                    if w not in have and w not in SAME:
                        unknown.setdefault(w, []).append(os.path.basename(os.path.dirname(f)))
    assert not unknown, unknown
    s = C.Sql("W08_quest_poi", ["Broken Isles: quest areas on maps without a picture go to their zone's map, Dalaran's to floor 1. Built by w_poi.py.",
                                "After every zone's 05_quests.sql. Safe to run again."])
    for a, b in SAME.items():
        k = sorted(q for q, v in rows.items() if v[0] == a)
        s.raw("UPDATE `quest_poi` SET `WorldMapAreaId` = %d WHERE `MapID` = %d AND `WorldMapAreaId` = %d;" % (b, C.MAP, a),
              "UPDATE `quest_poi` SET `WorldMapAreaId` = %d WHERE (`QuestID`, `id`) IN (%s);" % (a, ", ".join("(%d, %d)" % q for q in k)) if k else "-- none on %d" % a)
        print(a, "->", b, len(k), "rows")
    k = sorted(q for q, v in rows.items() if v == (DALARAN, 0))
    s.raw("UPDATE `quest_poi` SET `Floor` = 1 WHERE `MapID` = %d AND `WorldMapAreaId` = %d AND `Floor` = 0;" % (C.MAP, DALARAN),
          "UPDATE `quest_poi` SET `Floor` = 0 WHERE (`QuestID`, `id`) IN (%s);" % ", ".join("(%d, %d)" % q for q in k))
    print("Dalaran floor 0 -> 1:", len(k), "rows;", len(rows), "quest areas on the island in all")
    s.write()


if __name__ == "__main__":
    main()
