#!/usr/bin/env python3
"""Broken Isles step 0, quests: what every story quest of the five zones needs and which source has it. Reads only.

    python p0_quests.py      -> K:/tmp/legion_step0/out/p0_quests.json, .csv (one line per quest), .md (tables)

A story quest = QuestSortID is the zone, QuestInfo is no world quest / bonus goal / invasion, not daily, weekly or
repeatable. For each: givers and enders per source (spawned on map 1220, with or without a phase), the objectives and
who can satisfy each one, the C++ files and audit files that name it, its place in Blizzard's quest lines (7.3.5
QuestLineXQuest), its order (PrevQuestID ...), and a verdict:
  data      giver, ender and every objective exist as plain rows: no script needed
  effect    an objective comes from a spell credit, SmartAI or a criteria tree / progress bar that can be unfolded
  script    an objective has no target in any table, but C++ of one of the cores names the quest or the target
  open      an objective has no target anywhere
  no giver / no ender   nobody on the map gives or takes it in any source
  area goal   nobody gives it and it is in no quest line: a bonus goal that starts by itself in its area (3.3.5 has no
              such thing; `usable` ones have a text, XP and targets on the map and could be given by a script)

The walk: a quest is reachable when its verdict is data, effect or script and one of its earlier quests is reachable
(3.3.5 rule: PrevQuestID and every quest whose NextQuestID points at it are alternatives; a negative ExclusiveGroup
needs all of its members). An earlier quest that is no story quest of the five zones counts as met and is listed.
"""
import csv
import json
import re
import sys
from collections import Counter, defaultdict

sys.path.insert(0, __file__.replace("\\", "/").rsplit("/", 1)[0])
import legion_common as lc  # noqa: E402

I = lc.I
SRC = {"bfa": lc.Db("bfa"), "ref": lc.Db("reforged"), "arg": lc.Db("argus")}
ZQ = ",".join(map(str, lc.ZONES))

# ------------------------------------------------------------------ quests: the union of the three dumps, bfa first
quests, src_of = {}, defaultdict(set)
for s, d in SRC.items():
    for r in d.q("SELECT * FROM quest_template WHERE QuestSortID IN (%s)" % ZQ):
        src_of[r["ID"]].add(s)
        quests.setdefault(r["ID"], dict(r))
addon = {s: {r["ID"]: dict(r) for r in d.in_("SELECT * FROM quest_template_addon WHERE ID IN (%s)", quests)}
         for s, d in SRC.items()}


TRACKING = 0x400        # QUEST_FLAGS_TRACKING_EVENT: hidden markers (treasure looted, scene seen)


def story(q):
    if I(q["QuestInfoID"]) not in lc.STORY_INFO or I(q["Flags"]) & (lc.QUEST_FLAGS_DAILY | lc.QUEST_FLAGS_WEEKLY | TRACKING):
        return False
    return not any(I((addon[s].get(q["ID"]) or {}).get("SpecialFlags")) & lc.SPECIAL_REPEATABLE for s in ("bfa", "ref"))


STORY = {i for i, q in quests.items() if story(q)}

# ------------------------------------------------------------------ spawns, templates, credits
cre = {s: d.spawns("creature", lc.MAP) for s, d in SRC.items()}
gob = {s: d.spawns("gameobject", lc.MAP) for s, d in SRC.items()}
cset = {s: {c["id"] for c in v} for s, v in cre.items()}
gset = {s: {g["id"] for g in v} for s, v in gob.items()}
cfree = {s: {c["id"] for c in v if not c["phases"]} for s, v in cre.items()}
gfree = {s: {g["id"] for g in v if not g["phases"]} for s, v in gob.items()}
ALLC, ALLG = set().union(*cset.values()), set().union(*gset.values())
credit = defaultdict(set)        # credit entry -> spawned creatures that give it when killed
for s, d in SRC.items():
    if d.has("creature_template_wdb"):
        rows = d.in_("SELECT Entry e, KillCredit1 a, KillCredit2 b FROM creature_template_wdb WHERE Entry IN (%s)", ALLC)
    else:
        rows = d.in_("SELECT entry e, KillCredit1 a, KillCredit2 b FROM creature_template WHERE entry IN (%s)", ALLC)
    for r in rows:
        for k in "ab":
            if I(r[k]):
                credit[I(r[k])].add(r["e"])

