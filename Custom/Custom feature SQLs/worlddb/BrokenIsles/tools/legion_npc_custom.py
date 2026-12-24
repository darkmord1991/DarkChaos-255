#!/usr/bin/env python3
"""Broken Isles looks: skin colours of character NPCs that our tables lack or use for another skin. Staged only.

    python legion_npc_custom.py make       the textures and rows -> looks/custom (the shared tables are only read)
    python legion_npc_custom.py check      every new row has its files, no number is taken by somebody else

A baked NPC skin covers the body and the face; ears, mouth, mane and horns come from the second texture of the look's skin
colour (npc_skin_ears.py says more). Legion's colour numbers for NPCs and demon hunters are players' skins with us, so such a
look gets another number: an existing NPC colour with the right pictures, or a new NPC-only row (flags 8). custom.json holds
{"skin": {"race,sex,Legion's number": ours}} for run_looks.py gen; the race there is ours.
How the pictures are made: npc_skin_ears.make (retail's skin, our head map).
A look whose hair colour has no row for its style (then the client finds no hair picture) gets an NPC-only row with Legion's own
picture of that colour, when the client has it, else the one our other styles use.
"""
import csv
import json
import os
import re
import sys

from legion_common import STAGE

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = STAGE + "/looks/custom"
FIRST_ID, FIRST_HAIR = 957001, 957201
HAIR = os.path.join(HERE, "client_hair_rows.json")      # [race, sex, style, colour, picture]: only added to, the place gives the id
# race, sex, Legion's number, our colour, retail's file number (None: the colour exists with the right pictures)
SKINS = [
    (1, 0, 15, 18, "14"),
    (3, 0, 24, 35, None),
    (4, 0, 14, 38, "14"), (4, 0, 15, 39, "15"), (4, 0, 16, 40, "16"), (4, 0, 17, 41, "17"), (4, 0, 19, 42, "19"),
    (4, 0, 18, 36, None),
    (4, 1, 13, 39, "28"),
    (4, 1, 14, 34, None), (4, 1, 15, 35, None), (4, 1, 19, 36, None),
    (4, 1, 16, 37, "15"), (4, 1, 17, 38, "16"),
    (6, 0, 25, 42, "22"), (6, 0, 26, 43, "23"), (6, 0, 27, 44, "24"),
    (6, 1, 19, 19, "24"),
    (10, 0, 20, 36, None), (10, 0, 21, 37, None), (10, 0, 23, 38, None),
    (10, 0, 19, 39, "13"), (10, 0, 22, 40, "16"), (10, 0, 24, 41, "18"),
    (10, 1, 19, 36, None), (10, 1, 20, 37, None),
    (10, 1, 21, 38, "15"), (10, 1, 22, 39, "16"), (10, 1, 24, 40, "18"),
    (11, 0, 17, 33, "100"), (11, 0, 18, 34, "101"), (11, 0, 19, 35, "102"),
]
# the second picture of a tauren is the mane and the fur, not the head: these are the ones Legion's own rows name, all in the client
MANE = {(6, 0, "22"): "Character\\Tauren\\Male\\TaurenMaleSkin00_06_Extra.blp", (6, 0, "23"): "Character\\Tauren\\Male\\TaurenMaleSkin00_09_Extra.blp",
        (6, 0, "24"): "Character\\Tauren\\Male\\TaurenMaleSkin00_06_Extra.blp", (6, 1, "24"): "Character\\Tauren\\Female\\TaurenFemaleSkin00_05_Extra.blp"}


def tools():
    """npc_skin_ears.py with our list, our folder and our numbers"""
    import npc_skin_ears as E
    E.OUT, E.SRC, E.FIRST_ID = OUT, OUT + "/src/character/", FIRST_ID
    E.MOVES = [(r, s, old, new, n) for r, s, old, new, n in SKINS if n]
    return E


def fetch(E):
    """retail's skins from the local client in one go; 28 of the night elf women is written without the line in the name"""
    import shutil
    import legion_heads as H
    import npc_face_choice as C
    want = {}
    for race, sex, _old, _new, number in E.MOVES:
        base = "%s/%s/%s" % (H.NAMES[race].lower(), H.SEX[sex], H.NAMES[race].lower())
        line = "_" * ((race, sex) == (4, 1))
        real = base + ("" if number == "28" else line) + "%sskin00_%s_hd.blp" % (H.SEX[sex], number)
        want[base + line + "%sskin00_%s_hd.blp" % (H.SEX[sex], number)] = "character/" + real
    todo = {k: v for k, v in want.items() if not os.path.exists(E.SRC + k)}
    if todo:
        C.pull(sorted(todo.values()))
    for k, v in todo.items():
        os.makedirs(os.path.dirname(E.SRC + k), exist_ok=True)
        shutil.copyfile(C.src(v), E.SRC + k)


