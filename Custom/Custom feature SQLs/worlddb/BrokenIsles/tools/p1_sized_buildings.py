#!/usr/bin/env python3
"""Broken Isles terrain: a copy of a building in its real size for every placement with a size of its own.

    python p1_sized_buildings.py make  [client tree]     default K:/tmp/legion_step1/terrain/client
    python p1_sized_buildings.py check [client tree]     reads only: every copy against its original, no tile names a size any more

Since Legion a placement (MODF, last two bytes) carries a size, 1024 = as built. The old 32-bit client never reads it and the vmap
extractor writes 1.0. make builds <building>_sz<size>.wmo with its groups, everything inside in the new size, and lets the tile name the
copy with size 1024: right for both clients and for the server without any help. The box in the placement is Legion's and has the size
already. Changed tiles take the place of the hard link, the bake's own file stays as it is. A second run finds nothing to do.
Not "_s<size>": the vmap extractor takes a name with "_" and three digits before the end for a group file.

In the copy   root   MOHD box, MOGI boxes, portal corners and planes, visible-block corners, lights (place, fall-off), doodads (place, size),
                     fog (place, radii), convex planes. The building's own number (MOHD) stays, so its WMOAreaTable rows count.
              group  box, corners, batch boxes (from the corners), distances of the collision tree.
              Liquid (MLIQ) has cells of a fixed size: such a building is refused (LIQUID), none of the 37 of map 1220 has any.
Unknown chunks are refused too.
"""
import collections
import glob
import json
import math
import os
import struct
import sys

TREE = "K:/tmp/legion_step1/terrain/client"
LIST = "K:/tmp/legion_step1/terrain/sized_buildings.json"
ROOT_SAME = {"MVER", "MOTX", "MOMT", "MOGN", "MOSB", "MOPR", "MOVB", "MODS", "MODN", "WXLC"[::-1]}
GROUP_SAME = {"MOPY", "MOVI", "MONR", "MOTV", "MOLR", "MODR", "MOBR", "MOCV"}


def load(p):
    with open(p, "rb") as fh:
        return fh.read()


def save(p, b):
    with open(p + ".new", "wb") as fh:
        fh.write(b)
    os.replace(p + ".new", p)


def chunks(b, o=0, end=None):
    end = len(b) if end is None else end
    out = []
    while o < end:
        n = struct.unpack_from("<I", b, o + 4)[0]
        out.append((b[o:o + 4][::-1].decode("latin1"), o + 8, n))
        o += 8 + n
    assert o == end, (o, end)
    return out


def mul(b, o, fmt, s):
    struct.pack_into("<" + fmt, b, o, *(v * s for v in struct.unpack_from("<" + fmt, b, o)))


def root(src, s):
    b = bytearray(src)
    for k, o, n in chunks(src):
        if k in ROOT_SAME:
            continue
        if k == "MOHD":
            mul(b, o + 36, "6f", s)
        elif k == "MOGI":
            for i in range(o, o + n, 32):
                mul(b, i + 4, "6f", s)
        elif k in ("MOPV", "MOVV"):
            for i in range(o, o + n, 12):
                mul(b, i, "3f", s)
        elif k == "MOPT":
            for i in range(o, o + n, 20):
                mul(b, i + 16, "f", s)
        elif k == "MOLT":
            for i in range(o, o + n, 48):
                mul(b, i + 8, "3f", s)
                mul(b, i + 40, "2f", s)
        elif k == "MODD":
            for i in range(o, o + n, 40):
                mul(b, i + 4, "3f", s)
                mul(b, i + 32, "f", s)
        elif k == "MFOG":
            for i in range(o, o + n, 48):
                mul(b, i + 4, "5f", s)
                mul(b, i + 24, "f", s)
                mul(b, i + 36, "f", s)
        elif k == "MCVP":
            for i in range(o, o + n, 16):
                mul(b, i + 12, "f", s)
        else:
            raise SystemExit("unknown chunk %s of a building" % k)
    return bytes(b)


