#!/usr/bin/env python3
"""World quests: the staged C++ through the local MSVC (cl /Zs) and gcc (-fsyntax-only, as d_gcc.py), and the style rules. Builds nothing.

    .venv/Scripts/python.exe -B -X utf8 q_code.py </dev/null

The staged files are laid out as in the source tree (<work>/code) and checked there: scripts with the settings of
build/src/server/scripts, the bot file with those of build/modules, the patches against the tree as it is now. Pandaria's coresyntax.py
asks the same gcc question on the build host; that is the live server, so it runs with the release. Exit 1 with a fault.
"""
import collections
import glob
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

import q_common as Q

REPO = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), *[".."] * 5)).replace("\\", "/")
CPP = Q.STAGE + "/cpp"
TREE = Q.WORK + "/code"                                   # the staged files as they will lie in the source tree
DC = "src/server/scripts/DC/"
RPG = "modules/mod-playerbots/src/Ai/World/Rpg/"
CORE = "src/server/game/Entities/Player/"
SCRIPTS, MODULES = "build/src/server/scripts/scripts.vcxproj", "build/modules/modules.vcxproj"
NEW = {"BrokenIsles/WorldQuests/*": DC + "BrokenIsles/WorldQuests", "AddonExtension/*": DC + "AddonExtension"}      # ours alone
SHARED = {"files/" + DC + "AddonExtension/*": DC + "AddonExtension", "playerbots/files/" + RPG + "*": RPG, "files/" + CORE + "*": CORE}  # full copies with our change
LOW = getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0)


def environment():
    bat = [b for root in ("C:/Program Files", "C:/Program Files (x86)") for b in glob.glob(root + "/Microsoft Visual Studio/2022/*/VC/Auxiliary/Build/vcvars64.bat")][0]
    out = subprocess.run('cmd /s /c ""%s" >nul && set"' % bat, capture_output=True, text=True, stdin=subprocess.DEVNULL).stdout
    return dict(x.split("=", 1) for x in out.splitlines() if "=" in x)


def options(project):
    x = open(REPO + "/" + project, encoding="utf-8-sig").read()
    g = re.search(r"<ItemDefinitionGroup Condition=\"[^\"]*RelWithDebInfo\|x64[^\"]*\">(.*?)</ItemDefinitionGroup>", x, re.S).group(1)
    part = lambda n: re.search(r"<%s>(.*?)</" % n, g, re.S).group(1)  # noqa: E731
    return [o for o in part("AdditionalOptions").split() if not o.startswith(("%", "/utf-8", "/MP"))] + \
        ["/D" + p.replace('\\"', '"') for p in part("PreprocessorDefinitions").split(";") if p and p[0] != "%"] + \
        ["/I" + p for p in part("AdditionalIncludeDirectories").split(";") if p and p[0] != "%"]


def gcc(project, more, f, first=()):
    x = open(REPO + "/" + project, encoding="utf-8-sig").read()
    folders = re.findall(r'/external:I\s+"([^"]+)"', x)
    opts = [o for o in options(project) if o.startswith(("/D", "/I"))]
    cmd = ["C:/Strawberry/c/bin/g++.exe", "-std=gnu++20", "-fsyntax-only", "-Wall", "-Wextra", "-Wno-unused-parameter"]
    for o in opts:
        cmd += ["-D" + o[2:]] if o[1] == "D" else ["-isystem", o[2:]]
    for m in folders + more:
        cmd += ["-isystem", m]
    cmd += [x for h in first for x in ("-include", h)]
    r = subprocess.run(cmd + [f], capture_output=True, text=True, stdin=subprocess.DEVNULL, errors="replace", creationflags=LOW)
    return r.returncode, [x for x in r.stderr.splitlines() if " error: " in x or " warning: " in x]


def tree():
    """-> the files of ours, the shared ones"""
    shutil.rmtree(TREE, ignore_errors=True)
    out = []
    os.makedirs(TREE + "/" + DC + "AddonExtension")
    for f in glob.glob(REPO + "/" + DC + "AddonExtension/*.h"):  # they include each other from their own folder
        shutil.copy(f, TREE + "/" + DC + "AddonExtension")
    for part in (NEW, SHARED):
        out.append([])
        for pattern, folder in part.items():
            for f in sorted(glob.glob(CPP + "/" + pattern)):
                os.makedirs(TREE + "/" + folder, exist_ok=True)
                out[-1].append(folder.rstrip("/") + "/" + os.path.basename(f))
                shutil.copy(f, TREE + "/" + out[-1][-1])
    return out


