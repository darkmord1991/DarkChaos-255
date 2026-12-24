#!/usr/bin/env python3
"""Legion Assaults and the world quest window: what the server really sends as `as`, against what the addon's Data.lua makes of it. Offline.

    .venv/Scripts/python.exe -B -X utf8 a_window.py [folder of DC-WorldQuests] </dev/null

The staged server module of the world quests runs with their rows and ours (a_window.cpp, on their stand-in for the core) and writes its messages;
luajit loads the addon's Core.lua, MapData.lua and Data.lua as they are, reads the messages with the protocol addon's own JSON reader and prints
what the window holds (a_window.lua). Here both are compared with the staged rows and the clock. Reads others' files, changes none. Exit 1 with a fault.
"""
import collections
import json
import os
import re
import shutil
import subprocess
import sys

import a_check as C
import a_common as A
import a_unit as U
import q_unit as QU

CLIENT = "K:/tmp/legion_step3/worldquests/client/state_2/DC-WorldQuests"
PROTOCOL = U.REPO + "/Custom/Client addons needed/DC-AddonProtocol/DCAddonProtocol.lua"
SERVER = "K:/tmp/legion_step3/worldquests/stage/cpp"
LUA = "C:/Program Files/luajit/src/luajit.exe"
OUT = A.WORK + "/window"
FIELDS = ["a", "s", "q", "t", "have", "need", "st", "g", "ch", "nx"]


def four_zones(R):
    """our rows; a zone that has no files yet is made up out of Azsuna's"""
    have, tables = {r["eventEntry"] for r in R["game_event"]}, ("quest_template", "quest_template_addon", "conditions", "dc_world_quest", "creature_template")
    R = {t: [dict(r) for r in R[t]] for t in tables + ("game_event",)}
    offer = {r["SourceEntry"]: r["ConditionValue1"] for r in R["conditions"] if r["SourceTypeOrReferenceId"] == 19}
    old = {t: [dict(r) for r in R[t]] for t in R}
    for k, z in enumerate(A.ORDER):
        if A.FIRST_EVENT + k in have:
            continue
        q0 = 700000 + 100000 * k
        ours = lambda i: offer.get(i) == A.FIRST_EVENT  # noqa: E731
        for q in old["quest_template"]:
            if ours(q["ID"]):
                q = dict(q, ID=q["ID"] + q0, QuestSortID=A.AREA[z], LogTitle=q["LogTitle"].replace("Azsuna", A.NICE[z]))
                for g in range(1, 5):
                    if q["RequiredNpcOrGo%d" % g] == A.ENTRY + 11:
                        q["RequiredNpcOrGo%d" % g] += k
                R["quest_template"].append(q)
        R["quest_template_addon"] += [dict(r, ID=r["ID"] + q0, PrevQuestID=r["PrevQuestID"] and r["PrevQuestID"] + q0) for r in old["quest_template_addon"] if ours(r["ID"])]
        R["conditions"] += [dict(r, SourceEntry=r["SourceEntry"] + q0, ConditionValue1=A.FIRST_EVENT + k) for r in old["conditions"] if ours(r["SourceEntry"])]
        R["dc_world_quest"] += [dict(r, quest=r["quest"] + q0) for r in old["dc_world_quest"] if ours(r["quest"])]
        R["game_event"].append(dict(next(r for r in old["game_event"]), eventEntry=A.FIRST_EVENT + k, start_time=U.B.STARTS[k]))
    return R, 4 - len(have)