def hair(E):
    """rows for the looks of all zones whose style we have but not in their colour"""
    import glob
    import legion_common as LC
    import legion_heads as H
    shared, client = E.G.table("CharSections"), set()
    have = {(int(r["RaceID"]), int(r["SexID"]), int(r["VariationIndex"]), int(r["ColorIndex"])): r for r in shared
            if r["BaseSection"] == "3" and int(r["ID"]) < FIRST_ID}
    styles = {(int(r["RaceID"]), int(r["SexID"]), int(r["VariationID"])) for r in E.G.table("CharHairGeosets")}
    with open(STAGE + "/looks/client_inv.csv", encoding="utf-8", errors="replace") as fh:
        for line in fh:
            if re.search(r";character\\.*(hair|horns)", line, re.I):
                client.add(line.split(";")[1].lower())
    looks = {r["ID"]: r for r in H.table(STAGE + "/looks/db2/CreatureDisplayInfoExtra.csv")}
    lst = []
    if os.path.exists(HAIR):
        with open(HAIR, encoding="utf-8") as fh:
            lst = json.load(fh)
    want = set()
    for p in glob.glob(STAGE + "/looks/out/p2_looks_[0-9]*.json"):
        with open(p, encoding="utf-8") as fh:
            for v in json.load(fh)["creature_displays"].values():
                race = {23: 1, 22: 12, 28: 6}.get(v.get("race"), v.get("race"))
                if v["verdict"] == "character" and (race in H.NAMES or race in (9, 12)):
                    r = looks[str(v["extra"])]
                    k = (race, v["sex"], int(r["HairStyleID"]), int(r["HairColorID"]))
                    if k[:3] in styles and k not in have:
                        want.add(k)
    want -= {tuple(x[:4]) for x in lst}
    if want:
        files, names = {}, {}
        for r in LC.wago("TextureFileData"):
            files.setdefault(r["MaterialResourcesID"], []).append(r["FileDataID"])
        legion = {(int(r["RaceID"]), int(r["SexID"]), int(r["VariationIndex"]), int(r["ColorIndex"])): files.get(r["MaterialResourcesID_0"], [])
                  for r in LC.wago("CharSections") if r["BaseSection"] == "3"}
        ids = {f for v in legion.values() for f in v}
        with open("K:/Dark-Chaos/wow.export-main/tools/.casc-cache/community-listfile.csv", encoding="utf-8", errors="replace") as fh:
            for line in fh:
                a, _s, b = line.partition(";")
                if a in ids:
                    names[a] = b.strip().replace("/", "\\")
        lost = []
        for k in sorted(want):
            own = [names[f] for f in legion.get(({12: 22}.get(k[0], k[0]),) + k[1:], []) if names.get(f, "").lower() in client]
            near = [r["TextureName_1"] for h, r in sorted(have.items()) if h[:2] == k[:2] and h[3] == k[3] and r["TextureName_1"]]
            if own or near:
                lst.append(list(k) + [(own or near)[0]])
            else:
                lost.append(k)
        if lost:
            print("no hair picture for", lost)
        with open(HAIR, "w", encoding="utf-8", newline="\n") as fh:
            fh.write("[\n" + ",\n".join(json.dumps(x) for x in lst) + "\n]\n")
    return [[FIRST_HAIR + i, r, s, 3, picture, "", "", 8, style, colour] for i, (r, s, style, colour, picture) in enumerate(lst)]


def make():
    E = tools()
    os.makedirs(OUT + "/raw", exist_ok=True)
    fetch(E)
    have, rows, at = E.skins(), [], FIRST_ID
    there = {(r, s, c): row for (r, s, c), row in have.items()}
    for race, sex, _old, new, number in E.MOVES:
        want = [E.name(race, sex, number), MANE.get((race, sex, number)) or E.name(race, sex, number, True)]
        row = there.get((race, sex, new))
        if row:                             # released already with an earlier zone
            assert [row["TextureName_1"], row["TextureName_2"]] == want and int(row["ID"]) >= FIRST_ID, (race, sex, new, row)
        rows.append([at, race, sex, 0] + want + ["", 8, 0, new])
        at += 1
    done = [m for m in E.MOVES if all(os.path.exists(E.staged(E.name(m[0], m[1], m[4], x))) for x in (False, True))]
    todo = [m for m in E.MOVES if m not in done]
    if todo:
        E.MOVES, inside, E.G.in_client = todo, E.G.in_client, lambda path: False    # a released picture may be made again
        E.make()
        E.G.in_client = inside
    skins = len(rows)
    rows += hair(E)
    head = list(next(iter(have.values())))
    with open(OUT + "/CharSections.csv", "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, lineterminator="\n", quoting=csv.QUOTE_ALL)
        w.writerow(head)
        w.writerows(rows)
    with open(OUT + "/custom.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump({"skin": {"%d,%d,%d" % (r, s, old): new for r, s, old, new, _n in SKINS}}, fh, indent=1)
    print("skin rows", skins, "hair rows", len(rows) - skins, "pictures", sum(len(f) for _d, _s, f in os.walk(OUT + "/stage")))


def check():
    E, bad = tools(), []
    import legion_heads as H
    shared = {r["ID"]: r for r in E.G.table("CharSections")}
    have = E.skins()
    with open(OUT + "/CharSections.csv", encoding="utf-8", newline="") as fh:
        for r in csv.DictReader(fh):
            old = shared.get(r["ID"])
            if old and old != r:
                bad.append("id %s is somebody else's now" % r["ID"])
            if r["BaseSection"] == "3":
                if not E.G.in_client(r["TextureName_1"]):
                    bad.append("hair picture missing: " + r["TextureName_1"])
                continue
            k = int(r["RaceID"]), int(r["SexID"]), int(r["ColorIndex"])
            if k in have and have[k]["ID"] != r["ID"]:
                bad.append("colour %s is taken by row %s" % (k, have[k]["ID"]))
            for c in ("TextureName_1", "TextureName_2"):
                f = E.staged(r[c])
                if r[c] in MANE.values():
                    if not E.G.in_client(r[c]):
                        bad.append("mane picture missing: " + r[c])
                    continue
                if not os.path.exists(f) or H.A.decode_rgba(f).size != (512, 512):
                    bad.append("picture missing or wrong: " + r[c])
    for race, sex, _old, new, number in SKINS:
        if not number and (race, sex, new) not in have:
            bad.append("colour %s is not in our table" % ((race, sex, new),))
    print("problems:", len(bad), bad[:10])
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit({"make": make, "check": check}[sys.argv[1]]())
