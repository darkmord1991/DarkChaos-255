#!/usr/bin/env python3
"""Broken Isles port: the visuals of the staged Legion spells as rows for our 3.3.5 tables. Staged output only.

    .venv/Scripts/python.exe -B -X utf8 legion_visuals.py </dev/null         rows, map, list of models the client lacks
    bash legion_visuals_bake.sh                                              those models from the local retail client
    .venv/Scripts/python.exe -B -X utf8 legion_visuals_models.py </dev/null  checks them, builds the folder with the files to ship
    .venv/Scripts/python.exe -B -X utf8 legion_visuals_check.py </dev/null   independent check of everything

Reads out/staged_ids.json and spells/stage/csv/Spell.csv (legion_spells.py), the 7.3.5 tables and Custom/CSV DBC.
Writes K:/tmp/legion_step1/visuals/: dbc_rows/<Table>.csv (new rows, columns of the shared CSV), spell_visual_map.csv (spell -> visual),
visuals_report.md, work/want_models.txt, work/ids.json (an id once given never changes, also when a row gets its sound later).

Ids. A spell that a client write of ours brought keeps the visual its row there names.
A visual, kit or effect name we hold with the same content is used as it is. New content keeps Legion's id when no table of ours has it;
a taken id gets one from BLOCK, which no visual table of ours touches (highest id there on 2026-12-23: 91,796).
Sounds: a sound stays when we hold the same files; the others get the rows legion_sounds.py stages (sounds/map.json, "SoundEntries").
Without that map, or without a local file, the kit is silent and the report lists it.

Sizes (Pandaria, visuals3/FINDINGS.md, "How the client sizes marks"):
  * the client multiplies world effects and those at attachment -1 with the size of the creature, Legion does not: such effect names
    get min = max = scale, so they are equally large on every creature;
  * an area object (effect 27) draws only the kit's world model at model x scale, the radius of the spell does not count: the kit of the
    persistent area keeps one model, at Legion's scale. No staged spell makes an area object yet (2026-12-23), so no size was compared
    with a radius.
"""
import collections
import csv
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import legion_common as LC  # noqa: E402
import legion_visuals_conv as C  # noqa: E402

W = C.W
OUT, WORK = W + "dbc_rows/", W + "work/"
STAGE = LC.STAGE + "/"
DBCS = os.path.join(LC.REPO, "Custom", "DBCs")
CLIENT_LIST = STAGE + "looks/client_inv.csv"
BLOCK = getattr(LC, "D_BLOCK", range(100000, 120000))      # an instance has its own part (d_setup.py)
TABLES = ("SpellVisual", "SpellVisualKit", "SpellVisualKitModelAttach", "SpellVisualEffectName", "SpellMissileMotion")
FLOATS = {"SpellVisual": C.V_FLOATS, "SpellVisualKit": C.K_FLOATS, "SpellVisualKitModelAttach": range(4, 10),
          "SpellVisualEffectName": range(3, 7), "SpellMissileMotion": ()}
TEXTS = {"SpellVisualEffectName": (1, 2), "SpellMissileMotion": (1, 2)}
# falling pieces Legion has and we do not: the one of ours that looks alike
RAIN_LIKE = {"spells\\rainoffire_missile.m2": "spells\\rainoffire_impact_base.m2"}

notes = collections.Counter()
listed = collections.defaultdict(set)


def note(text):
    notes[text] += 1


def dc_table(name, folder=None):
    """our shared CSV as {id: [values]}"""
    fl, tx, out = FLOATS[name], TEXTS.get(name, ()), {}
    with open("%s/%s.csv" % (folder or LC.CSV_DIR, name), encoding="utf-8-sig", newline="") as fh:
        r = csv.reader(fh)
        head = next(r)
        for row in r:
            if row:
                out[int(row[0])] = [v if c in tx else float(v) if c in fl else int(v) for c, v in enumerate(row)]
    return head, out


def ids_of(path):
    with open(path, encoding="utf-8-sig", newline="") as fh:
        r = csv.reader(fh)
        next(r)
        return {int(row[0]) for row in r if row}


def r4(x):
    return round(float(x), 4)


HEAD, DC = {}, {}
for _t in TABLES:
    HEAD[_t], DC[_t] = dc_table(_t)
dc_attach = collections.defaultdict(list)
for _r in DC["SpellVisualKitModelAttach"].values():
    dc_attach[_r[1]].append(_r)
