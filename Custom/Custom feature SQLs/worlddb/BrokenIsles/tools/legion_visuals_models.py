#!/usr/bin/env python3
"""Broken Isles spell visuals: checks the baked models and builds the folder with the files a client would get. Deploys nothing.

    .venv/Scripts/python.exe -B -X utf8 legion_visuals_models.py </dev/null       after legion_visuals_bake.sh

Reads visuals/work/want_models.txt, visuals/bake and the file list of the test client (looks/client_inv.csv).
Writes visuals/client/ (models, skins, animations, textures of at most 512 pixels that the client lacks), visuals/layer_rows.tsv (rows these
models need in the native client's wxl-particle-layers.tsv), visuals/work/models.json and visuals/work/model_findings.json. Model rules: Tools/DarkChaosChecks (m2, m2deep) and the traps of the memory notes (sequence hash that
never ends, first array over the combiner slot 0x130, texture slots nobody fills, emitters with three textures).
An animation whose file the local client does not hold shows the standing pose (7xp_moustache: it only sits on a face).
A mesh that wants the skin of an item or a creature (texture type 2, 11 ...) would be a white shell on an effect: it goes out of the skin file.
"""
import collections
import json
import os
import shutil
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from legion_common import STAGE  # noqa: E402
sys.path.insert(0, "K:/Dark-Chaos/darkclient335/Tools/DarkChaosChecks")
sys.path.insert(0, "K:/Dark-Chaos/darkclient335/Tools/DarkChaosParticleLayers")
sys.path.insert(0, "K:/Dark-Chaos/retroport_tools")
from dcchecks import m2, m2deep  # noqa: E402
import dc_m2_sequence_hash_fix as hashfix  # noqa: E402
import make_particle_layers as layers  # noqa: E402
from dc_m2_sequence_bounds_repair import check_tree  # noqa: E402

V = STAGE + "/visuals/"
BAKED, RAW, SHIP = V + "bake/baked/", V + "bake/modern/", V + "client/"
LOOKS = STAGE + "/looks/models/baked/"
LAYERS = "K:/Dark-Chaos/DarkChaos-255-Master/Custom/Client patches needed/_native/wxl-particle-layers.tsv"
DOWNSCALE = "K:/Dark-Chaos/wow.export-main/tools/blp-downscale.js"
# (offset of count and pointer in the header, size of an element)
ARRAYS = ((0x14, 4), (0x1C, 64), (0x24, 2), (0x2C, 88), (0x34, 2), (0x3C, 48), (0x48, 40), (0x50, 16), (0x58, 20), (0x60, 60), (0x68, 2),
          (0x70, 4), (0x78, 2), (0x80, 2), (0x88, 2), (0x90, 2), (0x98, 2), (0xF0, 40), (0xF8, 2), (0x100, 36), (0x108, 156), (0x110, 116),
          (0x118, 2), (0x120, 176), (0x128, 476))

bad, count, info = [], collections.Counter(), {}
ship, in_client, unfilled, still = set(), set(), {}, {}
CLIENT = {line.split(";")[1].lower().replace("\\", "/") for line in open(STAGE + "/looks/client_inv.csv", encoding="utf-8")
          if ";" in line}
layer_table = {line.split("\t")[0].replace("\\", "/") for line in open(LAYERS, encoding="latin-1")}


FILES = {}                                      # file id -> path, for the texture names of retail files


def fail(model, *what):
    bad.append([model] + [str(w) for w in what])


def text(d, n, o):
    return d[o:o + n].split(b"\0")[0].decode("latin1").lower().replace("\\", "/")


