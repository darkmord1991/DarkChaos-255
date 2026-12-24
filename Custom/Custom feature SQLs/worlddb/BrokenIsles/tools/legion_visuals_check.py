#!/usr/bin/env python3
"""Broken Isles spell visuals: independent check of the staged rows and files. Reads only; ends with 1 when something is wrong.

    .venv/Scripts/python.exe -B -X utf8 legion_visuals_check.py [--spells <Spell.csv>] </dev/null

Shares no code with the generator. Merges visuals/dbc_rows over Custom/CSV DBC in memory and follows every spell of
visuals/spell_visual_map.csv: visual -> kits -> effect names -> model, skin and textures, animations, shakes, sounds, motions.
  FAIL  an id nobody has, an id our table already uses for something else, a file neither in the client nor in visuals/client, a text the
        client would cut (259 bytes), a scale of 0 or outside its limits, a missile slot out of range, a value that does not fit its column
  FAIL  a missile that never lands: a spell whose Speed still is Legion's flight time in seconds (SpellMisc attribute 9, 0x10)
  note  a missile picture on a spell with Speed 0 (it arrives at once, the model is not seen)
--spells: a Spell.csv that should carry the visuals already; every spell of the map is compared with it.
"""
import collections
import csv
import json
import os
import struct
import sys

from legion_common import STAGE

csv.field_size_limit(1 << 30)
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", ".."))
OURS, DBCS = REPO + "/Custom/CSV DBC/", REPO + "/Custom/DBCs/"
V = STAGE + "/visuals/"
SPELLS = STAGE + "/spells/stage/csv/Spell.csv"
MISC = "K:/tmp/legion_step0/wago_735/SpellMisc.csv"
KITS = ("PrecastKit", "CastKit", "ImpactKit", "StateKit", "StateDoneKit", "ChannelKit", "CasterImpactKit", "TargetImpactKit",
        "MissileTargetingKit", "InstantAreaKit", "ImpactAreaKit", "PersistentAreaKit")
ONCE = {"ImpactKit", "StateDoneKit", "CasterImpactKit", "TargetImpactKit", "InstantAreaKit", "ImpactAreaKit"}
PLACES = ("HeadEffect", "ChestEffect", "BaseEffect", "LeftHandEffect", "RightHandEffect", "BreathEffect", "LeftWeaponEffect",
          "RightWeaponEffect", "SpecialEffect_1", "SpecialEffect_2", "SpecialEffect_3", "WorldEffect")
TABLES = ("SpellVisual", "SpellVisualKit", "SpellVisualKitModelAttach", "SpellVisualEffectName", "SpellMissileMotion")

bad, count = [], collections.Counter()


def fail(*what):
    bad.append(what)


def table(path):
    with open(path, encoding="utf-8-sig", newline="") as fh:
        r = csv.DictReader(fh)
        return {int(x["ID"]): x for x in r}, r.fieldnames


def dbc_ids(name):
    d = open(DBCS + name + ".dbc", "rb").read()
    n, _f, size, _s = struct.unpack_from("<4I", d, 4)
    return {struct.unpack_from("<I", d, 20 + i * size)[0] for i in range(n)}


def path(p):
    p = p.lower().replace("/", "\\")
    return p[:-4] + ".m2" if p.endswith((".mdx", ".mdl")) else p


T, new = {}, {}
for name in TABLES:
    T[name], head = table(OURS + name + ".csv")
    new[name], head2 = table(V + "dbc_rows/" + name + ".csv")
    if head != head2:
        fail("columns differ from the shared table", name)
    for i, r in new[name].items():
        if i in T[name] and T[name][i] != r:
            fail("id taken by another row of ours", name, i)
        for c, v in r.items():
            if c in ("Name", "FileName", "ScriptBody"):
                continue
            try:
                x = float(v)
            except ValueError:
                fail("not a number", name, i, c, v)
                continue
            if x != x or abs(x) > 4e9 or "." not in v and "e" not in v and not -2 ** 31 <= int(v) < 2 ** 32:
                fail("number out of range", name, i, c, v)
        count["new rows in " + name] += 1
    T[name].update(new[name])
client = {}
with open(STAGE + "/looks/client_inv.csv", encoding="utf-8") as fh:
    for line in fh:
        if ";" in line:
            client[line.split(";")[1].lower()] = 1
own = {os.path.relpath(os.path.join(d, f), V + "client").replace("/", "\\").lower(): os.path.join(d, f)
       for d, _x, fs in os.walk(V + "client") for f in fs}
used_files = set()
anims, shakes = dbc_ids("AnimationData"), dbc_ids("SpellEffectCameraShakes")
sounds, _h = table(OURS + "SoundEntries.csv")
SOUNDS, staged_sounds = STAGE + "/sounds/", {}
if os.path.exists(SOUNDS + "dbc_rows/SoundEntries.csv"):
    staged_sounds, _h = table(SOUNDS + "dbc_rows/SoundEntries.csv")
    for s in set(staged_sounds) & set(sounds):
        fail("staged sound: id taken", s)
    sounds.update(staged_sounds)
