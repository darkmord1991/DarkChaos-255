#!/usr/bin/env python3
"""NPC looks whose hairstyle or hair colour our client lacks: shapes, textures and row snippets, staged only.

    python npc_hair_gaps.py make      models and textures -> K:/tmp/npc_faces/hair/stage, the models as they were -> undo
    python npc_hair_gaps.py rows      snippets -> K:/tmp/npc_faces/hair/csv (the tables in Custom/CSV DBC are only read)
    python npc_hair_gaps.py picture   heads without and with the new hair -> K:/tmp/npc_faces/hair/hair_before_after.png
    python npc_hair_gaps.py check     old parts of the models untouched, new ones sound, method proved, rows complete

14 looks use styles that came after our models (Ascension's, of Warlords' time) or a colour nobody else has. What each one
wears was read from retail's own tables (CreatureDisplayInfoOption -> ChrCustomizationElement -> ChrCustomizationGeoset,
12.0.7): style + 2 is the shape; tauren horns are 2401 + style there; blood elf man 16 "Short" and draenei woman 16
"Slicked" are shape 1, which our models have. The other seven shapes are taken out of retail's models of the local client.
Moving a shape: both models have the same bones under the same name hashes. Every vertex goes with its bones from retail's
rest pose to ours. That is nothing for most, a smaller size for gnome and tauren, and a bend for the blood elf's long braid,
which hangs down the back in retail's rest pose and lies over the shoulder in ours (same bone lengths).
New rows are NPC only (flags 8): neither character creation nor the barber offers them.
In the test client and in Custom/CSV DBC since 2026-12-23 21:54; make and rows refuse to run again, check knows it.
"""
import csv
import os
import struct
import sys
from collections import defaultdict

import numpy as np

import npc_skin_ears as E
import npc_skin_gaps as G

OUT = "K:/tmp/npc_faces/hair"
SRC = OUT + "/src/character/"
FIRST_SECTION, FIRST_GEOSET = 956203, 847
LOOKS = (38772, 46343, 46803, 50192, 501348, 501359, 501364, 501396, 501427, 501433, 501434, 501443, 501461, 501482)
# race, sex: [(retail's shape, our new shape)]
SHAPES = {
    (3, 0): [(18, 18)],
    (4, 1): [(14, 14), (15, 15)],
    (6, 0): [(2416, 17)],
    (6, 1): [(2418, 19)],
    (7, 0): [(13, 13)],
    (10, 1): [(21, 21)],
}
# race, sex, style, shape: rows for CharHairGeosets
STYLES = [(3, 0, 17, 18), (4, 1, 12, 14), (4, 1, 13, 15), (6, 0, 15, 17), (6, 1, 17, 19), (7, 0, 12, 13), (10, 0, 16, 1), (11, 1, 16, 1)]
# race, sex, style, colour, texture: rows for CharSections, base section 3
COLOURS = [
    (3, 0, 17, 5, "Dwarf\\Hair00_05"),
    (4, 1, 7, 13, "NightElf\\Hair00_13"),
    (4, 1, 12, 6, "NightElf\\Hair00_06"),
    (4, 1, 12, 12, "NightElf\\Hair00_10"),
    (4, 1, 13, 4, "NightElf\\Hair00_04"),
    (6, 0, 15, 6, "Tauren\\TaurenHorns_09"),
    (6, 1, 17, 7, "Tauren\\TaurenHorns_10"),
    (7, 0, 12, 1, "Gnome\\Hair00_01"),
    (7, 0, 12, 7, "Gnome\\Hair00_07"),
    (10, 0, 16, 1, "BloodElf\\Hair00_01"),
    (10, 1, 19, 0, "BloodElf\\Hair00_00"),
    (11, 1, 16, 0, "Draenei\\Hair00_00"),
]
# new in the client: our name, retail's file
TEXTURES = {
    "NightElf\\Hair00_13": "nightelf/female/nightelf_femalehair00_13.blp",
    "Tauren\\TaurenHorns_09": "tauren/taurenhorns_09.blp",
    "Tauren\\TaurenHorns_10": "tauren/taurenhorns_10.blp",
}
SECTION, BATCH, HAIR = 48, 24, 6