def compile_one(args):
    """errors anywhere, warnings only in the files that are ours; the shared scripts lean on the precompiled header, ours must not"""
    cl, env, rel, ours = args
    pch = [REPO + "/src/server/scripts/ScriptPCH.h"] if rel not in ours and rel.startswith((DC, CORE)) else []
    names = {os.path.basename(x) for x in ours}
    mine = lambda x: re.split(r"[(:]\d", x.replace("\\", "/"))[0].rsplit("/", 1)[-1] in names and "/code/" in x.replace("\\", "/")  # noqa: E731
    f, project, more = TREE + "/" + rel, MODULES if rel.startswith("modules") else SCRIPTS, [REPO + "/" + os.path.dirname(rel)]
    r = subprocess.run([cl, "/nologo", "/Zs", "/EHsc", "/std:c++20", "/W3", "/utf-8", "/MD"] + options(project) + ["/I" + m for m in more] + ["/FI" + h for h in pch] + [f],
                       capture_output=True, text=True, env=env, stdin=subprocess.DEVNULL, cwd=Q.WORK, errors="replace", creationflags=LOW)
    said = [x for x in (r.stdout + r.stderr).splitlines() if re.search(r": (fatal )?error", x) or ": warning" in x and mine(x)]
    code, more_said = gcc(project, more, f, pch)
    more_said = [x for x in more_said if " error: " in x or mine(x)]
    return rel, r.returncode, said, code, more_said


def patches():
    """every patch still fits the source tree, gives the full copy in the stage, and its new lines keep the style"""
    bad = 0
    for p in sorted(glob.glob(CPP + "/patches/*.patch") + glob.glob(CPP + "/playerbots/patches/*.patch")):
        x = open(p, encoding="utf-8", newline="").read()
        r = subprocess.run(["git", "-C", REPO + ("/modules/mod-playerbots" if "playerbots" in p else ""), "apply", "--check"] + (
            ["-p3"] if "playerbots" in p else []) + [p], capture_output=True, text=True, stdin=subprocess.DEVNULL)
        long = [y for y in x.split("\n") if y[:1] == "+" and y[:3] != "+++" and (len(y) > 121 or "\t" in y or "\r" in y or y != y.rstrip())]
        rel = re.search(r"^\+\+\+ b/(.+?)\s*$", x, re.M).group(1)
        full = next((q for q in (CPP + "/files/" + rel, CPP + "/playerbots/files/" + rel) if os.path.exists(q)), None)
        old, new = open(REPO + "/" + rel, encoding="utf-8").read().split("\n"), full and open(full, encoding="utf-8").read().split("\n")
        added = sorted(y[1:] for y in x.split("\n") if y[:1] == "+" and y[:3] != "+++")
        lost, came = collections.Counter(old) - collections.Counter(new or []), collections.Counter(new or []) - collections.Counter(old)
        same = bool(full) and not (came - collections.Counter(added)) and sum(lost.values()) <= sum(y[:1] == "-" and y[:3] != "---" for y in x.split("\n"))
        ok = not r.returncode and not long and same
        print("patch %s: %s" % (os.path.basename(p), "fits" if ok else "FAILED %s %s %s" % (r.stderr.strip()[:300], long[:3], "" if same else "the full copy differs")))
        bad += not ok
    return bad


def main():
    env, (ours, shared) = environment(), tree()
    bad = patches()
    cl = next(os.path.join(d, "cl.exe") for k, v in env.items() if k.upper() == "PATH" for d in v.split(";") if os.path.exists(os.path.join(d, "cl.exe")))
    units = [f for f in ours + shared if f.endswith(".cpp")]
    with ThreadPoolExecutor(4) as pool:
        for rel, code, said, code2, said2 in pool.map(compile_one, [(cl, env, f, ours) for f in units]):
            print("%s: MSVC exit %d, %d messages; gcc exit %d, %d messages" % (os.path.basename(rel), code, len(said), code2, len(said2)))
            print("\n".join("    " + x[:300] for x in (said + said2)[:20]), end="\n" if said or said2 else "")
            bad += bool(code or said or code2 or said2)
    for f in ours:
        for n, x in enumerate(open(TREE + "/" + f, encoding="utf-8", newline="").read().split("\n"), 1):
            if len(x) > 120 or "\t" in x or "\r" in x or x != x.rstrip():
                print("    style, %s line %d: %s" % (os.path.basename(f), n, x[:100]))
                bad += 1
    for name in ("codestyle-cpp.py", "codestyle-dc-sql.py"):    # the repository's own two linters
        r = subprocess.run([sys.executable, "-B", "-X", "utf8", "%s/apps/codestyle/%s" % (REPO, name)], cwd=TREE, stdin=subprocess.DEVNULL,
                           capture_output=True, text=True, encoding="utf-8", errors="replace")
        print("%s: %s" % (name, "ok" if not r.returncode else "FAILED\n" + r.stdout[-1500:]))
        bad += r.returncode != 0
    print("CODE: %s" % ("ok, %d files compiled, %d of ours" % (len(units), len(ours)) if not bad and len(units) >= 7 else "FAILED"))
    sys.exit(1 if bad or len(units) < 7 else 0)


if __name__ == "__main__":
    main()
