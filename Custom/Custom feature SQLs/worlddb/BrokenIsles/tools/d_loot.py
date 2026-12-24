#!/usr/bin/env python3
"""Broken Isles five-mans, step 3: item level and stats of the gear an instance drops. After d_zone.py.

    .venv/Scripts/python.exe -B -X utf8 d_loot.py 1456 </dev/null

Writes <stage>/sql/<Folder>/12_band_loot_items.sql and its revert file (Pandaria's p4_loot_items.py does the work, with Legion's stats).
The lists themselves (which boss drops what) come from the journal into the sources (d_journal.py) and with the import into 06_loot.sql.
Item level: the green ladder at the instance's highest level (610 + 3 x (level - 190)), blue +8, epic +16; so a boss of 230-234 gives 750,
one of 255 gives 813. RequiredLevel is the instance's lowest level: who may go in may wear it. Heroic and Mythic take their gear from the
heroic loot pool of the server, not from these items.
LOOT_LEVEL in dungeons/<map>.py: another level for the item level than the highest one of d_setup.INFO.
"""
import json
import os
import sys

import d_setup as D

S = D.activate(int(sys.argv[1]))
import legion_rewards as LR  # noqa: E402

LS, LC = LR.LS, LR.LC


def main():
    folder = "%s/%s" % (LS.SQL_DIR, S.folder)
    with open("%s/band_%d.json" % (LS.OUT, S.zone), encoding="utf-8") as fh:
        band = json.load(fh)
    level = S.data.get("LOOT_LEVEL", min(S.hi, 255))
    band["tier_base"] = [level] * len(band["tier_base"])
    path = LS.OUT + "/loot_band.json"
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(band, fh)
    LS.PC.query, LS.PC.in_chunks = LS.q, LR.chunks
    db = LS.PC.connect()
    LS.applied_before(S.zone, db)
    db.close()
    report = "%s/loot_items_%d.txt" % (LS.OUT, S.zone)
    LR.tool("p4_loot_items.py", [os.path.dirname(LS.PANDARIA_TOOLS), report, LR.SPELL_DBC, "%d,%s,%s,12" % (S.zone, folder, path)],
            ("PA-548", "BI-735"), ('"441200 AND 444799 AND', '"441200 AND 447199 AND'),
            ('"SELECT * FROM `world`.item_template WHERE entry IN (%s)", ids)}',
             '"SELECT * FROM `legion`.item_template WHERE entry IN (%s)", ids)}\nmop = LI.add_stats(mop)'),
            ("stat_block(i, r, band, ql, ilvl, band, spells, notes)", "stat_block(i, r, band, ql, ilvl, %d, spells, notes)" % S.lo),
            ("RequiredLevel = the band; MoP's stats scaled", "RequiredLevel %d; MoP's stats scaled" % S.lo),
            ("the gear of rares, treasure chests and vendors on the zone's level band", "the gear this instance gives"),
            ("Pandaria/tools/p4_loot_items.py", "BrokenIsles/tools/d_loot.py"),
            ("Pandaria: %s (map 870, zone %d)", "Broken Isles: %s (map " + str(S.map) + ", zone %d)"), ("MoP's", "Legion's"))
    text = open(report, encoding="utf-8").read()
    print(text[:3000])
    bad = [x for x in text.splitlines() if "CHECK" in x]
    for x in bad:
        print("CHECK FAILED:", x[:300])
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
