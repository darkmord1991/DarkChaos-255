#!/usr/bin/env python3
"""Legion Assaults: what the copies cast, in readable lines, and what may not be in it.

    python a_spells.py             every spell of our staged smart_scripts; exit 1 with a fault
    python a_spells.py <spell>...  only these (to look for one)

Rows: Custom/CSV DBC/Spell.csv, over it the staged spells of the five zones. Amounts as a share of a player's health at 255, worked out as
SpellInfo.cpp does (scale_trap.py's rule for the flag 0x80000: the core multiplies again). Faults: a hit or tick above the limit, a missile
whose speed is a flight time (below 6), a slow of 100 % and more, a radius of the whole map, a target that needs a condition and has none,
an effect our core does not know, a summon (it would stay behind), an aura without an end. (Print-out: after o_spells.py.)
"""
import csv
import os
import struct
import sys

import a_common as A

REPO = "K:/Dark-Chaos/DarkChaos-255-Master"
ZONES = ("K:/tmp/legion_step1",)
LEVEL = 255
GROWTH = 10.93                                              # a player's health at 255 against 80 (DCBalanceReference: the cap is 1.5 times that)
P = 13134 + (LEVEL - 80) * 515
HIT, TICKS = 0.405, 0.60                                   # one hit; all ticks of an aura together: from those with a name
STAND = 10000                                               # so long does somebody stand in a burning place: ticks of the ground count no longer
FEW_HIT, FEW_TICKS = 0.25, 0.35                             # the same from an ordinary enemy, of whom several come
EFFECTS = {2: "hit", 3: "dummy", 6: "aura", 27: "ground", 28: "summon", 32: "missile", 64: "trigger", 77: "script", 98: "knock back", 31: "weapon %", 121: "weapon +",
           58: "weapon +", 17: "weapon +", 124: "pull", 10: "heal", 30: "energize", 142: "trigger value", 29: "leap", 5: "teleport", 41: "jump", 42: "jump to", 9: "leech",
           148: "missile value", 35: "area aura", 38: "dispel", 68: "interrupt", 96: "charge", 144: "knock back", 48: "stealth"}
AURAS = {3: "damage every", 4: "dummy", 12: "stun", 5: "confuse", 7: "fear", 26: "root", 33: "slow %", 31: "speed %", 79: "damage done %", 87: "damage taken %",
         138: "melee haste %", 193: "haste %", 23: "trigger every", 226: "script every", 42: "proc", 27: "silence", 60: "pacify silence", 39: "immune", 8: "heal every",
         14: "damage taken", 15: "damage shield", 53: "leech every", 69: "absorb", 227: "trigger value every", 101: "armour %", 142: "armour %", 118: "healing taken %",
         43: "proc damage", 99: "attack power", 10: "threat %", 22: "resistance", 13: "damage done", 54: "hit chance", 107: "modifier", 65: "cast speed %"}
ASKS_CONDITION = {7, 8, 38, 40, 46, 52, 60, 61}             # targets by entry: need a row of conditions (type 13)


def table(name, folder):
    with open("%s/%s.csv" % (folder, name), encoding="utf-8-sig", newline="") as fh:
        return {int(r["ID"]): r for r in csv.DictReader(fh)}


def dbc(name, column):
    """{id: a float column} of a DBC that has no CSV"""
    raw = open("%s/Custom/DBCs/%s.dbc" % (REPO, name), "rb").read()
    n, _f, size, _s = struct.unpack("<4i", raw[4:20])
    return {struct.unpack_from("<i", raw, 20 + k * size)[0]: struct.unpack_from("<f", raw, 20 + k * size + 4 * column)[0] for k in range(n)}


def rows(name):
    out = table(name, REPO + "/Custom/CSV DBC")
    for z in ZONES:
        if os.path.exists("%s/spells/stage/csv/%s.csv" % (z, name)):
            out.update(table(name, z + "/spells/stage/csv"))
    return out


