#!/usr/bin/env python3
"""Broken Isles looks: character models our client lacks, under names of their own, and what every look on them wears.

    python legion_char_models.py make      after bake_chars.sh and bake_looks.sh -> looks/models/baked/character/..., looks/chars/chars.json
    python legion_char_models.py check     the made models are sound and every look finds its parts

vrykul (race 16, men): retail's new model as downported, beside the old one. The baked skins of Legion fit only the new one.
nightborne (race 27): none of our models fits (own head, own skin layout). Their skeleton is retail's night elf skeleton, and our
    night elf has the same bones under the same name hashes. So the model is our night elf with its animations and all its mesh
    taken out and retail's nightborne mesh put in (npc_hair_gaps.Move: every vertex goes with its bones into our rest pose).
    The table has no race for them: the look is written as a night elf (race 4) on this model.
highmountain (tauren with antlers): our tauren has no such hairstyles. Players' models stay as they are, so these looks get a model
    of their own: our tauren without its horns, retail's antlers on it (npc_hair_gaps). Each pair takes the number of a style we
    have, and its one picture is written into the model, so no table needs a new style.

3.3.5 shows geosets 0 to 2000 only when a table asks for them, and everything above 2000 always. So the feet (2001 bare, 2002 in
boots) go to the boot geosets 501 and 502 to 505, torso, face and eyes to geoset 0, and the rest above 2000 stays out.
Hair, brows, earrings and jewels of a nightborne are one set per look: retail's own tables say what each one wears
(CreatureDisplayInfoOption -> ChrCustomizationElement -> ChrCustomizationGeoset). Every set gets the number of a night elf
hairstyle, with its hair colour written into the model, so one number in the look's row brings all of it.
"""
import csv
import glob
import json
import os
import shutil
import struct
import sys
from collections import defaultdict

import numpy as np

import legion_heads as H
import npc_hair_gaps as N
from legion_common import STAGE

CHARS = STAGE + "/looks/chars"
SRC, BAKED = CHARS + "/src/character", CHARS + "/baked/character"
OUT = STAGE + "/looks/models/baked/character"
DB = "K:/tmp/npc_faces/hair/dl"         # tables of the local 12.0.7 client, read there by the hair tool
CSV_DIR = os.path.abspath(os.path.join(H.HERE, "..", "..", "..", "..", "CSV DBC"))
SEX = H.SEX
FEET = {2001: (501,), 2002: (502, 503, 504, 505)}
BODY = {0, 401, 402, 403, 404, 501, 502, 503, 504, 505, 702, 802, 803, 902, 903, 1002, 1102, 1104, 1202, 1301, 1302, 1502, 1503, 1504,
        1505, 1506, 1801, 1802}
ALWAYS = {2201: (0,), 3202: (0,), 3301: (0,)}
EYES = "eyes00_00_3692625.blp"
# sex: {style we lack: (retail's shape, its picture; None: the picture of the look's colour)}
ANTLERS = {0: {13: (2414, "taurenhorns_07.blp"), 14: (2415, "taurenhorns_08.blp")},
           1: {12: (2413, None), 13: (2414, None), 14: (2415, None), 15: (2416, "taurenhorns_10.blp"), 16: (2417, "taurenhorns_10.blp")}}
JEWEL = ("male\\nightborne_eararmor.blp", "female\\nightbornehairjewelry.blp")
SECTION, BATCH, SHADOW = N.SECTION, N.BATCH, 12