L = C.Legion()
if hasattr(LC, "D_VISUALS"):                 # an instance: d_spell_fix.py
    LC.D_VISUALS(L, C, DC, dc_attach, dc_table)
CATA_KIT, CATA_VIS = C.Dbc(C.CATA + "SpellVisualKit.dbc"), C.Dbc(C.CATA + "SpellVisual.dbc")
CATA_ATT = collections.defaultdict(list)
for _i in (_a := C.Dbc(C.CATA + "SpellVisualKitModelAttach.dbc")).rows:
    CATA_ATT[_a.rows[_i][1]].append(_a.values(_i, range(4, 10)))
ANIMS = set(C.Dbc(DBCS + "/AnimationData.dbc").rows)
ANIM_ROWS = C.by_id(C.load("AnimationData"))
SHAKES = set(C.Dbc(DBCS + "/SpellEffectCameraShakes.dbc").rows)
STAGED = json.load(open(STAGE + "out/staged_ids.json", encoding="utf-8"))
ITEMS = ids_of(LC.CSV_DIR + "/Item.csv") | {int(i) for i in STAGED["items"]}
with open(LC.CSV_DIR + "/SpellVisualKitAreaModel.csv", encoding="utf-8-sig", newline="") as _fh:
    RAIN = {C.norm(r["Name"]): n for n, r in enumerate(csv.DictReader(_fh))}      # model -> position in the table
REG = json.load(open(WORK + "ids.json")) if os.path.exists(WORK + "ids.json") else {}
new = {t: {} for t in TABLES}
# files the local retail client does not hold (written by legion_visuals_bake.sh)
GONE = {C.norm(p.strip()) for p in open(WORK + "not_local.txt", encoding="utf-8")} if os.path.exists(WORK + "not_local.txt") else set()

want_ids = {r["ModelFileDataID"] for r in L.names.values()} | {r["ModelFileDataID"] for r in L.areas.values()}
SOUND_FILES = collections.defaultdict(list)
for _r in C.load("SoundKitEntry"):
    SOUND_FILES[_r["SoundKitID"]].append(_r["FileDataID"])
want_ids |= {f for v in SOUND_FILES.values() for f in v}
PATHS = {}
with open(C.LISTFILE, encoding="utf-8") as _fh:
    for _l in _fh:
        _i, _, _p = _l.rstrip("\r\n").partition(";")
        if _i.isdigit() and int(_i) in want_ids:
            PATHS[int(_i)] = _p
CLIENT = set()
with open(CLIENT_LIST, encoding="utf-8") as _fh:
    for _l in _fh:
        CLIENT.add(_l.split(";")[1].lower() if ";" in _l else "")


def loose(table, source, content):
    """what makes a row the same one although it got a sound: Legion's visual; Legion's kit with the same models and animations"""
    if table == "SpellVisual":
        return source
    if table == "SpellVisualKit":
        c = json.loads(json.dumps(content))
        c[0][14] = 0
        return json.dumps([source, c])
    return None


SAME = {t: {loose(t, *json.loads(k)): i for k, i in reg.items()} for t, reg in REG.items()
        if t in ("SpellVisual", "SpellVisualKit")}                                       # the last id given wins


def give(table, source, content):
    """the id of a new row: the one it had before, else Legion's own, else the next of BLOCK"""
    reg, key = REG.setdefault(table, {}), json.dumps([source, content], sort_keys=True)
    if key in reg and reg[key] not in DC[table] and reg[key] not in new[table]:
        return reg[key]
    before = SAME.get(table, {}).get(loose(table, source, content)) if source else None
    if before and before not in DC[table] and before not in new[table]:
        note("id: kept, the row only got its sound, " + table)
        reg[key] = before
        return before
    taken = set(DC[table]) | set(new[table]) | set(reg.values())
    if source and source > 0 and source not in taken:
        reg[key] = source
        note("id: Legion's own kept, " + table)
    else:
        reg[key] = next(i for i in BLOCK if i not in taken)
        note("id: from the block, " + table)
    return reg[key]


# ---------------------------------------------------------------------------------------------------- effect names
def model_path(e):
    n = L.names.get(e)
    return C.norm(PATHS.get(n["ModelFileDataID"], "")) if n and n["Type"] == 0 else ""