with open(OURS + "SpellVisualKitAreaModel.csv", encoding="utf-8-sig", newline="") as fh:
    rain = [path(r["Name"]) for r in csv.DictReader(fh)]
with open(OURS + "Item.csv", encoding="utf-8-sig", newline="") as fh:
    items = {int(r["ID"]) for r in csv.DictReader(fh)}
attached = collections.defaultdict(list)
for r in T["SpellVisualKitModelAttach"].values():
    attached[int(r["ParentSpellVisualKitID"])].append(r)


def have(p):
    if p in own:
        used_files.add(p)
        return "own"
    return "client" if p in client else ""


def model(p, who):
    if p in seen_models:
        return
    seen_models.add(p)
    where = have(p)
    count["models from " + (where or "nowhere")] += 1
    if not where:
        return fail("model file", p, who)
    if where != "own":
        return None
    d = open(own[p], "rb").read()
    if d[:4] != b"MD20" or struct.unpack_from("<I", d, 4)[0] & 0xFFFF != 264:
        return fail("model version", p)
    if not have(p[:-3] + "00.skin"):
        fail("skin file", p)
    views = struct.unpack_from("<I", d, 0x44)[0]
    for v in range(1, views):
        have(p[:-3] + "%02d.skin" % v)
    ns, so = struct.unpack_from("<II", d, 0x1C)
    for i in range(ns):
        a, b, _l, _m, f = struct.unpack_from("<HHIfI", d, so + 64 * i)
        if not f & 0x60:
            have(p[:-3] + "%04d-%02d.anim" % (a, b)) or fail("animation file", p, a, b)
    n, o = struct.unpack_from("<II", d, 0x50)
    for i in range(n):
        kind, _f, size, at = struct.unpack_from("<4I", d, o + 16 * i)
        t = d[at:at + size].split(b"\0")[0].decode("latin1").lower().replace("/", "\\")
        if t and not kind:
            w = have(t)
            count["textures from " + (w or "nowhere")] += 1
            w or fail("texture file", t, p)
    return None


def effect(e, who):
    r = T["SpellVisualEffectName"].get(e)
    if not r:
        return fail("effect name missing", e, who)
    reached["SpellVisualEffectName"].add(e)
    if len(r["FileName"].encode()) > 259 or len(r["Name"].encode()) > 259:
        fail("text too long", e)
    if e in new["SpellVisualEffectName"]:
        s, lo, hi = float(r["Scale"]), float(r["MinAllowedScale"]), float(r["MaxAllowedScale"])
        if not 0 < s <= 100 or not 0 <= lo <= s <= hi:
            fail("scale", e, s, lo, hi)
    return model(path(r["FileName"]), ("effect", e))


def sound(s, where, who):
    if s <= 0:
        return
    r = sounds.get(s)
    if not r and who[0] == "kit":              # the stock row names it, as it does today
        count["sounds our own older kits name and nobody has"] += 1
        return None
    if not r:
        return fail("sound missing", s, who)
    count["sounds played"] += 1
    if s in staged_sounds:
        count["sounds played from sounds/dbc_rows"] += 1
        files = [r["File_%d" % n] for n in range(1, 11) if r["File_%d" % n]]
        lost = [f for f in files if f.lower() not in client and not os.path.isfile(SOUNDS + "client/" + f.replace("\\", "/"))]
        if lost or not files:
            return fail("staged sound without its file", s, lost[:2])
    if where in ONCE and int(r["Flags"]) & 0x200:
        looped[who[0] == "new kit"].add((s, who))
    return None


def kit(k, slot, visual):
    r = T["SpellVisualKit"].get(k)
    if not r:
        return fail("kit missing", k, visual)
    mine = k in new["SpellVisualKit"]
    reached["SpellVisualKit"].add(k)
    for c in ("StartAnimID", "AnimID"):
        if int(r[c]) >= 0 and int(r[c]) not in anims:
            fail("animation", k, r[c])
    for c in PLACES:
        if int(r[c]) > 0:
            effect(int(r[c]), ("kit", k))
    for a in attached[k]:
        reached["SpellVisualKitModelAttach"].add(int(a["ID"]))
        effect(int(a["SpellVisualEffectNameID"]), ("attach", a["ID"]))
        if mine and not -1 <= int(a["AttachmentID"]) <= 60:
            fail("attachment", a["ID"], a["AttachmentID"])
    sound(int(r["SoundID"]), slot, ("new kit" if mine else "kit", k))
    if int(r["ShakeID"]) and int(r["ShakeID"]) not in shakes:
        fail("shake", k, r["ShakeID"])
    for j in "1234":
        proc = int(r["CharProc_" + j])
        zero, one = float(r["CharParamZero_" + j]), float(r["CharParamOne_" + j])
        if mine and proc > 17:
            fail("character procedure the client does not know", k, proc)
        if mine and proc == 9:                 # position in SpellVisualKitAreaModel, not its id, and a rate
            count["kits with falling pieces"] += 1
            if not (0 <= zero < len(rain) and one > 0):
                fail("falling pieces without a model or a rate", k, zero, one)
            else:
                model(rain[int(zero)], ("falling pieces", k))
        if mine and proc == 17 and int(one) not in items:
            fail("held item", k, one)
    return None


