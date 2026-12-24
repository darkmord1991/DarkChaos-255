#!/usr/bin/env python3
"""Broken Isles step 0, zones: spawns, looks, spells, vehicles, services, flight points, graveyards, subzones, rares,
chests and gathering nodes of the five zones and Dalaran. Reads only.

    python p0_zones.py       -> K:/tmp/legion_step0/out/p0_zones.json + .md

Looks are compared by display id AND model: an id DC has with the same model is `have`, with another model `collision`
(needs a fresh id), without a row `row`. `models new` counts the different model files behind missing looks that are not
in the test client's file list of 2026-12-21 (an upper bound: later Pandaria releases added files).
"""
import csv
import json
import os
import re
import sys
from collections import Counter, defaultdict

sys.path.insert(0, __file__.replace("\\", "/").rsplit("/", 1)[0])
import legion_common as lc  # noqa: E402

I = lc.I
SRC = {"bfa": lc.Db("bfa"), "ref": lc.Db("reforged"), "arg": lc.Db("argus")}
LISTFILE = "K:/Dark-Chaos/wow.export-main/tools/.casc-cache/community-listfile.csv"
CLIENT_INV = "K:/tmp/pandaria_step2/client_inv_20261221.csv"
AREAS = dict(lc.ZONES)
AREAS[lc.HUB] = ("Dalaran", 230, 255)


def norm(p):
    p = (p or "").strip().replace("\\", "/").lower()
    return p[:-4] + ".m2" if p.endswith((".mdx", ".mdl")) else p