def same_effect(e):
    """our row of this id names the model Legion's row names"""
    return e in DC["SpellVisualEffectName"] and C.norm(DC["SpellVisualEffectName"][e][2]) == model_path(e)


by_path = collections.defaultdict(list)
for _i, _r in sorted(DC["SpellVisualEffectName"].items()):
    by_path[C.norm(_r[2])].append((_i, tuple(r4(x) for x in _r[4:7])))
effect_of = {}


def effect(e, mul=1.0, fixed=False):
    """id of our effect name for Legion's `e`. fixed: the same size on every creature"""
    if not e or e < 0:
        return 0
    key = (e, r4(mul), fixed)
    if key in effect_of:
        return effect_of[key]
    effect_of[key] = 0
    n, path = L.names.get(e), model_path(e)
    if not n or not path:
        note("effect name of type %s dropped, it has no model of its own" % (n["Type"] if n else "?"))
        listed["effect names without a model file"].add((e, n["Type"] if n else -1, n["GenericID"] if n else 0))
        return 0
    if path in GONE:
        note("effect dropped, its model is not in the local retail client")
        listed["models the local retail client does not hold"].add(path)
        return 0
    if n["TextureFileDataID"]:
        listed["effect names with a texture of their own (3.3.5 cannot swap it)"].add(e)
    s = r4((n["Scale"] or 1.0) * mul) or 1.0
    size = (s, s, s) if fixed else (s, r4(n["MinAllowedScale"]), r4(n["MaxAllowedScale"]) or 100.0)
    if not size[1] <= size[0] <= size[2] and not fixed:
        size = (s, min(size[1], s), max(size[2], s))
    hit = sorted((i for i, z in by_path.get(path, ()) if z == size), key=lambda i: (i != e, i))
    if hit:
        effect_of[key] = hit[0]
        return hit[0]
    name = "".join(w.capitalize() for w in re.split(r"[_ ]+", C.stem(path)))
    nid = give("SpellVisualEffectName", e, [path, size])
    new["SpellVisualEffectName"][nid] = [nid, name, path[:-3] + ".mdx", float(n["EffectRadius"] or 0)] + list(size)
    by_path[path].append((nid, size))
    effect_of[key] = nid
    return nid


def path_of(nid):
    r = new["SpellVisualEffectName"].get(nid) or DC["SpellVisualEffectName"].get(nid)
    return C.norm(r[2]) if r else ""


def animation(a):
    """our AnimationData has Legion's animation, or one it falls back to; Stand means there is none"""
    first = a
    for _n in range(8):
        if a in ANIMS:
            if a != first:
                note("kit: animation replaced by the one it falls back to")
            return a if a or a == first else -1
        a = ANIM_ROWS[a]["Fallback"] if a in ANIM_ROWS else 0
    return -1


# ---------------------------------------------------------------------------------------------------- sounds, motions
dc_sound, sound_by_files, looped = {}, {}, set()
with open(LC.CSV_DIR + "/SoundEntries.csv", encoding="utf-8-sig", newline="") as _fh:
    for _r in csv.DictReader(_fh):
        _f = frozenset(C.stem(_r["File_%d" % n]) for n in range(1, 11) if _r["File_%d" % n])
        dc_sound[int(_r["ID"])] = _f
        if _f and len(_f) == sum(1 for n in range(1, 11) if _r["File_%d" % n]):
            sound_by_files.setdefault(_f, int(_r["ID"]))
        if int(_r["Flags"]) & 0x200:
            looped.add(int(_r["ID"]))
SOUNDS = STAGE + "sounds/"
staged_sound = {}
if os.path.exists(SOUNDS + "map.json"):
    with open(SOUNDS + "map.json", encoding="utf-8") as _fh:
        staged_sound = {int(a): b for a, b in json.load(_fh).get("SoundEntries", {}).items()}
    with open(SOUNDS + "dbc_rows/SoundEntries.csv", encoding="utf-8", newline="") as _fh:
        _staged = {int(_r["ID"]): int(_r["Flags"]) for _r in csv.DictReader(_fh)}
    assert all(i in _staged or i in dc_sound for i in staged_sound.values()), "sounds/map.json names a row nobody has"
    looped |= {i for i, f in _staged.items() if f & 0x200}
sound_of = {}


