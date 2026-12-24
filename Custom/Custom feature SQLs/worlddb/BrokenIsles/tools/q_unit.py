#!/usr/bin/env python3
"""World quests: the two staged server scripts run in one small program on this PC, against the real rows of the stage. No server, no database.

    .venv/Scripts/python.exe -B -X utf8 q_unit.py </dev/null

q_unit_core.h stands in for the core (players, quests, events, conditions), q_unit.cpp holds the tests. The Legion Assault at the end is made up:
its real rows come from the assault stage. Built with the gcc of q_code.py.
What it cannot show: the core's own quest code, phases, the client. Exit 1 with a fault.
"""
import json
import os
import re
import shutil
import subprocess
import sys

import q_common as Q
import q_check as C

CPP, OUT = Q.STAGE + "/cpp", Q.WORK + "/unit"
GXX = "C:/Strawberry/c/bin/g++.exe"


def text(s):
    return json.dumps(s, ensure_ascii=False)


def rows(R):
    """the staged rows as calls of the test's own loaders"""
    out = []
    addon = {r["ID"]: r for r in R["quest_template_addon"]}
    for q in R["quest_template"]:
        out.append("AddQuest(%d, %du, %d, %d, %d, %d, %d, %s);" % (q["ID"], q["Flags"], addon[q["ID"]]["SpecialFlags"], q["MinLevel"], q["QuestSortID"], q["RewardMoney"], addon[q["ID"]]["ExclusiveGroup"], text(q["LogTitle"])))
        out += ["AddGoal(%d, %d, %d, %d, %s);" % (q["ID"], k - 1, q["RequiredNpcOrGo%d" % k], q["RequiredNpcOrGoCount%d" % k], text(q["ObjectiveText%d" % k]))
                for k in range(1, 5) if q["RequiredNpcOrGo%d" % k]]
        out += ["AddChoice(%d, %d, %d, %d);" % (q["ID"], k - 1, q["RewardChoiceItemID%d" % k], q["RewardChoiceItemQuantity%d" % k]) for k in range(1, 7) if q["RewardChoiceItemID%d" % k]]
        out += ["AddReputation(%d, %d, %d, %d);" % (q["ID"], k - 1, q["RewardFactionID%d" % k], q["RewardFactionValue%d" % k]) for k in range(1, 6) if q["RewardFactionID%d" % k]]
    out += ["AddCondition(%d, %d, %d, %d);" % (r["SourceEntry"], r["ElseGroup"], r["ConditionValue1"], r["NegativeCondition"]) for r in R["conditions"] if r["SourceTypeOrReferenceId"] == 19]
    out += ["AddField({ %s });" % ", ".join("{ %r }" % float(r[k]) for k in ("quest", "kind", "map", "x", "y", "z", "radius", "players")) for r in R["dc_world_quest"]]
    out += ["AddCreature(%d, %s);" % (t["entry"], text(t["name"])) for t in R["creature_template"]]
    return out


def main():
    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(OUT + "/include")
    head = open(CPP + "/files/src/server/scripts/DC/AddonExtension/dc_addon_namespace.h", encoding="utf-8").read()
    ops = re.search(r"        namespace WorldQuests\n        \{.*?\n        \}\n", head, re.S).group(0)
    module = re.search(r'constexpr char const\* WORLD_QUESTS\s*=\s*"WQST";', head).group(0)
    jsons = head[head.index("    class JsonValue\n"):head.index("\n    };\n", head.index("    class JsonParser\n")) + 8]
    with open(OUT + "/include/json.inc", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("namespace Module { %s }\nnamespace Opcode {\n%s}\n%s" % (module, ops, jsons))
    with open(OUT + "/include/rows.inc", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(rows(C.staged())) + "\n")
    names = set()
    for f in ("BrokenIsles/WorldQuests/WorldQuests.h", "BrokenIsles/WorldQuests/world_quests_broken_isles_dc.cpp", "AddonExtension/dc_addon_world_quests.cpp"):
        names |= set(re.findall(r'#include "(\w+\.h)"', open(CPP + "/" + f, encoding="utf-8").read())) - {"WorldQuests.h"}
    for n in names:
        with open(OUT + "/include/" + n, "w", encoding="utf-8", newline="\n") as fh:
            fh.write('#pragma once\n#include "%s/q_unit_core.h"\n' % Q.HERE.replace("\\", "/"))
    exe = OUT + "/q_unit.exe"
    r = subprocess.run([GXX, "-std=gnu++20", "-O0", "-g", "-Wall", "-Wextra", "-Wno-unused-parameter", "-D_GLIBCXX_ASSERTIONS", "-static", "-I", OUT + "/include", "-I", CPP,
                        "-o", exe, Q.HERE.replace("\\", "/") + "/q_unit.cpp"], capture_output=True, text=True, stdin=subprocess.DEVNULL, errors="replace")
    said = [x for x in r.stderr.splitlines() if " error: " in x or " warning: " in x]
    if r.returncode or said:
        print("\n".join(said[:40]) or r.stderr[-3000:])
        sys.exit("UNIT: does not build")
    r = subprocess.run([exe], capture_output=True, text=True, stdin=subprocess.DEVNULL, errors="replace", timeout=120)
    print(r.stdout.rstrip() + r.stderr[-2000:])
    print("UNIT: %s" % ("ok" if not r.returncode else "FAILED (%d)" % r.returncode))
    sys.exit(1 if r.returncode else 0)


if __name__ == "__main__":
    main()