def server(R):
    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(OUT + "/include")
    kind = {r["quest"]: r["kind"] for r in R["dc_world_quest"]}
    zone = {r["SourceEntry"]: r["ConditionValue1"] - A.FIRST_EVENT for r in R["conditions"] if r["SourceTypeOrReferenceId"] == 19}
    ours = QU.rows(R)
    ours += ["AddEvent(%d, %dLL, %dLL, %d, %d);" % (e["eventEntry"], U.clock(e["start_time"]), U.clock(e["end_time"]), e["occurence"], e["length"]) for e in R["game_event"]]
    ours += ["AddPrevious(%d, %d);" % (r["ID"], r["PrevQuestID"]) for r in R["quest_template_addon"] if r["PrevQuestID"]]
    for q, k in sorted(kind.items()):
        ours.append("Zones[%d].%s;" % (zone[q], {6: "assault = %d", 5: "battle = %d"}.get(k, "footholds.push_back(%d)") % q))
    for name, lines in (("rows_worldquests", QU.rows(QU.C.staged())), ("rows_assaults", ours)):
        open("%s/include/%s.inc" % (OUT, name), "w", encoding="utf-8", newline="\n").write("\n".join(lines) + "\n")
    head = open(SERVER + "/files/src/server/scripts/DC/AddonExtension/dc_addon_namespace.h", encoding="utf-8").read()
    ops = re.search(r"        namespace WorldQuests\n        \{.*?\n        \}\n", head, re.S).group(0)
    module = re.search(r'constexpr char const\* WORLD_QUESTS\s*=\s*"WQST";', head).group(0)
    jsons = head[head.index("    class JsonValue\n"):head.index("\n    };\n", head.index("    class JsonParser\n")) + 8]
    open(OUT + "/include/json.inc", "w", encoding="utf-8", newline="\n").write("namespace Module { %s }\nnamespace Opcode {\n%s}\n%s" % (module, ops, jsons))
    names = set()
    for f in ("BrokenIsles/WorldQuests/WorldQuests.h", "BrokenIsles/WorldQuests/world_quests_broken_isles_dc.cpp", "AddonExtension/dc_addon_world_quests.cpp"):
        names |= set(re.findall(r'#include "(\w+\.h)"', open(SERVER + "/" + f, encoding="utf-8").read())) - {"WorldQuests.h"}
    for n in names:
        open(OUT + "/include/" + n, "w", encoding="utf-8", newline="\n").write('#pragma once\n#include "%s/q_unit_core.h"\n' % A.HERE.replace("\\", "/"))
    r = subprocess.run([U.GXX, "-std=gnu++20", "-O0", "-w", "-static", "-I", OUT + "/include", "-I", SERVER, "-I", A.HERE, "-o", OUT + "/a_window.exe", A.HERE + "/a_window.cpp"],
                       capture_output=True, text=True, stdin=subprocess.DEVNULL, errors="replace")
    if r.returncode:
        raise SystemExit("WINDOW: does not build\n" + "\n".join(x for x in r.stderr.splitlines() if "error" in x)[:3000])
    r = subprocess.run([OUT + "/a_window.exe"], capture_output=True, stdin=subprocess.DEVNULL, timeout=120)
    if r.returncode:
        raise SystemExit("WINDOW: the server part ended with %d" % r.returncode)
    open(OUT + "/messages.tsv", "wb").write(r.stdout.replace(b"\r\n", b"\n"))


