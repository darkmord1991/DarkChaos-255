#!/usr/bin/env python3
"""Legion Assaults: the checks after a_build.py. Reads live (SELECT only) and the staged files, writes only in our own check folder.

    python a_check.py rules        our own rules: every goal can be met, every spawn has its event, rewards, offers, texts, distances
    python a_check.py load         load_check.py over the snapshots of the zones and the world quests plus our folder; prints what names a row of ours
    python a_check.py walk         can one walk from the zone's scout to every target and to the battle? (some minutes)
    python a_check.py table        our rows of dc_world_quest on the host in a session table: twice the same, then the undo
    python a_check.py free         our numbers against the live database and the other stages
    python a_check.py lint         the repository's codestyle-sql.py over our files, without its `git fetch`

Dry run and undo: LEGION_STAGE=<stage> python sim_stage.py run LegionAssaults, then sim_stage.py test. After q_check.py (world quests).
"""
import collections
import glob
import json
import math
import os
import re
import shutil
import subprocess
import sys

import a_build as B
import a_common as A

ZONE_STAGES = ("K:/tmp/legion_step1",)                    # all five zones stand in the joint stage since 12-24
WQ = "K:/tmp/legion_step3/worldquests/stage"
TWICE = {}                                                  # 45839 left Stormheim's import on 12-24
FILES = ["%s/sql/%s/%s" % (A.STAGE, A.FOLDER, f) for f in ("01_events.sql", "02_templates.sql", "03_spawns.sql", "04_quests.sql", "05_scripts.sql", "06_assault_fields.sql")]
HEIGHT = 80                                                 # dc_addon_world_quests.cpp, FIELD_HEIGHT


def staged():
    import load_check as L
    rows = collections.defaultdict(list)
    for f in FILES:
        text = open(f, encoding="utf-8").read()
        for t in sorted(set(re.findall(r"INSERT INTO `(\w+)`", text))):
            rows[t] += list(L.table_rows(text, t))
    return rows


