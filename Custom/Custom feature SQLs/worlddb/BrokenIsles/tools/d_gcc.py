#!/usr/bin/env python3
"""Broken Isles five-mans and raids: gcc's opinion of an instance's staged C++, on this PC. Writes nothing.

    .venv/Scripts/python.exe -B -X utf8 d_gcc.py 1651 [file.cpp ...] </dev/null

The build host compiles with gcc, but it runs the live server: a helper copies nothing there. d_code.py asks MSVC; this asks the
MinGW gcc of Strawberry Perl (13.2, C:/Strawberry/c/bin) with -fsyntax-only -Wall -Wextra and the include folders and defines of the
Windows build tree. The core's own headers count as system headers, so every line it prints is about the instance's files. Not
replaced: the build itself, and what gcc only finds while it optimises. About one minute for 13 files.
Exit 1 with an error.
"""
import glob
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

import d_setup as D

GCC = "C:/Strawberry/c/bin/g++.exe"
REPO = os.path.abspath(os.path.join(D.HERE, *[".."] * 5)).replace("\\", "/")
PROJ = REPO + "/build/src/server/scripts/scripts.vcxproj"
STAGE = D.stage_of(int(sys.argv[1])).replace("\\", "/")


def options():
    with open(PROJ, encoding="utf-8-sig") as fh:
        x = fh.read()
    g = re.search(r"<ItemDefinitionGroup Condition=\"[^\"]*RelWithDebInfo\|x64[^\"]*\">(.*?)</ItemDefinitionGroup>", x, re.S).group(1)

    def part(name):
        return re.search(r"<%s>(.*?)</" % name, g, re.S).group(1)
    folders = [p for p in part("AdditionalIncludeDirectories").split(";") if p and not p.startswith("%")]
    folders += re.findall(r'/external:I\s+"([^"]+)"', part("AdditionalOptions"))
    folders.append(REPO + "/src/server/scripts/DC/Pandaria/TempleOfTheJadeSerpent")   # "../../Pandaria/x.h" as in the tree (d_code.py)
    defines = [p.replace('\\"', '"') for p in part("PreprocessorDefinitions").split(";") if p and not p.startswith("%")]
    return ["-D" + d for d in defines] + sum((["-isystem", i] for i in folders), [])


def main():
    want = sys.argv[2:]
    files = [f.replace("\\", "/") for f in sorted(glob.glob(STAGE + "/cpp/**/*.cpp", recursive=True))
             if not want or os.path.basename(f) in want]
    opts, bad = options(), 0

    def run(path):
        cmd = [GCC, "-std=gnu++20", "-fsyntax-only", "-Wall", "-Wextra", "-Wno-unused-parameter"] + opts + [path]
        return path, subprocess.run(cmd, capture_output=True, text=True, errors="replace", stdin=subprocess.DEVNULL)
    with ThreadPoolExecutor(4) as pool:
        for path, p in pool.map(run, files):
            lines = [x for x in p.stderr.splitlines() if " error: " in x or " warning: " in x]
            print("%s: rc %d, %d messages" % (os.path.basename(path), p.returncode, len(lines)))
            for x in lines[:20]:
                print("    " + x.replace(STAGE, "")[:300])
            bad += p.returncode != 0
    print("GCC RESULT: %s (%d files)" % ("%d FAILED" % bad if bad else "ok", len(files)))
    return bad > 0


sys.exit(main())