rel = {}
for s, d in SRC.items():
    for kind, tab in (("cs", "creature_queststarter"), ("ce", "creature_questender"),
                      ("gs", "gameobject_queststarter"), ("ge", "gameobject_questender")):
        m = defaultdict(set)
        for r in d.in_("SELECT id, quest FROM " + tab + " WHERE quest IN (%s)", quests):
            m[r["quest"]].add(r["id"])
        rel[s, kind] = m
item_start = defaultdict(set)
for r in lc.wago("ItemSparse"):
    k = "StartQuestID" if "StartQuestID" in r else "StartQuest" if "StartQuest" in r else None
    if k is None:
        break
    if I(r[k]) in quests:
        item_start[I(r[k])].add(I(r["ID"]))
area_start = defaultdict(set)
if SRC["ref"].has("area_queststart"):
    cols = [c[1] for c in SRC["ref"].con.execute("PRAGMA table_info(area_queststart)")]
    for r in SRC["ref"].q("SELECT * FROM area_queststart"):
        area_start[I(r["quest"]) if "quest" in cols else I(r[1])].add(I(r[0]))
AUTO_ACCEPT, AUTO_COMPLETE = 0x80000, 0x10000

# ------------------------------------------------------------------ objectives and who satisfies them
objs = defaultdict(list)
seen = set()
for s, d in SRC.items():
    for r in d.in_("SELECT * FROM quest_objectives WHERE QuestID IN (%s)", quests):
        key = (r["QuestID"], r["Type"], r["ObjectID"], r["StorageIndex"])
        if key in seen:
            continue
        seen.add(key)
        objs[r["QuestID"]].append({"type": I(r["Type"]), "id": I(r["ObjectID"]), "n": I(r["Amount"]), "src": s,
                                   "flags": I(r["Flags"]), "text": r["Description"] or ""})
# one source only: a later dump adds an objective only where the earlier ones have none for the quest
for q, lst in objs.items():
    first = min(("bfa", "ref", "arg").index(o["src"]) for o in lst)
    objs[q] = [o for o in lst if ("bfa", "ref", "arg").index(o["src"]) == first]

spell_credit, spell_summon = defaultdict(set), defaultdict(set)
for r in lc.wago("SpellEffect"):
    e, m = I(r["Effect"]), I(r["EffectMiscValue_0"])
    if e in (90, 134):
        spell_credit[m].add(I(r["SpellID"]))
    elif e in (28, 56, 50, 76, 104, 105, 106, 107):
        spell_summon[m].add(I(r["SpellID"]))
sai_credit, sai_summon, sai_quest = defaultdict(set), defaultdict(set), defaultdict(set)
for s, d in SRC.items():
    for r in d.q("SELECT entryorguid e, source_type t, action_type a, action_param1 p, event_type v, event_param1 vp "
                 "FROM smart_scripts WHERE action_type IN (12, 15, 26, 33) OR event_type IN (19, 20, 47)"):
        who = "%s:%s:%s" % (s, r["t"], r["e"])
        if r["a"] == 33:
            sai_credit[I(r["p"])].add(who)
        elif r["a"] == 12:
            sai_summon[I(r["p"])].add(who)
        elif r["a"] in (15, 26):
            sai_quest[I(r["p"])].add(who)
        if r["v"] in (19, 20, 47) and I(r["vp"]):
            sai_quest[I(r["vp"])].add(who)

