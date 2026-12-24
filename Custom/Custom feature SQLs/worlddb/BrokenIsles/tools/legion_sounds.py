#!/usr/bin/env python3
"""Broken Isles: the creature sounds, voices and sound kits the staged import names and we lack. Staged output only.

    python legion_sounds.py plan     what is needed -> K:/tmp/legion_step1/sounds/plan.json, report.md, voice_lines.json
    python legion_sounds.py files    the sound files from the local retail clients (network blocked) -> client/, not_local.txt
    python legion_sounds.py rows     dbc_rows/*.csv (our column order), map.json, staged_sounds.json, all checks; ends with 1 on a problem

Needs come from: the displays and models of looks/dbc_rows, the sound events of the baked models, creature_text of the staged SQL and
the sound kits the spell visuals play (spell_kits.json, grown from visuals_report.md).
Rows are Legion's (7.3.5, wago_735); what only a newer table has comes from the 12.1.7 decode of 2026-12-12.

Ids. Legion's id stays when no row of ours has it. A kit id of ours with the same files is used as it is; with other files the kit gets an
id from 440001 on. Footstep rows get ids from 22001 on, their group keeps Legion's number. Both start behind what an earlier zone
brought into the shared tables; a kit it gave another id is known by its name ("Legion kit n") and used again.

Loop flag 0x200: stays on a kit a LoopSoundID slot, a model event or a spell uses; a creature's other slots, voices, footsteps and texts
would never stop, so they get the kit without it (a second row when a kit is used both ways).
Footsteps: only terrain ids TerrainTypeSounds has; a higher one makes the client write outside its array at the start.
"""
import csv
import glob
import json
import os
import re
import shutil
import sqlite3
import struct
import subprocess
import sys
from collections import Counter, defaultdict

from legion_common import STAGE

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", ".."))
CSV_DIR = REPO + "/Custom/CSV DBC"
OUT, LOOKS = STAGE + "/sounds", STAGE + "/looks"
W735 = "K:/tmp/legion_step0/wago_735"
R1217 = "K:/Dark-Chaos/retailextracts/_npc_sounds_20261212"
STEPS735 = OUT + "/dl735/FootstepTerrainLookup.csv"      # wago.tools/db2/FootstepTerrainLookup/csv?build=7.3.5.26972 (2026-12-23)
RAW1217 = "K:/Dark-Chaos/retailextracts/_raw_npc_sounds_20261212/retail"
WE = "K:/Dark-Chaos/wow.export-main"
LISTFILE = WE + "/tools/.casc-cache/community-listfile.csv"
NOCDN = "K:/tmp/pandaria_step2/shadopan/tools/nocdn.js"
INSTALLS = ("K:/UntouchedClients/World of Warcraft 12.07", "I:/World of Warcraft")
VISUALS_REPORT = STAGE + "/visuals/visuals_report.md"
KIT_FRESH, STEP_FRESH = 440001, 22001
FLAG_MASK, LOOP = 0x1E29, 0x200
TYPES = {13: 14}            # birds: no kit of ours has this type; doodad
KEEPS_LOOP = {"loop", "event", "spell"}
RENAMED = {"SoundFidget_%d" % (i + 1): "SoundFidget_%d" % i for i in range(5)}
RENAMED.update({"CustomAttack_%d" % (i + 1): "CustomAttack_%d" % i for i in range(4)})
NOT_KITS = {"ID", "SoundFootstepID", "NPCSoundID", "CreatureImpactType", "FidgetDelaySecondsMin", "FidgetDelaySecondsMax",
            "CreatureSoundDataIDPet"}
EVENTS = (b"$DSL", b"$DSO", b"$SND")
MAGIC = (b"OggS", b"RIFF", b"ID3", b"\xff\xfb", b"\xff\xf3", b"\xff\xf2")
FILES = ["File_%d" % n for n in range(1, 11)]


def I(v):                                                                                                 # noqa: E743
    return int(float(v or 0))


def F(v):
    return ("%.6f" % float(v or 0)).rstrip("0").rstrip(".")


def read(path):
    with open(path, encoding="utf-8-sig", newline="") as fh:
        r = csv.DictReader(fh)
        return r.fieldnames, list(r)


def by_id(rows):
    return {I(r["ID"]): r for r in rows}


def norm(p):
    return p.replace("\\", "/").lower()


def stem(p):
    return os.path.splitext(norm(p).rsplit("/", 1)[-1])[0]