def sound(s):
    """the id we hold or stage for Legion's sound kit `s`, else 0"""
    if not s or s < 0:
        return 0
    if s not in sound_of:
        files = frozenset(C.stem(PATHS[f]) for f in SOUND_FILES.get(s, ()) if f in PATHS)
        if s in dc_sound and (dc_sound[s] & files or not files):
            sound_of[s] = s
        else:
            sound_of[s] = (sound_by_files.get(files, 0) if files else 0) or staged_sound.get(s, 0)
    return sound_of[s]


MOTIONS = C.by_id(C.load("SpellMissileMotion"))
flat = lambda t: re.sub(r"\s+", " ", str(t)).strip()                                                      # noqa: E731
words = lambda t: set(re.findall(r"[A-Za-z_][\w.]*", re.sub(r"--[^\n]*", "", str(t))))                    # noqa: E731
script_id = {}
for _i, _r in sorted(DC["SpellMissileMotion"].items()):
    script_id.setdefault(flat(_r[2]), _i)
known_words = set().union(*(words(r[2]) for r in DC["SpellMissileMotion"].values()))
motion_of = {}


def motion(m):
    if not m or m < 0:
        return 0
    if m in motion_of:
        return motion_of[m]
    x, motion_of[m] = MOTIONS.get(m), 0
    if not x:
        note("missile motion not in Legion's table, the missile flies straight")
        return 0
    t = flat(x["ScriptBody"])
    if t in script_id:
        motion_of[m] = script_id[t]
    elif not t:
        note("missile motion without a script, the missile flies straight")
    elif words(x["ScriptBody"]) - known_words:
        note("missile motion with words our scripts never use, the missile flies straight")
        listed["missile motions left out (unknown words)"].add((m, " ".join(sorted(words(x["ScriptBody"]) - known_words))))
    else:
        nid = give("SpellMissileMotion", m, t)
        new["SpellMissileMotion"][nid] = [nid, str(x["Name"]), str(x["ScriptBody"]), x["Flags"], x["MissileCount"]]
        script_id[t] = motion_of[m] = nid
    return motion_of[m]


# ---------------------------------------------------------------------------------------------------- kits
def kit_key(r, more):
    return (tuple(r4(x) if c in C.K_FLOATS else x for c, x in enumerate(r))[1:],
            tuple(sorted((a[0], a[1]) + tuple(r4(x) for x in a[2]) for a in more)))


kit_ident = {}
for _i, _r in sorted(DC["SpellVisualKit"].items()):
    kit_ident.setdefault(kit_key(_r, [(a[2], a[3], a[4:10]) for a in dc_attach.get(_i, ())]), _i)
kit_of, kit_models, kit_silent = {}, {}, {}


def procs(r):
    return sorted(p for p in r[17:21] if p >= 0)


def like(old, old_more, r, more, scale):
    """an older row shows what Legion's row shows: the same models at the same places, the same shake and procedures"""
    return ([max(x, 0) for x in old[3:15]] == r[3:15] and old[16] == r[16] and procs(old) == procs(r) and not any(x != 1.0 for x in scale.values())
            and not any(a[3] != 1.0 for a in more)
            and sorted((a[0], a[1]) for a in old_more) == sorted((a[0], a[1]) for a in more))


