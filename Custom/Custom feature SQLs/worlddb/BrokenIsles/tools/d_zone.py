#!/usr/bin/env python3
"""Broken Isles five-mans, step 2: one instance from the converted sources to its staged SQL, until the spell list is closed.

    .venv/Scripts/python.exe -B -X utf8 d_zone.py 1456 [--fresh] </dev/null

run_zone.py's loop (import -> spells -> import ..., then the other client tables, then the last import). Its steps are started through
d_run.py, and d_import.py takes the place of gen_legion_import.py.
SPELLS of the hand-made file, and every SPELL_x = n of the staged C++ (cpp/): spells only the scripts cast. They join the list of missing spells before each spell run.
"""
import csv
import glob
import os
import re
import subprocess
import sys

import d_setup as D

S = D.activate(int(sys.argv[1]))
import run_zone as RZ  # noqa: E402

NAMES = {"gen_legion_import.py": "d_import.py"}


class Sub:
    DEVNULL = subprocess.DEVNULL

    @staticmethod
    def run(cmd, **kw):
        k = next(n for n, x in enumerate(cmd) if x.endswith(".py"))
        tool = NAMES.get(os.path.basename(cmd[k]), os.path.basename(cmd[k]))
        r = subprocess.run(cmd[:k] + [os.path.join(D.HERE, "d_run.py"), str(S.map), tool] + cmd[k + 1:], **kw)
        if tool == "d_import.py":
            script_spells()
        if tool == "legion_dbc.py":
            rows_of_before()
        return r


def rows_of_before():
    """A client row the zones or an earlier instance bring as well is theirs, also when this instance would write it a little differently.
    What the shared table has already goes before both: a released row may have been mended there since (143986)."""
    for path in glob.glob(S.stage + "/dbc_closure/stage/csv/*.csv"):
        t = os.path.basename(path)
        with open(path, encoding="utf-8-sig", newline="") as fh:
            rows = [r for r in csv.reader(fh) if r]
        theirs, n = {}, 0
        for s in [D.stage_of(m) for m in reversed(D.before(S.map))] + [D.JOINT]:
            f = "%s/dbc_closure/stage/csv/%s" % (s, t)
            if os.path.exists(f):
                with open(f, encoding="utf-8-sig", newline="") as fh:
                    theirs.update((r[0], r) for r in csv.reader(fh) if r)
        f = os.path.join(D.HERE, "..", "..", "..", "..", "CSV DBC", t)
        if os.path.exists(f):
            with open(f, encoding="utf-8-sig", newline="") as fh:
                theirs.update((r[0], r) for r in csv.reader(fh) if r)
        for i, r in enumerate(rows[1:], 1):
            if r != theirs.get(r[0], r) and len(r) == len(theirs[r[0]]):
                rows[i], n = theirs[r[0]], n + 1
        if n:
            print("    %s: %d rows as the zones or earlier instances have them" % (t, n))
            with open(path, "w", encoding="utf-8", newline="\n") as fh:
                csv.writer(fh, quoting=csv.QUOTE_ALL, lineterminator="\n").writerows(rows)


def script_spells():
    """The spells of the C++ scripts that nobody has yet, added to what the importer misses."""
    import legion_setup as LS
    path = "%s/missing_spells_%d.csv" % (LS.OUT, S.zone)
    with open(path, encoding="utf-8", newline="") as fh:
        rows = list(csv.reader(fh))
    have = {int(r[0]) for r in rows[1:]} | LS.IC.dbc_sets(names={"spells": "Spell.dbc"})["spells"]
    want = set(S.data.get("SPELLS", {}))
    for f in glob.glob(S.stage + "/cpp/**/*.*", recursive=True):              # every SPELL_x = n of the staged C++
        if f.endswith((".cpp", ".h")):
            with open(f, encoding="utf-8", errors="replace") as fh:
                want |= {int(n) for n in re.findall(r"\bSPELL_\w+\s*=\s*(\d+)", fh.read())}
    new = [s for s in sorted(want) if s and s not in have]
    with open(path, "a", encoding="utf-8", newline="") as fh:
        fh.writelines("%d,script of map %d\n" % (s, S.map) for s in new)


def main():
    RZ.subprocess = Sub
    sys.argv = [sys.argv[0], str(S.zone)] + sys.argv[2:]
    RZ.main()
    rows_of_before()                                       # again: a stage that stays ("the same needs as last time") may be older than the shared tables


if __name__ == "__main__":
    main()