def check(name):
    d = open(BAKED + name, "rb").read()
    if d[:4] != b"MD20" or struct.unpack_from("<I", d, 4)[0] & 0xFFFF != 264:
        return fail(name, "not a 3.3.5 model")
    u2 = lambda o: struct.unpack_from("<II", d, o)                                                        # noqa: E731
    ship.add(name)
    for kind, what in m2.Model(name.replace("/", "\\"), d, staged_refs=True).problems:
        fail(name, kind, what)
    views, skins = struct.unpack_from("<I", d, 0x44)[0], {}
    for v in m2.loaded_views(views):
        p = name[:-3] + "%02d.skin" % v
        if not os.path.exists(BAKED + p):
            fail(name, "skin missing", p)
            continue
        skins[v] = open(BAKED + p, "rb").read()
        ship.add(p)
        for kind, what in m2.skin_problems(d, skins[v]):
            fail(name, kind, what)
    if struct.unpack_from("<I", d, 4)[0] == 264:
        for kind, what in m2deep.problems(d, skins):
            fail(name, "deep: " + str(kind), what)
    ns, os_ = u2(0x1C)
    seqs = [struct.unpack_from("<HHIfI", d, os_ + 64 * i) for i in range(ns)]
    if not ns:
        fail(name, "no sequence")
    for k, s in enumerate(seqs):
        if not s[4] & 0x60:                     # its keys are in a file of its own
            p = name[:-3] + "%04d-%02d.anim" % s[:2]
            if os.path.exists(BAKED + p):
                ship.add(p)
            elif k and seqs[0][4] & 0x60 == 0x20:
                still.setdefault(name, []).append(k)
            else:
                fail(name, "animation file missing", p)
    nh, oh = u2(0x24)
    if nh:
        table, ids = struct.unpack_from("<%dH" % nh, d, oh), [s[0] for s in seqs]
        loops = [i for i in range(1024) if hashfix.probe(table, nh, i, ids) == "loop"]
        if loops:
            fail(name, "sequence hash that never ends", len(loops))
        if any(hashfix.probe(table, nh, i, ids) != "found" for i in set(ids)):
            fail(name, "sequence not in the hash")
    for off, size in ARRAYS:
        n, o = u2(off)
        if n and o < 0x138 and o + n * size > 0x130:
            fail(name, "array over the combiner slot", hex(off))
        if n and o + n * size > len(d):
            fail(name, "array past the end", hex(off))
    nt, ot = u2(0x50)
    nl, ol = u2(0x80)
    lookup = struct.unpack_from("<%dH" % nl, d, ol)
    used = set(lookup)
    slots = []
    for i in range(nt):
        kind, _f, n, o = struct.unpack_from("<IIII", d, ot + 16 * i)
        t = text(d, n, o) if n > 1 else ""
        slots.append([kind, t])
        if kind or not t:
            if i in used:
                unfilled.setdefault(name, set()).update(n for n, x in enumerate(lookup) if x == i)
        elif len(t) > 126:
            fail(name, "texture path too long", t)
        elif t in CLIENT:
            in_client.add(t)
        elif os.path.exists(BAKED + t):
            ship.add(t)
        else:
            fail(name, "texture nowhere", t)
    ne, _oe = u2(0x128)
    rows, facts = [], layers.baked_facts(d)
    if facts:                                   # emitters that draw three textures at once; the 3.3.5 record keeps the first
        rows, why = layers.match(facts, layers.retail_facts(open(RAW + name, "rb").read()), FILES)
        if rows is None:
            fail(name, "three-texture emitters without layer rows", why)
    info[name] = {"bytes": len(d), "sequences": len(seqs), "vertices": struct.unpack_from("<I", d, 0x3C)[0], "emitters": ne,
                  "ribbons": struct.unpack_from("<I", d, 0x120)[0], "textures": slots, "layer_rows": rows or [],
                  "in_layer_table": name in layer_table}
    if not (ne or info[name]["ribbons"] or info[name]["vertices"]):
        fail(name, "nothing to draw")


def drop_meshes(path, places):
    """takes the batches out of a skin file whose textures sit at these places of the model's lookup table"""
    d = bytearray(open(path, "rb").read())
    n, o = struct.unpack_from("<II", d, 0x24)
    keep = []
    for i in range(n):
        b = bytes(d[o + 24 * i:o + 24 * i + 24])
        layers_, first = struct.unpack_from("<HH", b, 14)
        if not places & set(range(first, first + max(1, layers_))):
            keep.append(b)
    if len(keep) == n:
        return 0
    d[o:o + 24 * len(keep)] = b"".join(keep)
    struct.pack_into("<I", d, 0x24, len(keep))
    open(path, "wb").write(d)
    return n - len(keep)