def kit(k, area=False):
    """id of our kit for Legion's kit `k`. area: for an area object"""
    if not k:
        return 0
    key = (k, area)
    if key in kit_of:
        return kit_of[key]
    kit_of[key] = 0
    if k not in L.kits:
        note("kit missing in Legion's table")
        return 0
    r, more, scale = L.kit(k, lambda t: note("kit: " + t))
    r[16] = r[16] if r[16] in SHAKES else 0
    legion_sound, ours = r[15], sound(r[15])
    models = [e for e in r[3:15] if e > 0] + [a[0] for a in more if a[0] > 0]
    old = DC["SpellVisualKit"].get(k)
    if old and all(same_effect(e) for e in models):
        old_more = [(a[2], a[3]) for a in dc_attach.get(k, ())]
        if like(old, old_more, r, more, scale) and (ours in (0, old[15])) and not area:
            note("kit: ours of the same id has the same content")
            kit_of[key] = k
            return k
    if k in CATA_KIT.rows:                     # Cataclysm's row still has what the event form lost
        c = CATA_KIT.values(k, range(22, 38))
        c = c[:3] + c[4:39]
        c[37] &= 0xFFFFF
        cata_more = [[a[2], a[3], a[4:10], 1.0, a[0]] for a in CATA_ATT.get(k, ())]
        if like(c, cata_more, r, more, scale):
            if c[1] < 0 and c[2] < 0:
                c[1:3] = r[1:3]
            ours = ours or sound(c[15])
            r, more = c, cata_more
    r[15] = ours
    if legion_sound > 0 and not ours:
        kit_silent[k] = legion_sound
    for c in (1, 2):
        if r[c] >= 0:
            r[c] = animation(r[c])
    # -- models
    if area:
        cand = [(r[c], scale.get(c, 1.0)) for c in (14, 5) if r[c] > 0] + [(a[0], a[3]) for a in more if a[0] > 0]
        cand += [(r[c], scale.get(c, 1.0)) for c in range(3, 14) if c != 5 and r[c] > 0]
        r[3:15], more = [0] * 12, []
        cand = [x for x in cand if model_path(x[0]) and model_path(x[0]) not in GONE]
        if cand:
            e, z = cand[0]
            listed["area kits (one model each)"].add((k, C.stem(model_path(e)), "of %d models" % len(cand)))
            r[14] = effect(e, z)
    else:
        for c in range(3, 15):
            r[c] = effect(r[c], scale.get(c, 1.0), c == 14) if r[c] > 0 else 0
        more = [[effect(a[0], a[3], a[1] == -1)] + a[1:] for a in more]
        more = [a for a in more if a[0]]
    # -- character procedures
    for j in range(4):
        t, gone = r[17 + j], False
        if t in (0, 12):
            gone = True
            note("kit: beam procedure dropped (none expected, SpellChainEffects is not converted)")
        elif t == C.HELD_ITEM and int(r[25 + j]) not in ITEMS:
            gone = True
            listed["held or worn items without a row in Item.csv"].add((k, int(r[25 + j])))
            note("kit: held or worn item we do not have dropped")
        elif t == C.AREA_RAIN:
            a = L.areas.get(int(r[21 + j]))
            path = C.norm(PATHS.get(a["ModelFileDataID"], "")) if a else ""
            pos = RAIN.get(RAIN_LIKE.get(path, path))
            if area and pos is not None:       # 3.3.5 wants the position in SpellVisualKitAreaModel and the pieces per second
                r[21 + j], r[25 + j], r[29 + j], r[33 + j] = float(pos), float(a["EmissionRate"] or 5), 0.0, 0.0
            else:
                gone = True
                listed["falling pieces left out"].add((k, C.stem(path), "area" if area else "not an area kit"))
                note("kit: falling pieces left out")
        if gone:
            r[17 + j] = -1
            for c in (21, 25, 29, 33):
                r[c + j] = 0.0
    if r[1] < 0 and r[2] < 0 and not any(r[3:17]) and not procs(r) and not more:
        note("kit: nothing left that 3.3.5 can show")
        return 0
    q = kit_key(r, more)
    if q in kit_ident:
        note("kit: ours with the same content")
        kit_of[key] = kit_ident[q]
        return kit_of[key]
    nid = give("SpellVisualKit", k, q)
    r[0] = nid
    new["SpellVisualKit"][nid] = r
    kit_ident[q] = kit_of[key] = nid
    for n, a in enumerate(more):
        aid = give("SpellVisualKitModelAttach", a[4], [nid, n, a[0], a[1], [r4(x) for x in a[2]]])
        new["SpellVisualKitModelAttach"][aid] = [aid, nid, a[0], a[1]] + [float(x) for x in a[2]]
        kit_models.setdefault(nid, []).append(aid)
    note("kit: new row")
    return nid


# ---------------------------------------------------------------------------------------------------- visuals
def visual_key(r):
    return tuple(r4(x) if c in C.V_FLOATS else x for c, x in enumerate(r))[1:]


visual_ident = {}
for _i, _r in sorted(DC["SpellVisual"].items()):
    visual_ident.setdefault(visual_key(_r), _i)
visual_of, visual_sounds = {}, {}


def like_visual(old, r):
    """the same kits at the same moments and the same missile"""
    empty = lambda k: 0 if k > 0 and k in L.kits and not L.effects.get(k) else max(k, 0)                  # noqa: E731
    a, b = [empty(old[c]) for c in C.SLOTS], [empty(r[c]) for c in C.SLOTS]
    if not old[14] and not old[15] and not r[3] and not r[14]:                  # stock writes the target's impact into ImpactKit
        a = [empty(old[{3: 15, 15: 3}.get(c, c)]) for c in C.SLOTS]
    return (a == b and max(old[8], 0) == max(r[8], 0)
            and (not r[8] or (old[21], old[10]) == (r[21], r[10]) and old[16] == r[16]))


