#!/usr/bin/env python3
"""Broken Isles five-mans: Legion's AreaTriggers of some spells, with what the sources know about them. Writes nothing.

    .venv/Scripts/python.exe -B -X utf8 d_areas.py <spell> ... </dev/null       or   -f <text file made by d_spell.py>

For every AreaTrigger effect (179) or aura (395) of the spells: Reforged's radius (start -> end), visual, movement and what happens
to whom (moment 1 entered, 2 left, 4 removed, 8 each update ... as in its AreaTrigger.cpp), and Argus' shape.
"""
import os
import re
import sqlite3
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import d_spell  # noqa: E402

DB = "file:K:/tmp/legion_step0/db/%s.sqlite?mode=ro"


def main():
    if sys.argv[1] == "-f":
        with open(sys.argv[2], encoding="utf-8") as fh:
            ids = [int(m) for m in re.findall(r"^(\d+) ", fh.read(), re.M)]
    else:
        ids = [int(x) for x in sys.argv[1:]]
    sp = d_spell.Spells()
    dbs = {n: sqlite3.connect(DB % n, uri=True) for n in ("reforged", "argus")}
    for db in dbs.values():
        db.row_factory = sqlite3.Row
    for s in dict.fromkeys(ids):
        for e in sp.rows("SpellEffect", s):
            if e["Effect"] != "179" and e["EffectAura"] != "395":
                continue
            misc = int(e["EffectMiscValue_0"])
            vis = sp.one("SpellXSpellVisual", s)
            print("%d %s #%s misc %d visual %s%s" % (s, sp.name(s), e["EffectIndex"], misc, vis and vis["SpellVisualID"],
                                                    " (aura 395: goes with the unit)" if e["EffectAura"] == "395" else ""))
            for t in dbs["reforged"].execute("SELECT * FROM areatrigger_template WHERE spellId = ? OR (entry = ? AND spellId = 0)", (s, misc)):
                keep = {k: t[k] for k in t.keys() if t[k] not in (0, "0", None, "", 0.0) and k not in ("spellId", "comment")}
                print("    reforged", keep)
            for t in dbs["reforged"].execute("SELECT * FROM areatrigger_data WHERE entry = ? AND spellId IN (0, ?)", (misc, s)):
                print("       move", {k: t[k] for k in t.keys() if t[k] not in (0, "0", None, "", 0.0)})
            for t in dbs["reforged"].execute("SELECT * FROM areatrigger_actions WHERE entry = ?", (misc,)):
                print("       action", {k: t[k] for k in t.keys() if t[k] not in (0, "0", None, "", 0.0, -1) and k != "entry"},
                      sp.name(t["spellId"]))
            for t in dbs["argus"].execute("SELECT * FROM areatrigger_create_properties WHERE Id = ?", (misc,)):
                print("    argus shape %s %s speed %s" % (t["Shape"], [t["ShapeData%d" % n] for n in range(6)], t["Speed"]))


if __name__ == "__main__":
    main()
