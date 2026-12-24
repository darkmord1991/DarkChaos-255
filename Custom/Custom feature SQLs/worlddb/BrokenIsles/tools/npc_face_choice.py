#!/usr/bin/env python3
"""Whose Legion head a skin gets, where the plain search by number in npc_faces.py does not settle it -> K:/tmp/npc_faces/choice.json

    python npc_face_choice.py alias     our own numbers (500000 and up): the same look in 7.3.5, proved by the small skin
    python npc_face_choice.py judge     Legion's skin of this number or the donor: which one fits today's face?
    python npc_face_choice.py compose   heads put together from skin, face, beard and scalp, where Legion has another person
    python npc_face_choice.py choose    all of it into choice.json; npc_faces.py bare / make / check read it

Run after npc_faces.py measure. Reads the client's archives and the local retail client (no network), writes only to
K:/tmp/npc_faces.
alias: 7.3.5 has the same race, sex, skin, face, hair and beard, and its small skin is ours pixel for pixel.
judge: about 3,600 skins whose small Legion skin equals ours teach, per race and sex, which old side view belongs to a
head sheet (ridge regression). The head that predicts today's side view better wins; by less than MARGIN the donor stays.
Tested on skins it had not seen: the right head beats all others in 0.5 (blood elf men, nearly all alike) to 1.0, mostly 0.8.
Rare paint (mask, blindfold, tusks) it cannot know: BY_EYE.
"""
import csv
import json
import os
import subprocess
import sys
from collections import Counter, defaultdict

import npc_faces as N

OUT = N.OUT
LOOK = ("DisplayRaceID", "DisplaySexID", "SkinID", "FaceID", "HairStyleID", "HairColorID", "FacialHairID")
EQUAL = 1.0             # mean difference of the small skins (0 to 255); the next group starts at 2
MARGIN = 1.5
# Legion's own skin, looked at: diamond dwarf, mouth mask, blindfolds, face paint, hair colour
BY_EYE = (3985, 22670, 10781, 4597, 22129, 2576, 19337, 23100, 10766, 118, 12979, 90)
# left out before because the old side view shows no hair or a costume; Legion has the same numbers and the same person
SAME_LOOK = (3529, 3643, 8072, 8074, 8075, 8076, 8077, 8080, 8082, 14444, 18010, 18089, 18163, 18373, 18424, 18541, 18635)
# Legion shows somebody else, or forgot the green of the leper gnome: skin, then what lies on it
PARTS = {
    36: ("human/female/humanfemaleskin00_00_hd", "human/female/humanfemalefaceupper00_00_hd", "human/scalpupperhair00_00_hd"),
    715: ("human/male/humanmaleskin00_00_hd", "human/male/humanmalefaceupper00_00_hd", "human/male/faciallowerhair00_00_hd"),
    8073: ("dwarf/female/dwarffemaleskin00_00_hd", "dwarf/female/dwarffemalefaceupper00_00_hd",
           "dwarf/female/dwarffemalescalpupperhair00_01_hd"),
    17027: ("gnome/female/gnomefemaleskin00_101_hd", "gnome/female/scalpupperhair00_02_hd"),
}
GREEN = {17027: (40, 205, 62, 235)}       # where its present skin (as 256x256) shows the colour of the cheek
PROOF = (501307, "human/female/humanfemaleskin00_03_hd", "human/female/humanfemalefaceupper06_03_hd", "human/scalpupperhair00_06_hd")


def load(name):
    with open("%s/%s.json" % (OUT, name), encoding="utf-8") as fh:
        return json.load(fh)


def save(name, what):
    with open("%s/%s.json" % (OUT, name), "w", encoding="utf-8", newline="\n") as fh:
        json.dump(what, fh, indent=0, sort_keys=True)


def src(path):
    p = OUT + "/src/" + (path or "-")
    return p if os.path.exists(p) else None