def rules():
    R, z, bad = staged(), A.Zones(), []
    say = lambda *a: bad.append(" ".join(str(x) for x in a))  # noqa: E731
    zones = B.load_zones()
    quests = {q["id"]: q for m in zones.values() for q in m.QUESTS}
    ct, go = {r["entry"]: r for r in R["creature_template"]}, {r["entry"]: r for r in R["gameobject_template"]}
    event = {("c", r["guid"]): r["eventEntry"] for r in R["game_event_creature"]}
    event.update({("g", r["guid"]): r["eventEntry"] for r in R["game_event_gameobject"]})
    stand, where = collections.Counter(), collections.defaultdict(list)
    for kind, tab in (("c", "creature"), ("g", "gameobject")):
        for r in R[tab]:
            tpl = (ct if kind == "c" else go).get(r["id"])
            if not tpl:
                say("spawn without template", r["guid"], r["id"])
                continue
            ev = event.get((kind, r["guid"]))
            if r["phaseMask"] != A.PHASE or r["map"] != A.MAP:
                say("spawn outside the phase", r["guid"])
            if not ev or not A.GUID <= r["guid"] <= A.GUID_END:
                say("spawn without event or number out of range", r["guid"])
            goal = -r["id"] if kind == "g" else tpl["KillCredit1"] or r["id"]
            stand[goal, ev] += 1
            where[goal].append((r["position_x"], r["position_y"], r["position_z"]))
    if len({r["guid"] for r in R["creature"]}) != len(R["creature"]) or {r["guid"] for r in R["creature"]} & {r["guid"] for r in R["gameobject"]}:
        say("a guid twice")
    for t, k in (("creature_template", "entry"), ("gameobject_template", "entry"), ("creature_summon_groups", "summonerId")):
        for r in R[t]:
            if not A.ENTRY <= r[k] <= A.ENTRY_END:
                say("number out of range", t, r[k])
    # events: one clock
    ev = {r["eventEntry"]: r for r in R["game_event"]}
    import datetime
    t0 = [datetime.datetime.strptime(ev[k]["start_time"], "%Y-%m-%d %H:%M:%S") for k in sorted(ev)]
    if any(r["occurence"] != 4 * B.DISTANCE or r["length"] != B.LENGTH or r["announce"] or r["world_event"] for r in ev.values()) or (
            len(ev) == 4 and any((b - a) != datetime.timedelta(minutes=B.DISTANCE) for a, b in zip(t0, t0[1:]))):
        say("the round of the events", ev)
    # quests
    offer = collections.defaultdict(list)
    for r in R["conditions"]:
        if r["SourceTypeOrReferenceId"] == 19:
            offer[r["SourceEntry"]].append((r["ConditionTypeOrReference"], r["ConditionValue1"], r["NegativeCondition"]))
    phase, auto = {r["quest"] for r in R["dc_quest_phase"]}, {r["quest_id"] for r in R["dc_quest_auto_complete"]}
    start, end = ({k: {r["id"] for r in R[t] if r["quest"] == k} for k in quests} for t in ("creature_queststarter", "creature_questender"))
    texts = {r["ID"] for r in R["quest_offer_reward"]} & {r["ID"] for r in R["quest_request_items"]}
    addon = {r["ID"]: r for r in R["quest_template_addon"]}
    poi = {(r["QuestID"], r["ObjectiveIndex"]) for r in R["quest_poi"]}
    levels = {}
    if {r["ID"] for r in R["quest_template"]} != set(quests):
        say("quests differ from the zone files")
    others = {r["ID"] for r in z.q("SELECT ID FROM quest_template")}
    for q in R["quest_template"]:
        i, s = q["ID"], quests[q["ID"]]
        zone, kind = s["zone"], s["kind"]
        if i in others and i in TWICE:
            print("TO SETTLE: quest %d is in another stage, too: %s" % (i, TWICE[i]))
        elif i in others:
            say("the quest is in another stage already", i)
        if q["Flags"] != 8 or addon[i]["SpecialFlags"] or q["MinLevel"] != 255 or q["QuestSortID"] != A.AREA[zone]:
            say("flags or level", i)
        if offer[i] != [(12, A.EVENT[zone], 0)]:
            say("offer", i, offer[i])
        if start[i] != end[i] or start[i] != {A.SCOUT[zone], A.DALARAN} or i not in texts or i not in phase or i not in auto:
            say("givers, texts, phase or turn-in", i)
        if addon[i]["PrevQuestID"] != (zones[zone].WRAPPER["id"] if kind == "battle" else 0):
            say("what comes before", i, addon[i]["PrevQuestID"])
        if (q["SuggestedGroupNum"] == 3) != (kind == "elite"):
            say("group", i)
        goals = [(q["RequiredNpcOrGo%d" % k], q["RequiredNpcOrGoCount%d" % k], q["ObjectiveText%d" % k]) for k in range(1, 5) if q["RequiredNpcOrGo%d" % k]]
        if not goals:
            say("no goal", i)
        for k, (g, n, line) in enumerate(goals):
            if g > 0 and g not in ct or g < 0 and (go[-g]["type"], go[-g]["Data1"]) != (10, i):
                say("goal", i, g)
            if kind in ("field", "elite"):
                single = n == 1 and g > 0
                if stand[g, A.EVENT[zone]] < (1 if single else n + 1):
                    say("goal", g, "of", i, "needs", n, "and has", stand[g, A.EVENT[zone]])
                if not single and not line:
                    say("no objective text", i, g)
                if (i, k) not in poi:
                    say("no map area", i, k)
        if (i, -1) not in poi:
            say("no map point to hand in", i)
        items = [q["RewardChoiceItemID%d" % k] for k in range(1, 7) if q["RewardChoiceItemID%d" % k]]
        if len(items) != (0 if kind == "field" else 6):
            say("choice", i, items)
        for it in items:
            r = z.one("item_template", "entry", it)
            levels[it] = r and (r["ItemLevel"], r["Quality"], r["RequiredLevel"], r["bonding"])
            if not levels[it] or levels[it][:2] != ((821, 4) if kind == "battle" else (813, 3)):
                say("reward", i, it, levels[it])
        for f in ("LogTitle", "LogDescription", "QuestDescription", "QuestCompletionLog"):
            if not q[f] or re.search(r"\$[^NnBbCcRrGg]|  |--|\u2014", q[f]) or f == "LogDescription" and len(q[f]) > 250:
                say("text", f, i, q[f][:60])
    for r in R["quest_offer_reward"] + R["quest_request_items"]:
        s = r.get("RewardText") or r.get("CompletionText")
        if not s or "  " in s:
            say("text", r["ID"], s)
    fields(R, quests, ct, say)
    battle(R, zones, ct, say)
    # the creatures
    for e, t in ct.items():
        if not any(m["CreatureID"] == e for m in R["creature_template_model"]):
            say("no look", e)
        quiet = t["AIName"] == "PassiveAI"
        if t["faction"] == B.HOSTILE and not quiet and not 0.3 < t["DamageModifier"] < 4 or t["faction"] in (B.HOSTILE, B.ESCORT) and not 0.2 < t["HealthModifier"] < 120:
            say("strength", e, t["name"], t["DamageModifier"], t["HealthModifier"])
        if t["faction"] == B.HOSTILE and (t["npcflag"] or t["unit_flags"] & 0x2000302):
            say("cannot be fought", e, t["name"])
        if t["difficulty_entry_1"] or t["VehicleId"] or t["ScriptName"] not in ("", "npc_legion_assault_battle"):
            say("left over from the original", e, t["name"])
    distances(R, z, where, say)
    print("quests %d %s; creatures %d, objects %d; spawns per assault %s" % (len(quests), dict(collections.Counter(q["kind"] for q in quests.values())), len(R["creature"]), len(
        R["gameobject"]), dict(sorted(collections.Counter(event.values()).items()))))
    print("rewards: %d items, (item level, quality, required level, bond) %s" % (len(levels), dict(collections.Counter(levels.values()))))
    print("RULES: %d broken" % len(bad))
    print("\n".join("  " + b for b in bad[:60]))
    return bool(bad)