def title(race, sex):
    import legion_heads as H
    return G.folder(race, sex) + H.NAMES[race] + H.SEX[sex].capitalize()


def staged(path, where="stage"):
    return "%s/%s/%s" % (OUT, where, path.replace("\\", "/"))


class Model:
    """One model with its skin, everything as arrays."""

    def __init__(self, m2, skin, skel=None):
        import legion_heads as H
        self.mesh = H.A.Mesh(m2, skin)
        self.m2, self.skin = self.mesh.m2, skin
        at = lambda o: struct.unpack_from("<II", self.m2, o)
        self.v = self.mesh.v
        n, o = at(0x78)
        self.combos = np.frombuffer(self.m2, "<u2", n, o)
        self.verts, self.index = self.mesh.vertex_list, self.mesh.index
        n, o = struct.unpack_from("<II", skin, 20)
        self.local = np.frombuffer(skin, "u1", n * 4, o).reshape(-1, 4)
        n, o = self.mesh.sections
        self.sections = [skin[o + SECTION * i:o + SECTION * (i + 1)] for i in range(n)]
        n, o = self.mesh.batches
        self.batches = [skin[o + BATCH * i:o + BATCH * (i + 1)] for i in range(n)]
        self.most = struct.unpack_from("<I", skin, 44)[0]
        buf, (n, o) = (self.m2, at(0x2C)) if skel is None else bones_of(skel)
        self.bones = [struct.unpack_from("<iIhHI", buf, o + 88 * i) + (np.array(struct.unpack_from("<3f", buf, o + 88 * i + 76)),)
                      for i in range(n)]            # key, flags, parent, -, name hash, pivot

    def head(self, i):
        return struct.unpack_from("<10H", self.sections[i])

    def find(self, geoset):
        """the sections of a shape that wear the hair texture"""
        kinds = {}
        for b in self.batches:
            x = struct.unpack_from("<BbHHHhHHHHHHH", b)
            kinds.setdefault(x[3], self.mesh.types[self.mesh.lookup[x[9]]])
        return [i for i in range(len(self.sections)) if self.head(i)[0] == geoset and kinds.get(i) == HAIR]

    def part(self, i):
        """vertices, their bones in the whole skeleton (4 each) and the triangles counted from 0"""
        _g, level, first, count, start, length, _n, combo = self.head(i)[:8]
        own = np.arange(first, first + count)
        start |= level << 16
        tri = self.index[start:start + length].astype(int) - first
        return self.v[self.verts[own]].copy(), self.combos[combo + self.local[own].astype(int)].astype(int), tri


def bones_of(skel):
    at = 0
    while at + 8 <= len(skel):
        name, size = skel[at:at + 4], struct.unpack_from("<I", skel, at + 4)[0]
        if name == b"SKB1":
            body = skel[at + 8:at + 8 + size]
            return body, struct.unpack_from("<II", body, 0)
        at += 8 + size
    raise SystemExit("no bones in the skeleton file")


def ours(race, sex, arch, where=None):
    """our model of the client, or a staged one"""
    import legion_heads as H
    names = [title(race, sex) + n for n in (".m2", "00.skin")]
    if where:
        return Model(*[open(staged(n, where), "rb").read() for n in names])
    return Model(*[H.A.stage.read(arch, n) for n in names])


def retail(race, sex):
    import legion_heads as H
    name = "%s/%s/%s%s_hd" % (H.NAMES[race].lower(), H.SEX[sex], H.NAMES[race].lower(), H.SEX[sex])
    base = "%s/src/character/%s" % (H.HEADS, name)
    return Model(open(base + ".m2", "rb").read(), open(base + "00.skin", "rb").read(), open(SRC + name + ".skel", "rb").read())


def turn(a, b):
    """the smallest rotation that takes direction a to direction b"""
    a, b = a / np.linalg.norm(a), b / np.linalg.norm(b)
    c, k = float(a @ b), np.cross(a, b)
    x = np.array([[0, -k[2], k[1]], [k[2], 0, -k[0]], [-k[1], k[0], 0]])
    return np.eye(3) + x + x @ x / (1 + c)


