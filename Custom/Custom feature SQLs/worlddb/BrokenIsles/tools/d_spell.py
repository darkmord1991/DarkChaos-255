#!/usr/bin/env python3
"""Broken Isles five-mans: Legion's spells (7.3.5.26972) in a few readable lines, for porting scripts. Writes nothing but its cache.

    .venv/Scripts/python.exe -B -X utf8 d_spell.py 192706 192708 [-r] [-c file.cpp ...] </dev/null
    -r   also the spells these ones trigger          -c   every number of the given C++ files that is a spell's

One spell:  id name | cast time, duration, range, speed | school, mechanic, stacks | description
            #n effect (aura) amount, radius or chain, period, misc, targets A/B, trigger; [d1] = only for that difficulty
"3.3.5" at the end of an effect line: our core does not know that effect or aura.
"""
import csv
import os
import re
import sqlite3
import sys

WAGO = "K:/tmp/legion_step0/wago_735"
CACHE = "K:/tmp/legion_step3/dungeons/tools/spells735.sqlite"
TABLES = ("Spell", "SpellMisc", "SpellEffect", "SpellAuraOptions", "SpellRadius", "SpellRange", "SpellDuration", "SpellCastTimes",
          "SpellTargetRestrictions", "SpellCategories", "SpellInterrupts", "SpellXSpellVisual", "SpellCooldowns", "SpellPower")
MAX_EFFECT, MAX_AURA = 164, 316
EFFECTS = {1: "instakill", 2: "damage", 3: "dummy", 5: "teleport", 6: "aura", 9: "leech", 10: "heal", 18: "resurrect", 24: "create item",
           27: "ground aura", 28: "summon", 29: "leap", 30: "energize", 31: "weapon %", 35: "area aura party", 36: "learn", 38: "dispel",
           41: "jump", 42: "jump dest", 50: "summon object", 53: "enchant", 58: "weapon dmg", 61: "send event", 62: "power burn", 64: "trigger",
           65: "area aura raid", 67: "heal max", 68: "interrupt", 77: "script", 86: "activate object", 87: "?87", 96: "charge", 98: "knock back",
           104: "summon object 1", 119: "area aura pet", 121: "norm weapon", 128: "area aura friend", 129: "area aura enemy", 132: "play music",
           136: "heal %", 137: "energize %", 138: "leap back", 140: "force cast", 141: "force cast value", 142: "trigger value",
           144: "knock back dest", 145: "pull to dest", 148: "trigger missile value", 149: "charge dest", 32: "trigger missile",
           151: "trigger 2", 160: "force cast 2", 164: "remove aura", 179: "AREATRIGGER", 183: "?183", 196: "scene", 198: "play scene"}
AURAS = {3: "periodic dmg", 4: "dummy", 8: "periodic heal", 12: "stun", 13: "dmg done", 16: "stealth", 18: "invisibility", 22: "resist",
         23: "periodic trigger", 26: "root", 27: "silence", 31: "speed", 33: "slow", 36: "shapeshift", 42: "proc trigger", 43: "proc dmg",
         44: "track", 53: "periodic leech", 56: "transform", 58: "swim speed", 61: "scale", 65: "cast speed", 69: "absorb", 77: "mech immunity",
         78: "mounted", 79: "dmg done %", 81: "split %", 87: "dmg taken %", 88: "regen", 89: "periodic dmg %", 101: "resist %", 105: "safe fall",
         118: "healing taken %", 133: "max health %", 138: "melee haste", 193: "haste %", 206: "fly speed vehicle", 226: "periodic dummy",
         227: "trigger w. value", 236: "vehicle", 262: "ignore state", 263: "allow only", 269: "ignore absorb", 271: "dmg from caster",
         319: "melee haste 3", 332: "OVERRIDE ACTION", 366: "?366", 419: "?419", 5: "confuse", 7: "fear", 10: "threat", 14: "dmg taken",
         34: "max health", 39: "school immunity", 41: "dispel immunity", 60: "pacify silence", 25: "pacify", 6: "charm", 11: "taunt",
         95: "ghost", 296: "vehicle id", 293: "override spells", 261: "phase", 255: "mech dmg taken %", 229: "aoe avoid", 267: "immunity",
         275: "mod ignore form", 249: "?", 278: "disarm", 292: "?", 295: "?", 315: "?"}


def cache():
    if os.path.exists(CACHE):
        return sqlite3.connect(CACHE)
    db = sqlite3.connect(CACHE + ".tmp")
    for t in TABLES:
        with open("%s/%s.csv" % (WAGO, t), encoding="utf-8-sig", newline="") as fh:
            rd = csv.reader(fh)
            head = next(rd)
            db.execute("CREATE TABLE %s (%s)" % (t, ", ".join('"%s"' % h for h in head)))
            db.executemany("INSERT INTO %s VALUES (%s)" % (t, ",".join("?" * len(head))), rd)
        key = "SpellID" if "SpellID" in head else "ID"
        db.execute("CREATE INDEX i_%s ON %s (%s)" % (t, t, key))
    db.commit()
    db.close()
    os.replace(CACHE + ".tmp", CACHE)
    return sqlite3.connect(CACHE)


