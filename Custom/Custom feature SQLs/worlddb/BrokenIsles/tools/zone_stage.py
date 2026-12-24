#!/usr/bin/env python3
"""Broken Isles: a stage folder of its own for the work on one zone, filled from the joint one. Nothing there is changed.

    python zone_stage.py K:/tmp/legion_step3/valsharah/stage [--from K:/tmp/legion_step1]
    LEGION_STAGE=K:/tmp/legion_step3/valsharah/stage bash run_all.sh 7558        (PARTS="" leaves looks and visuals out)

Everything the zone tools write is a real copy; what they only read (converted tables, models, the client's file list, the
database of the sources) is a hard link. build_legion548.py writes a new database file, so the joint one stays as it is.
Not taken over: terrain, server maps, models and pictures of the looks part, sound files.
"""
import os
import shutil
import sys
from concurrent.futures import ThreadPoolExecutor

SKIP = {"terrain", "servermaps", "tools", "map_rows", "cpp", "looks/models", "looks/bakes", "looks/gear", "looks/heads", "looks/naga",
        "looks/particles", "sounds/client", "sounds/raw0", "sounds/compiled", "visuals/bake", "visuals/render", "visuals/client"}
LINK = ("db/", "spells/t735/", "spells/icons_raw/", "dbc_closure/t735/", "looks/db2/", "looks/client_inv.csv",
        "out/SpellEffect_735.csv")          # tools replace these files, none writes into one


def main():
    args = sys.argv[1:]
    src = "K:/tmp/legion_step1"
    if "--from" in args:
        k = args.index("--from")
        src = args[k + 1]
        del args[k:k + 2]
    dst = args[0].replace("\\", "/").rstrip("/")
    assert dst.startswith("K:/tmp/legion_step3/") and not os.path.exists(dst), "a new folder below K:/tmp/legion_step3, please: " + dst
    jobs = []
    for root, dirs, files in os.walk(src):
        rel = os.path.relpath(root, src).replace("\\", "/")
        rel = "" if rel == "." else rel + "/"
        dirs[:] = [d for d in dirs if rel + d not in SKIP]
        os.makedirs(dst + "/" + rel, exist_ok=True)
        jobs += [(root + "/" + f, dst + "/" + rel + f, (rel + f).startswith(LINK)) for f in files]
    size = [0, 0]

    def one(j):
        a, b, link = j
        (os.link if link else shutil.copy2)(a, b)
        size[link] += os.path.getsize(a)

    with ThreadPoolExecutor(8) as ex:
        list(ex.map(one, jobs))
    print("%s: %d files, %.0f MB copied, %.0f MB linked" % (dst, len(jobs), size[0] / 1e6, size[1] / 1e6))


if __name__ == "__main__":
    main()
