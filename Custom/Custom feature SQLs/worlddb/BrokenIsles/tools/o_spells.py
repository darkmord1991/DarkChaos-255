#!/usr/bin/env python3
"""World bosses of the Broken Isles: the staged 3.3.5 spell rows in readable lines, and what may not be in them.

    .venv/Scripts/python.exe -B -X utf8 o_spells.py [spell ...] </dev/null          default: all of the stage's new spells

Amounts as a share of a player's health at 255. Reported as a fault: a flight speed below 6 (Legion writes seconds there), a single
hit above 0.46, an effect or aura our core does not know, an area without a radius, an aura without an end, a spell script's target
that the row does not have.
"""
import csv
import re
import struct
import sys

import o_setup as O

S = O.activate()
import legion_setup as LS  # noqa: E402

DBC = LS.LC.REPO + "/Custom/DBCs/"
P = LS.PB.player_hp(255)
AREAS = {7, 8, 15, 16, 20, 22, 24, 28, 30, 31, 33, 34, 54, 56, 104}
TARGET_OF = {"area": 15, "place": 16, "cone": 24}
EFFECTS = {2: "hit", 3: "dummy", 6: "aura", 27: "ground", 28: "summon", 32: "missile", 64: "trigger", 77: "script", 98: "knock back", 31: "weapon %",
           121: "weapon", 58: "weapon +", 124: "pull", 10: "heal", 30: "energize", 142: "trigger value", 29: "leap", 5: "teleport", 41: "jump", 42: "jump to"}
AURAS = {3: "damage every", 4: "dummy", 12: "stun", 5: "confuse", 7: "fear", 6: "charm", 2: "possess", 26: "root", 33: "speed %", 31: "speed %", 79: "damage done %",
         87: "damage taken %", 104: "water walk", 138: "melee haste %", 61: "scale %", 56: "transform", 23: "trigger every", 216: "cast haste %",
         193: "haste %", 226: "script every", 42: "proc", 255: "mechanic damage taken %", 11: "taunt", 27: "silence", 60: "pacify silence", 39: "immune",
         22: "resistance", 144: "safe fall", 192: "slow attack %", 8: "heal every", 14: "damage taken", 20: "heal % every", 142: "armour %", 101: "armour %"}


def dbc(name, *fields):
    raw = open(DBC + name + ".dbc", "rb").read()
    n, _f, size, _s = struct.unpack("<4i", raw[4:20])
    return {struct.unpack_from("<i", raw, 20 + k * size)[0]: tuple(struct.unpack_from("<" + t, raw, 20 + k * size + 4 * c)[0] for c, t in fields)
            for k in range(n)}


def table(name, folder=None):
    with open("%s/%s.csv" % (folder or LS.LC.CSV_DIR, name), encoding="utf-8-sig", newline="") as fh:
        return {int(r["ID"]): r for r in csv.DictReader(fh)}


def main():
    want = {int(a) for a in sys.argv[1:] if a.isdigit()}
    stage = LS.STAGE + "/spells/stage/csv"
    radius, rng = dbc("SpellRadius", (1, "f")), dbc("SpellRange", (3, "f"), (4, "f"))
    cast, dur = table("SpellCastTimes"), table("SpellDuration")
    import os
    for name, d in (("SpellCastTimes", cast), ("SpellDuration", dur)):
        if os.path.exists("%s/%s.csv" % (stage, name)):
            d.update(table(name, stage))
    import json
    new = set(json.load(open(LS.OUT + "/staged_ids.json", encoding="utf-8"))["spells"])
    rows = {i: r for i, r in table("Spell", stage).items() if i in (want or new)}
    scripts = {}
    for b in S.data["BOSSES"].values():
        for s, v in b["scripts"].items():
            scripts[s] = (v,) if isinstance(v, str) else v
    bad = []
    for i, r in sorted(rows.items()):
        v = {k: r[k] for k in r}
        n = lambda k: int(float(v[k]))                                                     # noqa: E731
        d = int(dur[n("DurationIndex")]["Duration"]) if n("DurationIndex") in dur else 0
        speed = float(v["Speed"])
        print("%d %s | cast %.1f dur %s range %d%s%s%s%s%s | visual %s%s" % (
            i, v["Name_Lang_enUS"], int(cast[n("CastingTimeIndex")]["Base"]) / 1000 if n("CastingTimeIndex") in cast else 0, "ever" if d < 0 else "%.1f" % (d / 1000),
            max(rng.get(n("RangeIndex"), (0, 0))), " speed %g" % speed if speed else "", " channel" if n("AttributesEx") & 0x44 else "",
            " dispel %d" % n("DispelType") if n("DispelType") else "", " mechanic %d" % n("Mechanic") if n("Mechanic") else "",
            " stacks %d" % n("CumulativeAura") if n("CumulativeAura") else "", v["SpellVisualID_1"], " max targets %s" % v["MaxTargets"] if n("MaxTargets") else ""))
        if 0 < speed < 6:
            bad.append("%d speed %g" % (i, speed))
        targets = set()
        for k in "123":
            e, a = n("Effect_" + k), n("EffectAura_" + k)
            if not e:
                continue
            lo, hi = n("EffectBasePoints_" + k) + 1, n("EffectBasePoints_" + k) + max(1, n("EffectDieSides_" + k))
            ta, tb, rad = n("ImplicitTargetA_" + k), n("ImplicitTargetB_" + k), radius.get(n("EffectRadiusIndex_" + k), (0,))[0]
            targets |= {ta, tb}
            many = e in (2, 9, 10) or e in (6, 27, 35, 65) and a in (3, 8, 53, 15)
            print("     #%d %s%s %s%s | targets %d/%d r %g%s%s" % (
                int(k) - 1, EFFECTS.get(e, "effect %d" % e), " " + AURAS.get(a, "aura %d" % a) if a else "", "%.3f P" % (hi / P) if many else hi,
                " every %.1f s" % (n("EffectAuraPeriod_" + k) / 1000) if n("EffectAuraPeriod_" + k) else "", ta, tb, rad,
                " misc %s/%s" % (v["EffectMiscValue_" + k], v["EffectMiscValueB_" + k]) if n("EffectMiscValue_" + k) or n("EffectMiscValueB_" + k) else "",
                " -> %s" % v["EffectTriggerSpell_" + k] if n("EffectTriggerSpell_" + k) else ""))
            if many and hi > 0.46 * P:
                bad.append("%d #%d %.2f P" % (i, int(k) - 1, hi / P))
            if e > 164 or a > 316:
                bad.append("%d #%d effect %d aura %d" % (i, int(k) - 1, e, a))
            if (ta in AREAS or tb in AREAS) and not rad:
                bad.append("%d #%d an area without a radius" % (i, int(k) - 1))
            if e in (6, 27, 35) and not d:
                bad.append("%d #%d an aura without a time" % (i, int(k) - 1))
        for s in scripts.get(i, ()):
            m = re.match(r"spell_legion_boss_(area|place|cone)_dc", s)
            if m and TARGET_OF[m.group(1)] not in targets:
                bad.append("%d: %s, but its targets are %s" % (i, s, sorted(targets - {0})))
    for i in sorted((want or set(scripts)) - set(rows)):
        bad.append("%d is not staged" % i)
    print("\n".join("FAULT " + x for x in bad))
    print("spells %d, faults %d" % (len(rows), len(bad)))


if __name__ == "__main__":
    main()