def visual(v):
    """id of our visual for Legion's visual `v`"""
    if v in visual_of:
        return visual_of[v]
    r = L.visual(v, lambda t: note("visual: " + t))
    if v in DC["SpellVisual"] and like_visual(DC["SpellVisual"][v], r):
        r = list(DC["SpellVisual"][v])
    elif v in CATA_VIS.rows and like_visual(CATA_VIS.values(v, C.V_FLOATS)[:32], r):
        r = CATA_VIS.values(v, C.V_FLOATS)[:32]
    raw = list(r)
    for c in C.SLOTS:
        r[c] = kit(r[c], c == 25) if r[c] > 0 else r[c]
    if r[8] > 0:
        t = L.names[r[8]]["Type"] if r[8] in L.names else 0
        if 3 <= t <= 7:
            r[8] = 2 - t                       # the weapon in the caster's hand flies
            note("visual: the missile is the caster's weapon")
        else:
            r[8] = effect(r[8])
    if r[7] and not r[8]:
        note("visual: missile without a model")
        listed["visuals whose missile has no model"].add(v)
    visual_sounds[v] = [s for s in (raw[11], raw[12]) if s > 0 and not sound(s)]
    r[11], r[12], r[21] = sound(r[11]), sound(r[12]), motion(r[21])
    if r[12] in looped and r[12] != DC["SpellVisual"].get(v, [0] * 13)[12]:
        r[12] = 0
    if not any(r[c] > 0 for c in C.SLOTS) and not r[8]:
        visual_of[v] = 0
        return 0
    q = visual_key(r)
    if v in DC["SpellVisual"] and visual_key(DC["SpellVisual"][v]) == q:
        visual_of[v] = v
    elif q in visual_ident:
        visual_of[v] = visual_ident[q]
    else:
        nid = give("SpellVisual", v, q)
        r[0] = nid
        new["SpellVisual"][nid] = r
        visual_ident[q] = visual_of[v] = nid
    return visual_of[v]


def row(table, i):
    return new[table].get(i) or DC[table].get(i)


def contents(vid):
    """what a visual of ours shows: models by moment, animations, sounds"""
    r, models, anims, sounds, other = row("SpellVisual", vid), [], 0, 0, 0
    if r[8] > 0:
        models.append(("Missile", r[8]))
    elif r[8] < 0:
        other += 1
    for c, name in C.SLOTS.items():
        k = row("SpellVisualKit", r[c]) if r[c] > 0 else None
        if not k:
            continue
        att = [new["SpellVisualKitModelAttach"][a][2] for a in kit_models[r[c]]] if r[c] in kit_models else \
            [a[2] for a in dc_attach.get(r[c], ())]
        models += [(name, e) for e in k[3:15] + att if e > 0]
        anims += k[1] >= 0 or k[2] >= 0
        sounds += k[15] > 0
        other += bool(procs(k)) or k[16] > 0
    return models, anims, sounds + (r[11] > 0), other


def legion_models(v):
    """the models Legion shows for its visual `v`, whatever the moment"""
    names = [L.attach[e["Effect"]]["SpellVisualEffectNameID"] for ev in L.events.get(v, ())
             for e in L.effects.get(ev["SpellVisualKitID"], ()) if e["EffectType"] == 2 and e["Effect"] in L.attach]
    names += [m["SpellVisualEffectNameID"] for m in L.missiles.get(L.visuals[v]["SpellVisualMissileSetID"], ())
              if L.visuals[v]["SpellVisualMissileSetID"]]
    return {model_path(e) for e in names} - {""}


def pick(rows):
    """the row the spell stage would take: normal difficulty, no condition, highest priority, lowest id"""
    rows = [r for r in rows if r["DifficultyID"] == 0] or rows
    plain = [r for r in rows if not any(r[k] for k in ("ViewerUnitConditionID", "ViewerPlayerConditionID",
                                                       "CasterUnitConditionID", "CasterPlayerConditionID"))]
    return sorted(plain or rows, key=lambda r: (-r["Priority"], r["ID"]))[0]


