#!/usr/bin/env python3
"""Buildings that the vmap extractor takes for a group file: give them a name it reads. STAGE ONLY.

    python p1_digit_names.py make <client tree>      after p1_sized_buildings.py; a second run finds nothing to do

The extractor calls every building a group file whose last "_" is followed by three digits (world/wmo/collisionobjects/
collision_plane_500x500.wmo, the floor of the Rift of Aln): it writes no root for it, and the server has no floor there. make puts a
"-" for that "_" into the names of the root and its groups, and into the tiles that place it. Same length, so nothing else moves.
"""
import glob
import os
import re
import sys

ODD = re.compile(rb"[^\0]*_\d\d\d[^\0_/\\]*\.wmo", re.I)


def load(p):
    with open(p, "rb") as fh:
        return fh.read()


def save(p, b):
    with open(p + ".new", "wb") as fh:
        fh.write(b)
    os.replace(p + ".new", p)


def make(tree):
    done, tiles = {}, 0
    for p in sorted(glob.glob(tree + "/world/maps/*/*.adt")):
        b = load(p)
        o = 0
        while o + 8 <= len(b):
            n = int.from_bytes(b[o + 4:o + 8], "little")
            if b[o:o + 4] == b"OMWM" and ODD.search(b, o + 8, o + 8 + n):
                def new(m):
                    old = m[0]
                    i = old.rindex(b"_")
                    out = old[:i] + b"-" + old[i + 1:]
                    done[old.decode("latin1").replace("\\", "/").lower()] = out.decode("latin1").replace("\\", "/").lower()
                    return out
                b = b[:o + 8] + ODD.sub(new, b[o + 8:o + 8 + n]) + b[o + 8 + n:]
                save(p, b)
                tiles += 1
                break
            o += 8 + n
    for old, to in sorted(done.items()):
        src = [tree + "/" + old] + sorted(glob.glob(tree + "/" + old[:-4] + "_[0-9][0-9][0-9].wmo"))
        assert os.path.exists(src[0]), ("the building is not in the tree: a client's own file cannot be renamed", old)
        for q in src:
            os.replace(q, tree + "/" + to[:-4] + q[len(tree) + 1 + len(old) - 4:])
        print("  %s -> %s, %d files" % (old, os.path.basename(to), len(src)))
    print("renamed %d buildings, tiles changed %d" % (len(done), tiles))


if __name__ == "__main__":
    assert sys.argv[1] == "make" and os.path.isdir(sys.argv[2]), __doc__
    make(sys.argv[2].replace("\\", "/").rstrip("/"))