def group(src, s, name):
    b, top = bytearray(src), chunks(src)
    assert [k for k, _o, _n in top] == ["MVER", "MOGP"], name
    o, n = top[1][1:]
    assert struct.unpack_from("<I", src, o + 8)[0] & 0x1000 == 0, "LIQUID in " + name
    mul(b, o + 12, "6f", s)
    sub = {k: (a, m) for k, a, m in chunks(src, o + 68, o + n)}
    assert "MLIQ" not in sub, "LIQUID in " + name
    assert not set(sub) - GROUP_SAME - {"MOVT", "MOBA", "MOBN"}, (name, sorted(sub))
    a, m = sub["MOVT"]
    for i in range(a, a + m, 12):
        mul(b, i, "3f", s)
    for i in range(sub["MOBN"][0], sum(sub["MOBN"]), 16) if "MOBN" in sub else ():
        mul(b, i + 12, "f", s)
    for i in range(sub["MOBA"][0], sum(sub["MOBA"]), 24) if "MOBA" in sub else ():
        lo, hi = struct.unpack_from("<2H", src, i + 18)
        v = [struct.unpack_from("<3f", b, a + 12 * k) for k in range(lo, hi + 1)]
        struct.pack_into("<6h", b, i, *(math.floor(min(c)) for c in zip(*v)), *(math.ceil(max(c)) for c in zip(*v)))
    return bytes(b)


def copy_name(name, size):
    return "%s_sz%d.wmo" % (name[:-4], size)


def parts(path):
    return [path] + sorted(glob.glob(glob.escape(path[:-4]) + "_[0-9][0-9][0-9].wmo"))


