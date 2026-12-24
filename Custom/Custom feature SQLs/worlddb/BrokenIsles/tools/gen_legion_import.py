#!/usr/bin/env python3
"""Broken Isles zone import: SQL files for one zone, staged only (nothing is applied).

    .venv/Scripts/python.exe -B -X utf8 gen_legion_import.py 7334 [--refresh] [--out DIR] [--tool-out DIR]

Runs Pandaria's importer on the Legion data (legion_setup.py). Output: K:/tmp/legion_step1/sql/<Zone>/02..09 and the
report K:/tmp/legion_step1/out/import_<zone>_report.txt. The live world database is only read.
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import legion_setup as LS  # noqa: E402
import legion_looks  # noqa: E402
import legion_fixes as LF  # noqa: E402

PC, IC, PS, PB, G = LS.PC, LS.IC, LS.PS, LS.PB, LS.G
SWAP = [(re.compile(a), b) for a, b in (
    (r"PA-548\b", "BI-735"), (r"PA-HAND\b", "BI-HAND"), (r"PANDARIA:", "BROKEN ISLES:"), (r": MoP catch'", ": catch'"))]


class LegionImport(G.Import):
    def __init__(self, args):
        self.before(args)
        hi, G.CLONE_HI = PC.CLONE_LO + PC.CLONE_STEP * len(PC.ZONES) - 1, 0   # the check there is on Pandaria's block
        super().__init__(args)
        G.CLONE_HI = hi

    @staticmethod
    def before(args):
        """The earlier zones count as applied. What acore_world had is asked again when their files changed, or with
        LEGION_FRESH=1, but never once the zone itself is live: then the old answers are the only ones left."""
        db = PC.connect()
        key = LS.applied_before(args.zone, db)
        base, mark = ("%s/%s_%d.%s" % (LS.OUT, n, args.zone, e) for n, e in (("acore_baseline", "json"), ("applied", "key")))
        old = open(mark, encoding="utf-8").read() if os.path.exists(mark) else "none"
        if key != old or os.environ.get("LEGION_FRESH"):
            live = LS._live_q(db, "SELECT COUNT(*) n FROM acore_world.creature WHERE map = %d AND zoneId = %d" % (PC.MAP, args.zone))
            assert not live[0]["n"], "zone %d is live: its earlier zones changed, %s has to be repaired by hand" % (args.zone, base)
            if os.path.exists(base):
                os.remove(base)
            with open(mark, "w", encoding="utf-8") as fh:
                fh.write(key)
        db.close()

    def load(self):
        legion_looks.assign(PS.pull(PS.Scope(zones=[self.zone]), refresh=self.refresh))
        self.refresh = False
        super().load()

    def load_ported(self):
        super().load_ported()
        for sec in ("ported scripts", "CHECK FAILED"):        # the loader line is about Pandaria's C++ folder
            self.R[sec] = [x for x in self.R[sec] if not x.startswith("loader: the AddSC_*")]
        if not self.R["CHECK FAILED"]:
            del self.R["CHECK FAILED"]

    def spawn_counts(self, table, ids):
        """Pandaria's importer leaves a template to an earlier zone only if that zone has spawns of it. A creature that is only
        summoned or named (the demons Tehd Shoemaker's helpers call in Azsuna) would be written again by every later zone, at that
        zone's level. So it counts as the first zone's as well, but not where this zone has spawns, nor legion_fixes.LATER_OWNS.
        Only the call that asks for the templates to be written hands over a dict. The first zone is the one whose file has the
        template: earlier_c also names what a zone read and left out (103076, whose spawns Val'sharah skips)."""
        out = super().spawn_counts(table, ids)
        if table == "creature" and isinstance(ids, dict):
            here = {r["id"] for r in self.kept_c}
            for z in PC.ZONE_IDS[:PC.ZONE_IDS.index(self.zone)]:
                wrote = self.written_ids("%s/%s/02_templates.sql" % (G.PANDARIA_DIR, G.ZONE_DIR[z]), "creature_template", "entry")
                for e in sorted(set(ids) & set(self.earlier_c) & wrote - here - LF.LATER_OWNS.get(self.zone, set())):
                    out[e][z] += 1
        return out

    def restage_zones(self):
        """Every spawn of the sources has its zone and area; no server map file of 1220 exists yet to compare with."""
        self.zone_fill = PS.ZoneFill(self.db)
        self.terrain_n = self.terrain_changed = 0


_write = IC.write


def write(out_dir, name, header, body):
    path = _write(out_dir, name, header, body)
    with open(path, encoding="utf-8") as fh:
        text = fh.read()
    for rx, new in SWAP:
        text = rx.sub(new, text)
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(text)
    return path


IC.write = write


def main(argv):
    imp = LegionImport(G.parse_args(argv))
    imp.run()
    for p in imp.write():
        print("wrote", p)
    bad = imp.R.get("CHECK FAILED") or []
    for x in bad:
        print("CHECK FAILED:", x[:400])
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