speeds = {}
at = SPELLS if "--spells" not in sys.argv else sys.argv[sys.argv.index("--spells") + 1]
with open(V + "spell_visual_map.csv", encoding="utf-8", newline="") as fh:
    todo = {int(r["SpellID"]): r for r in csv.DictReader(fh)}
for s in {int(i) for i in json.load(open(STAGE + "/out/staged_ids.json", encoding="utf-8"))["spells"]} - set(todo):
    fail("staged spell without a line in the map, run legion_visuals.py again", s)
with open(at, encoding="utf-8-sig", newline="") as fh:
    r = csv.reader(fh)
    h = {c: n for n, c in enumerate(next(r))}
    for x in r:
        if x and int(x[0]) in todo:
            speeds[int(x[0])] = (float(x[h["Speed"]]), int(x[h["SpellVisualID_1"]]))
seconds, slow = {}, {}                          # slow: Legion's own speed, no flight time
with open(MISC, encoding="utf-8-sig", newline="") as fh:
    for r in csv.DictReader(fh):
        if int(r["SpellID"]) in todo and r["DifficultyID"] == "0" and int(r["Attributes_9"]) & 0x10 and float(r["Speed"]):
            seconds[int(r["SpellID"])] = float(r["Speed"])
        elif int(r["SpellID"]) in todo and r["DifficultyID"] == "0" and 0 < float(r["Speed"]) < 4:
            slow[int(r["SpellID"])] = float(r["Speed"])
seen_models, looped, still = set(), {True: set(), False: set()}, []
reached = {t: set() for t in TABLES}
for s, x in todo.items():
    v = int(x["SpellVisualID_1"])
    if s not in speeds:
        fail("spell not in the spell stage", s)
        continue
    if "--spells" in sys.argv and speeds[s][1] != v:
        fail("the spell row does not carry the visual", s, speeds[s][1], v)
    if seconds.get(s) and abs(speeds[s][0] - seconds[s]) < 1e-3:
        fail("missile that never lands: Speed is a flight time", s, seconds[s])
    if not v:
        count["spells without a visual"] += 1
        continue
    r = T["SpellVisual"].get(v)
    if not r:
        fail("visual missing", s, v)
        continue
    count["spells with a visual"] += 1
    missile = int(r["MissileModel"])
    if missile and not speeds[s][0]:
        still.append(s)
    if 0 < speeds[s][0] < 4 and abs(speeds[s][0] - slow.get(s, 0)) > 1e-3:
        fail("missile slower than 4 yards a second", s, speeds[s][0])
    if v in reached["SpellVisual"]:
        continue
    reached["SpellVisual"].add(v)
    for c in KITS:
        if int(r[c]) > 0:
            kit(int(r[c]), c, v)
    if missile > 0:
        effect(missile, ("missile", v))
    raw = int(r["Flags"]) & 0x200
    if missile < -5 or v in new["SpellVisual"] and not raw and not (-1 <= int(r["MissileAttachment"]) < 16
                                                                     and 0 <= int(r["MissileDestinationAttachment"]) < 16):
        fail("missile model or attachment", v, missile, r["MissileAttachment"], r["MissileDestinationAttachment"])
    sound(int(r["MissileSound"]), "Missile", ("visual", v))
    sound(int(r["AnimEventSoundID"]), "AnimEvent", ("visual", v))
    if int(r["MissileMotion"]):
        reached["SpellMissileMotion"].add(int(r["MissileMotion"]))
        if int(r["MissileMotion"]) not in T["SpellMissileMotion"]:
            fail("missile motion", v, r["MissileMotion"])
    if v in new["SpellVisual"] and not missile and not any(int(r[c]) > 0 for c in KITS):
        fail("visual without content", v)
for s, who in sorted(looped[True]):
    fail("looped sound in a kit that plays once", s, who)
for t in TABLES:
    rest = set(new[t]) - reached[t]
    if rest:
        fail("rows no spell reaches", t, len(rest), sorted(rest)[:5])
for p in sorted(set(own) - used_files):
    fail("file nothing uses", p)
for p in own:
    if p in client:
        fail("file the client has already", p)
    if len(p) > 126:
        fail("file name too long", p)
count["files to ship"] = len(own)
for k in sorted(count):
    print("  %6d %s" % (count[k], k))
print("  %6d looped sounds in kits of ours that play once (as they are today)" % len(looped[False]))
print("  %6d spells with a missile picture and Speed 0: %s" % (len(still), still[:12]))
print("  %6d spells whose Legion Speed is a flight time" % len(seconds))
print("  %6d spells whose missile is slower than 4 yards a second in Legion too: %s" % (len(slow), slow))
print("FAILURES", len(bad), dict(collections.Counter(b[0] for b in bad)))
shown = collections.Counter()
for b in bad:
    shown[b[0]] += 1
    if shown[b[0]] <= 8:
        print("   ", *b)
sys.exit(1 if bad else 0)