def fields(R, quests, ct, say):
    """dc_world_quest: one row per quest, every target inside its field with room to spare"""
    F = {r["quest"]: r for r in R["dc_world_quest"]}
    if len(F) != len(R["dc_world_quest"]) or set(F) != set(quests):
        say("fields and quests differ", sorted(set(F) ^ set(quests)))
    own = {}
    for q in quests.values():
        if q["kind"] in ("field", "elite"):
            own.update({e: q["id"] for e in range(q["entry"], q["entry"] + B.PER_QUEST)})
        elif q["kind"] == "battle":
            own[q["entry"] + 2] = q["id"]
    room = []
    for tab in ("creature", "gameobject"):
        for r in R[tab]:
            f = F[own[r["id"]]]
            d = f["radius"] - math.dist((f["x"], f["y"]), (r["position_x"], r["position_y"]))
            room.append(d)
            if d < 55 or HEIGHT - abs(f["z"] - r["position_z"]) < 20:
                say("target too near the edge of the field", f["quest"], r["guid"], round(d), round(f["z"] - r["position_z"]))
    for i, f in F.items():
        kind = quests[i]["kind"]
        if f["kind"] != B.KIND[kind] or f["map"] != A.MAP or f["players"] != (3 if kind in ("elite", "battle") else 1) or (
                f["radius"] != 0 if kind == "wrapper" else not 90 <= f["radius"] <= 300):
            say("kind, map, players or radius", i, f)
    print("fields: radius %.0f to %.0f, nearest target %.0f yd inside" % (min(f["radius"] for f in F.values() if f["radius"]), max(f["radius"] for f in F.values()), min(room)))


