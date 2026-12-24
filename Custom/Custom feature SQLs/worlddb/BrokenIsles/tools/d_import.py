#!/usr/bin/env python3
"""Broken Isles five-mans: the importer for one instance (gen_legion_import.py with the rules an instance needs).

    python d_run.py 1456 d_import.py 8040          (d_zone.py calls it, with the loop over the missing spells)

Added to the zone import:
  * bosses: immunity set -361, no flee, no assistance call; rank 1 stays (the core makes them bosses by instance_encounters);
  * SCRIPT_NAMES of the hand-made file: the C++ script of a creature or object; its SmartAI rows are not written;
  * DOORS: an object a script opens and closes: no lock, no auto close, nobody can click it, its state comes from the spawn row;
  * TEMPLATE {entry: {column: (value, why)}} and GO_TEMPLATE the same for objects.
"""
import os
import sys

import d_setup as D
import gen_legion_import as GL

G, IC, S, DATA = GL.G, GL.IC, D.S, D.S.data
BOSS_IMMUNITIES = -361                   # the set the bosses of Pandaria's five-mans have (creature_immunities)
NOT_SELECTABLE_GO = 0x10 | 0x20          # GO_FLAG_NOT_SELECTABLE, GO_FLAG_NODESPAWN


def script_names():
    out = {}
    for name, entries in DATA.get("SCRIPT_NAMES", {}).items():
        for e in entries if isinstance(entries, (tuple, list, set)) else (entries,):
            assert e not in out, (e, name, out[e])
            out[e] = name
    return out


class DungeonImport(GL.LegionImport):
    def load(self):
        super().load()
        names = script_names()
        self.scripted = set(names)
        for e in sorted(names):              # a scripted creature has no SmartAI besides its script
            for t in ("smart_scripts",):
                self.P[t] = [r for r in self.P[t] if not (r["source_type"] == 0 and r["entryorguid"] == e)]

    def script_binding(self, kind, e, name, dump_sn):
        got = script_names().get(e) if kind == "creature" else DATA.get("GO_SCRIPT_NAMES", {}).get(e)
        return (got, "own") if got else None

    def creature_templates(self):
        super().creature_templates()
        for t in self.ct:
            e = t["entry"]
            if e in DATA.get("BOSSES", {}):
                t["CreatureImmunitiesId"] = BOSS_IMMUNITIES
                t["flags_extra"] |= 1                # the death of a boss binds the group on heroic and Mythic (Unit.cpp, 14399)
            for k, (v, why) in DATA.get("TEMPLATE", {}).get(e, {}).items():
                self.R["creature templates"].append("%d %s: %s %s -> %s: %s" % (e, t["name"], k, t[k], v, why))
                t[k] = v

    def gameobject_templates(self):
        super().gameobject_templates()
        for t in self.gt:
            e = t["entry"]
            if e in DATA.get("DOORS", {}):
                t["type"] = 0
                for n in range(24):
                    t["Data%d" % n] = 0
                self.gt_addon = [r for r in self.gt_addon if r[0] != e] + [[e, 0, NOT_SELECTABLE_GO, 0, 0, 0, 0, 0, 0]]
            for k, (v, why) in DATA.get("GO_TEMPLATE", {}).get(e, {}).items():
                self.R["gameobject templates"].append("%d %s: %s %s -> %s: %s" % (e, t["name"], k, t[k], v, why))
                t[k] = v


def main(argv):
    imp = DungeonImport(G.parse_args(argv))
    imp.run()
    for p in imp.write():
        print("wrote", p)
    bad = imp.R.get("CHECK FAILED") or []
    for x in bad:
        print("CHECK FAILED:", x[:400])
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