class Move:
    """Retail's rest pose -> ours, per bone."""

    def __init__(self, them, us):
        self.them, self.us = them, us
        hashes = {b[4]: i for i, b in enumerate(us.bones)}
        self.to = {i: hashes[b[4]] for i, b in enumerate(them.bones) if b[4] in hashes}
        pairs = [(them.bones[i][5], us.bones[j][5]) for i, j in self.to.items()]
        size = np.array([(np.linalg.norm(a), np.linalg.norm(b)) for a, b in pairs])
        self.scale = float(np.median(size[:, 1] / np.maximum(size[:, 0], 1e-6)))
        if abs(self.scale - 1) < 1e-3:
            self.scale = 1.0
        self.turned = {}

    def off(self, i):
        return float(np.linalg.norm(self.them.bones[i][5] * self.scale - self.us.bones[self.to[i]][5]))

    def rotation(self, i, chain):
        """only a bone in a chain that lies elsewhere in our rest pose is turned; chain = the bones the shape uses"""
        if i in self.turned:
            return self.turned[i]
        up, r = self.them.bones[i][2], np.eye(3)
        if up in chain and up in self.to:
            r = self.rotation(up, chain)
        below = [k for k in chain if self.them.bones[k][2] == i and k in self.to and self.off(k) > 0.004]
        if len(below) == 1:
            k = below[0]
            a = r @ (self.them.bones[k][5] - self.them.bones[i][5])
            b = self.us.bones[self.to[k]][5] - self.us.bones[self.to[i]][5]
            r = turn(a, b) @ r
        elif self.off(i) <= 0.004:
            r = np.eye(3)
        self.turned[i] = r
        return r

    def part(self, section):
        """vertices in our pose with our bone numbers, triangles"""
        v, bone, tri = self.them.part(section)
        w = v["w"].astype(float)
        used = {int(b) for b in np.unique(bone[w > 0])}
        lost = used - set(self.to)
        assert not lost, "bones our model lacks: %s" % lost
        self.turned = {}
        p, n = v["p"].astype(float), v["n"].astype(float)
        new_p, new_n, mine = np.zeros_like(p), np.zeros_like(n), np.zeros_like(bone)
        for b in used:
            r = self.rotation(b, used)
            q = (p - self.them.bones[b][5]) @ r.T * self.scale + self.us.bones[self.to[b]][5]
            share = (np.where(bone == b, w, 0).sum(1) / w.sum(1))[:, None]
            new_p += q * share
            new_n += n @ r.T * share
            mine[(bone == b) & (w > 0)] = self.to[b]
        v["p"], v["n"] = new_p, new_n / np.maximum(np.linalg.norm(new_n, axis=1), 1e-9)[:, None]
        return v, mine, tri