class Spells:
    def __init__(self):
        self.db = cache()
        self.db.row_factory = sqlite3.Row

    def rows(self, table, sid, key="SpellID"):
        return self.db.execute("SELECT * FROM %s WHERE %s = ?" % (table, key), (str(sid),)).fetchall()

    def one(self, table, sid, key="SpellID"):
        r = self.rows(table, sid, key)
        r.sort(key=lambda x: int(x["DifficultyID"]) if "DifficultyID" in x.keys() else 0)
        return r[0] if r else None

    def name(self, sid):
        r = self.one("Spell", sid, "ID")
        return r["Name_lang"] if r else None

    def show(self, sid):
        """(text, spells it triggers)"""
        s, m = self.one("Spell", sid, "ID"), self.one("SpellMisc", sid)
        if not s:
            return "%s: NOT IN 7.3.5" % sid, []
        head, more = [], []
        if m:
            ct, du = self.one("SpellCastTimes", m["CastingTimeIndex"], "ID"), self.one("SpellDuration", m["DurationIndex"], "ID")
            ra = self.one("SpellRange", m["RangeIndex"], "ID")
            head.append("cast %.4g" % (int(ct["Base"]) / 1000) if ct else "cast -")
            head.append("dur %.4g" % (int(du["Duration"]) / 1000) if du and du["Duration"] != "-1" else "dur forever" if du else "dur -")
            head.append("range %s" % ra["RangeMax_0"] if ra else "range -")
            if float(m["Speed"]):
                head.append("speed %s" % m["Speed"])
            head.append("school %s" % m["SchoolMask"])
            a = [int(m["Attributes_%d" % n]) & 0xFFFFFFFF for n in range(3)]
            head += [x for x, on in (("PASSIVE", a[0] & 0x40), ("scales", a[0] & 0x80000), ("channel", a[1] & 0x44)) if on]
        ao, tr, ca = self.one("SpellAuraOptions", sid), self.one("SpellTargetRestrictions", sid), self.one("SpellCategories", sid)
        if ao:
            if int(ao["CumulativeAura"]):
                head.append("stacks %s" % ao["CumulativeAura"])
            if int(ao["ProcTypeMask"]):
                head.append("proc 0x%X %s%% charges %s icd %s" % (int(ao["ProcTypeMask"]), ao["ProcChance"], ao["ProcCharges"], ao["ProcCategoryRecovery"]))
        if tr and (int(tr["MaxTargets"]) or float(tr["ConeDegrees"]) or float(tr["Width"])):
            head.append("max %s cone %s width %s" % (tr["MaxTargets"], tr["ConeDegrees"], tr["Width"]))
        if ca and (int(ca["Mechanic"]) or int(ca["DispelType"])):
            head.append("mechanic %s dispel %s" % (ca["Mechanic"], ca["DispelType"]))
        vis = self.one("SpellXSpellVisual", sid)
        head.append("visual %s" % vis["SpellVisualID"] if vis else "NO VISUAL")
        text = re.sub(r"\s+", " ", (s["Description_lang"] or "") + (" || " + s["AuraDescription_lang"] if s["AuraDescription_lang"] else ""))
        out = ["%s %s | %s%s" % (sid, s["Name_lang"], ", ".join(head), (" | " + text[:260]) if text.strip() else "")]
        for e in sorted(self.rows("SpellEffect", sid), key=lambda x: (int(x["DifficultyID"]), int(x["EffectIndex"]))):
            ef, au = int(e["Effect"]), int(e["EffectAura"])
            line = "   #%s %d %s" % (e["EffectIndex"], ef, EFFECTS.get(ef, "?"))
            if au:
                line += " (%d %s)" % (au, AURAS.get(au, "?"))
            line += " %s" % e["EffectBasePoints"]
            for k, tag in (("EffectRadiusIndex_0", "r"), ("EffectRadiusIndex_1", "r2")):
                if int(e[k]):
                    r = self.one("SpellRadius", e[k], "ID")
                    line += ", %s %s" % (tag, r["Radius"] if r and float(r["Radius"]) else (r and r["RadiusMax"]))
            if int(e["EffectChainTargets"]):
                line += ", chain %s" % e["EffectChainTargets"]
            if int(e["EffectAuraPeriod"]):
                line += ", every %.4g s" % (int(e["EffectAuraPeriod"]) / 1000)
            line += ", misc %s/%s, targets %s/%s" % (e["EffectMiscValue_0"], e["EffectMiscValue_1"], e["ImplicitTarget_0"], e["ImplicitTarget_1"])
            if int(e["EffectTriggerSpell"]):
                line += ", TRIGGERS %s %s" % (e["EffectTriggerSpell"], self.name(e["EffectTriggerSpell"]))
                more.append(int(e["EffectTriggerSpell"]))
            if int(e["DifficultyID"]):
                line += " [d%s]" % e["DifficultyID"]
            out.append(line + (" !3.3.5" if ef > MAX_EFFECT or au > MAX_AURA else ""))
        return "\n".join(out), more


def main():
    args, sp, ids, rec = sys.argv[1:], Spells(), [], "-r" in sys.argv
    if "-c" in args:
        for path in args[args.index("-c") + 1:]:
            with open(path, encoding="utf-8", errors="replace") as fh:
                text = re.sub(r"//.*|/\*.*?\*/", "", fh.read())
            ids += [int(x) for x in re.findall(r"\b(1[5-9]\d{4}|2\d{5})\b", text)]
        args = args[:args.index("-c")]
        ids = [i for i in ids if sp.name(i)]
    ids += [int(a) for a in args if a.isdigit()]
    ids, seen = list(dict.fromkeys(ids)), set()
    while ids:
        i = ids.pop(0)
        if i in seen:
            continue
        seen.add(i)
        text, more = sp.show(i)
        print(text)
        if rec:
            ids = more + ids


if __name__ == "__main__":
    main()