def battle(R, zones, ct, say):
    """the groups the controller calls, and how many stand at once"""
    G = collections.defaultdict(list)
    for r in R["creature_summon_groups"]:
        G[r["summonerId"], r["groupId"]].append(r)
        if r["entry"] not in ct:
            say("summons somebody unknown", r["entry"])
    texts = {(r["CreatureID"], r["GroupID"]) for r in R["creature_text"]}
    for z, m in zones.items():
        c = m.BATTLE["entry"] + 2
        n = {g: len(G[c, g]) for g in (1, 2, 3, 4, 5, 6, 7, 11, 12, 13, 14)}
        if n[1] != 4 or n[4] != 1 or min(n.values()) < 1 or max(n[11], n[12], n[13], n[14]) > 4:
            say("groups of the battle", z, n)
        if {r["entry"] for r in G[c, 1]} != {c - 2} or {r["entry"] for r in G[c, 4]} != {c - 1}:
            say("portal or commander", z)
        if any((c, k) not in texts for k in range(5)) or (c - 1, 0) not in texts or (c - 1, 1) not in texts or (G[c, 7][0]["entry"], 0) not in texts:
            say("a text of the battle is missing", z)
        far = max(math.dist(p, m.BATTLE["at"][:2]) for g in n for p in ((r["position_x"], r["position_y"]) for r in G[c, g]))
        print("battle %s: groups %s, farthest %.0f yd from the middle" % (z, n, far))


def distances(R, z, where, say):
    """no enemy of ours near a world quest's spawn, a talker, a flight master, a graveyard; none on top of another"""
    pts = [(r["position_x"], r["position_y"], r["position_z"], r["guid"]) for t in ("creature", "gameobject") for r in R[t]]
    wq = [(r["x"], r["y"], r["z"]) for r in z.q(
        "SELECT position_x x, position_y y, position_z z FROM creature WHERE phaseMask = ? UNION ALL SELECT position_x, position_y, position_z FROM gameobject WHERE "
        "phaseMask = ?", A.PHASE, A.PHASE)]
    people = [(r["x"], r["y"], r["z"], r["n"], r["f"]) for r in z.q(
        "SELECT c.position_x x, c.position_y y, c.position_z z, t.name n, t.npcflag f FROM creature c JOIN creature_template t ON t.entry = c.id WHERE c.map = ? AND "
        "c.phaseMask & 1 AND (t.npcflag & 0x13082 OR c.id IN (SELECT id FROM creature_queststarter) OR c.id IN (SELECT id FROM creature_questender))", A.MAP)]
    graves = A.graveyards()
    least = collections.defaultdict(lambda: 9999.0)
    for p in pts:
        for name, them, limit in (("world quest", wq, 40), ("somebody to talk to", people, 50), ("flight master", [q for q in people if q[4] & 0x2000], 150), ("graveyard", graves, 80)):
            if them:
                d = min(math.dist(p[:3], q[:3]) for q in them)
                least[name] = min(least[name], d)
                if d < limit:
                    say("too near:", name, p[3], round(d), next((q[3] for q in them if len(q) > 3 and math.dist(p[:3], q[:3]) == d), ""))
    close = sum(1 for i, p in enumerate(pts) for q in pts[i + 1:] if math.dist(p[:3], q[:3]) < 1.5)
    if close:
        say("spawns on top of each other", close)
    print("distances: %s (graveyards known: %d)" % ({k: round(v) for k, v in least.items()}, len(graves)))