def build():
    if os.path.isdir(SHIP):
        shutil.rmtree(SHIP)
    for p in sorted(ship):
        os.makedirs(os.path.dirname(SHIP + p), exist_ok=True)
        shutil.copyfile(BAKED + p, SHIP + p)
    for name in sorted(p for p in ship if p.endswith(".m2")):      # the client draws skin 00 alone when there are up to three: say so in the model
        d = bytearray(open(SHIP + name, "rb").read())
        if 1 < struct.unpack_from("<I", d, 0x44)[0] < 4 and name[:-3] + "01.skin" not in ship:
            struct.pack_into("<I", d, 0x44, 1)
            open(SHIP + name, "wb").write(d)
            count["models with one skin of several"] += 1
    print("models that name more skins than the client draws, set to one:", count["models with one skin of several"])
    for name, lost in still.items():
        d = bytearray(open(SHIP + name, "rb").read())
        o = struct.unpack_from("<I", d, 0x20)[0]
        for k in lost:                          # another name for sequence 0
            struct.pack_into("<I", d, o + 64 * k + 4, struct.unpack_from("<I", d, o + 4)[0])
            struct.pack_into("<I", d, o + 64 * k + 12, struct.unpack_from("<I", d, o + 64 * k + 12)[0] | 0x40)
            struct.pack_into("<H", d, o + 64 * k + 62, 0)
        open(SHIP + name, "wb").write(d)
        print("animations without a file, the standing pose instead:", name, len(lost))
    for name, places in unfilled.items():
        skins = [p for p in ship if p.startswith(name[:-3]) and p.endswith(".skin")]
        print("meshes with a texture nobody fills taken out:", name, sum(drop_meshes(SHIP + p, places) for p in skins))
    r = subprocess.run(["node", DOWNSCALE, SHIP, "--max", "512"], capture_output=True, text=True, stdin=subprocess.DEVNULL)
    print("textures cut to 512:", (r.stdout.strip().splitlines() or ["-"])[-1], r.stderr[-200:])
    size = collections.Counter()
    for p in ship:
        kind = p.rsplit(".", 1)[-1]
        size[kind] += os.path.getsize(SHIP + p)
        if kind != "blp":
            continue
        d = open(SHIP + p, "rb").read()
        if d[:4] != b"BLP2":
            fail(p, "not a BLP2")
            continue
        w, h = struct.unpack_from("<II", d, 12)
        off, length = struct.unpack_from("<16I", d, 20), struct.unpack_from("<16I", d, 84)
        if max(w, h) > 512 or w & (w - 1) or h & (h - 1):
            fail(p, "texture size", w, h)
        if any(o + n > len(d) for o, n in zip(off, length)):
            fail(p, "mip past the end")
    return size


def main():
    names = [x.strip() for x in open(V + "work/want_models.txt", encoding="utf-8") if x.strip()]
    FILES.update(layers.load_listfile("K:/Dark-Chaos/wow.export-main")[1])
    for n in names:
        if os.path.exists(BAKED + n):
            check(n)
        else:
            fail(n, "not baked")
    size = build()
    for x in check_tree(SHIP, True):            # an animation with bounds of zero: repaired in place
        print("bounds:", *x)
    shared = sorted(p for p in ship if os.path.exists(LOOKS + p))
    rows = {n: x["layer_rows"] for n, x in info.items() if x["layer_rows"]}
    with open(V + "layer_rows.tsv", "w", encoding="utf-8", newline="\n") as fh:
        for n in sorted(rows):
            if n not in layer_table:
                for r in rows[n]:
                    fh.write("\t".join([n.replace("/", "\\")] + [layers.number(v) for v in r]) + "\n")
    json.dump({"models": info, "ship": sorted(ship), "textures_in_client": sorted(in_client), "also_in_looks": shared}, open(V + "work/models.json", "w"), indent=0)
    json.dump(bad, open(V + "work/model_findings.json", "w"), indent=0)
    kinds = collections.Counter(p.rsplit(".", 1)[-1] for p in ship)
    print("models named %d, baked %d" % (len(names), len(info)))
    print("files to ship:", ", ".join("%s %d (%.1f MB)" % (k, n, size[k] / 1e6) for k, n in kinds.most_common()))
    print("textures the client has:", len(in_client), "| files the looks step ships too:", len(shared))
    print("models with three-texture emitters: %d (%d rows for the layer table), in the table already: %d" %
          (len(rows), sum(map(len, rows.values())), sum(n in layer_table for n in rows)))
    print("findings:", len(bad))
    for k, n in collections.Counter(b[1] for b in bad).most_common():
        print("  %4d %s: %s" % (n, k, [b[0].rsplit("/", 1)[-1] + (" " + b[2] if len(b) > 2 else "") for b in bad if b[1] == k][:6]))


if __name__ == "__main__":
    main()