def pull(paths, parts=4):
    """files of the local retail client -> src/"""
    need, runs = sorted(p for p in paths if not src(p)), []
    for k in range(parts):
        if need[k::parts]:
            lst = "%s/choice_names_%d.txt" % (OUT, k)
            with open(lst, "w", encoding="utf-8", newline="\n") as fh:
                fh.write("\n".join(need[k::parts]) + "\n")
            runs.append(subprocess.Popen(["node", "tools/casc-extract.js", "extract", "--install", N.INSTALL, "--product", "wow",
                                          "--names-file", lst, "--out", OUT + "/src"], cwd=N.WE, stdin=subprocess.DEVNULL,
                                         env=dict(os.environ, NODE_OPTIONS="--require " + N.NOCDN), stdout=subprocess.DEVNULL))
    codes = [r.wait() for r in runs]
    print("wanted %d, there now %d" % (len(need), sum(bool(src(p)) for p in need)), "exit codes", codes)


def looks():
    """our looks with the skin numbers they had before npc_skin_ears.py: those are Legion's"""
    back = {}
    p = OUT + "/ears/csv/SkinID_changes.csv"
    if os.path.exists(p):
        back = {r["ExtraID"]: r["SkinID_before"] for r in N.table(p)}
    return {int(r["ID"]): dict(r, SkinID=back.get(r["ID"], r["SkinID"])) for r in N.table(N.CSV_DIR + "/CreatureDisplayInfoExtra.csv")}


def every():
    m = load("measured")
    return dict(m["jobs"], **m["extra"])


def small_one(job):
    """(name, mean difference to each candidate's small skin)"""
    import numpy as np
    from PIL import Image
    import legion_heads as H
    name, paths = job
    now = N.today(name)
    x = None if now is None else np.asarray(now.convert("RGB").resize((128, 128), Image.Resampling.BOX)).astype(float)
    out = []
    for p in paths:
        if x is None or not src(p):
            out.append(None)
            continue
        im = H.A.decode_rgba(src(p)).convert("RGB")
        im = im.crop((0, 0, im.height, im.height)).resize((128, 128), Image.Resampling.BOX)
        out.append(round(float(np.abs(np.asarray(im).astype(float) - x).mean()), 2))
    return name, out


def alias():
    files, by = defaultdict(list), defaultdict(list)
    for r in N.table(N.W735 + "/TextureFileData.csv"):
        files[r["MaterialResourcesID"]].append(int(r["FileDataID"]))
    for r in N.table(N.W735 + "/CreatureDisplayInfoExtra.csv"):
        s, h = (files.get(r[k]) for k in ("BakeMaterialResourcesID", "HDBakeMaterialResourcesID"))
        if s and h:
            by[tuple(r[k] for k in LOOK)].append((int(r["ID"]), s[0], h[0]))
    ours, cand = looks(), {}
    for name, j in every().items():
        if j["extra"] >= 500000 and "path" not in j:
            cand[name] = by.get(tuple(ours[j["extra"]][k] for k in LOOK), [])
    want, path = {f for v in cand.values() for x in v for f in x[1:]}, {}
    with open(N.LISTFILE, encoding="utf-8", errors="replace") as fh:
        for line in fh:
            i, _s, p = line.rstrip("\n").partition(";")
            if i.isdigit() and int(i) in want:
                path[int(i)] = p
    pull({path[x[1]] for v in cand.values() for x in v if x[1] in path})
    got, n = {}, Counter()
    for name, off in N.pool(small_one, [(k, [path.get(x[1], "") for x in v]) for k, v in cand.items()], 8):
        best = min(((o, x) for o, x in zip(off, cand[name]) if o is not None), default=None)
        if best and best[0] <= EQUAL:
            got[name] = {"legion": best[1][0], "path": path[best[1][2]], "off": best[0]}
            n["the same skin under another number"] += 1
        elif not best and len(cand[name]) == 1:         # its small skin is not in the local client; the numbers are unique
            got[name] = {"legion": cand[name][0][0], "path": path[cand[name][0][2]], "off": None}
            n["the same numbers, only one such look, no small skin to compare"] += 1
        else:
            n["no candidate" if not cand[name] else "another picture"] += 1
    pull({v["path"] for v in got.values()})
    save("alias", {k: v for k, v in got.items() if src(v["path"])})
    for k, v in sorted(n.items()):
        print("%6d  %s" % (v, k))


def picture(job):
    """(name, path, head sheet as numbers, today's side view as numbers)"""
    import numpy as np
    from PIL import Image
    import legion_heads as H
    name, path = job
    head = side = None
    if path:
        im = H.A.decode_rgba(src(path)).convert("RGB")
        if im.width == 2 * im.height:
            im = im.crop((im.height, 0, im.width, im.height)).resize((40, 40), Image.Resampling.BOX)
            head = np.asarray(im).astype(np.float32).ravel()
    now = N.today(name) if name else None
    if now is not None:
        side = np.asarray(now.resize((128, 128), Image.Resampling.BOX)).astype(np.float32)[80:, :56]
        side = side.reshape(24, 2, 28, 2, 3).mean((1, 3)).ravel()
    return name, path, head, side