want_items = {o["id"] for q in STORY for o in objs[q] if o["type"] == 1}
loot = defaultdict(set)
for s, d in SRC.items():
    lid = {}
    col = "lootid" if "lootid" in [c[1] for c in d.con.execute("PRAGMA table_info(creature_template)")] else None
    if col:
        for r in d.in_("SELECT entry, lootid FROM creature_template WHERE entry IN (%s)", ALLC):
            lid.setdefault(I(r["lootid"]) or r["entry"], set()).add(r["entry"])
    for r in d.in_("SELECT Entry, Item FROM creature_loot_template WHERE Item IN (%s)", want_items):
        if r["Entry"] in lid or r["Entry"] in ALLC:
            loot[r["Item"]].add("loot")
    if d.has("gameobject_loot_template"):
        gl = {}
        for r in d.in_("SELECT entry, type, Data1 l FROM gameobject_template WHERE entry IN (%s)", ALLG):
            if I(r["l"]):
                gl.setdefault(I(r["l"]), set()).add(r["entry"])
        for r in d.in_("SELECT Entry, Item FROM gameobject_loot_template WHERE Item IN (%s)", want_items):
            if r["Entry"] in gl or r["Entry"] in ALLG:
                loot[r["Item"]].add("object loot")
    for tab, col, known, word in (("creature_questitem", "CreatureEntry", ALLC, "quest item list"),
                                  ("gameobject_questitem", "GameObjectEntry", ALLG, "object quest item list")):
        if d.has(tab):
            for r in d.in_("SELECT " + col + " e, ItemId i FROM " + tab + " WHERE ItemId IN (%s)", want_items):
                if r["e"] in known:
                    loot[r["i"]].add(word)
    if d.has("npc_vendor"):
        for r in d.in_("SELECT entry, item FROM npc_vendor WHERE item IN (%s)", want_items):
            if r["entry"] in ALLC:
                loot[r["item"]].add("vendor")
created = defaultdict(set)
for r in lc.wago("SpellEffect"):
    if I(r["Effect"]) in (24, 157) and I(r["EffectItemType"]) in want_items:
        created[I(r["EffectItemType"])].add(I(r["SpellID"]))
tree_kids = defaultdict(list)
trees = {}
for r in lc.wago("CriteriaTree"):
    trees[I(r["ID"])] = r
    tree_kids[I(r["Parent"])].append(r)
CRIT = {I(r["ID"]): r for r in lc.wago("Criteria")}

# ------------------------------------------------------------------ C++ and audits
quest_line = re.compile(r"quest", re.I)
cpp = {c: lc.number_index(c, "src/server/scripts", (".cpp", ".h"), quest_line) for c in lc.CORES}
cppany = {c: lc.number_index(c, "src/server/scripts", (".cpp", ".h")) for c in lc.CORES}
SKIP = re.compile(r"/(ClassHalls|Artifacts|ClassCampaigns|Draenor|Pandaria|Orderhalls|BattlePay|Commands|Kalimdor|"
                  r"EasternKingdoms|Northrend|Outland|Maelstrom|Custom)/")


def files(idx, n, skip=SKIP):
    return sorted(f for f in idx.get(n, ()) if not skip.search(f))


audits = lc.number_index("L735", "docs/audits", (".md",))
upd = lc.number_index("L735", "sql/updates/world", (".sql",), quest_line)
lines = defaultdict(list)
LN = {I(r["ID"]): r["Name_lang"] for r in lc.wago("QuestLine")}
for r in lc.wago("QuestLineXQuest"):
    lines[I(r["QuestID"])].append((I(r["QuestLineID"]), I(r["OrderIndex"])))


