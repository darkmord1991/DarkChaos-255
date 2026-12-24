#!/usr/bin/env python3
"""Broken Isles five-mans and raids: hand-made changes of Legion's spell rows before they are converted. Used by d_setup.py.

Names of a data file dungeons/<map>.py (all may be missing):
  GROUND     {spell: (yards, second spell)}   effect 179 becomes a persistent area (27): for pools that lie still. The core does the
             damage, bots step out of it by themselves. (legion_spells.py)
  WORN       {spell: why}   effect 179 or aura 395 becomes a dummy aura on whoever casts it, with the AreaTrigger's own look as the
             aura's look. For areas that move, grow or do something special: the script summons a helper creature with an invisible
             body (flags_extra WITHOUT 128, or players see nothing), lets it cast the spell on itself, moves it and looks who stands in it.
  SPELL_FIX  {spell: {"why": text, "effects": {index: {column: value} | None}, "<table>": {column: value}}}   columns as in
             K:/tmp/legion_step0/wago_735 (EffectMiscValue_0 ...); None drops the effect; an index the spell does not have is added
             (copy of its first effect with the given columns). Tables: SpellMisc, SpellAuraOptions, SpellCooldowns, SpellInterrupts ...
             "all_difficulties": True changes the rows of every DifficultyID, else only the plain one (0).
"""
import csv
import hashlib
import json
import os

NAMES = ("GROUND", "WORN", "SPELL_FIX")
DUMMY = {"Effect": 6, "EffectAura": 4, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0,
         "EffectTriggerSpell": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}


def _rows(path):
    with open(path, encoding="utf-8", newline="") as fh:
        rd = csv.reader(fh)
        return next(rd), list(rd)


def _write(path, head, rows):
    with open(path + ".tmp", "w", encoding="utf-8", newline="") as fh:
        csv.writer(fh).writerows([head] + rows)
    os.replace(path + ".tmp", path)


def _set(row, col, change):
    if change.get("EffectRadiusIndex_0") and "EffectRadiusIndex_1" not in change:
        change = dict(change, EffectRadiusIndex_1=0)         # the radius named here counts, not target B's (legion_spells.py, reach)
    for k, v in change.items():
        n = col.get(k)
        if n is None and k[-2] == "_":
            n = col.get("%s[%s]" % (k[:-2], k[-1]))
        assert n is not None, ("SPELL_FIX: no such column", k)
        row[n] = str(v)
        if k == "EffectBasePoints" and "EffectBasePointsF" in col:
            row[col["EffectBasePointsF"]] = str(v)


def fresh_tables(folder, data):
    """A change of the three names: the converted tables are made again from Legion's."""
    mark, now = folder + "/fixes.key", hashlib.md5(json.dumps([sorted((str(k), str(v)) for k, v in data.get(n, {}).items())
                                                               for n in NAMES]).encode()).hexdigest()
    old = open(mark).read() if os.path.exists(mark) else ""
    if old != now and os.path.isdir(folder):
        for name in os.listdir(folder):
            if name.endswith(".csv"):
                os.remove("%s/%s" % (folder, name))
    os.makedirs(folder, exist_ok=True)
    with open(mark, "w") as fh:
        fh.write(now)


def fix(folder, data):
    """WORN and SPELL_FIX in the converted tables of one stage. A second run changes nothing."""
    worn, fixes = data.get("WORN", {}), data.get("SPELL_FIX", {})
    if not worn and not fixes:
        return
    path = folder + "/SpellEffect.csv"
    head, rows = _rows(path)
    c = {x: n for n, x in enumerate(head)}
    out, seen, have = [], set(), set()
    for r in rows:
        s, i, plain = int(r[c["SpellID"]]), int(r[c["EffectIndex"]]), r[c["DifficultyID"]] == "0"
        if s in worn and (r[c["Effect"]] == "179" or r[c["EffectAura"]] == "395"):
            _set(r, c, DUMMY)
            seen.add(s)
        f = fixes.get(s)
        if f and (plain or f.get("all_difficulties")):
            have.add((s, i))
            e = f.get("effects", {})
            if i in e:
                if e[i] is None:
                    continue
                _set(r, c, e[i])
        out.append(r)
    for s, f in sorted(fixes.items()):
        for i, e in sorted(f.get("effects", {}).items()):
            if (s, i) not in have and e:
                r = [x for x in next(x for x in out if int(x[c["SpellID"]]) == s)]
                r[c["EffectIndex"]], r[c["ID"]] = str(i), "0"
                _set(r, c, e)
                out.append(r)
    own = {s for s in worn for e in fixes.get(s, {}).get("effects", {}).values() if e and e.get("EffectAura", 4) != 4}   # changed by hand too
    lack = sorted(set(worn) - seen - own - {int(r[c["SpellID"]]) for r in out if r[c["EffectAura"]] == "4"})
    assert not lack, ("WORN: no AreaTrigger effect", lack)
    _write(path, head, out)
    for t in sorted({k for f in fixes.values() for k in f} - {"why", "effects", "all_difficulties"}):
        head, rows = _rows("%s/%s.csv" % (folder, t))
        c = {x: n for n, x in enumerate(head)}
        for r in rows:
            f = fixes.get(int(r[c["SpellID"]]), {})
            if t in f and ("DifficultyID" not in c or r[c["DifficultyID"]] == "0" or f.get("all_difficulties")):
                _set(r, c, f[t])
        _write("%s/%s.csv" % (folder, t), head, rows)
    print("spell fixes: %d worn areas, %d spells changed by hand" % (len(worn), len(fixes)))


def visuals(L, C, DC, dc_attach, dc_table, data, staged):
    """legion_visuals.py, before it converts: rows the zones and earlier instances have staged count as ours; the look of a worn
    AreaTrigger (event 9 -> 10 at the area) becomes the state kit of the aura, bound to the helper's feet."""
    for folder in staged:
        for t in DC:
            if os.path.exists("%s/visuals/dbc_rows/%s.csv" % (folder, t)):
                for i, r in dc_table(t, folder + "/visuals/dbc_rows")[1].items():
                    if i not in DC[t]:
                        DC[t][i] = r
                        if t == "SpellVisualKitModelAttach":
                            dc_attach[r[1]].append(r)
    worn = set(data.get("WORN", {}))
    shown = {r["SpellVisualID"] for r in C.load("SpellXSpellVisual") if r["SpellID"] in worn}
    kits = set()
    for v in shown:
        for e in L.events.get(v, ()):
            if (e["StartEvent"], e["EndEvent"], e["TargetType"]) == (9, 10, 3):
                e["StartEvent"], e["EndEvent"], e["TargetType"] = 7, 8, 2
                kits.add(e["SpellVisualKitID"])
    for k in kits:
        for e in L.effects.get(k, ()):
            a = L.attach.get(e["Effect"]) if e["EffectType"] == 2 else None
            if a and a["AttachmentID"] == 127:
                a["AttachmentID"] = 19
    if worn:
        print("worn areas: %d spells, %d visuals, %d kits" % (len(worn), len(shown), len(kits)))