def free():
    """nobody else uses our numbers: live, and the staged SQL of everybody"""
    R, bad = staged(), []
    ids = ",".join(str(r["ID"]) for r in R["quest_template"])
    for name, sql in (("creature_template", "SELECT COUNT(*) FROM creature_template WHERE entry BETWEEN %d AND %d" % (A.ENTRY, A.ENTRY_END)),
                      ("gameobject_template", "SELECT COUNT(*) FROM gameobject_template WHERE entry BETWEEN %d AND %d" % (A.ENTRY, A.ENTRY_END)),
                      ("creature", "SELECT COUNT(*) FROM creature WHERE guid BETWEEN %d AND %d" % (A.GUID, A.GUID_END)),
                      ("gameobject", "SELECT COUNT(*) FROM gameobject WHERE guid BETWEEN %d AND %d" % (A.GUID, A.GUID_END)),
                      ("game_event", "SELECT COUNT(*) FROM game_event WHERE eventEntry BETWEEN 247 AND 250"),
                      ("quest_template", "SELECT COUNT(*) FROM quest_template WHERE ID IN (%s)" % ids)):
        n = int(A.live(sql)[0][0])
        if n:
            bad.append("live %s: %d rows" % (name, n))
    pat = re.compile(r"(?<![\d.])(86[5-9]\d{4}|609[5-9]\d{3})(?![\d.])")
    prices = re.compile(r"(?:INTO|FROM|UPDATE) `(?:item_template|creature_classlevelstats|spell_dbc|page_text)`")       # numbers of that size are prices and health there
    n = 0
    for f in glob.glob(A.STEP3 + "/**/sql/**/*.sql", recursive=True) + glob.glob("K:/tmp/legion_step1/sql/**/*.sql", recursive=True):
        f = f.replace("\\", "/")
        if "/assaults/" in f or "/check" in f or "_before" in f:
            continue
        n += 1
        got = sorted({x for part in re.split(r"(?m)^(?=INSERT|DELETE|UPDATE|REPLACE)", open(f, encoding="utf-8", errors="replace").read())
                      if not prices.search(part[:120]) for x in pat.findall(part)})
        if got:
            bad.append("%s: %s" % (f, got[:5]))
    print("FREE: live and %d staged files, %d in use elsewhere" % (n, len(bad)))
    print("\n".join("  " + b for b in bad))
    return bool(bad)


def walk():
    """The navmesh of the staged maps: scouts, targets and the battle on one walking part."""
    sys.path.insert(0, "K:/tmp/legion_step1/terrain/tools")
    import walk_check as WK
    R, z, bad = staged(), A.Zones(), 0
    flies = {r["CreatureId"] for r in R["creature_template_movement"] if r["Flight"]}
    quests = {q["entry"] + (2 if q["kind"] == "battle" else 0): q for m in B.load_zones().values() for q in m.QUESTS}
    T = collections.defaultdict(list)
    for tab in ("creature", "gameobject"):
        for r in R[tab]:
            q = quests[max(e for e in quests if e <= r["id"])]
            T[q["id"], q["title"]].append((r["position_x"], r["position_y"], r["position_z"], tab == "creature" and r["id"] in flies))
    for r in R["creature_summon_groups"]:
        q = quests[r["summonerId"]]
        T[q["id"], q["title"] + ", its groups"].append((r["position_x"], r["position_y"], r["position_z"], r["entry"] in flies))
    scouts = {e: tuple(z.q("SELECT position_x x, position_y y, position_z z FROM creature WHERE id = ? AND map = ?", e, A.MAP)[0].values()) for e in A.SCOUT.values()}
    for who, allow in (("bots", 1 | 4 | 8),):                # players can walk wherever bots can
        m = WK.Mesh([(x, y) for x in range(64) for y in range(64)], allow)
        size = collections.Counter(m.root(i) for i, p in enumerate(m.poly) if p)
        main = size.most_common(1)[0][0]
        part = lambda p, up=4.0: (lambda i: None if i is None else m.root(i))(m.find(*p, up=up, side=6.0))  # noqa: E731
        print("%s: scouts on the main part %s" % (who, {e: part(p) == main for e, p in scouts.items()}))
        for (i, title), spots in sorted(T.items()):
            at = [part(s[:3], 60.0 if s[3] else 4.0) == main for s in spots]
            fault = sum(at) * 3 < len(at) * 2 or "groups" in title and not all(at)
            bad += fault
            if sum(at) < len(at):
                print("  %s: %d %s, %d of %d on the main part" % ("BROKEN" if fault else "fine", i, title, sum(at), len(at)))
        sys.stdout.flush()
    print("WALK: %d targets groups looked at, %d faults" % (len(T), bad))
    return bool(bad)