def judge():
    import numpy as np
    J, rng, group = load("measured")["jobs"], np.random.default_rng(1), defaultdict(list)
    for name, j in J.items():
        if j["own"] is not None and j["own"] <= 3 and "donor" not in j:
            group[j["race"], j["sex"]].append(name)
    learn = {k: [v[i] for i in rng.permutation(len(v))[:700]] for k, v in group.items()}
    ask = {n: {"own": j["path"], "donor": j["donor"]} for n, j in J.items() if "donor" in j and src(j["path"])}
    a = [(n, J[n]["path"]) for v in learn.values() for n in v]
    b, c = [(n, None) for n in ask], [(None, p) for p in sorted({p for v in ask.values() for p in v.values()})]
    got = N.pool(picture, a + b + c, 32)
    known = {n: (h, s) for n, _p, h, s in got[:len(a)]}
    now = {n: s for n, _p, _h, s in got[len(a):len(a) + len(b)]}
    head, out = {p: h for _n, p, h, _s in got[len(a) + len(b):]}, {}
    for k, v in sorted(learn.items()):
        v = [n for n in v if known[n][0] is not None and known[n][1] is not None]
        x, y, h, best = np.stack([known[n][0] for n in v]), np.stack([known[n][1] for n in v]), len(v) // 6, None
        mx, my = x[h:].mean(0), y[h:].mean(0)
        gram = (x[h:] - mx) @ (x[h:] - mx).T
        for lam in (1e4, 1e5, 1e6, 1e7):
            w = (x[h:] - mx).T @ np.linalg.solve(gram + lam * np.eye(len(gram)), y[h:] - my)
            e = float(np.median(np.abs((x[:h] - mx) @ w + my - y[:h]).mean(1)))
            if best is None or e < best[0]:
                best = e, w
        guess = (x[:h] - mx) @ best[1] + my
        off = np.abs(guess[:, None] - y[None, :h]).mean(2)
        print("race %2d %s  learned from %3d  usual error %4.1f  right head first %.2f" % (
            k[0], "mf"[k[1]], len(v) - h, best[0], (off.argmin(0) == np.arange(h)).mean()))
        for n, q in ask.items():
            if (J[n]["race"], J[n]["sex"]) == k and now[n] is not None:
                out[n] = {t: round(float(np.abs((head[p] - mx) @ best[1] + my - now[n]).mean()), 2)
                          for t, p in q.items() if head[p] is not None}
    save("judge", out)
    print("judged", len(out))