def main():
    folder = sys.argv[1] if len(sys.argv) > 1 else CLIENT
    R, made_up = four_zones(C.staged())
    server(R)
    r = subprocess.run([LUA, A.HERE + "/a_window.lua", folder, PROTOCOL, OUT + "/messages.tsv"], capture_output=True, text=True, encoding="utf-8", stdin=subprocess.DEVNULL, timeout=120)
    if r.returncode:
        print("WINDOW: the addon stops: " + r.stderr[-1500:])
        return 1
    held = [x.split("\t") for x in r.stdout.rstrip("\n").split("\n")]
    sent = [x.split("\t", 3) for x in open(OUT + "/messages.tsv", encoding="utf-8").read().rstrip("\n").split("\n")]
    bad, cases, unread, absent, biggest = [], collections.Counter(), collections.Counter(), collections.Counter(), 0

    def say(*a):
        bad.append(" ".join(map(str, a)))

    quests, kind = {q["ID"]: q for q in R["quest_template"]}, {r["quest"]: r["kind"] for r in R["dc_world_quest"]}
    wrapper = {A.AREA[A.ORDER[k]]: q for q, n in kind.items() if n == 6 for k in range(4) if quests[q]["QuestSortID"] == A.AREA[A.ORDER[k]]}
    first, step, length = min(U.clock(e["start_time"]) for e in R["game_event"]), U.B.DISTANCE * 60, U.B.LENGTH * 60
    if len(held) != len(sent) or len(wrapper) != 4:
        say("lines", len(held), len(sent), wrapper)
    for h, s in zip(held, sent):
        scene, now, op, data = s[0], int(s[1]), int(s[2]), json.loads(s[3])
        biggest = max(biggest, len(s[3].encode()))
        if "as" not in data:
            if scene.startswith("no assaults") and len(h) > 6:
                say(scene, "the window shows an assault")
            cases["no `as`" if scene.startswith("no assaults") else "message without `as`"] += 1
            if op == 0x10 and data["done"] == 1 and not scene.startswith("no assaults"):
                say(scene, "the last page has no `as`")
            continue
        got = dict(zip(("phase", "a", "s", "nz", "ns", "q", "t", "have", "need", "st", "g", "ch", "zone", "next", "board"), h[6:]))
        # what must be there: from the rows and the clock alone
        n, into = divmod(now - first, step)
        running = into < length
        area, following = A.AREA[A.ORDER[n % 4]], A.AREA[A.ORDER[(n + 1) % 4]]
        want = dict(a=str(area if running else 0), s=str(length - into if running else 0), nz=str(following), ns=str(step - into), phase="running" if running else "next")
        if running:
            q = quests[wrapper[area]]
            state = scene[2:].replace(" again", "")
            st, have = {"open": (0, 0), "first foothold": (1, 1), "second foothold": (1, 2), "running": (1, 2), "finished": (2, 4), "assault quest": (3, 4), "done": (3, 4),
                        "battle": (3, 4), "ending": (3, 4)}.get(state, (None, None))
            want.update(q=str(q["ID"]), t=q["LogTitle"], need=str(q["RequiredNpcOrGoCount1"]), g=str(q["RewardMoney"]), zone=A.NICE[A.ORDER[n % 4]], board="true",
                        ch=" ".join("%dx%d" % (q["RewardChoiceItemID%d" % i], q["RewardChoiceItemQuantity%d" % i]) for i in range(1, 7) if q["RewardChoiceItemID%d" % i]))
            if st is not None:
                want.update(st=str(st), have=str(have))
        else:
            want.update(q="0", have="0", st="0", g="0", ch="", board="false")
        want["next"] = "Next: %s in %s" % (A.NICE[A.ORDER[(n + 1) % 4]], next(t for t in ("%d Hours" % ((step - into) // 3600), "%d Minutes" % ((step - into) // 60)) if t[0] != "0"))
        for k, v in want.items():
            if got.get(k) != v:
                say(scene, "field", k, "window", got.get(k), "expected", v)
        fields, asked = set(h[3].split(",")), set(h[4].split(","))
        unread.update(fields - asked)
        absent.update(asked - fields if running else asked & {"a", "s", "nx"} - fields)
        if running and fields != set(FIELDS) or not running and fields != {"a", "s", "nx"}:
            say(scene, "fields sent:", sorted(fields))
        cases["ending" if running and length - into < 60 else "running" if running else "only `nx`"] += 1
        if op == 0x10 and data["done"] == 1 and running and "again" not in scene:
            kinds, titles, named = h[5].split(" ")
            total = sum(map(int, kinds.split("/")))
            if kinds != "5/4/%d" % (state in ("done", "ending")) or int(titles) != total or int(named) != total:
                say(scene, "assault quests in the window", h[5])
    print("messages %d, biggest %d bytes; seen: %s" % (len(sent), biggest, dict(cases)))
    print("fields the server sends and Data.lua never reads: %s; read and not sent: %s" % (dict(unread) or "none", dict(absent) or "none"))
    for z in range(4):
        a, b = (next(h for h in held if h[0] == "%d %s" % (z, name) and h[3]) for name in ("running", "between"))
        print("  %s: %s, %s s, %s, %s of %s, state %s, %s copper, %s items; then: %s, %s" % (
            a[6], a[18], a[8], a[12], a[13], a[14], a[15], a[16], len(a[17].split()), b[6], b[19]))
    print("\n".join("  FAULT " + b for b in bad[:30]))
    print("WINDOW: %s%s" % ("ok" if not bad else "%d differences" % len(bad), ", %d zones made up" % made_up if made_up else ""))
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