def add(us, shapes):
    """our model with new sections at the end; shapes = [(geoset, vertices, our bones, triangles)]"""
    like = us.find(2)[0]
    batch = next(struct.unpack_from("<BbHHHhHHHHHHH", b) for b in us.batches if struct.unpack_from("<H", b, 4)[0] == like)
    verts, combos, listed, local, index = [us.v], [us.combos], [us.verts], [us.local], [us.index]
    sections, batches, most = list(us.sections), list(us.batches), us.most
    for geoset, v, bone, tri in shapes:
        first, at, start = sum(map(len, listed)), sum(map(len, verts)), sum(map(len, index))
        assert at + len(v) < 65536 and start < 65536, "the model is full"
        palette = sorted(set(bone[v["w"] > 0].tolist()))
        assert len(palette) <= 53 and max(palette) < 256
        lut = np.zeros(max(palette) + 1, int)
        lut[palette] = np.arange(len(palette))
        v = v.copy()
        v["b"] = np.where(v["w"] > 0, bone, 0)
        p = v["p"].astype(float)
        low, high = p.min(0), p.max(0)
        middle = (low + high) / 2
        many = int((v["w"] > 0).sum(1).max())
        sections.append(struct.pack("<10H7f", geoset, 0, first, len(v), start, len(tri), len(palette), sum(map(len, combos)), many, 0,
                                    *p.mean(0), *middle, np.linalg.norm(p - middle, axis=1).max()))
        number = len(sections) - 1
        batches.append(struct.pack("<BbHHHhHHHHHHH", *batch[:3], number, number, *batch[5:]))
        listed.append(np.arange(at, at + len(v), dtype="<u2"))
        local.append(np.where(v["w"] > 0, lut[np.minimum(v["b"], max(palette))], 0).astype("u1"))
        index.append((tri + first).astype("<u2"))
        combos.append(np.array(palette, "<u2"))
        verts.append(v)
        most = max(most, len(palette))
    m2 = bytearray(us.m2)
    for field, blocks in ((0x3C, verts), (0x78, combos)):
        m2 += b"\0" * (-len(m2) % 16)
        struct.pack_into("<II", m2, field, sum(map(len, blocks)), len(m2))
        m2 += b"".join(b.tobytes() for b in blocks)
    m2 += b"\0" * (-len(m2) % 16)
    skin, heads = bytearray(48), []
    for blocks, count in ((listed, sum(map(len, listed))), (index, sum(map(len, index))), (local, sum(map(len, local))),
                          (sections, len(sections)), (batches, len(batches))):
        skin += b"\0" * (-len(skin) % 16)
        heads += [count, len(skin)]
        skin += b"".join(b if isinstance(b, bytes) else b.tobytes() for b in blocks)
    struct.pack_into("<4s10II", skin, 0, b"SKIN", *heads, most)
    return bytes(m2), bytes(skin)


