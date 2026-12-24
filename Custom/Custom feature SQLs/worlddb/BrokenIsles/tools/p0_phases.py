#!/usr/bin/env python3
"""Broken Isles step 0, phases: what the phased spawns of LegionCore-Reforged become on 3.3.5. Reads only.

    python p0_phases.py      -> K:/tmp/legion_step0/out/p0_phases.json + .md

Reforged: `phase_definitions` (zone, entry, phase ids, flags) with `conditions` type 23 (SourceGroup zone, SourceEntry
entry). A definition without a condition is always on. A spawn is seen when one of its phase ids is on.
The visibility rule of a spawn = the set of condition groups that turn one of its phases on. Spawns with the same rule
can share one 3.3.5 bit; two rules can share a bit only where their spawns stand in different areas and
`dc_quest_phase` gets an area column (a player who earns the bit sees everything that has it).

  always   a phase of the spawn is on without a condition: plain spawn
  never    no definition names a phase of the spawn: nobody sees it in Reforged either
  class    only class, artifact, order hall or profession quests turn it on: left out
  story    a quest of our story set turns it on: needs a bit (20 spawns or more, or an enemy) or a condition row
"""
import json
import sys
from collections import Counter, defaultdict

sys.path.insert(0, __file__.replace("\\", "/").rsplit("/", 1)[0])
import legion_common as lc  # noqa: E402

I = lc.I
R = lc.Db("reforged")
with open(lc.OUT + "/p0_quests.json", encoding="utf-8") as fh:
    QUESTS = {r["id"]: r for r in json.load(fh)}
AREA = {I(r["ID"]): r for r in lc.wago("AreaTable")}
COND = {8: "rewarded", 9: "taken", 14: "never taken", 28: "complete", 41: "daily done", 43: "daily done", 6: "team",
        15: "class", 27: "level", 2: "item", 1: "aura", 23: "area", 16: "race"}
QCOND = {8, 9, 14, 28, 41, 43}

defs = defaultdict(list)            # (zone, phase id) -> definition entries
info = {}
for r in R.q("SELECT * FROM phase_definitions WHERE zoneId IN (%s)" % ",".join(map(str, lc.ZONES))):
    info[r["zoneId"], r["entry"]] = r["comment"]
    for p in str(r["phaseId"] or "").replace(",", " ").split():
        defs[r["zoneId"], I(p)].append(r["entry"])
conds = defaultdict(lambda: defaultdict(set))
for r in R.q("SELECT * FROM conditions WHERE SourceTypeOrReferenceId = 23"):
    conds[r["SourceGroup"], r["SourceEntry"]][r["ElseGroup"]].add(
        (r["ConditionTypeOrReference"], I(r["ConditionValue1"]), I(r["NegativeCondition"])))


def rule(zone, phases):
    groups, named = set(), False
    for p in phases:
        for e in defs.get((zone, p), ()):
            named = True
            c = conds.get((zone, e))
            if not c:
                return "always", frozenset()
            groups |= {frozenset(g) for g in c.values()}
    if not named:
        return "never", frozenset()
    qs = {v for g in groups for t, v, _n in g if t in QCOND}
    return ("story" if qs & set(QUESTS) else "class"), frozenset(groups)


rtype = {}
for tab in ("creature_template_wdb",):
    for r in R.q("SELECT Entry, Classification, Type, Name1 FROM " + tab):
        rtype[r["Entry"]] = (r["Classification"], r["Type"], r["Name1"])
fac = {r["entry"]: r["faction"] for r in R.q("SELECT entry, faction FROM creature_template")}
ft = {I(r["ID"]): r for r in lc.wago("FactionTemplate")}


def hostile(entry):
    """The template's faction is an enemy of both player groups (EnemyGroup bit 1 = players, 2 / 4 = Alliance / Horde)."""
    r = ft.get(I(fac.get(entry)))
    return bool(r and I(r.get("EnemyGroup")) & 7) or fac.get(entry) in (14, 16)


