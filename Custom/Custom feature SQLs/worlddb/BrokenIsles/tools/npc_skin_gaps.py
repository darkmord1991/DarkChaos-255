#!/usr/bin/env python3
"""Skin colours that NPCs use and CharSections does not (fully) have: rows and textures for them.

    python npc_skin_gaps.py find     looks whose colour has no row, or a row without the second texture
    python npc_skin_gaps.py make     the textures -> K:/tmp/npc_faces/extras/stage
    python npc_skin_gaps.py rows     the rows into Custom/CSV DBC/CharSections.csv (second run: no change)
    python npc_skin_gaps.py check    find again, and every texture the changed rows name is there

The second texture ("Extra") paints what a baked NPC skin does not hold: ears and the inside of the mouth (orc, night elf),
the inside of the mouth (gnome), mane, tail and hooves (tauren). Without a row the client takes another skin colour, so the
ears do not match the face; with an empty name it sets no texture at all.
Our "Extra" of a race with a head sheet is the right half of retail's large skin (0.98 to 1.00 on the parts the model uses,
tested on seven pairs that were there already). Which file belongs to which colour: CharSections of 7.3.5.26972.
Flags 8 = NPC only: players never get these colours. New rows go to the end; csv2wdbc.py sorts this table when it compiles.
"""
import csv
import io
import os
import subprocess
import sys
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
CSV_DIR = os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", "CSV DBC"))
OUT = "K:/tmp/npc_faces/extras"
FIRST_ID = 956179
# race, sex, colour, body skin, second texture, retail's skin (None: both files are in the client already)
GAPS = [
    (2, 1, 14, "OrcFemaleSkin00_102", "OrcFemaleSkin00_102_Extra", "orc/female/orcfemaleskin00_102_hd"),
    (2, 1, 15, "OrcFemaleSkin00_103", "OrcFemaleSkin00_103_Extra", "orc/female/orcfemaleskin00_103_hd"),
    (2, 1, 16, "OrcFemaleSkin00_104", "OrcFemaleSkin00_104_Extra", "orc/female/orcfemaleskin00_104_hd"),
    (4, 0, 12, "NightElfMaleSkin00_12", "NightElfMaleSkin00_12_Extra", None),
    (4, 1, 12, "NightElfFemaleSkin00_12", "NightElfFemaleSkin00_12_Extra", "nightelf/female/nightelf_femaleskin00_12_hd"),
    # retail's 05 is the picture of 04 (looked at)
    (6, 1, 17, "TaurenFemaleSkin00_22", "TaurenFemaleSkin00_04_Extra", "tauren/female/taurenfemaleskin00_22_hd"),
    (6, 1, 18, "TaurenFemaleSkin00_23", "TaurenFemaleSkin00_06_Extra", "tauren/female/taurenfemaleskin00_23_hd"),
    (7, 1, 5, "GnomeFemaleSkin00_100", "GnomeFemaleSkin00_100_Extra", "gnome/female/gnomefemaleskin00_100_hd"),
    (7, 1, 6, "GnomeFemaleSkin00_101", "GnomeFemaleSkin00_101_Extra", "gnome/female/gnomefemaleskin00_101_hd"),
]


def table(name):
    with open("%s/%s.csv" % (CSV_DIR, name), encoding="utf-8-sig", errors="replace", newline="") as fh:
        return list(csv.DictReader(fh))


def folder(race, sex):
    import legion_heads as H
    return "Character\\%s\\%s\\" % (H.NAMES[race], H.SEX[sex].capitalize())


def staged(path):
    return "%s/stage/%s" % (OUT, path.replace("\\", "/"))


def in_client(path, _arch=[]):
    import legion_heads as H
    if not _arch:
        _arch.append(H.archives())
    try:
        return bool(H.A.stage.read(_arch[0], path))
    except SystemExit:
        return False


def find():
    import legion_heads as H
    skins, shown, bad, seen = defaultdict(dict), defaultdict(list), defaultdict(list), {}
    for r in table("CharSections"):
        if r["BaseSection"] == "0":
            skins[int(r["RaceID"]), int(r["SexID"])].setdefault(int(r["ColorIndex"]), r)
    for r in table("CreatureDisplayInfo"):
        shown[r["ExtendedDisplayInfoID"]].append(int(r["ID"]))
    for e in table("CreatureDisplayInfoExtra"):
        k, c = (int(e["DisplayRaceID"]), int(e["DisplaySexID"])), int(e["SkinID"])
        if e["ID"] not in shown or k[0] not in H.NAMES:
            continue
        r = skins[k].get(c)
        name = r["TextureName_2"] if r else ""
        if name and name not in seen:
            seen[name] = os.path.exists(staged(name)) or in_client(name)
        why = "no row" if not r else "no second texture" if not name else "" if seen[name] else "file missing"
        if why:
            bad[k + (c, why)].append(shown[e["ID"]][0])
    for (race, sex, c, why), v in sorted(bad.items()):
        print("%-9s %-6s colour %2d  %-18s %2d looks, displays %s" % (H.NAMES[race], H.SEX[sex], c, why, len(v), v))
    print("looks with a gap:", sum(map(len, bad.values())))


