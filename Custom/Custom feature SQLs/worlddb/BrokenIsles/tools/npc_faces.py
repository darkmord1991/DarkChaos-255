#!/usr/bin/env python3
"""New skins for the NPCs that are already in the game: same file names, a face that fits our high-resolution models.

    python npc_faces.py plan       which skins can be made -> K:/tmp/npc_faces/plan.json, names.txt
    python npc_faces.py extract    retail's large skins, local client only, no network -> src/
    python npc_faces.py measure    are the clothes the same? who has the same face, where retail's own skin does not help?
    python npc_face_choice.py ...  alias, judge, compose, choose: the head where neither number nor side view settles it
    python npc_faces.py bare       where the body stays: which plain skin shows on it, and a donor of that colour
    python npc_faces.py make       the new skins -> stage/textures/BakedNpcTextures/<the name the table has today>
    python npc_faces.py check      every staged file: format, mips, another face than today, body as intended
    python npc_faces.py seams      the step in colour at the neck, before and after, against skins that are all retail's

Writes only to K:/tmp/npc_faces. Why and how the face is made: legion_heads.py. No table changes: a skin keeps its name
(BakeName). The body comes from retail's large skin when it shows the same clothes as our present skin, else from our
present skin, with its bare parts in retail's paint (npc_bare_skin.py): an NPC must not change its armour because its face
is mended.
"""
import csv
import hashlib
import json
import os
import subprocess
import sys
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
CSV_DIR = os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", "CSV DBC"))
W735 = "K:/tmp/legion_step0/wago_735"
WE = "K:/Dark-Chaos/wow.export-main"
LISTFILE = WE + "/tools/.casc-cache/community-listfile.csv"
INSTALL = "K:/UntouchedClients/World of Warcraft 12.07"
NOCDN = "K:/tmp/pandaria_step2/shadopan/tools/nocdn.js"
OUT = "K:/tmp/npc_faces"
STAGE = OUT + "/stage/textures/BakedNpcTextures"
OURS = "patch-x.mpq"     # the new skins in the test client: never read them back as "today's"
RACES = (1, 2, 3, 4, 5, 6, 7, 8, 10, 11)
KEYS = ("SkinID", "FaceID", "HairStyleID", "HairColorID")


