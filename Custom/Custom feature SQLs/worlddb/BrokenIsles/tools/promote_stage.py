#!/usr/bin/env python3
"""Broken Isles: carry the zone work of one stage into the joint one (K:/tmp/legion_step1).

    python promote_stage.py K:/tmp/legion_step3/island/stage            show what would change
    python promote_stage.py K:/tmp/legion_step3/island/stage --write    back up what gets replaced and copy

Only what the zone tools write is carried over: sql, out, spells, dbc_closure, cpp and db. Looks, sounds, visuals, terrain and the
client rows are made in the joint stage itself. Nothing is deleted there: a file the other stage no longer has is only named.
Use it from a stage in which all zones ran together (run_all.sh 7334 7558 7503 7541 7637), or the shared creatures are wrong.
"""
import filecmp
import os
import shutil
import sys
import time
from concurrent.futures import ThreadPoolExecutor

JOINT = "K:/tmp/legion_step1"
PARTS = ("sql", "out", "spells", "dbc_closure", "cpp", "db")


def files(top):
    out = {}
    for part in PARTS:
        for root, _, names in os.walk(top + "/" + part):
            for f in names:
                p = os.path.join(root, f).replace("\\", "/")
                out[p[len(top) + 1:]] = p
    return out


def main():
    src = sys.argv[1].replace("\\", "/").rstrip("/")
    assert src.startswith("K:/tmp/legion_step3/") and os.path.isdir(src + "/sql"), "a stage below K:/tmp/legion_step3, please"
    a, b = files(src), files(JOINT)

    def differs(rel):
        return rel not in b or not (os.path.samefile(a[rel], b[rel]) or filecmp.cmp(a[rel], b[rel], shallow=False))

    rels = sorted(a)
    with ThreadPoolExecutor(8) as ex:
        todo = [r for r, d in zip(rels, ex.map(differs, rels)) if d]
    gone = sorted(set(b) - set(a))
    for name, rows in (("new", [r for r in todo if r not in b]), ("changed", [r for r in todo if r in b]), ("only in the joint stage", gone)):
        count = {}
        for r in rows:
            k = "/".join(r.split("/")[:2 if r.startswith(("sql/", "spells/", "dbc_closure/")) else 1])
            count[k] = count.get(k, 0) + 1
        print("%s: %d %s" % (name, len(rows), count))
    if "--write" not in sys.argv:
        return
    keep = "K:/tmp/legion_step3/joint_before/" + time.strftime("%m%d_%H%M%S")

    def copy(rel):
        dst = JOINT + "/" + rel
        if rel in b:
            os.makedirs(os.path.dirname(keep + "/" + rel), exist_ok=True)
            os.replace(dst, keep + "/" + rel)          # moved, not overwritten: the old file may be a hard link of another stage
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copy2(a[rel], dst)

    with ThreadPoolExecutor(8) as ex:
        list(ex.map(copy, todo))
    print("copied %d files, the replaced ones are in %s" % (len(todo), keep))


if __name__ == "__main__":
    main()