def table():
    """dc_world_quest is new on the host: the table of the world quests in a session table, their rows, ours twice, then our undo"""
    os.environ["LEGION_STAGE"] = A.STAGE
    import sim_stage as S
    first = open(WQ + "/sql/WorldQuests/06_world_quest_fields.sql", encoding="utf-8").read()
    text, undo = (open(f, encoding="utf-8").read() for f in (FILES[-1], FILES[-1].replace(".sql", "_revert.sql")))
    look = "SELECT 'ROWS', COUNT(*), ROUND(SUM(radius)), COUNT(DISTINCT quest) FROM `dc_world_quest`;\nCHECKSUM TABLE `dc_world_quest`;\n"
    os.makedirs(S.SIM, exist_ok=True)
    with open(S.SIM + "/table.sql", "w", encoding="utf-8", newline="\n") as fh:
        fh.write(first + look + text + look + text + look + undo + look)
    err = S.server(S.SIM + "/table.sql", S.SIM + "/table.out")
    out = [x.split("\t") for x in open(S.SIM + "/table.out", encoding="utf-8").read().split("\n") if x]
    n = len(staged()["dc_world_quest"])
    ok = not err and len(out) == 8 and out[2:4] == out[4:6] and out[:2] == out[6:8] and int(out[2][1]) - int(out[0][1]) == n
    print(out, err)
    print("TABLE: %s" % ("ok: %d rows of ours, a second run changes nothing, the undo leaves the world quests' rows as they were" % n if ok else "FAILED"))
    return not ok


def merge_csv(rel, out):
    """the rows of all zones' files of one name, one per id"""
    head, rows = None, {}
    for p in [s + rel for s in ZONE_STAGES]:
        if os.path.exists(p):
            for line in open(p, encoding="utf-8-sig", newline="").read().splitlines():
                k = line.split(",", 1)[0].strip('"')
                if k.isdigit():
                    rows.setdefault(int(k), line)
                elif head is None:
                    head = line
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(([head] if head else []) + [rows[k] for k in sorted(rows)]) + "\n")


