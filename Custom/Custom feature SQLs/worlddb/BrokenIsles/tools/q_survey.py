#!/usr/bin/env python3
"""World quests of the Broken Isles, step 1: what each needs and which source has it. Reads only.

    python q_survey.py      -> <stage>/out/wq_survey.json, wq_survey.txt (one block per quest)

A world quest = QuestInfo 109-136 of 7.3.5 in one of the five zones. "timed" = one of the two cores with a rotation (HavenCore
world_quest, Reforged world_quest_update) recorded it as running; the others were cut by Blizzard or are test rows.
For each goal: who can satisfy it and how many of them stand on map 1220 (all phases counted: a world quest's enemies live in
a phase of their own in Legion), or which spell / script gives the credit.
"""
import json
import os
import sys
from collections import Counter, defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import legion_common as lc  # noqa: E402

I = lc.I
STAGE = os.environ.get("WQ_STAGE", "K:/tmp/legion_step3/worldquests/stage")
KIND = {109: "normal", 110: "epic", 111: "elite", 112: "epic elite", 113: "pvp", 114: "first aid", 115: "pet battle", 116: "profession",
        117: "profession", 118: "profession", 119: "profession", 120: "profession", 121: "profession", 122: "profession",
        123: "profession", 124: "profession", 125: "profession", 126: "profession", 129: "profession", 130: "profession",
        131: "profession", 135: "rare", 136: "rare elite"}
FIGHT = {109, 110, 111, 112, 113, 135, 136}
ORDER = ("bfa", "arg", "ref")