def staged_spells():
    """id -> name and visual of the spells the spell stage made"""
    ids, out = {int(i) for i in STAGED["spells"]}, {}
    with open(STAGE + "spells/stage/csv/Spell.csv", encoding="utf-8-sig", newline="") as fh:
        r = csv.reader(fh)
        h = {c: n for n, c in enumerate(next(r))}
        name = next(c for c in h if c.startswith("Name"))
        for x in r:
            if x and int(x[0]) in ids:
                out[int(x[0])] = {"name": x[h[name]], "visual": int(x[h["SpellVisualID_1"]])}
    missing = ids - set(out)
    if missing:
        raise SystemExit("not in the staged Spell.csv: %s" % sorted(missing)[:10])
    return out


def cell(v):
    if isinstance(v, float):
        s = next(s for s in ("%.*g" % (p, v) for p in range(1, 10)) if C.f32(float(s)) == C.f32(v))
        return "%d" % float(s) if float(s) == int(float(s)) and abs(float(s)) < 1e15 else s
    return str(v)


def write_rows():
    os.makedirs(OUT, exist_ok=True)
    for t in TABLES:
        with open(OUT + t + ".csv", "w", encoding="utf-8", newline="") as fh:
            w = csv.writer(fh, quoting=csv.QUOTE_ALL, lineterminator="\r\n")
            w.writerow(HEAD[t])
            w.writerows([[cell(v) for v in new[t][i]] for i in sorted(new[t])])


def prune(used):
    """leaves only rows a spell reaches"""
    keep = {t: set() for t in TABLES}
    for v in used:
        r = new["SpellVisual"].get(v)
        if not r:
            continue
        keep["SpellVisual"].add(v)
        keep["SpellVisualEffectName"].add(r[8])
        keep["SpellMissileMotion"].add(r[21])
        for c in C.SLOTS:
            k = new["SpellVisualKit"].get(r[c])
            if k:
                keep["SpellVisualKit"].add(r[c])
                keep["SpellVisualEffectName"] |= set(k[3:15])
                for a in kit_models.get(r[c], ()):
                    keep["SpellVisualKitModelAttach"].add(a)
                    keep["SpellVisualEffectName"].add(new["SpellVisualKitModelAttach"][a][2])
                if c in C.ONE_SHOT and k[15] in looped:
                    note("kit: looped sound in a kit that plays once dropped")
                    k[15] = 0
    for t in TABLES:
        new[t] = {i: r for i, r in new[t].items() if i in keep[t]}


def released_spells():
    """{spell: the visual its row in the shared Spell.csv names} for the spells our client writes brought (client_released.json): that number is in
    the client, so it stays, also when a kit found its sound later"""
    path = os.path.join(HERE, "client_released.json")
    if not os.path.exists(path):
        return {}
    with open(path, encoding="utf-8") as fh:
        mine = {str(i) for t in json.load(fh).values() for i in t.get("Spell", ())}
    with open(LC.CSV_DIR + "/Spell.csv", encoding="utf-8-sig", newline="") as fh:
        r = csv.reader(fh)
        at = next(r).index("SpellVisualID_1")
        return {int(row[0]): int(row[at]) for row in r if row and row[0] in mine}


