#!/usr/bin/env python3
"""Legion Assaults: which of Legion's looks we have, and which staged creature of the zones can lend its spells and look.

    python a_looks.py <Legion creature> ...      the creature's displays, whether we have them, and lenders with the same model

usable(display) -> our display id or 0. Reads the shared tables, the staged looks and the snapshot of a_common.py; writes nothing.
"""
import collections
import csv
import functools
import glob
import json
import sys

import a_common as A
import legion_looks as LL


SETS = ("7334", "7502", "7503", "7541", "7558", "7637", "ZonesRest", "worldquests", "assaults")      # client sets that go in before the assaults, or with them


class Looks:
    def __init__(self, z=None):
        self.z, self.l = z or A.Zones(), LL.Looks()
        self.map = {int(k): v for k, v in json.load(open("K:/tmp/legion_step1/out/p2_looks_map.json", encoding="utf-8"))["creature_display"].items()}
        self.back = {v: k for k, v in self.map.items()}
        self.staged = set()
        for f in ["K:/tmp/legion_step1/client_rows/CreatureDisplayInfo.csv"] + [p for s in SETS for p in glob.glob(A.STEP3 + "/looks/rel_%s/set/rows/CreatureDisplayInfo.csv" % s)]:
            with open(f, encoding="utf-8-sig", newline="") as fh:
                self.staged |= {int(r["ID"]) for r in csv.DictReader(fh)}
        self.lend = collections.defaultdict(list)
        for r in self.z.q("SELECT m.CreatureID e, m.CreatureDisplayID d, m.DisplayScale s, t.name n, t.unit_class c, t.minlevel l, t.faction f, "
                          "(SELECT COUNT(*) FROM smart_scripts s WHERE s.entryorguid = m.CreatureID AND s.source_type = 0 AND s.action_type = 11) k "
                          "FROM creature_template_model m JOIN creature_template t ON t.entry = m.CreatureID WHERE m.CreatureID NOT BETWEEN 8450000 AND 8599999"):
            self.lend[self.model(self.back.get(r["d"], r["d"]))].append(r)

    @functools.lru_cache(None)
    def usable(self, d):
        """our number of Legion's display d, 0: not there yet"""
        v, _p = self.l.look(d, "c")
        if v == "have":
            return d
        n = self.map.get(d, 0)
        return n if n and (n in self.staged or n in self.l.dc_c) and (n != d or v != "collision") else d if v == "row" and d in self.staged else 0

    def model(self, d):
        return self.l.cdi[d]["ModelID"] if d in self.l.cdi else None

    def size(self, d):
        """size of a display in Legion's own row"""
        return float(self.l.cdi[d]["CreatureModelScale"]) if d in self.l.cdi else 1.0


def displays(lg, e):
    r = lg.q("reforged", "SELECT Displayid1 a, Displayid2 b, Displayid3 c, Displayid4 d, Name1 n FROM creature_template_wdb WHERE Entry = ?", e)
    got = [v for k, v in r[0].items() if k != "n" and v] if r else []
    if not got:
        got = [x["CreatureDisplayID"] for x in lg.q("bfa", "SELECT CreatureDisplayID FROM creature_template_model WHERE CreatureID = ? ORDER BY Idx", e)]
    return got


def main():
    lk, lg = Looks(), A.Legion()
    for e in map(int, sys.argv[1:]):
        n = lg.q("bfa", "SELECT name n FROM creature_template WHERE entry = ?", e)
        ds = displays(lg, e)
        print("# %d %s: %s" % (e, n[0]["n"] if n else "?", ", ".join("%d %s x%.2f %s" % (d, "= %d" % lk.usable(d) if lk.usable(d) else "MISSING", lk.size(d), (
            lk.l.look(d, "c")[1] or "").rsplit("/", 1)[-1]) for d in ds)))
        got = {r["e"]: r for d in ds for r in lk.lend.get(lk.model(d), [])}
        for r in sorted(got.values(), key=lambda r: (-min(r["k"], 3), -r["l"]))[:12]:
            src = lk.back.get(r["d"], r["d"])
            print("     %d %-34s L%d class %d faction %d spells %d display %d x%.2f" % (r["e"], r["n"], r["l"], r["c"], r["f"], r["k"], r["d"], lk.size(src)))


if __name__ == "__main__":
    main()