Z = {}
for zone, (name, _lo, _hi) in lc.ZONES.items():
    rules = defaultdict(lambda: {"c": 0, "g": 0, "enemy": 0, "areas": Counter(), "npcs": Counter(), "phases": Counter(),
                                 "xy": []})
    total = Counter()
    for kind, tab in (("c", "creature"), ("g", "gameobject")):
        for s in R.spawns(tab, lc.MAP):
            if s["zone"] != zone:
                continue
            total[kind] += 1
            if not s["phases"]:
                total[kind, "no phase"] += 1
                continue
            k, g = rule(zone, s["phases"])
            total[kind, k] += 1
            x = rules[k, g]
            x[kind] += 1
            x["areas"][s["area"]] += 1
            x["xy"].append((s["x"], s["y"]))
            x["phases"][" ".join(map(str, sorted(s["phases"])[:3]))] += 1
            if kind == "c":
                x["npcs"][(rtype.get(s["id"]) or ("", "", str(s["id"])))[2]] += 1
                x["enemy"] += hostile(s["id"])
    out = []
    for (k, g), x in rules.items():
        if k != "story":
            continue
        qs = Counter((v, COND.get(t, t), "not" if n else "") for gr in g for t, v, n in gr)
        out.append({"creatures": x["c"], "objects": x["g"], "enemies": x["enemy"],
                    "areas": [(a, (AREA.get(a) or {}).get("AreaName_lang", "?"), n) for a, n in x["areas"].most_common(4)],
                    "quests": sorted({v for gr in g for t, v, _n in gr if t in QCOND}),
                    "rule": [sorted("%s%s %d" % ("not " if n else "", COND.get(t, t), v) for t, v, n in gr) for gr in g],
                    "npcs": x["npcs"].most_common(5), "all_areas": sorted(x["areas"]), "xy": x["xy"]})
    out.sort(key=lambda r: -(r["creatures"] + r["objects"]))
    big = [r for r in out if r["creatures"] + r["objects"] >= 20]
    small = [r for r in out if r["creatures"] + r["objects"] < 20]
    foe = [r for r in small if r["enemies"]]
    Z[zone] = {"name": name, "total": {str(k): v for k, v in total.items()}, "rules": out, "bits": len(big) + len(foe),
               "big": len(big), "small_enemy": len(foe), "small_peaceful": len(small) - len(foe),
               "condition_spawns": sum(r["creatures"] + r["objects"] for r in small if not r["enemies"])}

# ------------------------------------------------------------------ how few bits the bit rules need
# Two rules may share a bit when no spawn of one stands within CLEAR yards of a spawn of the other and they have no area
# in common (the rule then carries its areas; the layer is worked out again at every area change).
CLEAR = 400.0
need = [(z, r) for z, v in Z.items() for r in v["rules"] if r["creatures"] + r["objects"] >= 20 or r["enemies"]]


def clash(a, b):
    if set(a["all_areas"]) & set(b["all_areas"]):
        return True
    return any((x1 - x2) ** 2 + (y1 - y2) ** 2 < CLEAR ** 2 for x1, y1 in a["xy"] for x2, y2 in b["xy"])


near = {i: {j for j in range(len(need)) if j != i and clash(need[i][1], need[j][1])} for i in range(len(need))}
colour = {}
while len(colour) < len(need):          # DSATUR: the rule with the most different neighbour bits first
    i = max((k for k in near if k not in colour),
            key=lambda k: (len({colour[n] for n in near[k] if n in colour}), len(near[k])))
    used = {colour[n] for n in near[i] if n in colour}
    colour[i] = next(c for c in range(len(need)) if c not in used)
for i, (_z, r) in enumerate(need):
    r["bit"] = colour[i] + 1
per_zone = {z: len({colour[i] for i in colour if need[i][0] == z}) for z in Z}
bits_line = ("Bits: %d rules need a bit. One bit each: %d. One map with an area list per rule: %d bits. Per zone alone: %s." % (
    len(need), len(need), len(set(colour.values())), ", ".join("%s %d" % (Z[z]["name"], n) for z, n in per_zone.items())))
for v in Z.values():
    for r in v["rules"]:
        r.pop("xy")

md = ["| Zone | Creature spawns | no phase | always | story | class | never | different story rules | with 20+ spawns | small, "
      "with enemies | small, peaceful (spawns) | quests in the rules |", "|---|---|---|---|---|---|---|---|---|---|---|---|"]
for z in Z.values():
    t = z["total"]
    g = lambda k: t.get(str(("c", k)), 0)  # noqa: E731
    md.append("| %s | %d | %d | %d | %d | %d | %d | %d | %d | %d | %d (%d) | %d |" % (
        z["name"], t.get("c", 0), g("no phase"), g("always"), g("story"), g("class"), g("never"), len(z["rules"]), z["big"],
        z["small_enemy"], z["small_peaceful"], z["condition_spawns"], len({q for r in z["rules"] for q in r["quests"]})))
md += ["", bits_line]
for z in Z.values():
    md += ["", "%s, rules with 20 spawns or more:" % z["name"]]
    for r in z["rules"]:
        if r["creatures"] + r["objects"] >= 20:
            md.append("- %d creatures (%d enemies) + %d objects, %s: quests %s; %s" % (
                r["creatures"], r["enemies"], r["objects"], ", ".join("%s %d" % (a[1], a[2]) for a in r["areas"][:2]),
                r["quests"][:8], ", ".join("%s %d" % n for n in r["npcs"][:3])))
with open(lc.OUT + "/p0_phases.json", "w", encoding="utf-8") as fh:
    json.dump(Z, fh, indent=1, ensure_ascii=False)
with open(lc.OUT + "/p0_phases.md", "w", encoding="utf-8") as fh:
    fh.write("\n".join(md) + "\n")
print("\n".join(md))