def target(o):
    """How an objective can be satisfied: (class, words)."""
    t, i = o["type"], o["id"]
    if t in (0, 3):
        if i in ALLC:
            return "data", "spawned"
        if credit.get(i):
            return "data", "credit of spawned %s" % sorted(credit[i])[:3]
        if i in sai_credit:
            return "effect", "SmartAI credit"
        if i in spell_credit:
            return "effect", "spell credit %s" % sorted(spell_credit[i])[:3]
        if i in sai_summon or i in spell_summon:
            return "effect", "summoned"
    elif t == 1:
        if loot.get(i):
            return "data", "/".join(sorted(loot[i]))
        if created.get(i):
            return "effect", "made by spell %s" % sorted(created[i])[:3]
    elif t == 2:
        if i in ALLG:
            return "data", "spawned"
        if i in spell_summon:
            return "effect", "summoned"
    elif t in (4, 5, 6, 7, 8, 16, 17, 18):
        return "effect", lc.OBJ[t]
    elif t in (14, 15):
        if t == 15:
            return "effect", "progress bar"
        kids = tree_kids.get(i, [])
        got = [CRIT.get(I(k["CriteriaID"])) for k in kids] or [CRIT.get(I(trees.get(i, {}).get("CriteriaID")))]
        if any(c and I(c["Type"]) == 0 and (I(c["Asset"]) in ALLC or I(c["Asset"]) in credit) for c in got):
            return "effect", "criteria tree with spawned targets"
        return "none", "criteria tree"
    elif t in (10, 19, 20):
        return "effect", "area trigger"
    for c in lc.CORES:
        if files(cppany[c], i):
            return "script", "C++ of %s names %d" % (c, i)
    return "none", lc.OBJ.get(t, str(t))


XPT = lc.quest_xp_table()
CRAFT = re.compile(r"crafting|cooking|fishing|tailor|enchant|smith|alchem|leather|jewel|inscri|mining|herbal|skinning|"
                   r"archaeol|saga of|nomi", re.I)