def dc_rows(name):
    with open(os.path.join(lc.CSV_DIR, name), encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


CDI = {I(r["ID"]): I(r["ModelID"]) for r in lc.wago("CreatureDisplayInfo")}
CMD = {I(r["ID"]): I(r["FileDataID"]) for r in lc.wago("CreatureModelData")}
GDI = {I(r["ID"]): I(r["FileDataID"]) for r in lc.wago("GameObjectDisplayInfo")}
want = set(CMD.values()) | set(GDI.values())
PATH = {}
with open(LISTFILE, encoding="utf-8", errors="replace") as fh:
    for line in fh:
        a, _s, b = line.partition(";")
        if a.isdigit() and int(a) in want:
            PATH[int(a)] = norm(b)
DC_CMD = {I(r["ID"]): norm(r["ModelName"]) for r in dc_rows("CreatureModelData.csv")}
DC_CDI = {I(r["ID"]): DC_CMD.get(I(r["ModelID"]), "") for r in dc_rows("CreatureDisplayInfo.csv")}
DC_GDI = {I(r["ID"]): norm(r["ModelName"]) for r in dc_rows("GameObjectDisplayInfo.csv")}
DC_SPELL, DC_VEH = lc.dc_ids("Spell.csv"), lc.dc_ids("Vehicle.csv")
with open(CLIENT_INV, encoding="utf-8", errors="replace") as fh:
    CLIENT = {norm(line.split(";")[1]) for line in fh if line.count(";") >= 2}


def look(did, kind):
    fid = CMD.get(CDI.get(did, 0), 0) if kind == "c" else GDI.get(did, 0)
    path = PATH.get(fid, "fdid %d" % fid if fid else "")
    dc = (DC_CDI if kind == "c" else DC_GDI).get(did)
    if dc is None:
        return "row", path
    return ("have" if os.path.basename(dc) == os.path.basename(path) or not path else "collision"), path


AREAT = {I(r["ID"]): r for r in lc.wago("AreaTable")}
CAST = {11, 75, 85, 86, 134}
NPCFLAG = {"flight master": 0x2000, "innkeeper": 0x10000, "vendor": 0x80, "repair": 0x1000, "trainer": 0x10,
           "banker": 0x20000, "spirit healer": 0x4000}


def inside(area, zone):
    for _ in range(8):
        if area == zone:
            return True
        area = I((AREAT.get(area) or {}).get("ParentAreaID"))
        if not area:
            return False
    return False


taxi = [r for r in lc.wago("TaxiNodes") if I(r["ContinentID"]) == lc.MAP]
cre = {s: d.spawns("creature", lc.MAP) for s, d in SRC.items()}
gob = {s: d.spawns("gameobject", lc.MAP) for s, d in SRC.items()}


def nearest_zone(x, y):
    best = min(cre["bfa"], key=lambda c: (c["x"] - x) ** 2 + (c["y"] - y) ** 2)
    return best["zone"]


for t in taxi:
    t["zone"] = nearest_zone(float(t["Pos_0"]), float(t["Pos_1"]))
GRAVE = defaultdict(set)
locs = {r["ID"]: dict(r) for r in SRC["bfa"].q("SELECT * FROM world_safe_locs")}
for r in SRC["bfa"].q("SELECT ID, GhostZone, Faction FROM graveyard_zone"):
    if r["ID"] in locs and locs[r["ID"]]["MapID"] == lc.MAP:
        GRAVE[r["GhostZone"]].add(r["ID"])

Z = {}
for zone, (name, lo, hi) in AREAS.items():
    out = {"name": name}
    for s in SRC:
        c = [x for x in cre[s] if x["zone"] == zone]
        g = [x for x in gob[s] if x["zone"] == zone]
        out["spawns_" + s] = [len(c), sum(1 for x in c if x["phases"]), len({x["id"] for x in c}), len(g)]
    c = [x for x in cre["bfa"] if x["zone"] == zone]
    r = [x for x in cre["ref"] if x["zone"] == zone]
    ent = {x["id"] for x in c}
    rent = {x["id"] for x in r}
    out["entries_only_reforged"] = len(rent - ent)
    ents = {"bfa": ent, "ref": rent - ent}
    gent = {x["id"] for x in gob["bfa"] if x["zone"] == zone}
    grent = {x["id"] for x in gob["ref"] if x["zone"] == zone} - gent
    disp, spells, veh, flags = set(), set(), set(), Counter()
    rare, rank = set(), {}
    for s, es in ents.items():
        d = SRC[s]
        for v in d.displays(es).values():
            disp |= v
        rk = "`rank`" if s == "bfa" else "0"
        for t in d.in_("SELECT entry, " + rk + " rk, npcflag, VehicleId, AIName, ScriptName, " +
                       ", ".join("spell%d" % i for i in range(1, 9)) + " FROM creature_template WHERE entry IN (%s)", es):
            spells |= {I(t["spell%d" % i]) for i in range(1, 9)} - {0}
            veh |= {I(t["VehicleId"])} - {0}
            rank[t["entry"]] = I(t["rk"])
            for k, bit in NPCFLAG.items():
                if I(t["npcflag"]) & bit:
                    flags[k] += sum(1 for x in (c if s == "bfa" else r) if x["id"] == t["entry"])
        for t in d.in_("SELECT * FROM smart_scripts WHERE source_type = 0 AND entryorguid IN (%s)", es):
            if t["action_type"] in CAST and I(t["action_param1"]):
                spells.add(I(t["action_param1"]))
        for t in d.in_("SELECT entry, auras FROM creature_template_addon WHERE entry IN (%s)", es):
            spells |= {int(n) for n in re.findall(r"\d+", t["auras"] or "")} - {0}
        for t in d.in_("SELECT npc_entry, spell_id FROM npc_spellclick_spells WHERE npc_entry IN (%s)", es):
            spells.add(I(t["spell_id"]))
    out["smartai"] = len({t["e"] for t in SRC["bfa"].in_(
        "SELECT DISTINCT entryorguid e FROM smart_scripts WHERE source_type = 0 AND entryorguid IN (%s)", ent)})
    out["rares"] = sum(1 for e in ent if rank.get(e) in (2, 4))
    gd, chests, nodes = set(), 0, Counter()
    for s, es in (("bfa", gent), ("ref", grent)):
        n = Counter(x["id"] for x in gob[s] if x["zone"] == zone)
        for t in SRC[s].in_("SELECT entry, type, displayId, name FROM gameobject_template WHERE entry IN (%s)", es):
            gd |= {I(t["displayId"])} - {0}
            if s == "bfa" and t["type"] == 50:
                nodes[t["name"]] += n[t["entry"]]
            elif s == "bfa" and t["type"] == 3 and re.search(r"chest|cache|treasure|coffer|strongbox", t["name"] or "", re.I):
                chests += n[t["entry"]]
    out["chests"], out["nodes"] = chests, dict(nodes.most_common())
    cl = {x: look(x, "c") for x in disp}
    gl = {x: look(x, "g") for x in gd}
    out["creature_looks"] = [len(cl), Counter(v[0] for v in cl.values())]
    out["object_looks"] = [len(gl), Counter(v[0] for v in gl.values())]
    newm = {v[1] for v in list(cl.values()) + list(gl.values()) if v[0] != "have" and v[1] and v[1] not in CLIENT}
    out["models_new"] = sorted(newm)
    out["spells"] = [len(spells), sorted(spells - DC_SPELL)]
    out["vehicles"] = [len(veh), sorted(veh - DC_VEH)]
    out["services"] = dict(flags)
    out["taxi"] = [(I(t["ID"]), t["Name_lang"], I(t["Flags"])) for t in taxi if t["zone"] == zone]
    out["graveyards"] = len(GRAVE.get(zone, ()))
    sub = [a for a in AREAT if I(AREAT[a]["ContinentID"]) == lc.MAP and a != zone and inside(a, zone)]
    out["subzones"] = [len(sub), sum(1 for a in sub if I(AREAT[a]["ExplorationLevel"]) > 0)]
    used = Counter(x["area"] for x in c + r)
    out["subzones_with_spawns"] = sum(1 for a in sub if used.get(a))
    Z[zone] = out

md = ["| Zone | Creature spawns bfa / Reforged / Argus | Entries bfa (+ Reforged only) | Objects bfa / Reforged | SmartAI entries | "
      "Creature looks: have / no row / other model | Object looks | New models | Spells missing | Vehicles missing | Rares | "
      "Chests | Nodes | Flight points | Graveyards | Subzones |", "|" + "---|" * 16]
for z in Z.values():
    cl, gl = z["creature_looks"], z["object_looks"]
    md.append("| %s | %d / %d / %d | %d (+%d) | %d / %d | %d | %d / %d / %d | %d / %d / %d | %d | %d of %d | %d of %d | %d | %d | "
              "%d | %d | %d | %d |" % (
                  z["name"], z["spawns_bfa"][0], z["spawns_ref"][0], z["spawns_arg"][0], z["spawns_bfa"][2],
                  z["entries_only_reforged"], z["spawns_bfa"][3], z["spawns_ref"][3], z["smartai"], cl[1]["have"], cl[1]["row"],
                  cl[1]["collision"], gl[1]["have"], gl[1]["row"], gl[1]["collision"], len(z["models_new"]),
                  len(z["spells"][1]), z["spells"][0], len(z["vehicles"][1]), z["vehicles"][0], z["rares"], z["chests"],
                  sum(z["nodes"].values()), len(z["taxi"]), z["graveyards"], z["subzones"][0]))
md += ["", "Different new models over all zones: %d" % len({m for z in Z.values() for m in z["models_new"]}),
       "Different missing spells over all zones: %d" % len({m for z in Z.values() for m in z["spells"][1]}), ""]
md += ["%s: services %s; nodes %s" % (z["name"], z["services"], dict(list(z["nodes"].items())[:8])) for z in Z.values()]
with open(lc.OUT + "/p0_zones.json", "w", encoding="utf-8") as fh:
    json.dump(Z, fh, indent=1, ensure_ascii=False, default=dict)
with open(lc.OUT + "/p0_zones.md", "w", encoding="utf-8") as fh:
    fh.write("\n".join(md) + "\n")
print("\n".join(md))