def main():
    spells, there = staged_spells(), released_spells()
    shown = C.group([r for r in C.load("SpellXSpellVisual") if r["SpellID"] in spells], "SpellID")
    result = []
    for s, x in sorted(spells.items()):
        rows = shown.get(s)
        v = pick(rows)["SpellVisualID"] if rows else 0
        if len({r["SpellVisualID"] for r in rows or ()}) > 1:
            listed["spells with a choice of visuals (the first is taken)"].add((s, x["name"], len(rows)))
        if not v:
            state, now = "none in Legion", 0
        elif v not in L.visuals:
            state, now = "Legion's row is missing", 0
        else:
            now = visual(v)
            state = "nothing 3.3.5 can show" if not now else "ours" if now in DC["SpellVisual"] else "new"
        if s in there and there[s] != now:
            note("spell in the client already: keeps the visual it has there")
            now, state = there[s], "ours" if there[s] else "nothing 3.3.5 can show"
            assert not now or now in DC["SpellVisual"], (s, now)
        result.append([s, x, v, now, state])
    prune({r[3] for r in result})
    lost_sounds = set()
    want, info, fewer = set(), {}, {True: [], False: []}
    for s, x, v, now, state in result:
        models = anims = sounds = other = 0
        if now:
            m, anims, sounds, other = contents(now)
            files = sorted({path_of(e) for _n, e in m})
            models = len(files)
            want |= {p for p in files if p not in CLIENT}
            lost = legion_models(v) - {p for p in files}
            if lost and state == "new":
                fewer[len(files) == 0].append((s, x["name"], ", ".join(sorted(C.stem(p) for p in lost))))
            lost_sounds |= {kit_silent[k] for k in (L.visual(v, lambda t: None)[c] for c in C.SLOTS) if k in kit_silent}
            lost_sounds |= set(visual_sounds.get(v, ()))
        info[s] = (models, anims, sounds, other)
    write_rows()
    with open(W + "spell_visual_map.csv", "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, lineterminator="\n")
        w.writerow(["SpellID", "SpellVisualID_1", "legion_visual", "state", "models", "animations", "sounds", "other", "visual_in_stage", "name"])
        w.writerows([[s, now, v, state, *info[s], x["visual"], x["name"]] for s, x, v, now, state in result])
    os.makedirs(WORK, exist_ok=True)
    json.dump(REG, open(WORK + "ids.json", "w"), indent=0)
    with open(WORK + "want_models.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("".join(p.replace("\\", "/") + "\n" for p in sorted(want)))
    states = collections.Counter(r[4] for r in result)
    had = sum(1 for r in result if r[2])
    now_n = sum(1 for r in result if r[3])
    drawn = sum(1 for r in result if r[3] and info[r[0]][0] + info[r[0]][3])
    before = sum(1 for r in result if r[1]["visual"])
    used = {path_of(e) for r in result if r[3] for _n, e in contents(r[3])[0]}
    silent_visuals = [r for r in result if r[3] and not info[r[0]][0] + info[r[0]][3]]
    md = ["# Broken Isles: spell visuals (step 1)", "", "Made by legion_visuals.py. Staged only, nothing was seen in the game.", "",
          "| Count | Number |", "|---|---:|", "| staged spells | %d |" % len(result), "| with a visual in Legion | %d |" % had,
          "| with a visual in the spell stage now | %d |" % before, "| with a visual after this step | %d |" % now_n,
          "| of these, with a model or another picture | %d |" % drawn,
          "| of these, only an animation or a sound | %d |" % len(silent_visuals)]
    md += ["| %s | %d |" % (k, n) for k, n in states.most_common()]
    md += ["| new rows in %s | %d |" % (t, len(new[t])) for t in TABLES]
    md += ["| models the visuals name | %d |" % len(used), "| of these the client lacks | %d |" % len(want),
           "| spells whose visual lost some of Legion's models | %d |" % len(fewer[False]),
           "| spells whose visual lost all of them | %d |" % len(fewer[True]),
           "| sound kits Legion plays that we do not hold | %d |" % len(lost_sounds)]
    md += ["", "## What 3.3.5 could not take, and other counts", "", "| What | Times |", "|---|---:|"]
    md += ["| %s | %d |" % kv for kv in notes.most_common()]
    for k in sorted(listed):
        md += ["", "## %s (%d)" % (k[0].upper() + k[1:], len(listed[k])), ""]
        md += ["- %s" % (", ".join(map(str, x)) if isinstance(x, tuple) else x) for x in sorted(listed[k], key=str)]
    md += ["", "## Spells without a visual although Legion has one", ""]
    md += ["- %d %s (Legion's visual %d): %s" % (r[0], r[1]["name"], r[2], r[4]) for r in result if r[2] and not r[3]]
    for k, title in ((True, "Visuals without a single one of Legion's models"), (False, "Visuals that lost some of Legion's models")):
        md += ["", "## %s (%d)" % (title, len(fewer[k])), ""] + ["- %d %s: %s" % x for x in fewer[k]]
    md += ["", "## Sound kits we do not hold", "", ", ".join(map(str, sorted(lost_sounds)))]
    with open(W + "visuals_report.md", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(md) + "\n")
    print("\n".join(md[4:24 + len(states)]))
    print("notes:")
    for k, n in notes.most_common():
        print("  %5d %s" % (n, k))
    print("lists:", {k: len(v) for k, v in listed.items()})


if __name__ == "__main__":
    main()