out = []
for qid in sorted(STORY):
    q = quests[qid]
    zone, (zname, lo, hi) = q["QuestSortID"], lc.ZONES[q["QuestSortID"]]
    g_src, g_free, e_src, e_free = set(), set(), set(), set()
    for s in SRC:
        gc, gg = rel[s, "cs"][qid], rel[s, "gs"][qid]
        ec, eg = rel[s, "ce"][qid], rel[s, "ge"][qid]
        if gc & cset[s] or gg & gset[s]:
            g_src.add(s)
            if gc & cfree[s] or gg & gfree[s]:
                g_free.add(s)
        if ec & cset[s] or eg & gset[s]:
            e_src.add(s)
            if ec & cfree[s] or eg & gfree[s]:
                e_free.add(s)
    flags = I(q["Flags"])
    other = []
    if item_start.get(qid):
        other.append("item %s" % sorted(item_start[qid])[:2])
    if area_start.get(qid):
        other.append("area %s" % sorted(area_start[qid])[:2])
    auto = bool(flags & AUTO_ACCEPT)
    parts = [(o, *target(o)) for o in objs[qid]]
    kinds = {k for _o, k, _w in parts}
    cf = {c: files(cpp[c], qid) for c in lc.CORES}
    classes = max(I((addon[s].get(qid) or {}).get("AllowableClasses")) for s in ("bfa", "ref"))
    races = I(q["AllowableRaces"])
    a = races in (0, -1) or bool(races & lc.ALLIANCE_RACES)
    h = races in (0, -1) or bool(races & lc.HORDE_RACES)
    side = "both" if a == h else "A" if a else "H"
    if not g_src and not other:
        verdict = "no giver" if lines.get(qid) else "area goal"
    elif not e_src and not flags & AUTO_COMPLETE:
        verdict = "no ender"
    elif "none" in kinds:
        verdict = "script" if any(cf.values()) else "open"
    elif "script" in kinds:
        verdict = "script"
    elif "effect" in kinds:
        verdict = "effect"
    else:
        verdict = "data"
    npcgo = sum(1 for o in objs[qid] if o["type"] != 1)
    items = sum(1 for o in objs[qid] if o["type"] == 1)
    prev = {s: (I((addon[s].get(qid) or {}).get("PrevQuestID")), I((addon[s].get(qid) or {}).get("NextQuestID")),
                I((addon[s].get(qid) or {}).get("ExclusiveGroup"))) for s in SRC}
    diff = I(q["RewardXPDifficulty"])
    out.append({
        "id": qid, "title": q["LogTitle"], "zone": zname, "zone_id": zone, "side": side, "classes": classes,
        "info": I(q["QuestInfoID"]), "min": I(q["MinLevel"]), "level": I(q["QuestLevel"]), "xp_diff": diff,
        "xp": lc.quest_xp(XPT, (lo + hi) // 2, diff) * lc.XP_RATE_QUEST, "in": sorted(src_of[qid]),
        "giver": sorted(g_src), "giver_no_phase": sorted(g_free), "giver_other": other,
        "ender": sorted(e_src), "ender_no_phase": sorted(e_free), "verdict": verdict,
        "objectives": [{"type": lc.OBJ.get(o["type"], o["type"]), "id": o["id"], "n": o["n"], "how": k, "why": w,
                        "text": o["text"]} for o, k, w in parts],
        "slots": [npcgo, items], "too_many": npcgo > 4 or items > 6, "cpp": cf,
        "audits": len(audits.get(qid, ())), "sql_repairs_735": len(upd.get(qid, ())),
        "sai": len(sai_quest.get(qid, ())), "prev": prev, "auto_accept": auto,
        "goal_kinds": sorted(kinds),
        "lines": ["%s #%d" % (LN.get(l, l), k) for l, k in sorted(lines.get(qid, ()))],
        "text": bool(q["QuestDescription"]), "package": I(q["QuestPackageID"]),
        "skill": max(I((addon[s].get(qid) or {}).get("RequiredSkillID")) for s in SRC),
        "crafting": any(CRAFT.search(LN.get(l, "")) for l, _k in lines.get(qid, ()))})

# ------------------------------------------------------------------ the walk
by = {r["id"]: r for r in out}
GOOD = ("data", "effect", "script")


def order_of(r):
    """(PrevQuestID, NextQuestID, ExclusiveGroup) of the source the quest would be taken from."""
    for s in ("bfa", "ref", "arg"):
        if s in r["giver"] or (not r["giver"] and s in r["in"]):
            return r["prev"][s]
    return r["prev"][r["in"][0]]


ORDER = {i: order_of(r) for i, r in by.items()}
need = defaultdict(set)
for i, (p, n, _g) in ORDER.items():
    if p:
        need[i].add(abs(p))
    if n and n in by:
        need[n].add(i)
group = defaultdict(set)
for i, (_p, _n, g) in ORDER.items():
    if g < 0:
        group[g].add(i)
outside = {i: sorted(p for p in ps if p not in by) for i, ps in need.items()}
reach, grown = set(), True
while grown:
    grown = False
    for i, r in by.items():
        if i in reach or r["verdict"] not in GOOD:
            continue
        ps = need.get(i, ())

        def met(p):
            if p not in by:
                return True
            g = ORDER[p][2]
            return group[g] <= reach if g < 0 else p in reach
        if not ps or any(met(p) for p in ps):
            reach.add(i)
            grown = True
for i, r in by.items():
    r["reachable"] = i in reach
    r["needs"] = sorted(need.get(i, ()))
    r["needs_outside"] = outside.get(i, [])


def first_faults(i, seen=None):
    """The quests at the root of a block: the nearest earlier ones that fail by themselves."""
    seen = seen or set()
    if i in seen:
        return {("circle", i)}
    seen.add(i)
    if by[i]["verdict"] not in GOOD:
        return {(by[i]["verdict"], i)}
    f = set()
    for p in need.get(i, ()):
        if p in by and p not in reach:
            f |= first_faults(p, seen)
    return f


def counts(rs, side):
    """One-time quest XP one character can get: no class, profession or crafting-line quest, a positive ExclusiveGroup
    once (its best quest). Returns (open world, group and dungeon quests)."""
    best, world, party = {}, 0, 0
    for r in rs:
        if not r["reachable"] or r["classes"] or r["skill"] or r["crafting"] or r["side"] not in (side, "both"):
            continue
        g = ORDER[r["id"]][2]
        if g > 0:
            best[g] = max(best.get(g, (0, 0)), (r["xp"], r["info"] in (1, 62, 81, 85)))
        elif r["info"] in (1, 62, 81, 85):
            party += r["xp"]
        else:
            world += r["xp"]
    for xp, grp in best.values():
        party, world = party + (xp if grp else 0), world + (0 if grp else xp)
    return world, party


blocks = Counter()
for i, r in by.items():
    if not r["reachable"] and r["verdict"] in GOOD:
        r["blocked_by"] = sorted(first_faults(i))
        for b in r["blocked_by"]:
            blocks[b] += 1

with open(lc.OUT + "/p0_quests.json", "w", encoding="utf-8") as fh:
    json.dump(out, fh, indent=1, ensure_ascii=False)
with open(lc.OUT + "/p0_quests.csv", "w", encoding="utf-8", newline="") as fh:
    w = csv.writer(fh)
    w.writerow("id title zone side classes verdict xp giver giver_no_phase other ender cpp735 cppREF cppARG audits lines "
               "objectives".split())
    for r in out:
        w.writerow([r["id"], r["title"], r["zone"], r["side"], r["classes"], r["verdict"], r["xp"], " ".join(r["giver"]),
                    " ".join(r["giver_no_phase"]), "; ".join(r["giver_other"]), " ".join(r["ender"]),
                    len(r["cpp"]["L735"]), len(r["cpp"]["REF"]), len(r["cpp"]["ARG"]), r["audits"], "; ".join(r["lines"]),
                    " | ".join("%s %s x%s: %s" % (o["type"], o["id"], o["n"], o["why"]) for o in r["objectives"])])

md = ["| Zone | Story quests | data | effect | script | open | no giver | no ender | area goals (usable, XP) | reachable in order | "
      "open world XP A / H | group and dungeon quest XP | need | cover, open world only |",
      "|" + "---|" * 14]
for z, (name, lo, hi) in lc.ZONES.items():
    rs = [r for r in out if r["zone_id"] == z]
    v = Counter(r["verdict"] for r in rs)
    ok = [r for r in rs if r["reachable"] and not r["classes"]]
    xp, grp = zip(*[[v / 1e6 for v in counts(rs, s)] for s in "AH"])
    nd = lc.xp_needed(lo, hi) / 1e6
    goals = [r for r in rs if r["verdict"] == "area goal" and r["text"] | bool(r["title"]) and r["xp"] and r["objectives"]
             and not {"none", "script"} & set(r["goal_kinds"])]
    md.append("| %s | %d | %d | %d | %d | %d | %d | %d | %d (%d, %.1fM) | %d | %.1fM / %.1fM | %.1fM / %.1fM | %.1fM | %d%% / %d%% |" % (
        name, len(rs) - v["area goal"], v["data"], v["effect"], v["script"], v["open"], v["no giver"], v["no ender"],
        v["area goal"], len(goals), sum(r["xp"] for r in goals) / 1e6, len(ok), xp[0], xp[1], grp[0], grp[1], nd, 100 * xp[0] / nd, 100 * xp[1] / nd))
md += ["", "C++ that names a story quest (735 / Reforged / Argus): " + "; ".join("%s %d / %d / %d" % (
    n[0], *(sum(1 for r in out if r["zone_id"] == z and r["cpp"][c]) for c in ("L735", "REF", "ARG")))
    for z, n in lc.ZONES.items())]
md += ["", "Quests that block others behind them (verdict, id, title, zone, how many):"]
md += ["- %s %d %s (%s): %d" % (k[0], k[1], by[k[1]]["title"], by[k[1]]["zone"], n) for k, n in blocks.most_common()]
md += ["", "Earlier quests outside the five zones: " + "; ".join("%d needs %s" % (i, p) for i, p in sorted(outside.items()) if p)]
md += ["", "More goals than 3.3.5 has slots for: %s" % [r["id"] for r in out if r["too_many"] and r["verdict"] != "area goal"]]
with open(lc.OUT + "/p0_quests.md", "w", encoding="utf-8") as fh:
    fh.write("\n".join(md) + "\n")
print("\n".join(md))