def tile(b, made, tree):
    """the tile with copies in place of sized buildings; None = nothing to do"""
    ch = chunks(b)
    at = {k: (o, n) for k, o, n in reversed(ch)}
    if "MODF" not in at or not at["MODF"][1]:
        return None
    rows = bytearray(b[at["MODF"][0]:sum(at["MODF"])])
    blob = b[at["MWMO"][0]:sum(at["MWMO"])]
    names = [blob[i:blob.index(b"\0", i)].decode("latin1") for i in struct.unpack_from("<%dI" % (at["MWID"][1] // 4), b, at["MWID"][0])]
    new, n = list(names), 0
    for k in range(0, len(rows), 64):
        size = struct.unpack_from("<H", rows, k + 62)[0]
        if size in (0, 1024):
            continue
        old = names[struct.unpack_from("<I", rows, k)[0]]
        want = copy_name(old, size)
        made.setdefault((old.replace("\\", "/").lower(), size), []).append(struct.unpack_from("<I", rows, k + 4)[0])
        if want not in new:
            new.append(want)
        struct.pack_into("<I", rows, k, new.index(want))
        struct.pack_into("<H", rows, k + 62, 1024)
        n += 1
    if not n:
        return None
    used = {struct.unpack_from("<I", rows, k)[0] for k in range(0, len(rows), 64)}
    keep = [i for i, x in enumerate(new) if i in used or not any(copy_name(x, z) in new for _n, z in made)]      # originals nobody names now go
    for k in range(0, len(rows), 64):
        struct.pack_into("<I", rows, k, keep.index(struct.unpack_from("<I", rows, k)[0]))
    text, offs = b"", []
    for i in keep:
        offs.append(len(text))
        text += new[i].encode("latin1") + b"\0"
    data = {"MWMO": text, "MWID": struct.pack("<%dI" % len(offs), *offs), "MODF": bytes(rows)}
    out, move, seen = bytearray(), {}, set()
    for k, o, m in ch:
        move[o - 8] = len(out)
        body = data[k] if k in data and k not in seen else b[o:o + m]
        seen.add(k)
        out += b[o - 8:o - 4] + struct.pack("<I", len(body)) + body
    h0, h1 = at["MHDR"][0], move[at["MHDR"][0] - 8] + 8
    for i in range(1, 12):
        v = struct.unpack_from("<I", b, h0 + 4 * i)[0]
        if v:
            struct.pack_into("<I", out, h1 + 4 * i, move[h0 + v] - h1)
    c0, c1 = at["MCIN"][0], move[at["MCIN"][0] - 8] + 8
    for i in range(0, 4096, 16):
        v = struct.unpack_from("<I", b, c0 + i)[0]
        if v:
            struct.pack_into("<I", out, c1 + i, move[v])
    return bytes(out)


def make(tree):
    made, tiles = {}, []
    for p in sorted(glob.glob(tree + "/world/maps/*/*.adt")):
        out = tile(load(p), made, tree)
        if out:
            tiles.append((p, out))
    files = 0
    for (name, size) in sorted(made):
        src = parts(tree + "/" + name)
        head = load(src[0])
        assert struct.unpack_from("<I", head, [o for k, o, _n in chunks(head) if k == "MOHD"][0] + 4)[0] == len(src) - 1, name
        dst = copy_name(src[0], size)
        for q in src:
            to = dst if q == src[0] else dst[:-4] + q[-8:]
            assert len(os.path.relpath(to, tree)) < 120, to
            save(to, root(load(q), size / 1024) if q == src[0] else group(load(q), size / 1024, q))
            files += 1
    for p, out in tiles:
        save(p, out)
    if made:
        old = json.load(open(LIST)) if os.path.exists(LIST) else {}
        old[tree] = {"copies": [[n, s, sorted(set(u))] for (n, s), u in sorted(made.items())], "tiles": [os.path.basename(p) for p, _o in tiles]}
        with open(LIST, "w", encoding="utf-8") as fh:
            json.dump(old, fh, indent=1)
    print("copies %d of %d buildings, %d files; tiles changed %d, placements %d" % (len(made), len({n for n, _s in made}), files, len(tiles), sum(len(set(u)) for u in made.values())))


def check(tree):
    bad, n, sized, missing = [], collections.Counter(), 0, set()
    for p in sorted(glob.glob(tree + "/world/maps/*/*.adt")):
        b = load(p)
        ch = chunks(b)
        at = {k: (o, m) for k, o, m in reversed(ch)}
        for i, k in zip(range(1, 12), ("MCIN", "MTEX", "MMDX", "MMID", "MWMO", "MWID", "MDDF", "MODF", "MFBO", "MH2O", "MTXF")):
            v = struct.unpack_from("<I", b, at["MHDR"][0] + 4 * i)[0]
            if v and b[at["MHDR"][0] + v:at["MHDR"][0] + v + 4][::-1].decode("latin1") != k:
                bad.append((p, k))
        mc = [struct.unpack_from("<2I", b, at["MCIN"][0] + i) for i in range(0, 4096, 16)]
        if any(b[o:o + 4] != b"KNCM" for o, _s in mc):
            bad.append((p, "MCIN"))
        ids = struct.unpack_from("<%dI" % (at["MWID"][1] // 4), b, at["MWID"][0]) if "MWID" in at else ()
        for k in range(at["MODF"][0], sum(at["MODF"]), 64) if "MODF" in at else ():
            o = at["MWMO"][0] + ids[struct.unpack_from("<I", b, k)[0]]
            nm = b[o:b.index(b"\0", o)].decode("latin1").replace("\\", "/")
            sized += struct.unpack_from("<H", b, k + 62)[0] not in (0, 1024)
            n["placements"] += 1
            if "_sz" in nm:
                n["of copies"] += 1
                n["names"] = max(n["names"], len(nm))
            if not os.path.exists(tree + "/" + nm):
                missing.add(nm)
        n["tiles"] += 1
    for p in glob.glob(tree + "/world/wmo/**/*_sz[0-9]*.wmo", recursive=True):
        n["files of copies"] += 1
    print(dict(n), "placements that still carry a size:", sized, "| buildings missing:", len(missing), sorted(missing)[:3], "| faults:", bad[:5])
    return not (sized or missing or bad)


if __name__ == "__main__":
    where = sys.argv[2].replace("\\", "/") if len(sys.argv) > 2 else TREE
    if sys.argv[1] == "make":
        make(where)
    sys.exit(0 if check(where) else 1)
