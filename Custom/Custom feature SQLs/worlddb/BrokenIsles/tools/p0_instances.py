#!/usr/bin/env python3
"""Broken Isles step 0, instances: the 13 five-mans and 5 raids. Reads only.

    python p0_instances.py   -> K:/tmp/legion_step0/out/p0_instances.json + .md

Per map: spawns of each dump, journal bosses (7.3.5 JournalEncounter) and which of them stand on the map, C++ lines per
core, how many of its script names the C++ registers, spells and looks we lack, AreaTrigger scripts.
"""
import json
import os
import re
import sys
from collections import Counter, defaultdict

sys.path.insert(0, __file__.replace("\\", "/").rsplit("/", 1)[0])
import legion_common as lc  # noqa: E402
import p0_zones as pz  # noqa: E402  (looks and id sets; runs the zone report once more)

I = lc.I
SRC = pz.SRC
STR = re.compile(r'"([A-Za-z_][A-Za-z0-9_]*)"')
REG = re.compile(r"Register\w*\(\s*([A-Za-z_][A-Za-z0-9_]*)")
SPELL = re.compile(r"\bSPELL_[A-Z0-9_]*\s*=\s*(\d{4,7})\b")
NUM = re.compile(r"=\s*(\d{6})\b")
LEGION_SPELLS = {I(r["ID"]) for r in lc.wago("SpellMisc")} | {I(r["SpellID"]) for r in lc.wago("SpellEffect")}


def folder(core, name):
    if name is None:
        return None
    root = os.path.join(lc.CORES[core], "src/server/scripts")
    if core == "ARG":
        paths = [os.path.join(root, name)]
    else:
        paths = [os.path.join(d, name) for d, subs, _f in os.walk(root) if name in subs]
    names, spells, lines, at = set(), set(), 0, 0
    for p in paths:
        for d, _s, fs in os.walk(p):
            for f in fs:
                if f.endswith((".cpp", ".h")):
                    with open(os.path.join(d, f), encoding="utf-8", errors="replace") as fh:
                        t = fh.read()
                    lines += t.count("\n")
                    names |= set(STR.findall(t)) | set(REG.findall(t))
                    found = {int(x) for x in SPELL.findall(t)}
                    spells |= found or {int(x) for x in NUM.findall(t)} & LEGION_SPELLS
                    at += len(set(re.findall(r"(?:class|struct)\s+(\w+)[^{;]*:\s*(?:public\s+)?\w*(?:AreaTriggerAI|IAreaTrigger\w*|AreaTriggerEntityScript)\b", t)))
    return {"lines": lines, "names": names, "spells": spells, "areatriggers": at}


JI = {}
for r in sorted(lc.wago("JournalInstance"), key=lambda r: I(r["ID"])):
    JI.setdefault(I(r["MapID"]), I(r["ID"]))        # 1520 is also the map of the later "Invasion Points" page


def known(name):
    """Words of a boss name that can stand for it in a creature name."""
    words = re.findall(r"[a-z'-]{5,}", name.lower())
    return [w for w in words if w not in ("grand", "magistrix", "sisters", "council", "demonic", "opera", "queen", "prince")]


JE = defaultdict(list)
for r in lc.wago("JournalEncounter"):
    JE[I(r["JournalInstanceID"])].append((I(r["OrderIndex"]), I(r["ID"]), r["Name_lang"]))