def main():
    src = {"bfa": lc.Db("bfa"), "ref": lc.Db("reforged"), "arg": lc.Db("argus")}
    quests = {}
    for s in ORDER:
        for r in src[s].q("SELECT * FROM quest_template WHERE QuestSortID IN (%s) AND QuestInfoID IN (%s)" % (
                ",".join(map(str, lc.ZONES)), ",".join(map(str, KIND)))):
            quests.setdefault(r["ID"], {})[s] = dict(r)
    timed = {r["id"] for r in src["bfa"].q("SELECT id FROM world_quest")} | {
        r["QuestID"] for r in src["ref"].q("SELECT QuestID FROM world_quest_update")}
    addon = {s: {r["ID"]: dict(r) for r in d.in_("SELECT * FROM quest_template_addon WHERE ID IN (%s)", quests)} for s, d in src.items()}
    objs = defaultdict(dict)
    for s, d in src.items():
        for r in d.in_("SELECT * FROM quest_objectives WHERE QuestID IN (%s)", quests):
            objs[r["QuestID"]].setdefault(s, []).append({
                "type": I(r["Type"]), "id": I(r["ObjectID"]), "n": I(r["Amount"]), "flags": I(r["Flags"]),
                "weight": float(r["ProgressBarWeight"] or 0) if "ProgressBarWeight" in r.keys() else 0.0,
                "text": r["Description"] or "", "slot": I(r["StorageIndex"])})
    cre = {s: Counter(r["id"] for r in d.spawns("creature", lc.MAP)) for s, d in src.items()}
    gob = {s: Counter(r["id"] for r in d.spawns("gameobject", lc.MAP)) for s, d in src.items()}
    credit = defaultdict(set)
    name = {}
    for s, d in src.items():
        wdb = d.has("creature_template_wdb")
        for r in d.q("SELECT * FROM %s" % ("creature_template_wdb" if wdb else "creature_template")):
            e = r["Entry"] if wdb else r["entry"]
            nm = r["Name1"] if wdb and "Name1" in r.keys() else r["name"] if "name" in r.keys() else r["Name"] if "Name" in r.keys() else ""
            name.setdefault(e, nm)
            for k in ("KillCredit1", "KillCredit2"):
                if I(r[k]):
                    credit[I(r[k])].add(e)
    goname = {}
    for s, d in src.items():
        for r in d.q("SELECT entry, name FROM gameobject_template"):
            goname.setdefault(r["entry"], r["name"])
    items = {I(r["ID"]): r["Display_lang"] for r in lc.wago("ItemSparse")}
    spname = {I(r["ID"]): r["Name_lang"] for r in lc.wago("Spell")}
    sp_credit = defaultdict(set)
    for r in lc.wago("SpellEffect"):
        if I(r["Effect"]) in (90, 134):
            sp_credit[I(r["EffectMiscValue_0"])].add(I(r["SpellID"]))
    sai = defaultdict(set)
    for s, d in src.items():
        for r in d.q("SELECT entryorguid e, source_type t, action_param1 p FROM smart_scripts WHERE action_type = 33"):
            sai[I(r["p"])].add("%s:%d:%d" % (s, r["t"], r["e"]))
    loot = defaultdict(set)
    want = {o["id"] for q in objs.values() for l in q.values() for o in l if o["type"] == 1}
    for s, d in src.items():
        for t, k in (("creature_loot_template", "c"), ("gameobject_loot_template", "g")):
            col = {c[1].lower(): c[1] for c in d.con.execute("PRAGMA table_info(%s)" % t)}
            if not col:
                continue
            for r in d.in_("SELECT %s e, %s i FROM %s WHERE %s IN (%%s)" % (col["entry"], col["item"], t, col["item"]), want):
                loot[abs(I(r["i"]))].add((k, r["e"]))
    cpp = {c: lc.number_index(c, sub, (".cpp", ".h")) for c, sub in (
        ("L735", "src/server/scripts/Legion"), ("REF", "src/server/scripts/BrokenIsles"), ("ARG", "src/server/scripts/BrokenIsles"))}
    tree = {I(r["ID"]): r for r in lc.wago("CriteriaTree")}
    kids = defaultdict(list)
    for r in tree.values():
        kids[I(r["Parent"])].append(r)
    crit = {I(r["ID"]): r for r in lc.wago("Criteria")}

    def stand(tab, ids):
        return {s: sum(tab[s][i] for i in ids) for s in ORDER if sum(tab[s][i] for i in ids)}

    def leaves(t, out, depth=0):
        r = tree.get(t)
        if r is None or depth > 6:
            return out
        c = crit.get(I(r["CriteriaID"]))
        if c:
            out.append({"type": I(c["Type"]), "asset": I(c["Asset"]), "n": I(r["Amount"]), "text": r["Description_lang"]})
        for k in kids.get(t, ()):
            leaves(I(k["ID"]), out, depth + 1)
        return out

    out = {}
    for q in sorted(quests):
        m = quests[q]
        t = next(m[s] for s in ORDER if s in m)
        best = next((objs[q][s] for s in ORDER if objs[q].get(s)), [])
        goals = []
        for o in best:
            g = dict(o, kind=lc.OBJ.get(o["type"], str(o["type"])))
            if o["type"] == 0:
                who = {o["id"]} | credit.get(o["id"], set())
                g["name"] = name.get(o["id"], "")
                g["by"] = {e: stand(cre, [e]) for e in sorted(who) if stand(cre, [e]) or e == o["id"]}
                g["names"] = {e: name.get(e, "") for e in g["by"]}
                g["spells"] = sorted((s, spname.get(s, "")) for s in sp_credit.get(o["id"], ()))
                g["sai"] = sorted(sai.get(o["id"], ()))
            elif o["type"] == 2:
                g["name"], g["by"] = goname.get(o["id"], ""), {o["id"]: stand(gob, [o["id"]])}
            elif o["type"] == 1:
                g["name"] = items.get(o["id"], "")
                g["by"] = {("%s%d" % x): stand(cre if x[0] == "c" else gob, [x[1]]) for x in sorted(loot.get(o["id"], ()))}
                g["names"] = {"%s%d" % x: (name if x[0] == "c" else goname).get(x[1], "") for x in loot.get(o["id"], ())}
            elif o["type"] == 14:
                g["tree"] = leaves(o["id"], [])
                for x in g["tree"]:
                    if x["type"] == 0:
                        x["name"], x["by"] = name.get(x["asset"], ""), stand(cre, {x["asset"]} | credit.get(x["asset"], set()))
                    elif x["type"] == 68:
                        x["name"], x["by"] = goname.get(x["asset"], ""), stand(gob, [x["asset"]])
                    elif x["type"] == 28:
                        x["name"] = spname.get(x["asset"], "")
            goals.append(g)
        out[q] = {"id": q, "zone": t["QuestSortID"], "info": I(t["QuestInfoID"]), "kind": KIND[I(t["QuestInfoID"])], "timed": q in timed,
                  "src": sorted(m), "title": t["LogTitle"], "log": t["LogDescription"], "desc": t["QuestDescription"],
                  "area": t["AreaDescription"], "done": t["QuestCompletionLog"], "start": I(t["StartItem"]),
                  "faction": {I(t["RewardFactionID%d" % n]) for n in range(1, 6)} - {0}, "races": t["AllowableRaces"],
                  "addon": next((addon[s][q] for s in ("bfa", "ref", "arg") if q in addon[s]), None), "goals": goals,
                  "cpp": {c: sorted(v.get(q, {}).items()) for c, v in cpp.items() if v.get(q)}}
        out[q]["faction"] = sorted(out[q]["faction"])
    os.makedirs(STAGE + "/out", exist_ok=True)
    with open(STAGE + "/out/wq_survey.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump(out, fh, indent=1, ensure_ascii=False)
    lines = []
    for z in lc.ZONES:
        for q in sorted((v for v in out.values() if v["zone"] == z), key=lambda v: (v["info"], v["id"])):
            if q["info"] not in FIGHT:
                continue
            lines.append("#%d [%s %s%s] %s | %s%s%s" % (
                q["id"], lc.ZONES[z][0], q["kind"], "" if q["timed"] else ", NOT TIMED", q["title"], q["log"] or "",
                " || " + q["area"] if q["area"] else "", " | cpp " + ",".join(q["cpp"]) if q["cpp"] else ""))
            for g in q["goals"]:
                by = " ".join("%s%s=%s" % (e, "(" + g.get("names", {}).get(e, "") + ")" if g.get("names", {}).get(e) else "",
                                           "/".join("%s%d" % (s[0], n) for s, n in v.items()) or "-") for e, v in list(g.get("by", {}).items())[:9])
                lines.append("    %s %d x%d%s '%s' %s: %s%s%s" % (
                    g["kind"], g["id"], g["n"], " w%.1f" % g["weight"] if g["weight"] else "", g.get("name", ""), g["text"] and "\"" + g["text"] + "\"", by,
                    " spells " + str(g["spells"][:4]) if g.get("spells") else "", " sai " + ",".join(g["sai"][:4]) if g.get("sai") else ""))
                for x in g.get("tree", []):
                    lines.append("        tree %s" % {k: v for k, v in x.items() if v})
    with open(STAGE + "/out/wq_survey.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")
    print("quests", len(out), Counter((v["kind"], v["timed"]) for v in out.values()))


if __name__ == "__main__":
    main()
