#!/usr/bin/env python3
"""World quests of the Broken Isles: the checks after q_build.py. Reads live (SELECT only) and the staged files, writes only in our own check folder.

    python q_check.py rules        our own rules: every goal can be met on its day, every spawn has its event, rewards and offers are complete
    python q_check.py load         load_check.py over the snapshots of the five zones plus our folder; prints what names a row of ours
    python q_check.py walk         can one walk from the zone's scout to every quest? The three on islands are the exception (some minutes)
    python q_check.py table        dc_world_quest on the host in a session table: twice the same, then the undo

Dry run and undo: LEGION_STAGE=K:/tmp/legion_step3/worldquests/stage python sim_stage.py run WorldQuests, then sim_stage.py test.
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

import q_common as Q
import q_build as B

ZONE_STAGES = ("K:/tmp/legion_step1",)                    # all five zones stand in the joint stage since 12-24
FILES = ["%s/sql/%s/%s" % (Q.STAGE, Q.FOLDER, f) for f in ("01_events.sql", "02_templates.sql", "03_spawns.sql", "04_quests.sql", "05_scripts.sql",
                                                           "06_world_quest_fields.sql")]
ISLANDS = {43801, 43803, 43721}                             # Eye of Azshara, Shield's Rest: by air
AIR = {                                                     # targets that no path on foot leads to (walk, 12-24): players fly there, bots cannot
    41451: "Hrydshal, its gate is shut", 43626: "Hrydshal, its gate is shut", 43745: "Hrydshal, its gate is shut",
    41949: "a plateau of the Drekirjar", 43611: "a ledge", 43621: "a plateau", 43624: "a hut above the shore", 43963: "the decks of ships"}
HEIGHT = 80                                                 # dc_addon_world_quests.cpp, FIELD_HEIGHT
PAGE, PAGES = 2560 - 160, 6                                 # its PAGE_BYTES; more messages than this would be too many for one list


def staged():
    import load_check as L
    rows = collections.defaultdict(list)
    for f in FILES:
        text = open(f, encoding="utf-8").read()
        for t in sorted(set(re.findall(r"INSERT INTO `(\w+)`", text))):
            rows[t] += list(L.table_rows(text, t))
    return rows


def rules():
    R, z, bad = staged(), Q.Zones(), []
    say = lambda *a: bad.append(" ".join(str(x) for x in a))  # noqa: E731
    ct = {r["entry"]: r for r in R["creature_template"]}
    go = {r["entry"]: r for r in R["gameobject_template"]}
    event = {("c", r["guid"]): r["eventEntry"] for r in R["game_event_creature"]}
    event.update({("g", r["guid"]): r["eventEntry"] for r in R["game_event_gameobject"]})
    stand = collections.Counter()                                                  # (entry of the goal, event) -> spawns
    for kind, tab in (("c", "creature"), ("g", "gameobject")):
        for r in R[tab]:
            tpl = (ct if kind == "c" else go).get(r["id"])
            if not tpl:
                say("spawn without template", r["guid"], r["id"])
                continue
            ev = event.get((kind, r["guid"]))
            if r["phaseMask"] == Q.PHASE:
                if not ev:
                    say("spawn without event", r["guid"])
                stand[(-r["id"] if kind == "g" else tpl["KillCredit1"] or r["id"]), ev] += 1
            elif r["id"] not in B.SCOUT.values() and r["id"] != B.DALARAN:
                say("spawn of ours outside the phase", r["guid"])
    offer = {}
    for r in R["conditions"]:
        if r["SourceTypeOrReferenceId"] == 19 and r["ConditionTypeOrReference"] == 12:
            offer.setdefault(r["SourceEntry"], {}).setdefault(r["ElseGroup"], {})[r["NegativeCondition"]] = r["ConditionValue1"]
    phase = {r["quest"] for r in R["dc_quest_phase"]}
    special = {r["ID"]: r["SpecialFlags"] for r in R["quest_template_addon"]}
    start, end = collections.Counter(r["quest"] for r in R["creature_queststarter"]), collections.Counter(r["quest"] for r in R["creature_questender"])
    texts = {r["ID"] for r in R["quest_offer_reward"]} & {r["ID"] for r in R["quest_request_items"]}
    poi = {(r["QuestID"], r["ObjectiveIndex"]) for r in R["quest_poi"]}
    levels = {}
    per = collections.Counter()
    for q in R["quest_template"]:
        i, goals = q["ID"], [(q["RequiredNpcOrGo%d" % k], q["RequiredNpcOrGoCount%d" % k], q["ObjectiveText%d" % k]) for k in range(1, 5) if q["RequiredNpcOrGo%d" % k]]
        weekly = i in B.WEEKLY
        days = offer.get(i, {})
        if len(days) != (5 if weekly else 1):
            say("offer condition", i, days)
        for d in days.values():
            if (d[0] - B.EVENT + 1) % B.CYCLE != d[1] - B.EVENT:
                say("offer days", i, d)
            per[d[0], weekly] += 1
        if start[i] != end[i] or start[i] != (1 if weekly else 2) or i not in texts:
            say("givers or texts", i, start[i], end[i])
        if not goals:
            say("no goal", i)
        for k, (g, n, line) in enumerate(goals):
            if weekly:
                continue
            ev = next(iter(days.values()))[0]
            single = n == 1 and g > 0
            if stand[g, ev] < (1 if single else n + 1):
                say("goal", g, "of", i, "needs", n, "and has", stand[g, ev])
            if (i, k) not in poi:
                say("no map area", i, k)
            if g < 0 and (go[-g]["type"], go[-g]["Data1"]) != (10, i):
                say("object does not belong to the quest", i, g)
            if not single and not line:
                say("no objective text", i, g)
        if (i, -1) not in poi:
            say("no map point to hand in", i)
        if (q["Flags"] & 0x9000, special.get(i)) != ((0x8000, 1) if weekly else (0x1000, B.NO_LIMIT)):
            say("flags", i, q["Flags"], special.get(i))
        if not weekly and i not in phase:
            say("no phase rule", i)
        items = [q["RewardChoiceItemID%d" % k] for k in range(1, 7) if q["RewardChoiceItemID%d" % k]]
        for it in items:
            if it not in levels:
                r = z.one("item_template", "entry", it)
                levels[it] = r and (r["ItemLevel"], r["Quality"], r["RequiredLevel"], r["bonding"])
            if not levels[it]:
                say("reward does not exist", i, it)
        for f in ("LogTitle", "LogDescription", "QuestDescription", "QuestCompletionLog"):
            if not q[f] or re.search(r"\$[^NnBbCcRrGg]|  |--|\u2014", q[f]):
                say("text", f, i, q[f][:60])
            if f == "LogDescription" and len(q[f]) > 250:
                say("long", i)
    fields(R, ct, go, offer, say)
    for e, t in ct.items():
        if not any(m["CreatureID"] == e for m in R["creature_template_model"]):
            say("no look", e)
        if t["faction"] == 14 and t["AIName"] != "PassiveAI" and not 0.4 < t["DamageModifier"] < 4:
            say("damage", e, t["name"], t["DamageModifier"])
        if t["faction"] == 14 and not 0.2 < t["HealthModifier"] < 30:
            say("health", e, t["name"], t["HealthModifier"])
        if t["faction"] == 14 and (t["npcflag"] or t["unit_flags"] & 0x2000302):
            say("cannot be fought", e, t["name"])
    names = collections.defaultdict(set)
    for t in ct.values():
        names[t["name"]].add(t["entry"])
    print("quests %d, offers per day %s, weekly per day %s" % (len(R["quest_template"]), sorted({v for k, v in per.items() if not k[1]}), sorted({
        v for k, v in per.items() if k[1]})))
    print("rewards: %d items, (item level, quality, required level, bond) %s" % (len(levels), collections.Counter(levels.values())))
    print("RULES: %d broken" % len(bad))
    print("\n".join("  " + b for b in bad[:60]))
    return bool(bad)


def targets(R, ct, go):
    """quest -> its spawns (guid, x, y, z); the entries of a quest are the hundred numbers of its place in the plan"""
    own = {}
    for q in B.load_specs()[0]:
        own.update({e: q["id"] for e in range(q["entry"], q["entry"] + B.PER_ENTRY)})
    out = collections.defaultdict(list)
    for tab in ("creature", "gameobject"):
        for r in R[tab]:
            if r["phaseMask"] == Q.PHASE:
                out[own[r["id"]]].append((r["guid"], r["position_x"], r["position_y"], r["position_z"]))
    return out


def fields(R, ct, go, offer, say):
    """dc_world_quest: one field per quest, every target inside it with room to spare; what the list of a day weighs"""
    F, T = {r["quest"]: r for r in R["dc_world_quest"]}, targets(R, ct, go)
    quests = {q["ID"]: q for q in R["quest_template"] if q["ID"] not in B.WEEKLY}
    if len(F) != len(R["dc_world_quest"]) or set(F) != set(quests) != set(T):
        say("fields and quests differ", sorted(set(F) ^ set(quests)))
    room, high = [], []
    for i, f in F.items():
        d = [(f["radius"] - math.dist((f["x"], f["y"]), t[1:3]), HEIGHT - abs(f["z"] - t[3])) for t in T[i]]
        room.append(min(a for a, _b in d))
        high.append(min(b for _a, b in d))
        q = quests[i]
        if room[-1] < 55 or high[-1] < 25:
            say("target too near the edge of the field", i, d)
        if f["map"] != Q.MAP or f["kind"] != (2 if q["SuggestedGroupNum"] else 1 if q["RewardChoiceItemID1"] else 0) or f["players"] != max(1, q["SuggestedGroupNum"]):
            say("kind, map or players", i, f)
        if not 90 <= f["radius"] <= 300:
            say("radius", i, f["radius"])
    day = {i: next(iter(offer[i].values()))[0] - B.EVENT for i in quests}
    pairs = []
    for a in F.values():
        for b in F.values():
            if a["quest"] < b["quest"] and day[a["quest"]] == day[b["quest"]]:
                gap = math.dist((a["x"], a["y"]), (b["x"], b["y"])) - a["radius"] - b["radius"]
                if gap < 0 and abs(a["z"] - b["z"]) < 2 * HEIGHT:
                    pairs.append("%d %s + %d %s (%.0f yd)" % (a["quest"], quests[a["quest"]]["LogTitle"], b["quest"], quests[b["quest"]]["LogTitle"], -gap))
    size = {i: weight(q, F[i]) for i, q in quests.items()}
    worst = 0
    for d in range(B.CYCLE):                               # today's list and, at worst, all of yesterday's still in the log
        page, n = weekly_weight(R), 1
        for i in sorted((i for i in day if day[i] in (d, (d - 1) % B.CYCLE)), key=lambda i: (day[i], i)):
            if page + size[i] + 1 > PAGE:
                page, n = weekly_weight(R), n + 1
            page += size[i] + 1
        worst = max(worst, n)
    if max(size.values()) + weekly_weight(R) > PAGE or worst > PAGES:
        say("the list is too big", max(size.values()), worst)
    print("fields: %d, radius %.0f to %.0f, nearest target %.0f yd inside, %.0f yd below or above the limit of height" % (
        len(F), min(f["radius"] for f in F.values()), max(f["radius"] for f in F.values()), min(room), min(high)))
    print("a quest in the list weighs %d to %d bytes, the longest list %d pages" % (min(size.values()), max(size.values()), worst))
    print("fields of one day that touch (both quests come, nothing is lost): %d\n  %s" % (len(pairs), "\n  ".join(pairs)))


def pairs_of(q, item, count, n):
    return [[q[item % k], q[count % k]] for k in range(1, n + 1) if q[item % k]]


def weight(q, f):
    """bytes of one quest in SMSG_LIST, as DescribeQuest() of dc_addon_world_quests.cpp writes it"""
    goals = [(q["ObjectiveText%d" % k] or "x" * 40, q["RequiredNpcOrGoCount%d" % k]) for k in range(1, 5) if q["RequiredNpcOrGo%d" % k]]
    return len(json.dumps(dict(q=q["ID"], t=q["LogTitle"], k=f["kind"], m=f["map"], a=q["QuestSortID"], x=round(f["x"]), y=round(f["y"]), z=round(f["z"]),
                               r=round(f["radius"]), s=172800, p=f["players"], o=[g[0] for g in goals], n=[g[1] for g in goals], g=q["RewardMoney"],
                               rep=[[q["RewardFactionID%d" % k], 9999] for k in range(1, 6) if q["RewardFactionID%d" % k]],
                               it=pairs_of(q, "RewardItem%d", "RewardAmount%d", 4), ch=pairs_of(q, "RewardChoiceItemID%d", "RewardChoiceItemQuantity%d", 6),
                               st=0), separators=(",", ":"), ensure_ascii=False).encode())


def weekly_weight(R):
    return max(len(json.dumps(dict(q=q["ID"], t=q["LogTitle"], have=15, need=15, s=604800, st=1, ch=pairs_of(
        q, "RewardChoiceItemID%d", "RewardChoiceItemQuantity%d", 6)), separators=(",", ":"))) for q in R["quest_template"] if q["ID"] in B.WEEKLY)


def walk():
    """The navmesh of the staged maps: scouts and targets on one walking part. Whoever walks to a target enters the field first: it reaches
    FIELD_ROOM yards farther than every target, and no target is near its limit of height (rules)."""
    sys.path.insert(0, "K:/tmp/legion_step1/terrain/tools")
    import numpy as np
    import walk_check as WK
    R = staged()
    ct, go = ({r["entry"]: r for r in R[t]} for t in ("creature_template", "gameobject_template"))
    T, bad = targets(R, ct, go), 0
    F = {r["quest"]: r for r in R["dc_world_quest"]}
    flies = {r["CreatureId"] for r in R["creature_template_movement"] if r["Flight"]}
    air = {r["guid"] for r in R["creature"] if r["id"] in flies}
    scouts = {r["id"]: (r["position_x"], r["position_y"], r["position_z"]) for r in R["creature"] if r["id"] in B.SCOUT.values()}
    title = {q["ID"]: q["LogTitle"] for q in R["quest_template"]}
    for who, allow in (("players", 1 | 4 | 8 | 16), ("bots", 1 | 4 | 8)):
        m = WK.Mesh([(x, y) for x in range(64) for y in range(64)], allow)
        size = collections.Counter(m.root(i) for i, p in enumerate(m.poly) if p)
        part = lambda p, up=4.0: (lambda i: None if i is None else m.root(i))(m.find(*p, up=up, side=6.0))  # noqa: E731
        main = size.most_common(1)[0][0]
        print("%s: %d polygons, main part %d; scouts on it: %s" % (who, sum(size.values()), size[main], {e: part(p) == main for e, p in scouts.items()}))
        mid = np.array([p[0].mean(0)[[2, 0, 1]] for i, p in enumerate(m.poly) if p and m.root(i) == main])
        shut = [i for i, f in sorted(F.items()) if not ((np.hypot(mid[:, 0] - f["x"], mid[:, 1] - f["y"]) < f["radius"]) & (
            abs(mid[:, 2] - f["z"]) < HEIGHT)).any()]
        print("  fields that cannot be entered on foot: %s" % ["%d %s" % (i, title[i]) for i in shut])
        bad += (who == "players") * len(set(shut) - ISLANDS - set(AIR))
        for i, spots in sorted(T.items()):
            at = [part(s[1:], 60.0 if s[0] in air else 4.0) == main for s in spots]
            if sum(at) < len(at):
                kind = "island" if i in ISLANDS else "fine" if sum(at) * 3 >= len(at) * 2 else "by air (%s)" % AIR[i] if i in AIR else "BROKEN"
                print("  %s: %d %s, %d of %d targets on the main part" % (kind, i, title[i], sum(at), len(at)))
                bad += kind == "BROKEN" and who == "players"
            elif i in ISLANDS or i in AIR:
                print("  %d %s can be walked to after all" % (i, title[i]))
        sys.stdout.flush()
    print("WALK: %d faults (a field that cannot be entered or targets out of reach, islands and AIR apart)" % bad)
    return bool(bad)


def table():
    """dc_world_quest is new: sim_stage.py compares only tables the host has. Here it runs in a session table: twice, then its undo."""
    os.environ["LEGION_STAGE"] = Q.STAGE
    import sim_stage as S
    text, undo = (open(f, encoding="utf-8").read() for f in (FILES[-1], FILES[-1].replace(".sql", "_revert.sql")))
    look = "SELECT 'ROWS', COUNT(*), ROUND(SUM(radius)), COUNT(DISTINCT quest) FROM `dc_world_quest`;\nCHECKSUM TABLE `dc_world_quest`;\n"
    with open(S.SIM + "/table.sql", "w", encoding="utf-8", newline="\n") as fh:
        fh.write(text + look + text + look + undo + "SELECT 'AFTER';\nSELECT COUNT(*) FROM `dc_world_quest`;\n")
    err = S.server(S.SIM + "/table.sql", S.SIM + "/table.out")
    out = [x.split("\t") for x in open(S.SIM + "/table.out", encoding="utf-8").read().split("\n") if x]
    ok = len(out) == 5 and out[0] == out[2] and out[1] == out[3] and int(out[0][1]) == 150 and len(err) == 1 and "doesn't exist" in err[0]
    print(out, "after the undo:", err)
    print("TABLE: %s" % ("ok: 150 rows, a second run changes nothing, the undo leaves no table" if ok else "FAILED"))
    return not ok


def merge_csv(rel, out):
    """the rows of all zones' files of one name, one per id"""
    head, rows = None, {}
    for p in [s + rel for s in ZONE_STAGES] + [Q.LOOKS + "/looks/dbc_rows/" + os.path.basename(rel)] * rel.startswith("/client_rows"):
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
    c = Q.CHECK
    for d in ("sql/" + Q.FOLDER, "out/ladder", "client_rows", "sim"):
        os.makedirs("%s/%s" % (c, d), exist_ok=True)
    for f in FILES:
        shutil.copy2(f, "%s/sql/%s/" % (c, Q.FOLDER))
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
    folders = [f for f in Q.SOURCE if os.path.isdir(c + "/sql/" + f)] + [Q.FOLDER]
    code = "import sys, sim_stage as S\nS.order(%r)\nq = S.tool('p3_sim_apply.py', S.SQL, S.SIM + '/order.txt', S.SIM + '/sim.sql')\n" \
           "open(S.SIM + '/cols.sql', 'w', encoding='utf-8', newline='\\n').write(q + '\\n')\n" \
           "print(S.server(S.SIM + '/cols.sql', S.SIM + '/cols.tsv', lock=False))" % (folders,)
    for args in (["-c", code], ["load_check.py", *folders]):
        r = subprocess.run([sys.executable, "-B", "-X", "utf8", *args], cwd=Q.HERE, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, text=True, encoding="utf-8")
        if r.returncode not in (0, 1) or "Traceback" in r.stdout:
            raise SystemExit(r.stdout[-3000:])
    quests = {r["ID"] for r in staged()["quest_template"]}
    ours, all_, kind, rule = [], collections.Counter(), "", ""
    for line in open(c + "/sim/load_check.txt", encoding="utf-8").read().split("\n"):
        if re.match(r"[A-Z]+: ", line):
            kind = line.split(":")[0]
        elif re.match(r"  \S", line):
            rule = line.strip()
        elif line.startswith("      "):
            all_[kind] += 1
            nums = {int(x) for x in re.findall(r"\d+", line)}
            if any(8450000 <= n <= 8599999 or 6080000 <= n <= 6089999 or n in quests for n in nums):
                ours.append("%s | %s | %s" % (kind, rule, line.strip()))
    print("load check over %s: lines %s, of them ours %d" % (folders, dict(all_), len(ours)))
    print("\n".join("  " + x[:260] for x in ours[:80]))
    return any(x.startswith("FAULT") for x in ours)


if __name__ == "__main__":
    todo = {"rules": rules, "load": load, "walk": walk, "table": table}.get(sys.argv[1] if len(sys.argv) > 1 else "")
    if not todo:
        sys.exit(__doc__)
    sys.exit(todo())
