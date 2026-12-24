#!/usr/bin/env python3
"""Legion Assaults: the staged server scripts run in one small program on this PC, against the staged rows. No server, no database.

    .venv/Scripts/python.exe -B -X utf8 a_unit.py </dev/null

a_unit_core.h stands in for the core, a_unit.cpp holds the tests. The code that starts and stops game events is the core's own, cut from
GameEventMgr.cpp. A zone that has no files yet is made up out of Azsuna's rows. What this cannot show: fights, movement, the client. Exit 1 with a fault.
"""
import datetime
import json
import os
import re
import shutil
import subprocess
import sys

import a_build as B
import a_check as C
import a_common as A

OUT = A.WORK + "/unit"
GXX = "C:/Strawberry/c/bin/g++.exe"
REPO = os.path.abspath(os.path.join(A.HERE, *[".."] * 5)).replace("\\", "/")


def text(s):
    return json.dumps(s, ensure_ascii=False)


def summer(t):
    """the game host's clock (Europe/Berlin): is it summer time at these seconds?"""
    year = datetime.datetime.fromtimestamp(t, datetime.timezone.utc).year
    change = []
    for month in (3, 10):                                  # the last Sunday, 01:00 UTC
        d = datetime.datetime(year, month, 31, 1, tzinfo=datetime.timezone.utc)
        change.append((d - datetime.timedelta(days=(d.weekday() + 1) % 7)).timestamp())
    return change[0] <= t < change[1]


def clock(s):
    """as MySQL's UNIX_TIMESTAMP on the game host"""
    t = int(datetime.datetime.strptime(s, "%Y-%m-%d %H:%M:%S").replace(tzinfo=datetime.timezone.utc).timestamp()) - 3600
    return t - 3600 * summer(t)


def shown(t):
    return datetime.datetime.fromtimestamp(t + 3600 + 3600 * summer(t), datetime.timezone.utc).strftime("%m-%d %H:%M")