def eyes(job):
    """glow of the eyes: green, blue, gold or none; today's from the side view, a head's from the eyeball on its sheet"""
    import numpy as np
    from PIL import Image
    import legion_heads as H
    name, sex, own, donor = job

    def glow(im, share):
        a = np.asarray(im.convert("HSV").resize((48, 48), Image.Resampling.BOX)).astype(float).reshape(-1, 3)
        a = a[(a[:, 0] > 35) & (a[:, 0] < 190) & (a[:, 1] > 90) & (a[:, 2] > 90)]       # 0 to 255: not the red of skin
        if len(a) < 48 * 48 * share:
            return "none"
        h = np.median(a[:, 0])
        return "gold" if h < 48 else "green" if h < 108 else "blue"
    now, got = N.today(name), []
    w = now.width
    got.append(glow(now.crop((w * 2 // 100, w * 72 // 100, w * 20 // 100, w * 86 // 100)), 0.003))
    at = (0.78, 0.74, 0.98, 0.94) if sex == 0 else (0.0, 0.76, 0.2, 0.98)
    for p in (own, donor):
        im = H.A.decode_rgba(src(p)).convert("RGB")
        im = im.crop((im.height, 0, im.width, im.height))
        got.append(glow(im.crop(tuple(int(q * im.width) for q in at)), 0.05))
    return name, got


def compose():
    import numpy as np
    from PIL import Image
    import legion_heads as H
    pull({"character/" + p + ".blp" for v in list(PARTS.values()) + [PROOF[1:]] for p in v})

    def head(parts):
        skin = H.A.decode_rgba(src("character/" + parts[0] + ".blp")).convert("RGB")
        im = skin.crop((skin.height, 0, skin.width, skin.height)).convert("RGBA").resize((512, 512), Image.Resampling.BICUBIC)
        for p in parts[1:]:
            im.alpha_composite(H.A.decode_rgba(src("character/" + p + ".blp")).resize((512, 512), Image.Resampling.BICUBIC))
        out = Image.new("RGB", (1024, 512))
        out.paste(skin.crop((0, 0, skin.height, skin.height)).resize((512, 512), Image.Resampling.BICUBIC), (0, 0))
        out.paste(im.convert("RGB"), (512, 0))
        return out
    real = [v["path"] for k, v in load("alias").items() if "%d" % PROOF[0] in k][0]
    a = H.A.decode_rgba(src(real)).convert("RGB").resize((1024, 512), Image.Resampling.BICUBIC).crop((512, 0, 1024, 512))
    b = head(PROOF[1:]).crop((512, 0, 1024, 512))
    print("proof: look %d put together against Legion's own head, mean difference %.2f" % (
        PROOF[0], np.abs(np.asarray(a).astype(float) - np.asarray(b).astype(float)).mean()))
    os.makedirs(OUT + "/src/composed", exist_ok=True)
    name = {j["extra"]: n for n, j in every().items()}
    for e, parts in PARTS.items():
        im = head(parts)
        if e in GREEN:              # one factor per channel, for what has the hue of Legion's skin: hair, mouth and eyes stay
            x = np.asarray(im).astype(float)
            skin = np.median(x[int(512 * 0.35):int(512 * 0.6), 512 + 160:512 + 300].reshape(-1, 3), 0)
            old = np.asarray(N.today(name[e]).resize((256, 256), Image.Resampling.BOX)).astype(float)
            want = np.median(old[GREEN[e][1]:GREEN[e][3], GREEN[e][0]:GREEN[e][2]].reshape(-1, 3), 0)

            def hue(q):
                return q / np.maximum(q.sum(-1, keepdims=True), 24)
            like = np.exp(-(np.abs(hue(x) - hue(skin)).max(-1) / 0.12) ** 2)[..., None]
            im = Image.fromarray(np.clip(x * (1 + (want / skin - 1) * like), 0, 255).astype(np.uint8), "RGB")
            print("look %d: skin %s -> %s" % (e, skin.astype(int), want.astype(int)))
        im.save("%s/src/composed/%d.png" % (OUT, e))


def choose():
    J, same, verdict, out = every(), load("alias"), load("judge"), {}
    by = {j["extra"]: n for n, j in J.items()}
    for n, v in same.items():
        out[n] = {"path": v["path"], "why": "the same look under another number", "clothes": v["off"] is not None}
    for n, v in verdict.items():
        if "own" in v and "donor" in v and v["donor"] - v["own"] > MARGIN:
            out[n] = {"path": J[n]["path"], "why": "Legion's own fits better than the donor"}
    ask = [(n, j["sex"], j["path"], j["donor"]) for n, j in J.items()
           if j["race"] == 10 and "donor" in j and n not in out and src(j.get("path")) and not j.get("differs")]
    seen = Counter()
    for n, (now, own, donor) in N.pool(eyes, ask, 8):
        seen["today %s, own %s, donor %s" % (now, own, donor)] += 1
        if now == own != donor and verdict[n]["own"] - verdict[n]["donor"] < 10:
            out[n] = {"path": J[n]["path"], "why": "the donor's eyes have another colour"}
    print("blood elves' eyes:", dict(seen))
    for e in BY_EYE + SAME_LOOK:
        out[by[e]] = {"path": J[by[e]]["path"], "why": "Legion's own, looked at"}
    for e in PARTS:
        out[by[e]] = {"path": "composed/%d.png" % e, "why": "put together from Legion's parts", "head only": True}
    for v in out.values():
        assert src(v["path"]), v
    save("choice", out)
    for k, v in sorted(Counter(v["why"] for v in out.values()).items()):
        print("%6d  %s" % (v, k))


if __name__ == "__main__":
    {"alias": alias, "judge": judge, "compose": compose, "choose": choose}[sys.argv[1]]()