def make():
    import shutil
    import legion_heads as H
    arch = H.archives()
    for (race, sex), shapes in SHAPES.items():
        us, them, new = ours(race, sex, arch), retail(race, sex), []
        assert not [g for _a, g in shapes if g in {us.head(i)[0] for i in range(len(us.sections))}], "already in the client's model"
        move = Move(them, us)
        for theirs, geoset in shapes:
            for section in them.find(theirs):
                new.append((geoset,) + move.part(section))
        files = add(us, new)
        for name, data, old in zip((".m2", "00.skin"), files, (us.m2, us.skin)):
            for where, body in (("stage", data), ("undo", old)):
                path = staged(title(race, sex) + name, where)
                os.makedirs(os.path.dirname(path), exist_ok=True)
                with open(path, "wb") as fh:
                    fh.write(body)
        print("%-9s %-6s scale %.4f " % (H.NAMES[race], H.SEX[sex], move.scale) +
              ", ".join("shape %d: %d vertices, %d triangles, %d bones" % (g, len(v), len(t) // 3, len(set(b[v["w"] > 0].tolist())))
                        for g, v, b, t in new) + " | model %d -> %d, skin %d -> %d bytes" % (
                            len(us.m2), len(files[0]), len(us.skin), len(files[1])))
    for name, file in TEXTURES.items():
        path = staged("Character\\%s.blp" % name)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        shutil.copyfile(SRC + file, path)
        print("texture", name)


def new_rows():
    sections = [[str(FIRST_SECTION + i), str(r), str(s), "3", "Character\\%s.blp" % t, "", "", "8", str(style), str(colour)]
                for i, (r, s, style, colour, t) in enumerate(COLOURS)]
    geosets = [[str(FIRST_GEOSET + i), str(r), str(s), str(style), str(shape), "0"] for i, (r, s, style, shape) in enumerate(STYLES)]
    return sections, geosets


def rows():
    os.makedirs(OUT + "/csv", exist_ok=True)
    for table, new in zip(("CharSections", "CharHairGeosets"), new_rows()):
        have = G.table(table)
        assert not {r["ID"] for r in have} & {r[0] for r in new}, table + ": numbers taken"
        with open("%s/csv/%s_new.csv" % (OUT, table), "w", encoding="utf-8", newline="") as fh:
            w = csv.writer(fh, quoting=csv.QUOTE_ALL, lineterminator="\n")
            w.writerow(list(have[0]))
            w.writerows(new)
        print(table, len(new), "rows from", new[0][0])


def styles(extra):
    """(race, sex, style) -> shape and (race, sex, style, colour) -> texture, with or without the new rows"""
    shape = {(int(r["RaceID"]), int(r["SexID"]), int(r["VariationID"])): int(r["GeosetID"]) for r in G.table("CharHairGeosets")}
    paint = {(int(r["RaceID"]), int(r["SexID"]), int(r["VariationIndex"]), int(r["ColorIndex"])): r["TextureName_1"]
             for r in G.table("CharSections") if r["BaseSection"] == "3"}
    if extra:
        shape.update({x[:3]: x[3] for x in STYLES})
        paint.update({x[:4]: "Character\\%s.blp" % x[4] for x in COLOURS})
    return shape, paint


def proof(them, us, race):
    """the same move on every shape both models have: how far from our own vertices it lands"""
    move, off = Move(them, us), []
    have = {us.head(i)[0] for i in range(len(us.sections))}
    for g in range(2, 23):
        theirs = them.find(2399 + g if race == 6 else g)
        mine = us.find(g)
        if g not in have or not theirs or not mine:
            continue
        a = np.concatenate([move.part(i)[0]["p"] for i in theirs]).astype(float)
        b = np.concatenate([us.part(i)[0]["p"] for i in mine]).astype(float)
        off.append(float(np.median(np.sqrt(((b[:, None] - a[None]) ** 2).sum(2)).min(1))))
    return off


def check():
    import legion_heads as H
    arch, bad = H.archives(), 0

    def wrong(ok, text):
        nonlocal bad
        if not ok:
            bad += 1
            print("   PROBLEM", text)
    now = {}
    for (race, sex), shapes in SHAPES.items():
        old, new, client = ours(race, sex, arch, "undo"), ours(race, sex, arch, "stage"), ours(race, sex, arch)
        now[race, sex] = new
        where = "client has the old one" if client.skin == old.skin and client.m2 == old.m2 else (
            "client has the new one" if client.skin == new.skin and client.m2 == new.m2 else None)
        wrong(where, "the client's model is neither the old nor the new one")
        n = len(old.sections)
        wrong(new.sections[:n] == old.sections and new.batches[:len(old.batches)] == old.batches, "old sections or batches changed")
        for name in ("v", "combos", "verts", "local", "index"):
            a, b = getattr(old, name), getattr(new, name)
            wrong(a.tobytes() == b[:len(a)].tobytes(), "old %s changed" % name)
        body = bytearray(new.m2[:len(old.m2)])
        for f in (0x3C, 0x78):
            body[f:f + 8] = old.m2[f:f + 8]
        wrong(bytes(body) == old.m2, "something else in the model changed")
        wrong([new.head(i)[0] for i in range(n, len(new.sections))] == [g for _a, g in shapes], "other shapes than planned")
        them = retail(race, sex)
        text = []
        for i in range(n, len(new.sections)):
            v, bone, tri = new.part(i)
            head = new.head(i)
            wrong(tri.min() == 0 and tri.max() == len(v) - 1 and len(tri) % 3 == 0, "triangles out of range")
            wrong(bool((v["w"].astype(int).sum(1) == 255).all()), "weights do not add up")
            wrong(bool((v["b"][v["w"] > 0] == bone[v["w"] > 0]).all()), "bones of vertex and skin differ")
            wrong(new.local[head[2]:head[2] + head[3]].max() < head[6] <= new.most, "bone palette")
            wrong(new.find(head[0]) == [i], "no hair texture")
            p, top = v["p"], next(b[5] for b in new.bones if b[0] == 6)
            text.append("shape %d, up to %.2f from the head bone" % (head[0], np.linalg.norm(p - top, axis=1).max()))
        off = proof(them, old, race)
        wrong(len(off) >= 5 and np.median(off) < 0.004, "the method misses our own shapes: %s" % np.round(off, 4))
        print("%-9s %-6s %s; %s; method on %d shared shapes: %.4f off (worst %.4f)" % (
            H.NAMES[race], H.SEX[sex], where, "; ".join(text), len(off), np.median(off), max(off)))
    (shape, paint), (shape0, paint0) = styles(True), styles(False)
    used, done = E.looks(), 0
    at = {d: (k, e) for k, v in used.items() for e, shown in v for d in shown}
    for d in LOOKS:
        (race, sex, _c), e = at[d]
        k = (race, sex, int(e["HairStyleID"]))
        colour = k + (int(e["HairColorID"]),)
        wrong(k in shape and colour in paint, "display %d still without hair" % d)
        if (race, sex) not in now:
            now[race, sex] = ours(race, sex, arch)
        m = now[race, sex]
        wrong(shape[k] in {m.head(i)[0] for i in range(len(m.sections))}, "display %d: the model lacks shape %d" % (d, shape[k]))
        t = paint[colour]
        try:
            there = bool(H.A.stage.read(arch, t))
        except SystemExit:
            there = os.path.exists(staged(t))
        wrong(there, "display %d: no texture %s" % (d, t))
        done += 1
    todo = [r for r in COLOURS if r[:4] not in paint0], [r for r in STYLES if r[:3] not in shape0]
    left = [e["ID"] for (race, sex, _c), v in used.items() if race in H.NAMES for e, _s in v
            if (race, sex, int(e["HairStyleID"])) not in shape or (race, sex, int(e["HairStyleID"]), int(e["HairColorID"])) not in paint]
    print("looks", done, "| rows still to write: CharSections %d, CharHairGeosets %d" % tuple(map(len, todo)),
          "| looks of our ten races without hair afterwards:", left)
    wrong(not left, "looks left")
    print("problems:", bad)
    return bad


def draw(m, skin, extra, hair, geoset, size, zoom, yaw):
    """The standing model's head from the front side: skin, second texture and the hair on it."""
    from PIL import Image
    a, w = np.radians(yaw), size * 2
    v = m.v
    p = v["p"].astype(float)
    x, deep, z = p[:, 0] * np.sin(a) - p[:, 1] * np.cos(a), p[:, 0] * np.cos(a) + p[:, 1] * np.sin(a), p[:, 2]
    top = next(b[5] for b in m.bones if b[0] == 6)
    cx, cz = top[0] * np.sin(a) - top[1] * np.cos(a), top[2] + zoom * 0.12
    sx, sy = (x - cx) / zoom * w / 2 + w / 2, w / 2 - (z - cz) / zoom * w / 2
    picture, depth = np.full((w, w, 3), 45.0), np.full((w, w), -1e9)
    shown = {0, geoset, 101, 201, 301, 401, 501, 702, 1301, 1501}
    kinds = {}
    for b in m.batches:
        t = struct.unpack_from("<BbHHHhHHHHHHH", b)
        kinds.setdefault(t[3], m.mesh.types[m.mesh.lookup[t[9]]])
    paint = {1: skin, 8: extra, HAIR: hair}
    for i in range(len(m.sections)):
        g, level, first, _c, start, length = m.head(i)[:6]
        im = paint.get(kinds.get(i))
        if g not in shown or im is None:
            continue
        px = np.asarray(im.convert("RGBA")).astype(float)
        for t in m.verts[m.index[(start | level << 16):(start | level << 16) + length]].reshape(-1, 3):
            q = np.stack([sx[t], sy[t]], 1)
            lo, hi = np.floor(q.min(0)).astype(int), np.ceil(q.max(0)).astype(int) + 1
            lo, hi = np.maximum(lo, 0), np.minimum(hi, w)
            if (hi <= lo).any():
                continue
            d = (q[1, 0] - q[0, 0]) * (q[2, 1] - q[0, 1]) - (q[2, 0] - q[0, 0]) * (q[1, 1] - q[0, 1])
            if abs(d) < 1e-9:
                continue
            gx, gy = np.meshgrid(np.arange(lo[0], hi[0]) + 0.5, np.arange(lo[1], hi[1]) + 0.5)
            b1 = ((gx - q[0, 0]) * (q[2, 1] - q[0, 1]) - (q[2, 0] - q[0, 0]) * (gy - q[0, 1])) / d
            b2 = ((q[1, 0] - q[0, 0]) * (gy - q[0, 1]) - (gx - q[0, 0]) * (q[1, 1] - q[0, 1])) / d
            b0 = 1 - b1 - b2
            f = b0 * deep[t[0]] + b1 * deep[t[1]] + b2 * deep[t[2]]
            uv = v["uv"][t].astype(float)
            u = (b0 * uv[0, 0] + b1 * uv[1, 0] + b2 * uv[2, 0]) % 1
            s = (b0 * uv[0, 1] + b1 * uv[1, 1] + b2 * uv[2, 1]) % 1
            c = px[(s * px.shape[0]).astype(int) % px.shape[0], (u * px.shape[1]).astype(int) % px.shape[1]]
            view = depth[lo[1]:hi[1], lo[0]:hi[0]]
            ok = (b0 >= 0) & (b1 >= 0) & (b2 >= 0) & (f > view) & (c[..., 3] > 127)
            normal = np.cross(p[t[1]] - p[t[0]], p[t[2]] - p[t[0]])
            light = 0.6 + 0.4 * abs(normal @ np.array([np.cos(a), np.sin(a), 0.5])) / max(np.linalg.norm(normal) * 1.118, 1e-9)
            picture[lo[1]:hi[1], lo[0]:hi[0]][ok] = c[ok][:, :3] * light
            view[ok] = f[ok]
    return Image.fromarray(np.clip(picture, 0, 255).astype("u1")).resize((size, size), Image.Resampling.BOX)


def look_twice(look):
    """one look as the client shows it today (the style it falls back to) and with its own hair, two views each"""
    import legion_heads as H
    import npc_faces as N
    arch, w = H.archives(), 198
    race, sex, colour, e = next((k + (e,)) for k, v in E.looks().items() for e, shown in v if look in shown)
    (shape, paint), (shape0, paint0) = styles(True), styles(False)
    style, tint = int(e["HairStyleID"]), int(e["HairColorID"])
    skin = H.A.decode_rgba(N.STAGE + "/" + e["BakeName"].strip().lower())
    extra = E.second(race, sex, colour, None, E.skins(), arch)
    old = [s for (r, g, s, c) in sorted(paint0) if (r, g, c) == (race, sex, tint)]
    fall = old[style % len(old)] if old else None
    before = shape0.get((race, sex, fall), 1), paint0.get((race, sex, fall, tint))
    after = shape[race, sex, style], paint[race, sex, style, tint]
    zoom = {6: 0.95 if sex == 0 else 0.6, 7: 0.42, 3: 0.4, 11: 0.4}.get(race, 0.36)
    views = []
    for k, (g, t) in enumerate((before, after)):
        m, hair = ours(race, sex, arch, "stage" if k and (race, sex) in SHAPES else None), None
        if t:
            hair = H.A.decode_rgba(staged(t)) if os.path.exists(staged(t)) else H.client_image(arch, t)
        views += [draw(m, skin, extra, hair, g, w, zoom, yaw) for yaw in (25, 115)]
    return "%d %s %s, style %d colour %d: today shape %d | its own: shape %d" % (
        look, H.NAMES[race], H.SEX[sex], style, tint, before[0], after[0]), views


def picture():
    from multiprocessing import Pool
    from PIL import Image, ImageDraw
    w, wide = 200, 2
    im = Image.new("RGB", (w * 4 * wide, -(-len(LOOKS) // wide) * (w + 14)))
    d = ImageDraw.Draw(im)
    with Pool(8) as pool:
        for n, (text, views) in enumerate(pool.imap(look_twice, LOOKS)):
            x, y = n % wide * 4 * w, n // wide * (w + 14)
            for k, v in enumerate(views):
                im.paste(v, (x + k * w, y + 14))
            d.text((x + 3, y + 1), text, fill="yellow")
    im.save(OUT + "/hair_before_after.png")
    print(OUT + "/hair_before_after.png", im.size)


if __name__ == "__main__":
    step = {"make": make, "rows": rows, "picture": picture, "check": check}.get(sys.argv[1] if sys.argv[1:] else "")
    if not step:
        sys.exit(__doc__)
    sys.exit(1 if step() else 0)