def main():
    want = [int(a) for a in sys.argv[1:]]
    users, common = {}, set()
    if not want:
        import a_check
        R = a_check.staged()
        names = {r["entry"]: r["name"] for r in R["creature_template"]}
        plain = {r["entry"] for r in R["creature_template"] if not r["rank"] and r["HealthModifier"] < 3}
        for r in R["smart_scripts"]:
            if r["action_type"] == 11:
                users.setdefault(r["action_param1"], set()).add(names[r["entryorguid"]])
                if r["entryorguid"] in plain:
                    common.add(r["action_param1"])
        want = sorted(users)
    z = A.Zones()
    ruled = {r["e"] for r in z.q("SELECT SourceEntry e FROM conditions WHERE SourceTypeOrReferenceId = 13")}
    S, D, C, R_, G = rows("Spell"), rows("SpellDuration"), rows("SpellCastTimes"), dbc("SpellRadius", 1), dbc("SpellRange", 3)
    exp = {(int(a), int(b)): float(c) for a, b, c in A.live("SELECT level, class, damage_exp2 FROM creature_classlevelstats WHERE class = 1")}
    key = lambda t, w: next(k for k in next(iter(t.values())) if w in k)  # noqa: E731
    dk, ck = key(D, "Duration"), key(C, "Base")
    power = lambda lv: exp[lv, 1] if lv <= 80 else min(exp[lv, 1], exp[80, 1] * 1.5 * ((13134 + (lv - 80) * 515) / P * GROWTH))  # noqa: E731
    bad, warn = [], []

    def show(i, depth=0, via=None, times=1, top=None):
        top = top or i
        most, all_ = (FEW_HIT, FEW_TICKS) if top in common else (HIT, TICKS)
        r = S.get(i)
        if not r:
            bad.append("%d does not exist" % i)
            return
        n = lambda k: int(float(r[k] or 0))  # noqa: E731
        d, speed = int(float(D[n("DurationIndex")][dk])) if n("DurationIndex") in D else 0, float(r["Speed"] or 0)
        again = 1.0
        if n("Attributes") & 0x80000 and n("SpellLevel") > 0:
            again = power(LEVEL) / power(min(n("SpellLevel"), 255))
        print("%s%d %s | cast %.1f lasts %.1f range %s%s%s%s%s | visual %s%s" % (
            "      " * depth, i, r["Name_Lang_enUS"], int(float(C[n("CastingTimeIndex")][ck])) / 1000 if n("CastingTimeIndex") in C else 0, d / 1000,
            "%g" % G.get(n("RangeIndex"), 0), " speed %g" % speed if speed else "", " channel" if n("AttributesEx") & 0x44 else "",
            " mechanic %d" % n("Mechanic") if n("Mechanic") else "", " x%.1f (level %d)" % (again, n("SpellLevel")) if again != 1 else "", r["SpellVisualID_1"],
            "  <- " + ", ".join(sorted(users.get(i, ()))) if not depth else ""))
        if 0 < speed < 6:
            bad.append("%d speed %g is a flight time" % (i, speed))
        for k in "123":
            e, a = n("Effect_" + k), n("EffectAura_" + k)
            if not e:
                continue
            v = (n("EffectBasePoints_" + k) + max(1, n("EffectDieSides_" + k))) * again + float(r["EffectRealPointsPerLevel_" + k] or 0) * max(
                0, min(LEVEL, n("MaxLevel") or LEVEL) - n("SpellLevel"))
            ta, tb, every = n("ImplicitTargetA_" + k), n("ImplicitTargetB_" + k), n("EffectAuraPeriod_" + k)
            rad = R_.get(n("EffectRadiusIndex_" + k), 0)
            hit, tick = e in (2, 9, 142, 148), e in (6, 27, 35) and a in (3, 53, 227)
            share = v / P
            print("%s     #%s %s%s %s%s | targets %d/%d%s%s%s" % (
                "      " * depth, k, EFFECTS.get(e, "effect %d" % e), " " + AURAS.get(a, "aura %d" % a) if a else "",
                "%.2f P" % share if hit or tick or e == 10 or a == 8 else "%g" % round(v, 1), " every %.1f s" % (every / 1000) if every else "", ta, tb,
                " r %g" % rad if rad else "", " misc %s" % r["EffectMiscValue_" + k] if n("EffectMiscValue_" + k) else "",
                " -> %s" % r["EffectTriggerSpell_" + k] if n("EffectTriggerSpell_" + k) else ""))
            if hit and share * times > (most if times == 1 else all_):
                bad.append("%d #%s hits for %.2f P%s" % (i, k, share, " x%d" % times if times > 1 else ""))
            ticks = (min(d, STAND) if e == 27 else d) // every if every else 0
            if tick and d > 0 and share * ticks > all_:
                bad.append("%d #%s ticks for %.2f P together" % (i, k, share * ticks))
            if tick and every and d <= 0:
                bad.append("%d #%s ticks for ever" % (i, k))
            if a in (31, 33) and v <= -100:
                bad.append("%d #%s slows by %g" % (i, k, v))
            if rad > 200:
                bad.append("%d #%s radius %g" % (i, k, rad))
            if e > 164 or a > 316:
                bad.append("%d #%s effect %d aura %d: unknown here" % (i, k, e, a))
            if {ta, tb} & ASKS_CONDITION and i not in ruled:
                bad.append("%d #%s target %d/%d needs a condition" % (i, k, ta, tb))
            if e in (28, 41, 5, 29) and not (e == 5 and ta == 1) or a in (2, 6):      # Shadowstep moves the caster itself
                bad.append("%d #%s %s" % (i, k, EFFECTS.get(e, AURAS.get(a, "aura %d" % a))))
            if e in (6, 27, 35) and not d and a:
                warn.append("%d #%s an aura without a time" % (i, k))
            t = n("EffectTriggerSpell_" + k)
            if t and t != via and depth < 3:
                show(t, depth + 1, i, d // every if a in (23, 227) and every and d > 0 else times, top)

    for i in want:
        show(i)
    print("\n".join(["FAULT " + x for x in dict.fromkeys(bad)] + ["look: " + x for x in dict.fromkeys(warn)]))
    print("SPELLS: %d, faults %d, to look at %d" % (len(want), len(set(bad)), len(set(warn))))
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