def load():
    c = A.CHECK
    for d in ("sql/" + A.FOLDER, "out/ladder", "client_rows", "sim"):
        os.makedirs("%s/%s" % (c, d), exist_ok=True)
    for f in FILES:
        shutil.copy2(f, "%s/sql/%s/" % (c, A.FOLDER))
    ids = collections.defaultdict(set)
    for s in ZONE_STAGES:
        for k, v in json.load(open(s + "/out/staged_ids.json", encoding="utf-8")).items():
            ids[k] |= set(v)
    json.dump({k: sorted(v) for k, v in ids.items()}, open(c + "/out/staged_ids.json", "w"))
    for part in ("/client_rows", "/spells/stage/csv", "/dbc_closure/stage/csv"):
        for n in sorted({os.path.basename(p) for s in ZONE_STAGES for p in glob.glob(s + part + "/*.csv")}):
            merge_csv(part + "/" + n, c + part + "/" + n)
    for p in glob.glob(ZONE_STAGES[0] + "/out/variant_item_csv_rows_*.csv"):
        n = os.path.basename(p)
        merge_csv("/out/" + n, c + "/out/" + n)
    merge_csv("/out/ladder/ladder_item_csv_rows.csv", c + "/out/ladder/ladder_item_csv_rows.csv")
    os.environ["LEGION_STAGE"] = c
    folders = [f for f in A.SOURCE if os.path.isdir(c + "/sql/" + f)] + [A.FOLDER]
    code = "import sys, sim_stage as S\nS.order(%r)\nq = S.tool('p3_sim_apply.py', S.SQL, S.SIM + '/order.txt', S.SIM + '/sim.sql')\n" \
           "open(S.SIM + '/cols.sql', 'w', encoding='utf-8', newline='\\n').write(q + '\\n')\n" \
           "print(S.server(S.SIM + '/cols.sql', S.SIM + '/cols.tsv', lock=False))" % (folders,)
    for args in (["-c", code], ["load_check.py", *folders]):
        r = subprocess.run([sys.executable, "-B", "-X", "utf8", *args], cwd=A.HERE, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, text=True, encoding="utf-8")
        if r.returncode not in (0, 1) or "Traceback" in r.stdout:
            raise SystemExit(r.stdout[-3000:])
    quests = {r["ID"] for r in staged()["quest_template"]}
    ours, all_, kind, rule, scripts = [], collections.Counter(), "", "", 0
    code = "".join(open(f, encoding="utf-8").read() for f in glob.glob(A.STAGE + "/cpp/BrokenIsles/LegionAssaults/*.cpp"))
    for line in open(c + "/sim/load_check.txt", encoding="utf-8").read().split("\n"):
        if re.match(r"[A-Z]+: ", line):
            kind = line.split(":")[0]
        elif re.match(r"  \S", line):
            rule = line.strip()
        elif line.startswith("      "):
            all_[kind] += 1
            if any(A.ENTRY <= n <= A.ENTRY_END or A.GUID <= n <= A.GUID_END or n in quests for n in {int(x) for x in re.findall(r"\d+", line)}):
                if rule.startswith("creature_template: ScriptName set: ") and re.search(r"RegisterCreatureAI\(%s\)" % rule.split(": ")[2], code):
                    scripts += 1                          # it has none on the server yet: it comes with our own C++
                    continue
                ours.append("%s | %s | %s" % (kind, rule, line.strip()))
    print("LOAD CHECK over %s: lines %s, of them ours %d; scripts of our own C++ %d" % (folders, dict(all_), len(ours), scripts))
    print("\n".join("  " + x[:260] for x in ours[:80]))
    return any(x.startswith("FAULT") for x in ours)


def lint():
    """codestyle-sql.py asks git for the changed files, and fetches from the net first. Here it sees our files as the pending ones and no git."""
    d = A.WORK + "/lint"
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d + "/data/sql/updates/pending_db_world")
    for f in FILES + [FILES[-1].replace(".sql", "_revert.sql")]:
        shutil.copy2(f, d + "/data/sql/updates/pending_db_world")
    script = os.path.abspath(os.path.join(A.HERE, *[".."] * 5, "apps", "codestyle", "codestyle-sql.py"))
    code = "import runpy, subprocess\nclass R: stdout = ''\nsubprocess.run = lambda *a, **k: R()\nrunpy.run_path(%r, run_name='__main__')" % script
    r = subprocess.run([sys.executable, "-B", "-X", "utf8", "-c", code], cwd=d, stdin=subprocess.DEVNULL, capture_output=True, text=True, encoding="utf-8")
    faults = [x for x in r.stdout.splitlines() if re.search(r" at line \d+|\.sql", x) or "\u2757" in x]
    known = [x for x in faults if re.search(r"Entries from (creature|gameobject|quest)_template should not be deleted", x)]      # meant for upstream's rows: ours are new numbers
    said, n = [x for x in faults if x not in known], len(re.findall(r": (?:Passed|Failed)", r.stdout))
    print("LINT: %s, %d rules asked, %d times a template of our own number range is replaced (as in every stage)" % ("ok" if not said and n == 8 else "FAILED", n, len(known)))
    print("\n".join("  " + x[:220] for x in said[:20] or (r.stderr.splitlines()[-5:] if n != 8 else [])))
    return bool(said or n != 8)


if __name__ == "__main__":
    todo = {"rules": rules, "load": load, "walk": walk, "table": table, "free": free, "lint": lint}.get(sys.argv[1] if len(sys.argv) > 1 else "")
    if not todo:
        sys.exit(__doc__)
    sys.exit(todo())