def table(path):
    with open(path, encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


def ours(name):
    return table("%s/%s.csv" % (CSV_DIR, name))


def looks():
    """the character looks of every inventory: extra -> (race, sex)"""
    out = {}
    for path in sorted(glob.glob(STAGE + "/looks/out/p2_looks_[0-9]*.json")):
        with open(path, encoding="utf-8") as fh:
            for v in json.load(fh)["creature_displays"].values():
                if v["verdict"] == "character":
                    out[v["extra"]] = v["race"], v["sex"]
    return out


def worn(extras):
    """extra -> (geosets it wears, hair colour)"""
    colour = {int(r["ID"]): int(r["HairColorID"]) for r in table(STAGE + "/looks/db2/CreatureDisplayInfoExtra.csv") if int(r["ID"]) in extras}
    picks = defaultdict(set)
    for r in table(DB + "/CreatureDisplayInfoOption.csv"):
        e = int(r["CreatureDisplayInfoExtraID"])
        if e in extras:
            picks[e].add(r["ChrCustomizationChoiceID"])
    lost = extras - set(picks)
    if lost:
        raise SystemExit("no choices for the looks %s" % sorted(lost))
    parts = defaultdict(list)
    for r in table(DB + "/ChrCustomizationElement.csv"):
        if r["ChrCustomizationGeosetID"] != "0":
            parts[r["ChrCustomizationChoiceID"]].append((r["RelatedChrCustomizationChoiceID"], r["ChrCustomizationGeosetID"]))
    geo = {r["ID"]: int(r["GeosetType"]) * 100 + int(r["GeosetID"]) for r in table(DB + "/ChrCustomizationGeoset.csv")}
    return {e: (sorted({geo[g] for c in mine for need, g in parts[c] if need == "0" or need in mine}), colour[e])
            for e, mine in picks.items()}


def styles(sex, race="4"):
    """hairstyles (of the night elves) with a geoset number of their own: [(style, shape, a colour that exists)]"""
    paint = defaultdict(list)
    for r in ours("CharSections"):
        if (r["RaceID"], r["SexID"], r["BaseSection"]) == (race, str(sex), "3"):
            paint[int(r["VariationIndex"])].append(int(r["ColorIndex"]))
    out, seen = [], {0, 1}
    for r in sorted((r for r in ours("CharHairGeosets") if (r["RaceID"], r["SexID"]) == (race, str(sex))), key=lambda r: int(r["VariationID"])):
        style, shape = int(r["VariationID"]), int(r["GeosetID"])
        if shape not in seen and paint[style]:
            seen.add(shape)
            out.append((style, shape, min(paint[style])))
    return out


def pack(blocks):
    """(count, bytes) blocks behind a skin's head -> the head's numbers and the body"""
    skin, heads = bytearray(48), []
    for count, body in blocks:
        skin += b"\0" * (-len(skin) % 16)
        heads += [count, len(skin)]
        skin += body
    return skin, heads


def nightborne(sex, arch, wear):
    """our night elf with the mesh of the nightborne; wear = {shape: (geosets, hair colour)}"""
    name = "nightborne/%s/nightborne%s" % (SEX[sex], SEX[sex])
    elf = "nightelf/%s/nightelf%s_hd.skel" % (SEX[sex], SEX[sex])

    def read(path):
        with open("%s/%s" % (SRC, path), "rb") as fh:
            return fh.read()
    us, them = N.ours(4, sex, arch), N.Model(read(name + ".m2"), read(name + "00.skin"), read(elf))
    move = N.Move(them, us)
    worn_bones = {int(k) for s in range(len(them.sections)) for v, bone, _t in [them.part(s)] for k in np.unique(bone[v["w"] > 0])}
    for i, b in enumerate(them.bones):      # our night elf woman has the names of her two feet mixed up: a bone at the same place counts, not its name
        if i in move.to and i in worn_bones and move.off(i) > .05:
            same = [j for j, u in enumerate(us.bones) if u[2] == move.to.get(b[2], -1) and np.linalg.norm(b[5] * move.scale - u[5]) < .005]
            if len(same) == 1:
                print("%s: bone %d goes to %d, not to %d of the same name" % (name, i, same[0], move.to[i]))
                move.to[i] = same[0]
    combos = them.combos.copy()             # a bone we lack (the eyes of the women): its nearest parent that we have
    for b in range(len(them.bones)):
        up = b
        while up not in move.to and up >= 0:
            up = them.bones[up][2]
        combos[them.combos == b] = max(up, 0)
    them.combos = combos
    kinds = {}
    for b in them.batches:
        x = struct.unpack_from("<BbHHHhHHHHHHH", b)
        kinds.setdefault(x[3], them.mesh.types[them.mesh.lookup[x[9]]])

    # textures: ours stay at their numbers, the painted ones come behind them
    n, o = struct.unpack_from("<II", us.m2, 0x50)
    textures = [us.m2[o + 16 * i:o + 16 * i + 16] for i in range(n)]
    m2 = bytearray(us.m2)
    number = {us.mesh.types[i]: i for i in reversed(range(n))}
    files = {}

    def painted(path):
        if path not in files:
            files[path] = len(textures)
            nonlocal m2
            text = path.encode() + b"\0"
            m2 += b"\0" * (-len(m2) % 16)
            textures.append(struct.pack("<4I", 0, 3, len(text), len(m2)))
            m2 += text
        return files[path]
    n, o = struct.unpack_from("<II", us.m2, 0x80)
    lookup = list(struct.unpack_from("<%dH" % n, us.m2, o))

    def combo(texture):
        if texture not in lookup:
            lookup.append(texture)
        return lookup.index(texture)

    def like(shape, kind):
        """one of our own batches of this kind: its shader, material and lookups fit the client"""
        for b in us.batches:
            x = struct.unpack_from("<BbHHHhHHHHHHH", b)
            if us.head(x[3])[0] == shape and us.mesh.types[us.mesh.lookup[x[9]]] == kind:
                return x
        raise SystemExit("our night elf has no batch %d of kind %d" % (shape, kind))
    skin, hair, cape = like(0, 1), like(2, 6), like(1502, 2)
    folder = "Character\\Nightborne\\"

    todo = []                               # (their section, our geoset, batch it copies, texture)
    for i in range(len(them.sections)):
        g, kind = them.head(i)[0], kinds.get(i)
        for to in ((g,) if g in BODY else FEET.get(g, ()) or ALWAYS.get(g, ())):
            if kind in (1, 19):
                todo.append((i, to, skin, number[1] if kind == 1 else painted(folder + EYES)))
            elif kind == 2:
                todo.append((i, to, cape, number[2]))
    for shape, (geosets, colour) in sorted(wear.items()):
        for i in range(len(them.sections)):
            if them.head(i)[0] in geosets and them.head(i)[0] not in (0, 3202) and kinds.get(i) in (6, 20):
                tint = folder + ("nightbornehair00_%02d.blp" % colour if kinds[i] == 6 else JEWEL[sex])
                todo.append((i, shape, hair, painted(tint)))

    verts, listed, local, index, palettes, sections, batches, made, most = [], [], [], [], [], [], [], {}, 0
    for i, geoset, batch, texture in todo:
        if i not in made:
            v, bone, tri = move.part(i)
            first, start = sum(map(len, listed)), sum(map(len, index))
            assert first + len(v) < 65536 and start < 65536 * 2, "the model is full"
            palette = sorted(set(bone[v["w"] > 0].tolist()))
            assert len(palette) <= 75 and max(palette) < 256, (geoset, len(palette))
            lut = np.zeros(max(palette) + 1, int)
            lut[palette] = np.arange(len(palette))
            v = v.copy()
            v["b"] = np.where(v["w"] > 0, bone, 0)
            p = v["p"].astype(float)
            middle = (p.min(0) + p.max(0)) / 2
            made[i] = (start >> 16, first, len(v), start & 0xFFFF, len(tri), len(palette), sum(map(len, palettes)),
                       int((v["w"] > 0).sum(1).max()), 0, *p.mean(0), *middle, np.linalg.norm(p - middle, axis=1).max())
            listed.append(np.arange(first, first + len(v), dtype="<u2"))
            local.append(np.where(v["w"] > 0, lut[np.minimum(v["b"], max(palette))], 0).astype("u1"))
            index.append((tri + first).astype("<u2"))
            palettes.append(np.array(palette, "<u2"))
            verts.append(v)
            most = max(most, len(palette))
        sections.append(struct.pack("<10H7f", geoset, *made[i]))
        n = len(sections) - 1
        batches.append(struct.pack("<BbHHHhHHHHHHH", *batch[:3], n, n, *batch[5:9], combo(texture), *batch[10:]))
    for field, count, body in ((0x3C, sum(map(len, verts)), b"".join(v.tobytes() for v in verts)),
                               (0x78, sum(map(len, palettes)), b"".join(p.tobytes() for p in palettes)),
                               (0x50, len(textures), b"".join(textures)), (0x80, len(lookup), struct.pack("<%dH" % len(lookup), *lookup))):
        m2 += b"\0" * (-len(m2) % 16)
        struct.pack_into("<II", m2, field, count, len(m2))
        m2 += body
    m2 += b"\0" * (-len(m2) % 16)
    joined = [np.concatenate(x) for x in (listed, index, local)]
    out, heads = pack([(len(a), a.tobytes()) for a in joined] + [(len(sections), b"".join(sections)), (len(batches), b"".join(batches))])
    struct.pack_into("<4s10II", out, 0, b"SKIN", *heads, most)
    return bytes(m2), bytes(out), sorted(files), (us, them, move)


def write(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as fh:
        fh.write(data)


def animations(arch, sex, m2, to, race="NightElf"):
    """a model reads its animation files under its own name: copies of our night elf's (tauren's)"""
    n, o = struct.unpack_from("<II", m2, 0x1C)
    names = set()
    for i in range(n):
        ident, sub, _len, _speed, flags = struct.unpack_from("<HHIfI", m2, o + 64 * i)
        if not flags & 0x20 and not flags & 0x40:
            names.add("%04d-%02d.anim" % (ident, sub))
    base, lost = "Character\\%s\\%s\\%s%s" % ((race, SEX[sex].capitalize()) * 2), []
    for a in sorted(names):
        try:
            write(to + a, H.A.stage.read(arch, base + a))
        except SystemExit:
            lost.append(a)
    return len(names), lost


def vrykul():
    """retail's vrykul with its feet on the boot geosets"""
    src, to = BAKED + "/vrykul/male/", OUT + "/vrykul/male/"
    if os.path.isdir(to):
        shutil.rmtree(to)
    with open(src + "vrykulmale00.skin", "rb") as fh:
        skin = bytearray(fh.read())
    # the downported skin still has retail's head: sections, batches and shadow batches with (count, place) at 28, 36 and 48
    fields = ((28, SECTION), (36, BATCH), (48, SHADOW))
    lists = []
    for at, size in fields:
        n, o = struct.unpack_from("<II", skin, at)
        lists.append([bytes(skin[o + size * i:o + size * (i + 1)]) for i in range(n)])
    sections, batches, shadows = lists
    for i in range(len(sections)):          # new ones only behind the old ones: every number stays
        g = struct.unpack_from("<H", sections[i])[0]
        places = FEET.get(g, (g,))
        if places[0] > 2000:
            raise SystemExit("vrykul: geoset %d has no place" % g)
        sections[i] = struct.pack("<H", places[0]) + sections[i][2:]
        for more in places[1:]:
            sections.append(struct.pack("<H", more) + sections[i][2:])
            new = struct.pack("<H", len(sections) - 1)
            batches += [b[:4] + new * 2 + b[8:] for b in batches if struct.unpack_from("<H", b, 4)[0] == i]
            shadows += [b[:4] + new + b[6:] for b in shadows if struct.unpack_from("<H", b, 4)[0] == i]
    for (at, _size), items in zip(fields, lists):
        skin += b"\0" * (-len(skin) % 16)
        struct.pack_into("<II", skin, at, len(items), len(skin))
        skin += b"".join(items)
    write(to + "vrykulmale_hd00.skin", bytes(skin))
    shutil.copyfile(src + "vrykulmale.m2", to + "vrykulmale_hd.m2")
    n = 0
    for f in glob.glob(src + "vrykulmale*.anim"):
        shutil.copyfile(f, to + os.path.basename(f).replace("vrykulmale", "vrykulmale_hd"))
        n += 1
    print("vrykul male: %d geosets, %d animation files" % (len(sections), n))


def antlers(sex, arch):
    """our tauren without its horns and with the antlers -> model, skin, {style we lack: style that shows it}"""
    us, them = N.ours(6, sex, arch), N.retail(6, sex)
    move, new, shows, mark = N.Move(them, us), [], {}, 30000       # mark: not to be mixed up with our own shape of this number
    for (lack, (theirs, picture)), (style, shape, tint) in zip(sorted(ANTLERS[sex].items()), [x for x in styles(sex, "6") if x[1] > 2]):
        shows[lack] = style, tint if picture else None, shape
        for i in them.find(theirs):
            new.append((mark + shape,) + move.part(i))
    m2, skin = N.add(us, new)
    m, painted = N.Model(m2, skin), {}
    keep = [i for i in range(len(m.sections)) if not 1 < m.head(i)[0] < 100]
    number, sections, index, batches = {i: n for n, i in enumerate(keep)}, [], [], []
    for i in keep:
        h, at = m.head(i), sum(map(len, index))
        assert at < 65536, "the model is full"
        start = h[1] << 16 | h[4]
        index.append(m.index[start:start + h[5]])
        sections.append(struct.pack("<10H", h[0] % mark, 0, h[2], h[3], at, *h[5:]) + m.sections[i][20:])
    m2 = bytearray(m2)
    n, o = struct.unpack_from("<II", m2, 0x50)
    textures = [bytes(m2[o + 16 * i:o + 16 * i + 16]) for i in range(n)]
    n, o = struct.unpack_from("<II", m2, 0x80)
    lookup = list(struct.unpack_from("<%dH" % n, m2, o))
    of = {mark + shape: ANTLERS[sex][lack][1] for lack, (_s, _t, shape) in shows.items()}
    for b in m.batches:
        x = list(struct.unpack_from("<BbHHHhHHHHHHH", b))
        if x[3] not in number:
            continue
        assert x[3] == x[4], x
        picture = of.get(m.head(x[3])[0])
        if picture:
            path = "Character\\Tauren\\TaurenHorns_10.blp" if "_10" in picture else "Character\\HighmountainTauren\\" + picture
            if path not in painted:
                text = path.encode() + b"\0"
                m2 += b"\0" * (-len(m2) % 16)
                painted[path] = len(lookup)
                lookup.append(len(textures))
                textures.append(struct.pack("<4I", 0, 3, len(text), len(m2)))
                m2 += text
            x[9] = painted[path]
        x[3] = x[4] = number[x[3]]
        batches.append(struct.pack("<BbHHHhHHHHHHH", *x))
    for field, count, body in ((0x50, len(textures), b"".join(textures)), (0x80, len(lookup), struct.pack("<%dH" % len(lookup), *lookup))):
        m2 += b"\0" * (-len(m2) % 16)
        struct.pack_into("<II", m2, field, count, len(m2))
        m2 += body
    m2 += b"\0" * (-len(m2) % 16)
    index = np.concatenate(index)
    out, heads = pack([(len(m.verts), m.verts.tobytes()), (len(index), index.tobytes()), (len(m.local), m.local.tobytes()),
                       (len(sections), b"".join(sections)), (len(batches), b"".join(batches))])
    struct.pack_into("<4s10II", out, 0, b"SKIN", *heads, m.most)
    return bytes(m2), bytes(out), shows, [p for p in painted if "Highmountain" in p]


def make():
    arch, every = H.archives(), looks()
    vrykul()
    out = {"race": {}, "model": {}, "hair": {}, "worn": {}}
    for d in ("nightborne", "highmountaintauren"):
        if os.path.isdir(OUT + "/" + d):
            shutil.rmtree(OUT + "/" + d)
    for e, (race, sex) in every.items():
        if race == 16 and sex == 0:
            out["model"][e] = "character/vrykul/male/vrykulmale_hd.m2"
        elif race == 13:
            out["model"][e] = "character/naga_/%s/naga_%s_hd.m2" % (SEX[sex], SEX[sex])
        elif race == 27:
            out["model"][e] = "character/nightborne/%s/nightborne%s_hd.m2" % (SEX[sex], SEX[sex])
            out["race"][e] = [4, sex]
    pictures = set()
    for sex in (0, 1):
        dressed = worn({e for e, k in every.items() if k == (27, sex)})
        sets, free = {}, styles(sex)
        for e in sorted(dressed):
            sets.setdefault((tuple(dressed[e][0]), dressed[e][1]), []).append(e)
        if len(sets) > len(free):
            raise SystemExit("nightborne %s: %d looks, only %d night elf hairstyles" % (SEX[sex], len(sets), len(free)))
        wear = {}
        for (geosets, colour), who in sorted(sets.items()):
            style, shape, tint = free.pop(0)
            wear[shape] = geosets, colour
            for e in who:
                out["hair"][e], out["worn"][e] = [style, tint], [shape, list(geosets), colour]
        m2, skin, files, (us, _them, _move) = nightborne(sex, arch, wear)
        base = "%s/nightborne/%s/nightborne%s_hd" % (OUT, SEX[sex], SEX[sex])
        write(base + ".m2", m2)
        write(base + "00.skin", skin)
        n, lost = animations(arch, sex, m2, base)
        pictures |= set(files)
        print("nightborne %s: %d looks in %d sets, %.1f MB, %d animation files%s" % (
            SEX[sex], sum(map(len, sets.values())), len(sets), len(m2) / 1e6, n, ", our night elf lacks %s too" % lost if lost else ""))
    row = {int(r["ID"]): r for r in table(STAGE + "/looks/db2/CreatureDisplayInfoExtra.csv") if int(r["ID"]) in every}
    for sex in (0, 1):
        who = {e: int(row[e]["HairStyleID"]) for e, k in every.items() if k[0] in (6, 28) and k[1] == sex and int(row[e]["HairStyleID"]) in ANTLERS[sex]}
        if not who:
            continue
        m2, skin, shows, files = antlers(sex, arch)
        base = "%s/highmountaintauren/%s/highmountaintauren%s_hd" % (OUT, SEX[sex], SEX[sex])
        write(base + ".m2", m2)
        write(base + "00.skin", skin)
        n, lost = animations(arch, sex, m2, base, "Tauren")
        for p in files:
            shutil.copyfile(N.SRC + "tauren/" + p.rsplit("\\", 1)[1], OUT + "/highmountaintauren/" + p.rsplit("\\", 1)[1])
        for e, style in who.items():
            ours_, tint, _shape = shows[style]
            out["model"][e] = "character/highmountaintauren/%s/highmountaintauren%s_hd.m2" % (SEX[sex], SEX[sex])
            out["hair"][e] = [ours_, int(row[e]["HairColorID"]) if tint is None else tint]
        print("tauren with antlers, %s: %d looks, %.1f MB, %d animation files%s" % (
            SEX[sex], len(who), len(m2) / 1e6, n, ", our tauren lacks %s too" % lost if lost else ""))
    for p in sorted(pictures):
        p = p.replace("\\", "/").lower()
        shutil.copyfile(SRC + "/" + p.split("/", 1)[1], os.path.join(OUT, p.split("/", 1)[1]))
    with open(CHARS + "/chars.json", "w", encoding="utf-8") as fh:
        json.dump(out, fh, indent=1, sort_keys=True)
    print("pictures", len(pictures), "| looks on a model of their own", len(out["model"]))


if __name__ == "__main__":
    make()