def rows(R):
    out, addon, have = [], {r["ID"]: r for r in R["quest_template_addon"]}, {r["eventEntry"] for r in R["game_event"]}
    health = {r["entry"]: max(1, round(r["HealthModifier"] * 1000)) for r in R["creature_template"]}
    middle = {r["id"]: r for r in R["creature"] if r["id"] % 2000 == 1102}
    offer = {r["SourceEntry"]: r["ConditionValue1"] for r in R["conditions"] if r["SourceTypeOrReferenceId"] == 19}

    def zone(k, src):                                      # src != k: made up
        n, q0 = 2000 * (k - src), 0 if k == src else 700000 + 100000 * k
        e = next(r for r in R["game_event"] if r["eventEntry"] == A.FIRST_EVENT + src)
        out.append("AddEvent(%d, %dLL, %dLL, %d, %d);" % (A.FIRST_EVENT + k, clock(B.STARTS[k] if k != src else e["start_time"]), clock(e["end_time"]), e["occurence"], e["length"]))
        for q in R["quest_template"]:
            if offer[q["ID"]] != A.FIRST_EVENT + src:
                continue
            i, prev = q["ID"] + q0, addon[q["ID"]]["PrevQuestID"]
            out.append("AddQuest(%d, %d, %d, %s);" % (i, q["MinLevel"], prev and prev + q0, text(q["LogTitle"])))
            for g in range(1, 5):
                goal = q["RequiredNpcOrGo%d" % g]
                if goal:
                    goal += 0 if goal < 0 else k - src if goal in range(A.ENTRY + 11, A.ENTRY + 15) else n
                    out.append("AddGoal(%d, %d, %d, %d);" % (i, g - 1, goal, q["RequiredNpcOrGoCount%d" % g]))
            out.append("AddCondition(%d, %d, false);" % (i, A.FIRST_EVENT + k))
        me = 8651102 + 2000 * src
        for r in R["creature_summon_groups"]:
            if r["summonerId"] == me:
                out.append("AddSummon(%d, %d, %d, %rf, %rf, %rf, %d, %d);" % (me + n, r["groupId"], r["entry"] + n, float(r["position_x"]), float(r["position_y"]), float(r["position_z"]), r["summonType"], r["summonTime"]))
        out.extend("AddText(%d, %d, %s);" % (r["CreatureID"] + n, r["GroupID"], text(r["Text"])) for r in R["creature_text"] if (r["CreatureID"] - A.ENTRY) // 2000 == src)
        out.append("AddBattle(%d, %rf, %rf, %rf);" % ((k,) + tuple(float(middle[me]["position_" + c]) for c in "xyz")))
        out.extend("AddHealth(%d, %d);" % (e + n, h) for e, h in health.items() if (e - A.ENTRY) // 2000 == src)

    for k in range(4):
        zone(k, k if A.FIRST_EVENT + k in have else 0)
    return out, 4 - len(have)


def events():
    """the core's own functions about when an event runs"""
    src = open(REPO + "/src/server/game/Events/GameEventMgr.cpp", encoding="utf-8").read()
    out = []
    for name in (r"bool GameEventMgr::CheckOneGameEvent\(", r"uint32 GameEventMgr::NextCheck\(", r"bool GameEventMgr::StartEvent\(", r"void GameEventMgr::StopEvent\(", r"uint32 GameEventMgr::Update\("):
        out.append(re.search(r"(?m)^%s.*?^\}\n" % name, src, re.S | re.M).group(0))
    return "\n".join(out)


def main():
    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(OUT + "/include")
    lines, made_up = rows(C.staged())
    open(OUT + "/include/rows.inc", "w", encoding="utf-8", newline="\n").write("\n".join(lines) + "\n")
    open(OUT + "/include/events.inc", "w", encoding="utf-8", newline="\n").write(events())
    names = {}
    for f in ("LegionAssaults.h", "legion_assaults_broken_isles_dc.cpp", "legion_assault_battle_dc.cpp"):
        code = open("%s/cpp/BrokenIsles/LegionAssaults/%s" % (A.STAGE, f), encoding="utf-8").read()
        names.update(dict.fromkeys(re.findall(r'#include "(\w+\.h)"', code)))
    names.pop("LegionAssaults.h", None)
    for n in names:
        open(OUT + "/include/" + n, "w", encoding="utf-8", newline="\n").write('#pragma once\n#include "%s/a_unit_core.h"\n' % A.HERE.replace("\\", "/"))
    exe = OUT + "/a_unit.exe"
    r = subprocess.run([GXX, "-std=gnu++20", "-O1", "-g", "-Wall", "-Wextra", "-Wno-unused-parameter", "-Wno-subobject-linkage", "-fno-access-control", "-D_GLIBCXX_ASSERTIONS", "-static",
                        "-I", OUT + "/include", "-I", A.HERE, "-I", A.STAGE + "/cpp", "-o", exe, A.HERE + "/a_unit.cpp"],
                       capture_output=True, text=True, stdin=subprocess.DEVNULL, errors="replace")
    said = [x for x in r.stderr.splitlines() if " error: " in x or " warning: " in x]
    if r.returncode or said:
        print("\n".join(said[:40]) or r.stderr[-3000:])
        print("UNIT: does not build")
        return 1
    r = subprocess.run([exe], capture_output=True, text=True, stdin=subprocess.DEVNULL, errors="replace", timeout=300)
    print("\n".join(r.stdout.rstrip().split("\n")[:60]) + r.stderr[-2000:])
    # the wall clock: starts in seconds never move, so they are one hour later by the clock in summer
    t = clock(B.STARTS[0])
    times = [shown(t + n * B.DISTANCE * 60) for n in (0, 4, 148, 152)]
    print("clock: Azsuna at %s, %s; around the change to summer time (2027-03-28) %s, %s" % tuple(times))
    print("UNIT: %s%s" % ("ok" if not r.returncode else "FAILED (%d)" % r.returncode, ", %d zones made up" % made_up if made_up else ""))
    return 1 if r.returncode else 0


if __name__ == "__main__":
    sys.exit(main())