ITEMS = Counter(I(r["JournalEncounterID"]) for r in lc.wago("JournalEncounterItem"))
out = {}
for mid, (name, fold, arg, kind, zone) in lc.INSTANCES.items():
    o = {"name": name, "kind": kind, "zone": zone}
    ents, names, disp, gd = {}, set(), set(), set()
    for s, d in SRC.items():
        c, g = d.spawns("creature", mid), d.spawns("gameobject", mid)
        ents[s] = {x["id"] for x in c}
        o["spawns_" + s] = [len(c), len(ents[s]), len(g)]
        for v in d.displays(ents[s] if s == "bfa" else ents[s] - ents["bfa"]).values():
            disp |= v
        gset = {x["id"] for x in g}
        for t in d.in_("SELECT displayId FROM gameobject_template WHERE entry IN (%s)", gset):
            gd |= {I(t["displayId"])} - {0}
        if d.has("creature_template_wdb"):
            for t in d.in_("SELECT entry, ScriptName FROM creature_template WHERE entry IN (%s)", ents[s]):
                names |= {t["ScriptName"]} - {"", None}
        o["names_" + s] = {t["ScriptName"] for t in d.in_("SELECT ScriptName FROM creature_template WHERE entry IN (%s)",
                                                        ents[s])} - {"", None}
    everyone = set().union(*ents.values())
    who = defaultdict(set)
    for r in SRC["ref"].in_("SELECT Entry, Name1 FROM creature_template_wdb WHERE Entry IN (%s)", everyone):
        who[(r["Name1"] or "").lower()].add(r["Entry"])
    for r in SRC["bfa"].in_("SELECT entry, name FROM creature_template WHERE entry IN (%s)", everyone):
        who[(r["name"] or "").lower()].add(r["entry"])
    bosses = sorted(JE.get(JI.get(mid), []))
    o["bosses"] = [{"id": b[1], "name": b[2], "loot": ITEMS.get(b[1], 0),
                    "spawned": sorted({s for s in SRC if any(e & ents[s] and any(w in n for w in known(b[2]))
                                                            for n, e in who.items())})} for b in bosses]
    f = {"L735": folder("L735", fold), "REF": folder("REF", fold), "ARG": folder("ARG", arg)}
    o["cpp"] = {k: (v["lines"], v["areatriggers"]) for k, v in f.items() if v}
    sp = f["L735"]["spells"] | f["REF"]["spells"]
    o["spells"] = [len(sp), len(sp - pz.DC_SPELL)]
    o["names_found"] = {s: [len(o["names_" + s]), len(o["names_" + s] & (f["REF"] if s == "ref" else f["L735"])["names"])]
                        for s in ("ref", "bfa")}
    o["looks"] = [sum(1 for x in disp if pz.look(x, "c")[0] != "have"), len(disp),
                  sum(1 for x in gd if pz.look(x, "g")[0] != "have"), len(gd)]
    for s in SRC:
        o["names_" + s] = sorted(o["names_" + s])
    out[mid] = o
md = ["| Map | Instance | Spawns bfa / Reforged / Argus | Bosses in the journal (on the map) | C++ lines 7.3.5 / Reforged / Argus | "
      "AreaTrigger classes | Script names bound in the Reforged dump, found in its C++ | Boss loot items | Spells missing | "
      "Looks missing cr / obj |", "|" + "---|" * 10]
for mid, o in out.items():
    c = o["cpp"]
    md.append("| %d | %s | %d / %d / %d | %d (%d) | %d / %d / %s | %d | %d of %d | %d | %d of %d | %d / %d |" % (
        mid, o["name"], o["spawns_bfa"][0], o["spawns_ref"][0], o["spawns_arg"][0], len(o["bosses"]),
        sum(1 for b in o["bosses"] if b["spawned"]), c["L735"][0], c["REF"][0], c.get("ARG", ("-",))[0], c["L735"][1],
        o["names_found"]["ref"][1], o["names_found"]["ref"][0], sum(b["loot"] for b in o["bosses"]), o["spells"][1],
        o["spells"][0], o["looks"][0], o["looks"][2]))
md += [""] + ["%s: not on the map by name: %s" % (o["name"], ", ".join(b["name"] for b in o["bosses"] if not b["spawned"]))
              for o in out.values() if any(not b["spawned"] for b in o["bosses"])]
with open(lc.OUT + "/p0_instances.json", "w", encoding="utf-8") as fh:
    json.dump(out, fh, indent=1, ensure_ascii=False)
with open(lc.OUT + "/p0_instances.md", "w", encoding="utf-8") as fh:
    fh.write("\n".join(md) + "\n")
print("\n".join(md))