def make():
    import numpy as np
    from PIL import Image
    import legion_heads as H
    A, lines = H.A, []
    os.makedirs(OUT + "/raw", exist_ok=True)

    def add(im, race, sex, name):
        path = folder(race, sex) + name + ".blp"
        if not os.path.exists(staged(path)) and in_client(path):
            print("in the client already:", name)
            return
        os.makedirs(os.path.dirname(staged(path)), exist_ok=True)
        raw = "%s/raw/%s.rgba" % (OUT, name)
        with open(raw, "wb") as fh:
            fh.write(im.convert("RGBA").tobytes())
        lines.append("%s;%d;%s\n" % (raw, im.width, staged(path)))
    for race, sex, _c, body, extra, src in GAPS:
        if not src:
            continue
        im = A.decode_rgba("%s/src/character/%s.blp" % (OUT, src)).convert("RGB")
        assert im.width == 2 * im.height, (src, im.size)
        head = im.crop((im.height, 0, im.width, im.height)).resize((512, 512), Image.Resampling.BICUBIC)
        if extra.startswith(body):
            add(head, race, sex, extra)
        m = np.load("%s/maps/%d_%d.npz" % (H.HEADS, race, sex))
        skin = im.crop((0, 0, im.height, im.height)).resize((512, 512), Image.Resampling.BICUBIC)
        face = Image.fromarray(A.sample(head, m["u"], m["v"]).astype(np.uint8), "RGB")
        skin.paste(face.resize((A.BLOCK_W, A.BLOCK_H), Image.Resampling.BOX), (0, A.BLOCK_TOP))
        add(skin, race, sex, body)
    with open(OUT + "/raw/list.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.writelines(lines)
    subprocess.run(["node", os.path.join(HERE, "legion_dxt1.js"), OUT + "/raw/list.txt"], check=True, stdin=subprocess.DEVNULL)


def rows():
    path = CSV_DIR + "/CharSections.csv"
    with open(path, encoding="utf-8", newline="") as fh:
        text = fh.read()
    eol = "\r\n" if "\r\n" in text else "\n"
    have, ids = {}, set()
    for r in csv.DictReader(io.StringIO(text)):
        ids.add(int(r["ID"]))
        if r["BaseSection"] == "0" and r["VariationIndex"] == "0":
            have[int(r["RaceID"]), int(r["SexID"]), int(r["ColorIndex"])] = r
    new, changed, at = [], 0, FIRST_ID
    for race, sex, c, body, extra, _src in GAPS:
        f, r = folder(race, sex), have.get((race, sex, c))
        cells = [r["ID"] if r else "", race, sex, 0, f + body + ".blp", f + extra + ".blp", "", 8, 0, c]
        if r is None:
            while at in ids:
                at += 1
            ids.add(at)
            cells[0] = at
            new.append(",".join('"%s"' % x for x in cells))
        elif not r["TextureName_2"]:
            assert r["TextureName_1"] == cells[4] and r["Flags"] == "8", r
            old = ",".join('"%s"' % x for x in r.values())
            assert text.count(eol + old + eol) == 1, old
            text = text.replace(eol + old + eol, eol + ",".join('"%s"' % x for x in cells) + eol)
            changed += 1
    if new or changed:
        text += ("" if text.endswith(eol) else eol) + "".join(x + eol for x in new)
        with open(path, "w", encoding="utf-8", newline="") as fh:
            fh.write(text)
    print("rows added", len(new), "filled in", changed)
    print("\n".join(new))


def check():
    find()
    want = [folder(r, s) + n + ".blp" for r, s, _c, body, extra, _x in GAPS for n in (body, extra)]
    print("textures named", len(want), "neither staged nor in the client:",
          [x for x in want if not os.path.exists(staged(x)) and not in_client(x)],
          "not in the client yet:", sum(not in_client(x) for x in want))


if __name__ == "__main__":
    {"find": find, "make": make, "rows": rows, "check": check}[sys.argv[1]]()
