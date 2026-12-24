#!/usr/bin/env python3
"""NPC looks whose ears come from another skin than their face: textures and row snippets, staged only.

    python npc_skin_ears.py make      the textures -> K:/tmp/npc_faces/ears/stage
    python npc_skin_ears.py rows      snippets -> K:/tmp/npc_faces/ears/csv (the tables in Custom/CSV DBC are only read)
    python npc_skin_ears.py picture   before/after heads -> K:/tmp/npc_faces/ears/ears_before_after.png
    python npc_skin_ears.py check     numbers and names free, textures there, ears of every look against its own retail skin

With --more as the last word: the second set, demon hunters and one draenei, in K:/tmp/npc_faces/ears2.
Both sets are in the test client and in Custom/CSV DBC (2026-12-23, 21:25 and 21:39); make and rows refuse to run again, check knows it.

Our CharSections gives some colour numbers to player skins that mean an NPC skin in Legion. The baked NPC skin is right, but
ears, mouth, mane and horns come from the second texture of that colour. The player rows must stay, so these looks get
another number: a new NPC-only one (flags 8), or an existing one whose second texture fits (looks that are alone).
How the textures are made: npc_skin_gaps.py. "_hd" in the new names: DwarfMaleSkin00_12.blp to 14 and the female 12 and 14
are in the stock archives already, with other pictures.
"""
import csv
import os
import shutil
import subprocess
import sys
from collections import defaultdict

import npc_skin_gaps as G

OUT = "K:/tmp/npc_faces/ears"
SRC = OUT + "/src/character/"
FIRST_ID = 956186
# race, sex, colour today, new colour, retail's skin (None: the new colour exists already)
MOVES = [
    (2, 0, 18, 46, "106"),
    (2, 0, 19, 47, "107"),
    (3, 0, 22, 33, "12"),
    (3, 0, 23, 34, "13"),
    (3, 0, 24, 35, "14"),
    (3, 1, 14, 33, "12"),
    (3, 1, 16, 34, "14"),
    (2, 0, 25, 21, None),
    (6, 0, 25, 6, None),
    (11, 0, 19, 31, None),
]

# the same for Legion's demon hunters, whose skins were only mended after the first set
MORE = [
    (4, 0, 18, 36, "18"),
    (4, 1, 14, 34, "13"),
    (4, 1, 15, 35, "14"),
    (4, 1, 19, 36, "18"),
    (10, 0, 20, 36, "14"),
    (10, 0, 21, 37, "15"),
    (10, 0, 23, 38, "17"),
    (10, 1, 19, 36, "13"),
    (10, 1, 20, 37, "14"),
    (11, 1, 17, 33, "17"),
]
if "--more" in sys.argv:
    MOVES, OUT, FIRST_ID = MORE, "K:/tmp/npc_faces/ears2", 956193
    SRC = OUT + "/src/character/"


def name(race, sex, number, extra=False):
    import legion_heads as H
    return "%s%s%sSkin00_%s_hd%s.blp" % (G.folder(race, sex), H.NAMES[race], H.SEX[sex].capitalize(), number, "_Extra" * extra)


def staged(path):
    return "%s/stage/%s" % (OUT, path.replace("\\", "/"))


def skins():
    out = {}
    for r in G.table("CharSections"):
        if r["BaseSection"] == "0":
            out.setdefault((int(r["RaceID"]), int(r["SexID"]), int(r["ColorIndex"])), r)
    return out


def looks():
    """(race, sex, colour) -> [(row of CreatureDisplayInfoExtra, its displays)], only rows that a display uses."""
    shown, out = defaultdict(list), defaultdict(list)
    for r in G.table("CreatureDisplayInfo"):
        shown[r["ExtendedDisplayInfoID"]].append(int(r["ID"]))
    for e in G.table("CreatureDisplayInfoExtra"):
        if e["ID"] in shown:
            out[int(e["DisplayRaceID"]), int(e["DisplaySexID"]), int(e["SkinID"])].append((e, shown[e["ID"]]))
    return out