def load(name):
    with open(OUT + "/" + name, encoding="utf-8") as fh:
        return json.load(fh)


def save(name, data):
    with open(OUT + "/" + name, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(data, fh, indent=1, sort_keys=True, ensure_ascii=False)


def terrain_max():
    """highest TerrainTypeSounds id: the size of the client's array"""
    with open(REPO + "/Custom/DBCs/TerrainTypeSounds.dbc", "rb") as fh:
        b = fh.read()
    n, _fields, size = struct.unpack_from("<III", b, 4)
    return max(struct.unpack_from("<I", b, 20 + size * k)[0] for k in range(n))


def client_files():
    with open(LOOKS + "/client_inv.csv", encoding="utf-8") as fh:
        next(fh)
        return {norm(line.split(";")[1]) for line in fh if ";" in line}


def good(path):
    if not os.path.isfile(path) or os.path.getsize(path) < 64:
        return False
    with open(path, "rb") as fh:
        return fh.read(4).startswith(MAGIC)


# ---------------------------------------------------------------------------------------------------------------- needs
def looks_needs(have_csd, have_npc):
    """-> ({sound set: who}, {voice set: who}) the new display and model rows name in Legion and we lack"""
    want, voices = defaultdict(set), defaultdict(set)
    with open(LOOKS + "/out/p2_looks_map.json", encoding="utf-8") as fh:
        ours_of = json.load(fh)["creature_display"]
    new = set(by_id(read(LOOKS + "/dbc_rows/CreatureDisplayInfo.csv")[1]))
    new_models = set(by_id(read(LOOKS + "/dbc_rows/CreatureModelData.csv")[1]))
    disp, model = by_id(read(LOOKS + "/db2/CreatureDisplayInfo.csv")[1]), by_id(read(LOOKS + "/db2/CreatureModelData.csv")[1])
    for d, o in ours_of.items():
        r = disp.get(int(d))
        if o not in new or not r:
            continue
        for col, have, out in (("SoundID", have_csd, want), ("NPCSoundID", have_npc, voices)):
            if I(r[col]) and I(r[col]) not in have:
                out[I(r[col])].add("display %s" % d)
        m = model.get(I(r["ModelID"]))
        if m and I(m["SoundID"]) and I(m["SoundID"]) not in have_csd and I(r["ModelID"]) in new_models:     # else ours is used
            want[I(m["SoundID"])].add("model %s" % r["ModelID"])
    return want, voices


def event_needs():
    """kits the sound events of the baked models play"""
    out = defaultdict(set)
    for p in glob.glob(LOOKS + "/models/baked/**/*.m2", recursive=True):
        with open(p, "rb") as fh:
            b = fh.read()
        if b[:4] != b"MD20":
            continue
        n, o = struct.unpack_from("<II", b, 0x100)
        for k in range(n if o + 36 * n <= len(b) else 0):
            if b[o + 36 * k:o + 36 * k + 4] in EVENTS:
                s = struct.unpack_from("<I", b, o + 36 * k + 4)[0]
                if s:
                    out[s].add(norm(os.path.relpath(p, LOOKS + "/models/baked")))
    return out


def staged_texts():
    """(creature, group, id) of the creature_text rows of the staged SQL"""
    out = set()
    for p in glob.glob(STAGE + "/sql/*/07_*.sql"):
        inside = False
        with open(p, encoding="utf-8") as fh:
            for line in fh:
                if line.startswith("INSERT INTO `creature_text`"):
                    inside = True
                elif inside:
                    m = re.match(r"\((\d+),\s*(\d+),\s*(\d+),'", line)
                    if m:
                        out.add(tuple(map(int, m.groups())))
                    inside = not line.rstrip().endswith(";")
    return out


def text_needs(have_kits):
    """-> ({kit: who}, voices for lines the dump has no sound for, lines whose text has more than one voice)"""
    keys = staged_texts()
    db = sqlite3.connect("file:%s/db/legion548.sqlite?mode=ro" % STAGE, uri=True)
    rows = db.execute("SELECT entry, text_group, id, text, text_female, sound FROM creature_text").fetchall()
    said = defaultdict(set)
    for r in read(W735 + "/BroadcastText.csv")[1]:
        for t, s in ((r["Text_lang"], r["SoundKitID_0"]), (r["Text1_lang"], r["SoundKitID_1"])):
            if t and I(s):
                said[" ".join(t.split())].add(I(s))
    out, voices, unsure, seen = defaultdict(set), [], [], 0
    for e, g, i, text, _female, sound in rows:
        if (I(e), I(g), I(i)) not in keys:
            continue
        seen += 1
        who = "%d/%d/%d" % (I(e), I(g), I(i))
        if I(sound):
            if I(sound) not in have_kits:
                out[I(sound)].add(who)
            continue
        kits = said.get(" ".join((text or "").split()), ())
        if len(kits) == 1:
            k = min(kits)
            voices.append({"creature": I(e), "group": I(g), "id": I(i), "kit": k, "text": text})
            out[k].add(who + " (voice of the same text)")
        elif kits:
            unsure.append({"creature": I(e), "group": I(g), "id": I(i), "kits": sorted(kits), "text": text})
    print("staged creature_text rows %d, found in the source %d" % (len(keys), seen))
    return out, voices, unsure


def spell_needs():
    """kits the spell visuals play and we lack: what visuals_report.md lists, kept once seen (the report stops naming those it gets)"""
    p, kits = OUT + "/spell_kits.json", set()
    if os.path.exists(p):
        kits = set(load("spell_kits.json"))
    with open(VISUALS_REPORT, encoding="utf-8") as fh:
        part = fh.read().split("## Sound kits we do not hold", 1)[1]
    kits |= {int(x) for x in re.findall(r"\d+", part)}
    save("spell_kits.json", sorted(kits))
    return kits


# ---------------------------------------------------------------------------------------------------------------- plan
def plan():
    csd_h, csd_rows = read(CSV_DIR + "/CreatureSoundData.csv")
    have_csd, have_npc = by_id(csd_rows), by_id(read(CSV_DIR + "/NPCSounds.csv")[1])
    ours = by_id(read(CSV_DIR + "/SoundEntries.csv")[1])
    steps_ours = read(CSV_DIR + "/FootstepTerrainLookup.csv")[1]
    groups, step_ids = {I(r["CreatureFootstepID"]) for r in steps_ours}, {I(r["ID"]) for r in steps_ours}
    terrain = terrain_max()
    csd, npc = by_id(read(W735 + "/CreatureSoundData.csv")[1]), by_id(read(W735 + "/NpcSounds.csv")[1])
    kits, entries = by_id(read(W735 + "/SoundKit.csv")[1]), defaultdict(list)
    for r in read(W735 + "/SoundKitEntry.csv")[1]:
        entries[I(r["SoundKitID"])].append(r)
    kits_new, entries_new = by_id(read(R1217 + "/SoundKit.csv")[1]), defaultdict(list)
    for r in read(R1217 + "/SoundKitEntry.csv")[1]:
        entries_new[I(r["SoundKitID"])].append(r)
    retail_steps = {}
    for p in (R1217 + "/FootstepTerrainLookup.csv", STEPS735):           # 7.3.5 wins, group by group
        part = defaultdict(list)
        for r in read(p)[1]:
            part[I(r["CreatureFootstepID"])].append(r)
        retail_steps.update(part)

    uses, notes = defaultdict(lambda: defaultdict(set)), Counter()       # kit -> kind of use -> who
    P = {"csd": {}, "npc": {}, "steps": [], "kits": {}}
    gone = {"csd": {}, "npc": {}, "kits": {}, "steps": {}}

    def add_steps(g):
        if not g or g in groups:
            return g
        rows = [r for r in retail_steps.get(g, ()) if 0 <= I(r["TerrainSoundID"]) <= terrain]
        notes["footstep rows for terrain we do not have, left out"] += len(retail_steps.get(g, ())) - len(rows)
        if not rows:
            gone["steps"][g] = 1
            return 0
        groups.add(g)
        for r in sorted(rows, key=lambda r: I(r["ID"])):
            n = max([STEP_FRESH - 1] + [i for i in step_ids if i >= STEP_FRESH]) + 1 + len(P["steps"])
            assert n not in step_ids
            P["steps"].append({"ID": n, "CreatureFootstepID": g, "TerrainSoundID": I(r["TerrainSoundID"]),
                               "SoundID": I(r["SoundID"]), "SoundIDSplash": I(r["SoundIDSplash"])})
            for c in ("SoundID", "SoundIDSplash"):
                if I(r[c]):
                    uses[I(r[c])]["step"].add("footstep group %d" % g)
        return g

    def add_npc(i, who):
        if not i or i in have_npc or i in P["npc"]:
            return i
        if i not in npc:
            gone["npc"][i] = who
            return 0
        P["npc"][i] = [I(npc[i]["SoundID_%d" % n]) for n in range(4)]
        for s in P["npc"][i]:
            if s:
                uses[s]["voice"].add("voice set %d" % i)
        return i

    def add_csd(i, who):
        if not i or i in have_csd or i in P["csd"]:
            return i
        if i not in csd:
            gone["csd"][i] = who
            return 0
        src = csd[i]
        r = P["csd"][i] = {c: src[RENAMED.get(c, c)] for c in csd_h}
        r["SoundFootstepID"] = add_steps(I(r["SoundFootstepID"]))
        r["NPCSoundID"] = add_npc(I(r["NPCSoundID"]), "sound set %d" % i)
        r["CreatureSoundDataIDPet"] = add_csd(I(r["CreatureSoundDataIDPet"]), "pet of sound set %d" % i)
        for c in csd_h:
            if c not in NOT_KITS and I(r[c]):
                uses[I(r[c])]["loop" if c == "LoopSoundID" else "slot"].add("sound set %d %s" % (i, c))
        return i

    want, voices = looks_needs(have_csd, have_npc)
    for i, who in sorted(want.items()):
        add_csd(i, sorted(who)[0])
    for i, who in sorted(voices.items()):
        add_npc(i, sorted(who)[0])
    events = event_needs()
    for s, who in events.items():
        uses[s]["event"] |= who
    texts, lines, unsure = text_needs(ours)
    for s, who in texts.items():
        uses[s]["text"] |= who
    spells = spell_needs()
    for s in spells:
        uses[s]["spell"].add("spell visual")

    fids = {I(e["FileDataID"]) for s in uses for e in entries.get(s, ()) or entries_new.get(s, ())}
    names = {}
    with open(LISTFILE, encoding="utf-8", errors="replace") as fh:
        for line in fh:
            a, _, b = line.partition(";")
            if a.isdigit() and int(a) in fids:
                names[int(a)] = b.strip()
    # the same words can be another one's: the file must carry the speaker's name
    db = sqlite3.connect("file:%s/db/legion548.sqlite?mode=ro" % STAGE, uri=True)
    others = []
    for x in list(lines):
        speaker = db.execute("SELECT name FROM creature_template WHERE entry = ?", (x["creature"],)).fetchone()
        words = [w for w in re.findall(r"[a-z]+", ((speaker or [""])[0] or "").lower()) if len(w) > 3]
        said = " ".join(names.get(I(e["FileDataID"]), "").lower() for e in entries.get(x["kit"], ()))
        if not any(w in said for w in words):
            lines.remove(x)
            others.append(dict(x, files=said))
            uses[x["kit"]]["text"] = {w for w in uses[x["kit"]]["text"] if not w.startswith("%d/%d/%d " % (x["creature"], x["group"], x["id"]))}
            if not uses[x["kit"]]["text"]:
                del uses[x["kit"]]["text"]
                texts.pop(x["kit"], None)
            if not uses[x["kit"]]:
                del uses[x["kit"]]
    unnamed = sorted(f for f in fids if not names.get(f, "").lower().startswith("sound/"))
    for f in unnamed:
        names[f] = "sound/legion/%d.ogg" % f

    fresh = max(KIT_FRESH, max(ours) + 1)
    assert max(kits_new) < KIT_FRESH
    named = defaultdict(list)                   # rows an earlier zone brought under another id
    for i, r in ours.items():
        n = re.search(r"\(Legion kit (\d+)\)$", r["Name"])
        if n and int(n.group(1)) != i:
            named[int(n.group(1))].append(i)
    for s in sorted(uses):
        kinds, who = set(uses[s]), sorted(w for v in uses[s].values() for w in v)
        row, ent = (kits.get(s), entries.get(s)) if s in kits and entries.get(s) else (kits_new.get(s), entries_new.get(s))
        old = ours.get(s)
        old_files = {stem(old[c]) for c in FILES if old[c]} if old else set()
        ent = [e for e in ent or () if float(e["Frequency"] or 0) > 0]
        files = [names[I(e["FileDataID"])] for e in ent]
        once, keeps = kinds - KEEPS_LOOP, kinds & KEEPS_LOOP
        if old and (not files or {stem(f) for f in files} & old_files):
            looped = I(old["Flags"]) & LOOP
            if not looped or not once:
                P["kits"][s] = {"id": s, "once_id": s, "ours": True, "uses": sorted(kinds), "who": who[:4]}
                notes["kits we have"] += 1
                continue
            if not row or not files:
                P["kits"][s] = {"id": s, "once_id": 0, "ours": True, "uses": sorted(kinds), "who": who[:4]}
                notes["kits we have that loop, dropped where they must play once"] += 1
                continue
        if not row or not files:
            gone["kits"][s] = who[:4]
            continue
        if s not in kits:
            notes["kits only the 12.1.7 table has"] += 1
        flags = I(row["Flags"]) & FLAG_MASK
        k = {"uses": sorted(kinds), "who": who[:4], "ours": False, "type": TYPES.get(I(row["SoundType"]), I(row["SoundType"])), "volume": F(row["VolumeFloat"]),
             "min": F(row["MinDistance"]), "cut": F(row["DistanceCutoff"]), "eax": I(row["EAXDef"]), "flags": flags,
             "files": [[I(e["FileDataID"]), names[I(e["FileDataID"])], I(e["Frequency"]) or 1] for e in ent[:10]]}
        if len(ent) > 10:
            notes["kits with more than 10 files (cut)"] += 1

        there = [i for i in named.get(s, ()) if not I(ours[i]["Flags"]) & LOOP]

        def take():
            nonlocal fresh
            if s not in ours:
                return s
            fresh += 1
            return fresh - 1
        if flags & LOOP and keeps and once:
            same = bool(old and {stem(f) for f in files} & old_files)       # ours already is the endless one
            k["id"], k["ours"] = s if same else take(), same
            if there:
                k["once_id"], k["once_ours"] = there[0], True
            else:
                fresh, k["once_id"] = fresh + 1, fresh
            notes["kits that need a second row without the loop flag"] += 1
        elif s in ours and there and not (flags & LOOP and keeps):
            k["id"] = k["once_id"] = there[0]
            k["ours"] = True
        else:
            k["id"] = k["once_id"] = take()
            if flags & LOOP and once:
                k["flags"] &= ~LOOP
                notes["kits that lost the loop flag"] += 1
        if k["id"] != s:
            notes["kits whose id has other files with us: new id"] += 1
        P["kits"][s] = k
    P["unnamed_files"], P["gone"], P["notes"] = unnamed, gone, notes
    P["events"] = {str(s): sorted(w) for s, w in events.items()}
    P["needed"] = {"csd": sorted(want), "npc": sorted(voices), "spell": sorted(spells), "text": sorted(texts)}
    save("plan.json", P)
    save("voice_lines.json", {"one_voice": lines, "more_than_one": unsure, "another_speaker": others})
    new = [k for k in P["kits"].values() if not k["ours"]]
    client = client_files()
    all_files = {f[1] for k in new for f in k["files"]}
    md = ["# Broken Isles: sounds the staged import lacks", "", "Made by legion_sounds.py plan. Staged only.", "", "| Count | Number |", "|---|---:|",
          "| sound sets the new looks name | %d |" % len(want), "| voice sets the new looks name | %d |" % len(voices),
          "| CreatureSoundData rows | %d |" % len(P["csd"]), "| NPCSounds rows | %d |" % len(P["npc"]),
          "| FootstepTerrainLookup rows | %d |" % len(P["steps"]), "| sound kits used | %d |" % len(uses), "| new kits | %d |" % len(new),
          "| kits with a new id | %d |" % sum(1 for s, k in P["kits"].items() if not k["ours"] and k["id"] != s),
          "| kits of spells | %d |" % len(spells), "| kits of model events | %d |" % len(events), "| kits of creature_text | %d |" % len(texts),
          "| text lines without a sound that get a voice | %d |" % len(lines), "| text lines whose words only another speaker recorded (left silent) | %d |" % len(others),
          "| text lines with more than one possible voice | %d |" % len(unsure),
          "| sound files | %d |" % len(all_files), "| of these in the client already | %d |" % len({f for f in all_files if norm(f) in client}),
          "| files without a name in the listfile | %d |" % len(unnamed)]
    md += ["| %s | %d |" % kv for kv in sorted(notes.items())]
    for t, x in gone.items():
        md += ["", "## No source: %s (%d)" % (t, len(x)), ""] + ["- %s: %s" % (i, w) for i, w in sorted(x.items())]
    with open(OUT + "/report.md", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(md) + "\n")
    print("\n".join(md[4:]))


# --------------------------------------------------------------------------------------------------------------- files
def no_new_row(k):
    return k["ours"] and (k["once_id"] in (0, k["id"]) or k.get("once_ours"))


def files():
    P, client, todo = load("plan.json"), client_files(), {}
    wanted = {norm(f[1]) for k in P["kits"].values() if not no_new_row(k) for f in k.get("files", ())}
    for d, _x, fs in os.walk(OUT + "/client"):                              # what an earlier plan wanted and this one does not
        for f in fs:
            if norm(os.path.relpath(os.path.join(d, f), OUT + "/client")) not in wanted:
                os.remove(os.path.join(d, f))
    for k in P["kits"].values():
        for f, path, _n in () if no_new_row(k) else k.get("files", ()):
            if norm(path) not in client and not good(OUT + "/client/" + path):
                todo[f] = path
    got = Counter()

    def put(src, f):
        dst = OUT + "/client/" + todo[f]
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copyfile(src, dst)
        del todo[f]
    for f, path in list(todo.items()):
        if good(RAW1217 + "/" + path):
            put(RAW1217 + "/" + path, f)
            got["extracted on 12-12"] += 1
    env = dict(os.environ, NODE_OPTIONS="--require " + NOCDN)
    for n, inst in enumerate(INSTALLS):
        raw = OUT + "/raw%d" % n
        ids = sorted(todo)
        for a in range(0, len(ids), 400):
            subprocess.run(["node", "tools/casc-extract.js", "extract", "--install", inst, "--product", "wow",
                            "--ids", ",".join(map(str, ids[a:a + 400])), "--out", raw], cwd=WE, env=env, stdin=subprocess.DEVNULL,
                           stdout=open(OUT + "/extract%d.log" % n, "a"), stderr=subprocess.STDOUT)
        found = {os.path.splitext(os.path.basename(p))[0]: p for p in glob.glob(raw + "/**/*.*", recursive=True)}
        paths = {norm(os.path.relpath(p, raw)): p for p in found.values()}
        for f in ids:
            p = found.get(str(f)) or paths.get(norm(todo[f]))
            if p and good(p):
                put(p, f)
                got[inst] += 1
    with open(OUT + "/not_local.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.writelines("%d;%s\n" % x for x in sorted(todo.items()))
    print("files:", dict(got), "not local:", len(todo))
    for x in sorted(todo.items())[:40]:
        print("  ", *x)


# ---------------------------------------------------------------------------------------------------------------- rows
def write(name, head, rows):
    os.makedirs(OUT + "/dbc_rows", exist_ok=True)
    with open("%s/dbc_rows/%s.csv" % (OUT, name), "w", encoding="utf-8", newline="") as fh:
        w = csv.DictWriter(fh, head, quoting=csv.QUOTE_ALL, lineterminator="\n")
        w.writeheader()
        w.writerows(rows)


def rows():
    P, client = load("plan.json"), client_files()
    kits = {int(s): k for s, k in P["kits"].items()}
    head = {t: read("%s/%s.csv" % (CSV_DIR, t))[0] for t in ("SoundEntries", "CreatureSoundData", "NPCSounds", "FootstepTerrainLookup")}
    se, dead = [], set()
    for s, k in sorted(kits.items()):
        if no_new_row(k):
            continue
        use = [f for f in k["files"] if norm(f[1]) in client or good(OUT + "/client/" + f[1])]
        if not use:
            dead.add(s)
            continue
        r = dict.fromkeys(head["SoundEntries"], "0")
        r.update({"SoundType": k["type"], "Name": ("DC %s (Legion kit %d)" % (stem(use[0][1]), s))[:100], "DirectoryBase": "",
                  "Volumefloat": k["volume"], "MinDistance": k["min"], "DistanceCutoff": k["cut"], "EAXDef": k["eax"]})
        for n, c in enumerate(FILES):
            r[c] = use[n][1].replace("/", "\\") if n < len(use) else ""
            r["Freq_%d" % (n + 1)] = use[n][2] if n < len(use) else 0
        if not k["ours"]:
            se.append(dict(r, ID=k["id"], Flags=k["flags"]))
        if k["once_id"] != k["id"] and not k.get("once_ours"):
            se.append(dict(r, ID=k["once_id"], Flags=k["flags"] & ~LOOP))

    def kit(s, field="once_id"):
        return kits[s][field] if s in kits and s not in dead else 0
    csd = []
    for i, r in sorted((int(i), r) for i, r in P["csd"].items()):
        o = {}
        for c, v in r.items():
            if c.startswith("FidgetDelay"):
                o[c] = F(v)
            elif c in NOT_KITS:
                o[c] = I(v)
            else:
                o[c] = kit(I(v), "id" if c == "LoopSoundID" else "once_id") if I(v) else 0
        csd.append(dict(o, ID=i))
    npc = [dict({"SoundID_%d" % (n + 1): kit(s) if s else 0 for n, s in enumerate(v)}, ID=int(i))
           for i, v in sorted(P["npc"].items(), key=lambda x: int(x[0]))]
    steps = [dict(r, SoundID=kit(r["SoundID"]) if r["SoundID"] else 0, SoundIDSplash=kit(r["SoundIDSplash"]) if r["SoundIDSplash"] else 0)
             for r in P["steps"]]
    se.sort(key=lambda r: r["ID"])
    write("SoundEntries", head["SoundEntries"], se)
    write("CreatureSoundData", head["CreatureSoundData"], csd)
    write("NPCSounds", head["NPCSounds"], npc)
    write("FootstepTerrainLookup", head["FootstepTerrainLookup"], steps)
    m = {"CreatureSoundData": {str(r["ID"]): r["ID"] for r in csd}, "NPCSounds": {str(r["ID"]): r["ID"] for r in npc},
         "SoundEntries": {str(s): k["id"] for s, k in sorted(kits.items()) if s not in dead and "spell" in k["uses"]}}
    save("map.json", m)
    save("staged_sounds.json", {"sounds": sorted(r["ID"] for r in se)})
    import legion_setup
    legion_setup.stage_ids("sounds", [int(r["ID"]) for r in se])          # so the importer keeps the texts' sounds
    lines = [dict(x, sound=kit(x["kit"])) for x in load("voice_lines.json")["one_voice"]]
    save("creature_text_voices.json", [x for x in lines if x["sound"]])
    check(P, kits, dead, client, m)


def check(P, kits, dead, client, m):
    problems, facts = [], Counter()
    ours = {t: read("%s/%s.csv" % (CSV_DIR, t))[1] for t in ("SoundEntries", "CreatureSoundData", "NPCSounds", "FootstepTerrainLookup")}
    new = {t: read("%s/dbc_rows/%s.csv" % (OUT, t))[1] for t in ours}
    for t in ours:
        old_ids, ids = {I(r["ID"]) for r in ours[t]}, [I(r["ID"]) for r in new[t]]
        problems += ["%s %d: id taken" % (t, i) for i in ids if i in old_ids]
        problems += ["%s %d: id twice" % (t, i) for i, n in Counter(ids).items() if n > 1]
        facts["rows " + t] = len(ids)
    types, eax = {r["SoundType"] for r in ours["SoundEntries"]}, {r["EAXDef"] for r in ours["SoundEntries"]}
    sounds = {I(r["ID"]): r for t in (ours, new) for r in t["SoundEntries"]}
    used_files = set()
    for r in new["SoundEntries"]:
        i = I(r["ID"])
        if r["SoundType"] not in types:
            problems.append("kit %d: type %s" % (i, r["SoundType"]))
        if r["EAXDef"] not in eax:
            problems.append("kit %d: EAX %s" % (i, r["EAXDef"]))
        if I(r["Flags"]) & ~FLAG_MASK:
            problems.append("kit %d: flags %s" % (i, r["Flags"]))
        if not float(r["Volumefloat"]) or not float(r["DistanceCutoff"]):
            facts["kits without volume or reach (as in Legion)"] += 1
        for n, c in enumerate(FILES):
            if not r[c]:
                continue
            used_files.add(norm(r[c]))
            if norm(r[c]) in client:
                facts["files in the client"] += 1
            elif good(OUT + "/client/" + r[c].replace("\\", "/")):
                facts["files staged"] += 1
            else:
                problems.append("kit %d: no file %s" % (i, r[c]))
            if len(r[c]) > 255 or len(r["Name"]) > 255 or not r[c].isascii():
                problems.append("kit %d: text too long or not ASCII" % i)
            if I(r["Freq_%d" % (n + 1)]) < 1:
                problems.append("kit %d: weight 0" % i)

    def ref(s, who, once=True):
        if not s:
            return
        if s not in sounds:
            problems.append("%s: kit %d missing" % (who, s))
        elif once and I(sounds[s]["Flags"]) & LOOP:
            problems.append("%s: kit %d would never stop" % (who, s))
        facts["references"] += 1
    groups = {I(r["CreatureFootstepID"]) for t in (ours, new) for r in t["FootstepTerrainLookup"]}
    sets, voices = [{I(r["ID"]) for t in (ours, new) for r in t[n]} for n in ("CreatureSoundData", "NPCSounds")]
    for r in new["CreatureSoundData"]:
        for c, v in r.items():
            if c not in NOT_KITS:
                ref(I(v), "sound set %s %s" % (r["ID"], c), c != "LoopSoundID")
        for c, have in (("SoundFootstepID", groups), ("NPCSoundID", voices), ("CreatureSoundDataIDPet", sets)):
            if I(r[c]) and I(r[c]) not in have:
                problems.append("sound set %s: %s %s missing" % (r["ID"], c, r[c]))
        if not any(I(v) for c, v in r.items() if c not in ("ID", "CreatureImpactType")):
            facts["sound sets without a single sound"] += 1
    for r in new["NPCSounds"]:
        for n in range(1, 5):
            ref(I(r["SoundID_%d" % n]), "voice set " + r["ID"])
    terrain = terrain_max()
    for r in new["FootstepTerrainLookup"]:
        if not 0 <= I(r["TerrainSoundID"]) <= terrain:
            problems.append("footstep %s: terrain %s breaks the client" % (r["ID"], r["TerrainSoundID"]))
        ref(I(r["SoundID"]), "footstep " + r["ID"])
        ref(I(r["SoundIDSplash"]), "footstep " + r["ID"])
    for s, who in P["events"].items():                    # the model names the number itself
        s = int(s)
        if str(s) in P["gone"]["kits"] and s > KIT_FRESH:
            facts["model events with a number no kit of Legion has (silent)"] += 1
        elif s in dead or s not in kits or kits[s]["id"] != s:
            problems.append("model event kit %d: %s: %s" % (s, "no source" if s not in kits else "no file" if s in dead else "has another id with us", who[0]))
    for n in ("text", "spell", "csd", "npc"):
        have = {"text": lambda s: s in kits and s not in dead and kits[s]["once_id"] == s, "spell": lambda s: str(s) in m["SoundEntries"],
                "csd": lambda s: str(s) in m["CreatureSoundData"], "npc": lambda s: str(s) in m["NPCSounds"]}[n]
        miss = [s for s in P["needed"][n] if not have(s)]
        facts["needed %s" % n], facts["needed %s, not possible" % n] = len(P["needed"][n]), len(miss)
        if miss:
            print("not possible:", n, miss)
    for d, _x, fs in os.walk(OUT + "/client"):
        for f in fs:
            if norm(os.path.relpath(os.path.join(d, f), OUT + "/client")) not in used_files:
                problems.append("file nothing uses: " + f)
    os.makedirs(OUT + "/compiled", exist_ok=True)
    for t in new:
        dst = "%s/compiled/%s.dbc" % (OUT, t)
        r = subprocess.run([sys.executable, WE + "/tools/csv2wdbc.py", "--csv", "%s/dbc_rows/%s.csv" % (OUT, t), "--out", dst, "--table", t],
                           stdin=subprocess.DEVNULL, capture_output=True, text=True)
        if r.returncode:
            problems.append("compile %s: %s" % (t, (r.stderr or r.stdout).strip()[-200:]))
            continue
        with open(dst, "rb") as fh:
            if struct.unpack("<4sI", fh.read(8)) != (b"WDBC", len(new[t])):
                problems.append("compile %s: number of records" % t)
    size = sum(os.path.getsize(os.path.join(d, f)) for d, _x, fs in os.walk(OUT + "/client") for f in fs)
    md = ["# Broken Isles: staged sound rows", "", "Made by legion_sounds.py rows. Staged only, nothing was heard in the game.", "",
          "| Count | Number |", "|---|---:|"] + ["| %s | %d |" % kv for kv in sorted(facts.items())]
    md += ["| kits without any file here | %d |" % len(dead), "| MB to ship | %d |" % (size >> 20), "", "Problems: %d" % len(problems), ""]
    md += ["- " + p for p in problems] + ["", "Kits without any file here: " + (", ".join(map(str, sorted(dead))) or "none")]
    with open(OUT + "/report_rows.md", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(md) + "\n")
    print("\n".join(md[4:60]))
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    {"plan": plan, "files": files, "rows": rows}[sys.argv[1]]()