def table(path):
    with open(path, encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


def plan():
    used = {int(r["ExtendedDisplayInfoID"] or 0) for r in table(CSV_DIR + "/CreatureDisplayInfo.csv")} - {0}
    files = defaultdict(list)
    for r in table(W735 + "/TextureFileData.csv"):
        files[int(r["MaterialResourcesID"])].append(int(r["FileDataID"]))
    legion = {int(r["ID"]): r for r in table(W735 + "/CreatureDisplayInfoExtra.csv")}
    n, by_name, left = Counter(), defaultdict(list), []
    for r in table(CSV_DIR + "/CreatureDisplayInfoExtra.csv"):
        e, race, sex, name = int(r["ID"]), int(r["DisplayRaceID"]), int(r["DisplaySexID"]), r["BakeName"].strip().lower()
        if e not in used or race not in RACES:
            if name and e in used:
                by_name[name].append((e, race, sex, 0, ""))
            continue
        n["looks of the ten races"] += 1
        x, why = legion.get(e), ""
        hd = files.get(int(x["HDBakeMaterialResourcesID"] or 0)) if x else None
        if not name:
            why = "no skin file today"
        elif not x:
            why = "not in 7.3.5"
        elif (int(x["DisplayRaceID"]), int(x["DisplaySexID"])) != (race, sex):
            why = "other race or sex in 7.3.5"
        elif not hd:
            why = "no large skin in 7.3.5"
        if why:
            n["left out: " + why] += 1
            left.append((e, race, sex, name, why))
        differs = ",".join(k for k in KEYS if x and not why and r[k] != x[k])
        if differs:
            n["other look in 7.3.5: " + differs] += 1
        if name:
            by_name[name].append((e, race, sex, 0 if why else hd[0], differs))
    small = {e: (files.get(int(x["BakeMaterialResourcesID"] or 0)) or [0])[0] for e, x in legion.items()}
    want = {f for v in by_name.values() for e, _r, _s, f, _d in v if f}
    want |= {small[e] for v in by_name.values() for e, _r, _s, f, _d in v if f and small[e]}
    path = {}
    with open(LISTFILE, encoding="utf-8", errors="replace") as fh:
        for line in fh:
            i, _s, p = line.rstrip("\n").partition(";")
            if i.isdigit() and int(i) in want:
                path[int(i)] = p
    jobs = {}
    for name, v in sorted(by_name.items()):
        good = [x for x in v if x[3] in path]
        if not good:
            continue
        if len({x[1:3] for x in v}) > 1:
            n["left out: one file for two races or sexes"] += len(good)
            left += [(x[0], x[1], x[2], name, "one file for two races or sexes") for x in good]
            continue
        best = min(good, key=lambda x: (bool(x[4]), x[0]))
        jobs[name] = {"extra": best[0], "race": best[1], "sex": best[2], "file": best[3], "path": path[best[3]], "looks": len(v),
                      "differs": best[4], "small": path.get(small[best[0]], "")}
        n["looks covered"] += len(v)
        n["files used by more than one look"] += len(v) > 1
    n["skins to make"], n["retail files"] = len(jobs), len({j["file"] for j in jobs.values()})
    os.makedirs(OUT, exist_ok=True)
    with open(OUT + "/plan.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump({"jobs": jobs, "left": left}, fh, indent=0)
    with open(OUT + "/names.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("".join(p + "\n" for p in sorted({p for j in jobs.values() for p in (j["path"], j["small"]) if p})))
    for k, v in sorted(n.items()):
        print("%6d  %s" % (v, k))


def extract(parts=3):
    with open(OUT + "/names.txt", encoding="utf-8") as fh:
        names = [x for x in fh.read().split("\n") if x and not os.path.exists(OUT + "/src/" + x)]
    env, runs = dict(os.environ, NODE_OPTIONS="--require " + NOCDN), []
    for k in range(parts):
        lst = "%s/names_%d.txt" % (OUT, k)
        with open(lst, "w", encoding="utf-8", newline="\n") as fh:
            fh.write("\n".join(names[k::parts]) + "\n")
        log = open("%s/extract_%d.log" % (OUT, k), "w", encoding="utf-8")
        runs.append(subprocess.Popen(["node", "tools/casc-extract.js", "extract", "--install", INSTALL, "--product", "wow",
                                      "--names-file", lst, "--out", OUT + "/src"], cwd=WE, env=env, stdin=subprocess.DEVNULL,
                                     stdout=log, stderr=subprocess.STDOUT))
    print("exit codes", [r.wait() for r in runs])
    print("wanted %d, still missing %d" % (len(names), sum(not os.path.exists(OUT + "/src/" + x) for x in names)))


SAME_PERSON = 8         # mean difference between our side-view face and the one retail has for the same NPC (looked at)


def pool(fn, items, chunk=64):
    from concurrent.futures import ProcessPoolExecutor
    with ProcessPoolExecutor(12) as ex:
        return list(ex.map(fn, items, chunksize=chunk))


def today(name, _arch=[]):
    """the skin before this tool, from the test client's archives (read only, without our own); None when it is not there"""
    import legion_heads as H
    if not _arch:
        _arch.append(H.archives(skip=(OURS,)))
    try:
        return H.client_image(_arch[0], "textures\\BakedNpcTextures\\" + name)
    except SystemExit:
        return None


def measure_one(job):
    """(name, size today, likeness of the two bodies, small picture of today's side-view face)"""
    import numpy as np
    from PIL import Image
    import legion_heads as H
    name, src, own = job
    now = today(name)
    if now is None:
        return name, None, None, None, None
    small = np.asarray(now.resize((128, 128), Image.Resampling.BOX)).astype(float)
    face, like = small[80:, :56].astype(np.uint8), None
    if src:
        hd = H.A.decode_rgba(OUT + "/src/" + src).convert("RGB")
        body = np.asarray(hd.crop((0, 0, hd.height, hd.height)).resize((128, 128), Image.Resampling.BOX)).astype(float)
        m = np.ones((128, 128), bool)
        m[80:, :64] = False
        like = float(np.corrcoef(small[m].ravel(), body[m].ravel())[0, 1])
    off = None          # retail's small skin of this NPC has the same side view as ours: is it the same person?
    if own and os.path.exists(OUT + "/src/" + own):
        s = H.A.decode_rgba(OUT + "/src/" + own).convert("RGB")
        if s.width == s.height:
            s = np.asarray(s.resize((128, 128), Image.Resampling.BOX)).astype(float)[80:, :56]
            off = round(float(np.abs(s - small[80:, :56]).mean()), 2)
    return name, now.size, like, face, off


def measure():
    """likeness of the bodies; a donor with the same side-view face for looks whose own large skin is missing or different"""
    import numpy as np
    with open(OUT + "/plan.json", encoding="utf-8") as fh:
        P = json.load(fh)
    jobs, extra = P["jobs"], {}
    for name in [n for n, j in jobs.items() if not os.path.exists(OUT + "/src/" + j["path"])]:
        extra[name] = dict(jobs.pop(name), why="retail's file is not in the local client")
    for e, race, sex, name, why in P["left"]:
        if name and name not in jobs:
            extra[name] = {"extra": e, "race": race, "sex": sex, "looks": 0, "why": why}
        if name in extra and "path" not in extra[name]:
            extra[name]["looks"] += 1
    got = pool(measure_one, [(n, j["path"], j["small"]) for n, j in jobs.items()] + [(n, None, None) for n in extra])
    face = {n: f.astype(float) for n, _s, _l, f, _o in got if f is not None}
    size, like = {n: s for n, s, _l, _f, _o in got}, {n: v for n, _s, v, _f, _o in got}
    own = {n: o for n, _s, _l, _f, o in got}
    n = Counter("size today %s" % (s,) for s in size.values())
    with open(OUT + "/big_today.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump({x: v for x, v in size.items() if v and v[0] > 256}, fh, indent=0)
    group = defaultdict(list)
    for name, j in jobs.items():
        j["like"], j["own"] = like[name], own[name]
        if name in face and own[name] is not None and own[name] <= SAME_PERSON:
            group[j["race"], j["sex"]].append(name)
    block = {k: np.stack([face[x] for x in v]) for k, v in group.items()}
    skin = {k: np.median(v[:, 8:40, 6:34].reshape(len(v), -1, 3), 1) for k, v in block.items()}
    for name, j in list(jobs.items()) + list(extra.items()):
        special = name in extra or own[name] is None or own[name] > SAME_PERSON
        if not special or name not in face:
            continue
        k = (j["race"], j["sex"])
        d = np.abs(block[k] - face[name]).mean((1, 2, 3))
        cheek = np.abs(skin[k] - np.median(face[name][8:40, 6:34].reshape(-1, 3), 0)).max(1)
        i = int((d + cheek / 2).argmin())
        if name in jobs and own[name] is not None and own[name] <= d[i] + 2:
            continue
        j["donor"], j["donor_off"], j["size"] = jobs[group[k][i]]["path"], round(float(d[i]), 2), size[name]
        j["donor_skin"] = round(float(cheek[i]), 1)
    with open(OUT + "/measured.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump({"jobs": jobs, "extra": extra, "not in the client": sorted(x for x in size if size[x] is None)}, fh, indent=0)
    for k, v in sorted(n.items()):
        print("%6d  %s" % (v, k))
    print("side view against retail's own:", dict(sorted(Counter(
        "none" if o is None else "<=%d" % next(t for t in (1, 2, 3, 4, 6, 8, 12, 20, 40, 300) if o <= t)
        for x, o in own.items() if x in jobs).items())))
    bins = Counter("%.1f" % (int(j["like"] * 10) / 10) for j in jobs.values() if j["like"] is not None)
    print("body likeness", dict(sorted(bins.items())))
    off = sorted((j["donor_off"], name) for name, j in list(jobs.items()) + list(extra.items()) if "donor" in j)
    print("donor searches", len(off), "difference of the faces:", [o[0] for o in off[::max(1, len(off) // 30)]])


SAME_CLOTHES = 0.80     # look 20447 has other armour in Legion at 0.78; above this only the skin is painted anew
NEARLY_SAME = 0.70      # the same where only the paint of the skin is another (looked at: 11 orcs)
SAME_SKIN = 30          # difference of the cheeks' colour; `bare` finds a donor of the right colour or recolours the face
SAME_FACE = 22          # mean difference of the side-view faces; up to here somebody close (all looked at from 14 on)
OWN_FACE = 26           # the same for the NPC's own face in Legion: a beard or paint may be new, it is still that NPC


def neck(race, sex):
    """texture places on both sides of the seam between head and body [(head u, v), (body u, v)]. Seams to ears, eyes and hair
    do not count: only the body's chest area is the neck's other side"""
    import struct
    import numpy as np
    import legion_heads as H
    arch, n = H.archives(), H.NAMES[race] + H.SEX[sex]
    m, k = (H.A.stage.read(arch, "Character\\%s\\%s\\%s" % (H.NAMES[race], H.SEX[sex], n + x)) for x in (".m2", "00.skin"))
    nv, ov = struct.unpack_from("<II", m, 0x3C)
    a = np.frombuffer(m, np.dtype([("p", "<3f4"), ("x", "V20"), ("t", "<2f4"), ("u", "<2f4")]), nv, ov)
    ni, oi, _nt, ot, _nb, _ob, ns, os_ = struct.unpack_from("<8I", k, 4)
    idx, tri, use = np.frombuffer(k, "<u2", ni, oi), np.frombuffer(k, "<u2", _nt, ot), set()
    for i in range(ns):
        q = struct.unpack_from("<6H", k, os_ + 48 * i)
        if q[0] == 0:
            use |= set(idx[tri[q[4] + (q[1] << 16):][:q[5]]].tolist())
    v = np.array(sorted(use))
    uv, at = a["t"][v], a["p"][v]
    head, out = (uv[:, 0] < 0.5) & (uv[:, 1] > 0.625), []
    chest = (uv[:, 0] % 1 >= 0.5) & (uv[:, 1] % 1 <= 0.375)
    for i in np.where(head)[0]:
        d = np.abs(at[chest] - at[i]).max(1)
        if d.min() < 1e-3:
            out.append((uv[i].tolist(), uv[chest][d.argmin()].tolist()))
    return out


def tones(im, places):
    import numpy as np
    from PIL import Image
    a = np.asarray(im.resize((256, 256), Image.Resampling.BOX)).astype(float)
    return np.array([a[min(255, int(v % 1 * 256)), min(255, int(u % 1 * 256))] for u, v in places])


def lab(a):
    import numpy as np
    a = a / 255.0
    a = np.where(a > 0.04045, ((a + 0.055) / 1.055) ** 2.4, a / 12.92)
    a = a @ np.array([[0.4124, 0.3576, 0.1805], [0.2126, 0.7152, 0.0722], [0.0193, 0.1192, 0.9505]]).T / np.array([0.9505, 1, 1.089])
    f = np.where(a > 0.008856, np.cbrt(a), 7.787 * a + 16 / 116)
    return np.stack([116 * f[..., 1] - 16, 500 * (f[..., 0] - f[..., 1]), 200 * (f[..., 1] - f[..., 2])], -1)


def seam_one(job):
    """(name, is the body retail's, step at the neck, how much of the neck's other side is bare skin)"""
    import numpy as np
    from PIL import Image
    import legion_heads as H
    import npc_bare_skin as B
    name, race, sex, ours, pairs, bare = job
    im = H.A.decode_rgba(STAGE + "/" + name).convert("RGB")
    share = 1.0
    if ours:
        a = B.swap(today(name), race, sex, bare["old"], bare["want"], 256)[1][..., 0]
        on = [a[min(255, int(v % 1 * 256)), min(255, int(u % 1 * 256))] > 0.6 for _h, (u, v) in pairs]
        share = float(np.mean(on))
        if sum(on) < max(3, len(pairs) // 5):
            return name, ours, None, share
        pairs = [p for p, x in zip(pairs, on) if x]
    head, body = (np.median(lab(tones(im, [p[i] for p in pairs])), 0) for i in (0, 1))
    return name, ours, float(np.linalg.norm(head - body)), share


def seams():
    """every skin with today's body, and every 12th with retail's: is the step at the neck larger than in retail's own art?"""
    import numpy as np
    jobs, _n, _left = jobs_to_make()
    pairs = {(r, s): neck(r, s) for r in RACES for s in (0, 1)}
    todo = [x for x in sorted(jobs.items()) if not x[1][4]] + [x for x in sorted(jobs.items()) if x[1][4]][::12]
    got = pool(seam_one, [(n, j[1], j[2], not j[4], pairs[j[1:3]], BARE.get(n)) for n, j in todo], 16)
    step = defaultdict(list)
    for name, ours, d, _share in got:
        if d is not None:
            step[jobs[name][1:3], ours].append((d, jobs[name][0]))
    for k in sorted({k for k, _o in step}):
        a, b = (np.array([x[0] for x in step[k, o]] or [np.nan]) for o in (True, False))
        print("race %2d sex %d  today's body %4d: median %5.1f, highest %5.1f %-32s  retail's body: median %5.1f, 90%% %5.1f" % (
            *k, len(step[k, True]), np.median(a), a.max(), [x[1] for x in sorted(step[k, True], reverse=True)[:4]], np.median(b), np.percentile(b, 90)))
    a = np.array([x[0] for k, v in step.items() if k[1] for x in v])
    print("today's body: %d with a bare neck, median %.1f, above 12: %d, above 20: %d; %d with a covered neck" % (
        len(a), np.median(a), (a > 12).sum(), (a > 20).sum(), sum(d is None for _n, _o, d, _s in got)))


BARE = {}


def bare():
    """bare.json: skins that keep today's body -> the number of its plain skin, retail's number to paint, the head to use"""
    import numpy as np
    import npc_bare_skin as B
    if not os.path.exists(B.OUT + "/1_0.npz"):
        B.plains(WE, INSTALL, NOCDN)
    if os.path.exists(OUT + "/bare.json"):
        os.remove(OUT + "/bare.json")
    jobs, _n, _left = jobs_to_make()
    M = measured()
    every = dict(M["jobs"], **M["extra"])
    number = {(int(r["RaceID"]), int(r["SexID"]), int(r["ColorIndex"])): r["TextureName_1"].lower().split("skin00_")[-1][:-4].replace("_hd", "")
              for r in table(CSV_DIR + "/CharSections.csv") if r["BaseSection"] == "0"}
    skin = {int(r["ID"]): int(r["SkinID"]) for r in table(CSV_DIR + "/CreatureDisplayInfoExtra.csv")}
    todo = [(n, j) for n, j in sorted(jobs.items()) if not j[4]]
    got, n = {}, Counter()
    for name, old, head in pool(B.evidence, [(n, j[1], j[2], today, OUT + "/src/" + j[3]) for n, j in todo], 8):
        e, race, sex = jobs[name][:3]
        if max(old.values()) < B.ENOUGH and (every[name].get("like") or 0) >= NEARLY_SAME:
            got[name] = {"whole": every[name]["path"]}      # a skin colour newer than the old archives: nothing to swap
            n["no old plain skin of this colour: retail's skin as a whole"] += 1
            continue
        o = B.colour(old, head, number.get((race, sex, skin[e])))
        want = o if "new_" + o in B.plain(race, sex) else head
        if "old_" + o not in B.plain(race, sex):        # a colour that only retail has: the nearest old skin finds the bare parts
            o = max(old, key=old.get)
        got[name] = {"old": o, "want": want, "have": head, "head": jobs[name][3], "sure": max(old.values())}
        n["the head has the body's skin colour" if want == head else "the head has another skin colour"] += 1
    # a donor of the right skin colour, when its face is about as close
    wrong = {x: v for x, v in got.items() if "want" in v and "donor" in every[x] and v["want"] != v["have"]
             and B.far(*jobs[x][1:3], v["want"], v["have"]) >= 6}
    kinds = {jobs[x][1:3] + (v["want"],) for x, v in wrong.items()}
    group = defaultdict(list)
    for x, j in M["jobs"].items():
        k = (j["race"], j["sex"], number.get((j["race"], j["sex"], skin[j["extra"]])))
        if k in kinds and j["own"] is not None and j["own"] <= SAME_PERSON:
            group[k].append(x)
    face = {x: f.astype(float) for x, _s, _l, f, _o in
            pool(measure_one, [(x, None, None) for x in sorted({y for v in group.values() for y in v} | set(wrong))]) if f is not None}
    for x, v in wrong.items():
        others = group[jobs[x][1:3] + (v["want"],)]
        off = [float(np.abs(face[y] - face[x]).mean()) for y in others]
        i = int(np.argmin(off)) if off else 0
        if off and off[i] <= min(SAME_FACE, every[x]["donor_off"] + 5):
            v["head"], v["have"] = M["jobs"][others[i]]["path"], v["want"]
            n["of these: another donor, with the right colour"] += 1
    with open(OUT + "/bare.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump(got, fh, indent=0, sort_keys=True)
    for k, v in sorted(n.items()):
        print("%6d  %s" % (v, k))


def measured():
    """measured.json with the decisions of npc_face_choice.py: these skins get that head and need no donor"""
    with open(OUT + "/measured.json", encoding="utf-8") as fh:
        M = json.load(fh)
    if os.path.exists(OUT + "/choice.json"):
        with open(OUT + "/choice.json", encoding="utf-8") as fh:
            choice = json.load(fh)
        for name, c in choice.items():
            j = M["jobs" if name in M["jobs"] else "extra"][name]
            for k in ("donor", "donor_off", "donor_skin"):
                j.pop(k, None)
            if c["path"] != j.get("path"):          # the clothes: equal small skins, or not known -> today's body
                j["like"] = 1.0 if c.get("clothes") else 0.0
            j["path"], j["own"], j["chosen"] = c["path"], None, c["why"]
    return M


def jobs_to_make():
    """name -> (extra, race, sex, head file, body file or None = keep today's)"""
    M = measured()
    with open(OUT + "/big_today.json", encoding="utf-8") as fh:
        big = json.load(fh)
    out, n, left = {}, Counter(), []
    for name, j in list(M["jobs"].items()) + list(M["extra"].items()):
        if "donor" in j:
            if j["donor_off"] > SAME_FACE or j["donor_skin"] > SAME_SKIN:
                n["left out: nobody in Legion has this face"] += 1
                left.append((j["extra"], name, j["donor_off"]))
                continue
            head, body, kind = j["donor"], None, "face of a donor, body of today"
        elif (j["own"] or 0) > OWN_FACE:
            n["left out: nobody in Legion has this face"] += 1
            left.append((j["extra"], name, j["own"]))
            continue
        elif j["like"] < SAME_CLOTHES:
            head, body, kind = j["path"], None, "own face, body of today (other clothes in Legion)"
        elif name in big:
            head, body, kind = j["path"], j["path"], "own face, retail's body with the finer detail of today's"
        else:
            head, body, kind = j["path"], j["path"], "own face, retail's body"
        out[name] = (j["extra"], j["race"], j["sex"], head, body, max(512, big.get(name, (0,))[0]), name in big)
        n[kind + (" (npc_face_choice.py)" if "chosen" in j else "")] += 1
    if os.path.exists(OUT + "/bare.json"):
        with open(OUT + "/bare.json", encoding="utf-8") as fh:
            BARE.update(json.load(fh))
        for name in [x for x, j in out.items() if not j[4]]:
            whole = BARE[name].get("whole")
            out[name] = out[name][:3] + ((whole, whole) if whole else (BARE[name]["head"], None)) + out[name][5:]
    return out, n, left


def make_batch(arg):
    batch, bare_of = arg
    import numpy as np
    from PIL import Image
    import legion_heads as H
    import npc_bare_skin as B
    A, pid = H.A, os.getpid()
    raw = "%s/raw/%d" % (OUT, pid)
    os.makedirs(raw, exist_ok=True)
    lines, notes, maps = [], [], {}
    for i, (name, (_extra, race, sex, head, body, size, sharp)) in enumerate(batch):
        if (race, sex) not in maps:
            m = np.load("%s/maps/%d_%d.npz" % (H.HEADS, race, sex))
            maps[race, sex] = m["u"], m["v"]
        hd = H.decode(OUT + "/src/" + head).convert("RGB")
        assert hd.width == 2 * hd.height, (name, hd.size)
        old, sheet = today(name), hd.crop((hd.height, 0, hd.width, hd.height))
        if body:
            b = hd if body == head else H.decode(OUT + "/src/" + body).convert("RGB")
            pic = b.crop((0, 0, b.height, b.height))
        else:
            q = bare_of[name]
            pic = B.swap(old, race, sex, q["old"], q["want"], size)[0]
            sheet = B.recolour(sheet, race, sex, q["have"], q["want"])
        pic = pic.resize((size, size), Image.Resampling.BICUBIC) if pic.size != (size, size) else pic.copy()
        if body and sharp:          # retail's colours, and what today's skin shows finer than 256 pixels
            full = old.resize((size, size), Image.Resampling.BICUBIC)
            soft = full.resize((256, 256), Image.Resampling.BOX).resize((size, size), Image.Resampling.BICUBIC)
            pic = Image.fromarray(np.clip(np.asarray(pic).astype(float) + np.asarray(full) - np.asarray(soft).astype(float),
                                          0, 255).astype(np.uint8), "RGB")
        u, v = maps[race, sex]
        face = Image.fromarray(A.sample(sheet, u, v).astype(np.uint8), "RGB")
        k = size // 512
        face = face.resize((A.BLOCK_W * k, A.BLOCK_H * k), Image.Resampling.BOX if k == 1 else Image.Resampling.BICUBIC)
        pic.paste(face, (0, A.BLOCK_TOP * k))
        # is today's face the front view already? then the file is right and stays
        a, c = (np.asarray(x.resize((64, 48), Image.Resampling.BOX).convert("L")).astype(float).ravel()
                for x in (face, old.crop((0, old.height * 5 // 8, old.width // 2, old.height))))
        notes.append((name, round(float(np.corrcoef(a, c)[0, 1]), 3)))
        path = "%s/%d.rgba" % (raw, i)
        with open(path, "wb") as fh:
            fh.write(pic.convert("RGBA").tobytes())
        lines.append("%s;%d;%s/%s\n" % (path, size, STAGE, name))
    with open(raw + "/list.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.writelines(lines)
    subprocess.run(["node", os.path.join(HERE, "legion_dxt1.js"), raw + "/list.txt"], check=True, stdout=subprocess.DEVNULL,
                   stdin=subprocess.DEVNULL)
    for i in range(len(batch)):
        os.remove("%s/%d.rgba" % (raw, i))
    return notes


def make():
    """[number]: only so many, spread over the list; a skin is made again when its recipe changed or with --again"""
    import legion_heads as H
    os.makedirs(STAGE, exist_ok=True)
    jobs, n, left = jobs_to_make()
    maps = {}
    for x in RACES:
        for s in (0, 1):
            with open("%s/maps/%d_%d.npz" % (H.HEADS, x, s), "rb") as fh:
                maps[x, s] = hashlib.md5(fh.read()).hexdigest()[:8]
    recipe, done = {x: json.dumps([v, maps[v[1:3]], BARE.get(x)]) for x, v in jobs.items()}, {}
    if os.path.exists(OUT + "/made.json"):
        with open(OUT + "/made.json", encoding="utf-8") as fh:
            done = json.load(fh)
    todo = [x for x in sorted(jobs.items()) if "--again" in sys.argv or done.get(x[0]) != recipe[x[0]]
            or not os.path.exists(STAGE + "/" + x[0])]
    for x in set(os.listdir(STAGE)) - set(jobs):        # made earlier, now left out
        os.remove(STAGE + "/" + x)
    if len(sys.argv) > 2 and sys.argv[2].isdigit():
        todo = todo[::max(1, len(todo) // int(sys.argv[2]))]
    notes = sum(pool(make_batch, [(todo[i:i + 50], {x[0]: BARE.get(x[0]) for x in todo[i:i + 50]})
                             for i in range(0, len(todo), 50)], 1), [])
    done.update({x[0]: recipe[x[0]] for x in todo})
    with open(OUT + "/made.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump({x: v for x, v in sorted(done.items()) if x in jobs}, fh, indent=0)
    known = {}
    if os.path.exists(OUT + "/likeness.json"):
        with open(OUT + "/likeness.json", encoding="utf-8") as fh:
            known = json.load(fh)
    known.update(notes)
    with open(OUT + "/likeness.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump(known, fh, indent=0, sort_keys=True)
    with open(OUT + "/left_out.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump(left, fh, indent=0)
    for k, v in sorted(n.items()):
        print("%6d  %s" % (v, k))
    print("made now", len(todo), "staged", len(os.listdir(STAGE)), "of", len(jobs))
    print("today's face like the new one, highest:", sorted(known.items(), key=lambda x: -x[1])[:5])


def check_one(job):
    """problems of one staged file: format, every mip in its place, really another face, body as intended"""
    import struct
    import numpy as np
    from PIL import Image, ImageFilter
    import legion_heads as H
    import npc_bare_skin as B
    (name, (_extra, race, sex, _head, body, size, _sharp)), q = job
    path, bad = STAGE + "/" + name, []
    if not os.path.exists(path):
        return name, ["missing"]
    with open(path, "rb") as fh:
        d = fh.read()
    if d[:4] != b"BLP2" or tuple(d[8:12]) != (2, 0, 0, 1) or struct.unpack_from("<II", d, 12) != (size, size):
        return name, ["header"]
    off, length, at, s = struct.unpack_from("<16I", d, 20), struct.unpack_from("<16I", d, 84), 1172, size
    for k in range(size.bit_length()):
        want = max(1, s // 4) ** 2 * 8
        if (off[k], length[k]) != (at, want):
            bad.append("mip %d" % k)
        at, s = at + want, s >> 1
    if at != len(d) or any(length[size.bit_length():]):
        bad.append("length")
    new, old = (x.convert("L").resize((128, 128), Image.Resampling.BOX) for x in (H.A.decode_rgba(path), today(name)))
    new, old = np.asarray(new).astype(float), np.asarray(old).astype(float)
    if np.corrcoef(new[80:, :56].ravel(), old[80:, :56].ravel())[0, 1] > 0.8:
        bad.append("face as before")
    if new[80:, :56].std() < 4:
        bad.append("face without a picture")
    m = np.ones((128, 128), bool)
    m[80:, :] = False
    if not body:            # outside the bare skin it is today's body
        a = B.swap(today(name), race, sex, q["old"], q["want"], 256)[1][..., 0]
        a = np.asarray(Image.fromarray((a * 255).astype(np.uint8)).filter(ImageFilter.MaxFilter(5)).resize((128, 128), Image.Resampling.BOX))
        if (m & (a == 0)).any() and np.abs(new - old)[m & (a == 0)].mean() > 4:
            bad.append("clothes changed")
    return name, bad


def check():
    jobs, _n, _left = jobs_to_make()
    got = pool(check_one, [(x, BARE.get(x[0])) for x in sorted(jobs.items())])
    n = Counter(b.split(" ")[0] if b.startswith("mip") else b for _x, v in got for b in v)
    extra = set(os.listdir(STAGE)) - set(jobs)
    print("skins", len(got), "problems", dict(n), "files nobody asked for", len(extra))
    print("%.2f GB" % (sum(os.path.getsize(STAGE + "/" + f) for f in os.listdir(STAGE)) / 1e9))
    for name, v in [x for x in got if x[1]][:20]:
        print("  ", name, jobs[name][:3], v)


if __name__ == "__main__":
    {"plan": plan, "extract": extract, "measure": measure, "bare": bare, "make": make, "check": check, "seams": seams}[sys.argv[1]]()