def retail(race, sex, number):
    import legion_heads as H
    path = "%s/%s/%s%s%sskin00_%s_hd.blp" % (H.NAMES[race].lower(), H.SEX[sex], H.NAMES[race].lower(), "_" * ((race, sex) == (4, 1)),
                                             H.SEX[sex], number)
    if not os.path.exists(SRC + path):
        import npc_face_choice as C
        C.pull(["character/" + path])
        os.makedirs(os.path.dirname(SRC + path), exist_ok=True)
        shutil.copyfile(C.src("character/" + path), SRC + path)
    im = H.A.decode_rgba(SRC + path).convert("RGB")
    assert im.width == 2 * im.height, im.size
    return im.crop((0, 0, im.height, im.height)), im.crop((im.height, 0, im.width, im.height))


def make():
    import numpy as np
    from PIL import Image
    import legion_heads as H
    A, lines, big = H.A, [], Image.Resampling.BICUBIC
    os.makedirs(OUT + "/raw", exist_ok=True)
    for race, sex, _old, _new, number in MOVES:
        if not number:
            continue
        body, head = (x.resize((512, 512), big) for x in retail(race, sex, number))
        m = np.load("%s/maps/%d_%d.npz" % (H.HEADS, race, sex))
        face = Image.fromarray(A.sample(head, m["u"], m["v"]).astype(np.uint8), "RGB")
        body.paste(face.resize((A.BLOCK_W, A.BLOCK_H), Image.Resampling.BOX), (0, A.BLOCK_TOP))
        for im, extra in ((body, False), (head, True)):
            path = name(race, sex, number, extra)
            assert not G.in_client(path), path
            os.makedirs(os.path.dirname(staged(path)), exist_ok=True)
            raw = "%s/raw/%s.rgba" % (OUT, path.split("\\")[-1][:-4])
            with open(raw, "wb") as fh:
                fh.write(im.convert("RGBA").tobytes())
            lines.append("%s;%d;%s\n" % (raw, im.width, staged(path)))
    with open(OUT + "/raw/list.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.writelines(lines)
    subprocess.run(["node", os.path.join(G.HERE, "legion_dxt1.js"), OUT + "/raw/list.txt"], check=True, stdin=subprocess.DEVNULL)


def write(file, head, body):
    os.makedirs(OUT + "/csv", exist_ok=True)
    with open("%s/csv/%s" % (OUT, file), "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, lineterminator="\n", quoting=csv.QUOTE_ALL if file.startswith("CharSections") else csv.QUOTE_MINIMAL)
        w.writerow(head)
        w.writerows(body)


def lines():
    """CreatureDisplayInfoExtra as it is written: header and ID -> line, so that the snippets replace word for word."""
    with open(G.CSV_DIR + "/CreatureDisplayInfoExtra.csv", encoding="utf-8-sig", newline="") as fh:
        first, *rest = fh.read().splitlines()
    return first, {x.split(",")[0].strip('"'): x for x in rest if x}


def rows():
    have, used = skins(), looks()
    ids = {int(r["ID"]) for r in G.table("CharSections")}
    (first, line), new, before, after, short, at = lines(), [], [], [], [], FIRST_ID
    for race, sex, old, to, number in MOVES:
        if number:
            assert (race, sex, to) not in have and (race, sex, to) not in used, ("colour taken", race, sex, to)
            while at in ids:
                at += 1
            ids.add(at)
            new.append([at, race, sex, 0, name(race, sex, number), name(race, sex, number, True), "", 8, 0, to])
        for e, shown in used[race, sex, old]:
            cells = line[e["ID"]].split(",")
            assert cells[3].strip('"') == str(old), line[e["ID"]]
            before.append(line[e["ID"]])
            after.append(",".join(cells[:3] + [cells[3].replace(str(old), str(to))] + cells[4:]))
            short.append([e["ID"], race, sex, old, to, " ".join(map(str, shown)), e["BakeName"]])
    write("CharSections_new.csv", list(next(iter(have.values()))), new)
    for file, body in (("before", before), ("after", after)):
        with open("%s/csv/CreatureDisplayInfoExtra_%s.csv" % (OUT, file), "w", encoding="utf-8", newline="") as fh:
            fh.write("".join(x + "\n" for x in [first] + body))
    write("SkinID_changes.csv", ["ExtraID", "Race", "Sex", "SkinID_before", "SkinID_after", "Displays", "BakeName"], short)
    print("new CharSections rows", len(new), "changed CreatureDisplayInfoExtra rows", len(after))


def second(race, sex, colour, number, have, arch):
    """The second texture as the client would load it: the staged file for a new colour."""
    import legion_heads as H
    if number:
        return H.A.decode_rgba(staged(name(race, sex, number, True))).convert("RGB")
    return H.client_image(arch, have[race, sex, colour]["TextureName_2"]).convert("RGB")


def mesh(race, sex, arch, _have={}):
    import legion_heads as H
    if (race, sex) not in _have:
        base = G.folder(race, sex) + H.NAMES[race] + H.SEX[sex].capitalize()
        _have[race, sex] = H.A.Mesh(H.A.stage.read(arch, base + ".m2"), H.A.stage.read(arch, base + "00.skin"))
    return _have[race, sex]


def head(m, skin, extra, size, zoom, yaw):
    """The head of the standing model from the side: baked skin and second texture, no hair or helmet."""
    import numpy as np
    from PIL import Image
    p, uv, a, w = m.v["p"].astype(float), m.v["uv"].astype(float), np.radians(yaw), size * 2
    x, deep, z = p[:, 0] * np.sin(a) - p[:, 1] * np.cos(a), p[:, 0] * np.cos(a) + p[:, 1] * np.sin(a), p[:, 2]
    ear = np.unique(m.triangles({702}, 8))
    ear = ear if len(ear) else np.nonzero(z > z.max() * 0.85)[0]
    cx, cz, scale = x[ear].mean(), z[ear].mean(), w / (z.max() * zoom)
    img, near = np.full((w, w, 3), 70.0), np.full((w, w), -1e9)
    for tex, geosets, kind in ((skin, {0, 1, 101, 201, 301, 401, 501, 1301, 1501}, 1), (extra, {0, 702}, 8)):
        t = np.asarray(tex.convert("RGB")).astype(float)
        th, tw = t.shape[:2]
        for q in m.triangles(geosets, kind):
            c = np.stack([(x[q] - cx) * scale + w / 2, w / 2 - (z[q] - cz) * scale], 1)
            (x0, y0), (x1, y1) = np.maximum(np.floor(c.min(0)), 0).astype(int), np.minimum(np.ceil(c.max(0)), w - 1).astype(int)
            basis = np.array([c[1] - c[0], c[2] - c[0]]).T
            if x1 < x0 or y1 < y0 or abs(np.linalg.det(basis)) < 1e-6:
                continue
            xs, ys = np.meshgrid(np.arange(x0, x1 + 1), np.arange(y0, y1 + 1))
            k = np.linalg.solve(basis, (np.stack([xs + 0.5, ys + 0.5], -1) - c[0])[..., None])[..., 0]
            k = np.concatenate([1 - k.sum(-1, keepdims=True), k], -1)
            box = np.s_[y0:y1 + 1, x0:x1 + 1]
            ok = (k >= -0.01).all(-1) & (k @ deep[q] > near[box])
            u = k @ uv[q]
            img[box][ok] = t[(u[..., 1] % 1 * th).astype(int) % th, (u[..., 0] % 1 * tw).astype(int) % tw][ok]
            near[box][ok] = (k @ deep[q])[ok]
    return Image.fromarray(img.astype(np.uint8)).resize((size, size), Image.Resampling.LANCZOS)


def picture():
    from PIL import Image, ImageDraw
    import legion_heads as H
    import npc_faces as N
    arch, have, used, w = H.archives(), skins(), looks(), 300
    sheet = Image.new("RGB", (w * 5, (w * 2 + 16) * 2), (20, 20, 20))
    draw = ImageDraw.Draw(sheet)
    for i, (race, sex, old, to, number) in enumerate(MOVES):
        v = used[race, sex, old]
        e, shown = v[len(v) // 3]
        file = "%s/%s" % (N.STAGE, e["BakeName"])
        bake = H.A.decode_rgba(file) if os.path.exists(file) else H.client_image(arch, "Textures\\BakedNpcTextures\\" + e["BakeName"])
        x, y = i % 5 * w, i // 5 * (w * 2 + 16)
        zoom, yaw = {6: (0.36, 50), 11: (0.24, 50)}.get(race, (0.17, 65))
        for j, tex in enumerate((second(race, sex, old, None, have, arch), second(race, sex, to, number, have, arch))):
            sheet.paste(head(mesh(race, sex, arch), bake, tex, w - 2, zoom, yaw), (x, y + 16 + j * w))
        draw.text((x + 3, y + 2), "%s %s colour %d -> %d, %d looks, display %d" % (
            H.NAMES[race], H.SEX[sex], old, to, len(v), shown[0]), fill=(255, 255, 0))
    sheet.save(OUT + "/ears_before_after.png")


def check():
    import numpy as np
    from PIL import Image
    import legion_heads as H
    import npc_faces as N
    A, arch, have, used, bad = H.A, H.archives(), skins(), looks(), 0
    known = N.measured()
    known = {**known["jobs"], **known["extra"]}

    def small(im):
        return np.asarray(im.convert("RGB").resize((256, 256), Image.Resampling.BOX)).astype(float)
    for race, sex, old, to, number in MOVES:
        done = (race, sex, to) in have and have[race, sex, to]["TextureName_1"] == name(race, sex, number or "")
        if number:
            taken = not done and ((race, sex, to) in have or (race, sex, to) in used)
            files = [staged(name(race, sex, number, x)) for x in (False, True)]
            sizes = [A.decode_rgba(f).size if os.path.exists(f) else None for f in files]
            there = [G.in_client(name(race, sex, number, x)) for x in (False, True)]
            bad += taken or sizes != [(512, 512)] * 2 or there != [done, done]
        else:
            bad += (race, sex, to) not in have
        tri = mesh(race, sex, arch).triangles({702}, 8)
        at = mesh(race, sex, arch).v["uv"][tri].astype(float) % 1.00001 * 256
        ear = np.zeros((256, 256), bool)
        A.rasterise(tri, at, at, 256, 256, np.zeros((256, 256)), np.zeros((256, 256)), ear)
        was, now = (small(second(race, sex, *x, have, arch))[ear] for x in ((old, None), (to, number)))
        diffs = []
        for e, _shown in used[race, sex, to if done else old]:
            file = "%s/src/%s" % (N.OUT, known.get(e["BakeName"].strip().lower(), {}).get("path", "?"))
            if race in (6, 11) or not os.path.exists(file):
                continue
            im = A.decode_rgba(file)
            if im.width == 2 * im.height:
                own = small(im.crop((im.height, 0, im.width, im.height)))[ear]
                diffs.append((abs(was - own).mean(), abs(now - own).mean()))
        bad += any(b >= a for a, b in diffs)
        print("%-8s %-6s %2d -> %2d  %2d looks, %2d measured%s" % (
            H.NAMES[race], H.SEX[sex], old, to, len(used[race, sex, to if done else old]), len(diffs),
            ", ear against the look's own skin: %.0f -> %.0f (worst %.0f)" % (
                *np.median(diffs, 0), max(b for _a, b in diffs)) if diffs else ""))
    print("problems:", bad)


if __name__ == "__main__":
    {"make": make, "rows": rows, "picture": picture, "check": check}[sys.argv[1]]()
