#!/usr/bin/env python3
"""Legion Assaults: the staged C++ through the local MSVC (cl /Zs) and gcc (-fsyntax-only), the repository's linters, the config patch. Builds nothing.

    .venv/Scripts/python.exe -B -X utf8 a_code.py </dev/null

The compilers are asked with q_code.py's own functions, on a copy laid out as in the source tree (<work>/code). Exit 1 with a fault.
"""
import glob
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

import a_common as A
import q_code as Q

FOLDER = Q.DC + "BrokenIsles/LegionAssaults"
CPP, TREE = A.STAGE + "/cpp", A.WORK + "/code"


def style(files):
    bad = 0
    for f in files:
        for n, x in enumerate(open(f, encoding="utf-8", newline="").read().split("\n"), 1):
            if len(x) > 120 or "\t" in x or "\r" in x or x != x.rstrip():
                print("    style, %s line %d: %s" % (os.path.basename(f), n, x[:100]))
                bad += 1
    return bad


def main():
    shutil.rmtree(TREE, ignore_errors=True)
    os.makedirs(TREE + "/" + FOLDER)
    for f in glob.glob(CPP + "/BrokenIsles/LegionAssaults/*"):
        shutil.copy(f, TREE + "/" + FOLDER)
    Q.TREE = TREE
    env, ours = Q.environment(), sorted(FOLDER + "/" + os.path.basename(f) for f in glob.glob(TREE + "/" + FOLDER + "/*"))
    cl = next(os.path.join(d, "cl.exe") for k, v in env.items() if k.upper() == "PATH" for d in v.split(";") if os.path.exists(os.path.join(d, "cl.exe")))
    units, bad = [f for f in ours if f.endswith(".cpp")], 0
    with ThreadPoolExecutor(2) as pool:
        for rel, code, said, code2, said2 in pool.map(Q.compile_one, [(cl, env, f, ours) for f in units]):
            print("%s: MSVC exit %d, %d messages; gcc exit %d, %d messages" % (os.path.basename(rel), code, len(said), code2, len(said2)))
            print("\n".join("    " + x[:300] for x in (said + said2)[:20]), end="\n" if said or said2 else "")
            bad += bool(code or said or code2 or said2)
    bad += style(TREE + "/" + f for f in ours)
    for name in ("codestyle-cpp.py", "codestyle-dc-sql.py"):
        r = subprocess.run([sys.executable, "-B", "-X", "utf8", "%s/apps/codestyle/%s" % (Q.REPO, name)], cwd=TREE, stdin=subprocess.DEVNULL,
                           capture_output=True, text=True, encoding="utf-8", errors="replace")
        print("%s: %s" % (name, "ok" if not r.returncode else "FAILED\n" + r.stdout[-1500:]))
        bad += r.returncode != 0
    for p in glob.glob(CPP + "/patches/*.patch"):
        r = subprocess.run(["git", "-C", Q.REPO, "apply", "--check", p], capture_output=True, text=True, stdin=subprocess.DEVNULL)
        if r.returncode:                # since 12-24 11:47 the code of all parts stands in the source tree
            r = subprocess.run(["git", "-C", Q.REPO, "apply", "--check", "-R", p], capture_output=True, text=True, stdin=subprocess.DEVNULL)
            r.stderr = "" if not r.returncode else r.stderr
        print("patch %s: %s" % (os.path.basename(p), "fits, or is in already" if not r.returncode else "FAILED " + r.stderr.strip()[:300]))
        bad += r.returncode != 0
    names = set(re.findall(r"RegisterCreatureAI\((\w+)\)", "".join(open(TREE + "/" + f, encoding="utf-8").read() for f in units)))
    print("CODE: %s" % ("ok, %d files, scripts %s" % (len(ours), sorted(names)) if not bad and len(units) == 2 else "FAILED"))
    return 1 if bad or len(units) != 2 else 0


if __name__ == "__main__":
    sys.exit(main())
