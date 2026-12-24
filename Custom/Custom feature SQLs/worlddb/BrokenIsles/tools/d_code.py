#!/usr/bin/env python3
"""Broken Isles five-mans, step 6: the staged C++ of one instance. Compiles nothing into anything, writes only below the stage.

    .venv/Scripts/python.exe -B -X utf8 d_code.py 1456 [file.cpp ...] </dev/null

Takes <stage>/cpp (as it will stand in src/server/scripts/DC) and runs
  syntax    the local MSVC (cl /Zs) with the include folders and defines of the Windows build tree. gcc on the build host has the last word
  style     apps/codestyle/codestyle-cpp.py and codestyle-dc-sql.py on a copy below sim/code
  numbers   every SPELL_x = n has a row in Spell (ours, the zones' or this instance's); every NPC_x / GO_x = n has a template; every
            script name of the data file is registered, every registered one is bound in the staged SQL
  traps     members that keep a Player*, Creature*, Unit* or GameObject* over a tick; names Windows headers use (Yield, GetMessage ...)
  fights    bosses and FIGHTS whose staged row says that players cannot fight them (seen in the middle of a scene by the sources), and
            whether their script ever changes that
Exit 1 with an error in syntax, style or numbers. Traps are only listed: look at them.
"""
import csv
import glob
import os
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

import d_setup as D

S = D.activate(int(sys.argv[1]))
import d_base  # noqa: E402

REPO = os.path.abspath(os.path.join(D.HERE, *[".."] * 5)).replace("\\", "/")
PROJ = REPO + "/build/src/server/scripts/scripts.vcxproj"
CPP, COPY = S.stage + "/cpp", S.stage + "/sim/code"
BAD = []


def sources():
    return [f.replace("\\", "/") for f in sorted(glob.glob(CPP + "/**/*.*", recursive=True)) if f.endswith((".cpp", ".h"))]


def read(path):
    with open(path, encoding="utf-8", errors="replace") as fh:
        return fh.read()


# ------------------------------------------------------------------ syntax
def environment():
    base = next(b for b in ("C:/Program Files/Microsoft Visual Studio/2022", "C:/Program Files (x86)/Microsoft Visual Studio/2022")
                if glob.glob(b + "/*/VC/Auxiliary/Build/vcvars64.bat"))
    bat = glob.glob(base + "/*/VC/Auxiliary/Build/vcvars64.bat")[0]
    out = subprocess.run('cmd /s /c ""%s" >nul && set"' % bat, capture_output=True, text=True, stdin=subprocess.DEVNULL).stdout
    return dict(x.split("=", 1) for x in out.splitlines() if "=" in x)


def options():
    x = open(PROJ, encoding="utf-8-sig").read()
    g = re.search(r"<ItemDefinitionGroup Condition=\"[^\"]*RelWithDebInfo\|x64[^\"]*\">(.*?)</ItemDefinitionGroup>", x, re.S).group(1)

    def part(name):
        return re.search(r"<%s>(.*?)</" % name, g, re.S).group(1)
    opts = [o for o in part("AdditionalOptions").split() if not o.startswith(("%", "/utf-8", "/MP"))]
    return opts + ["/D" + p.replace('\\"', '"') for p in part("PreprocessorDefinitions").split(";") if p and p[0] != "%"] + \
        ["/I" + p for p in part("AdditionalIncludeDirectories").split(";") if p and p[0] != "%"]


def syntax(files):
    env, opts = environment(), options() + ["/I" + REPO + "/src/server/scripts/DC", "/I" + CPP]
    opts.append("/I" + REPO + "/src/server/scripts/DC/Pandaria/TempleOfTheJadeSerpent")     # from there "../../Pandaria/x.h" is found as in the tree
    cl = next(os.path.join(d, "cl.exe") for k, v in env.items() if k.upper() == "PATH" for d in v.split(";") if os.path.exists(os.path.join(d, "cl.exe")))

    def one(f):
        r = subprocess.run([cl, "/nologo", "/Zs", "/EHsc", "/std:c++20", "/W3", "/utf-8", "/MD", *opts, f], capture_output=True, text=True, env=env,
                           stdin=subprocess.DEVNULL, cwd=S.stage + "/sim", errors="replace")
        mine = os.path.normcase(os.path.abspath(CPP))
        return f, r.returncode, [x for x in (r.stdout + r.stderr).splitlines()
                                 if re.search(r": (fatal )?error", x) or ": warning" in x and os.path.normcase(x).replace("/", "\\").startswith(mine)]
    n = 0
    with ThreadPoolExecutor(6) as ex:
        for f, code, diag in ex.map(one, files):
            n += code != 0
            if diag or code:
                print("  %s: exit %d" % (f[len(CPP) + 1:], code))
                for x in diag[:15]:
                    print("      " + x.replace("\\", "/").replace(CPP + "/", "")[:260])
    print("syntax: %d files, %d with errors" % (len(files), n))
    if n:
        BAD.append("syntax")


# ------------------------------------------------------------------ style
def style():
    shutil.rmtree(COPY, ignore_errors=True)
    shutil.copytree(CPP, COPY + "/src/server/scripts/DC")
    for name in ("codestyle-cpp.py", "codestyle-dc-sql.py"):
        r = subprocess.run([sys.executable, "-B", "-X", "utf8", "%s/apps/codestyle/%s" % (REPO, name)], cwd=COPY, stdin=subprocess.DEVNULL,
                           capture_output=True, text=True, encoding="utf-8", errors="replace")
        print("%s: %s" % (name, "ok" if not r.returncode else "FAILED"))
        if r.returncode:
            BAD.append(name)
            print("\n".join("      " + x for x in r.stdout.splitlines()[-30:]))
    for f in sources():
        with open(f, "rb") as fh:
            raw = fh.read()
        text = raw.decode("utf-8", "replace")
        long = [i for i, x in enumerate(text.split("\n"), 1) if len(x) > 120]
        for what, no in (("CRLF", b"\r" in raw), ("a tab", b"\t" in raw), ("no line end at the end", not raw.endswith(b"\n")), ("lines over 120: %s" % long[:5], long)):
            if no:
                BAD.append("style")
                print("  %s: %s" % (f[len(CPP) + 1:], what))


# ------------------------------------------------------------------ numbers
def ids_in_csv(name, *more):
    out = set()
    for p in ["%s/%s.csv" % (d_base.CSV_DIR, name), *more]:
        for f in glob.glob(p):
            with open(f, encoding="utf-8-sig", newline="") as fh:
                out |= {r[0] for r in csv.reader(fh) if r}
    return out


def templates(table, want):
    """entries of a template table: staged here, staged before, live"""
    have = {str(i) for i in d_base.before_ids(table, "entry")}
    table_rows = d_base.rows_tool()
    for f in glob.glob("%s/sql/%s/*.sql" % (S.stage, S.folder)):
        if "revert" not in f and "undo" not in f:
            text = read(f)
            if "INTO `%s`" % table in text:
                have |= {str(r["entry"]) for r in table_rows(text, table)}
    left = sorted(want - have)
    if left:
        db = S.LS.PC.connect()
        have |= {str(next(iter(r.values())) if isinstance(r, dict) else r[0]) for r in S.LS.PC.in_chunks(db, "SELECT entry FROM `%s` WHERE entry IN (%%s)" % table,
                                                                                                      [int(i) for i in left])}
    return have


def numbers(files):
    text = {f: read(f) for f in files}
    names = {k: {} for k in ("SPELL", "NPC", "GO")}
    for f, t in text.items():
        for kind, name, n in re.findall(r"\b(SPELL|NPC|GO)_(\w+)\s*=\s*(\d+)", t):
            names[kind].setdefault(n, "%s_%s (%s)" % (kind, name, os.path.basename(f)))
    spells = ids_in_csv("Spell", S.stage + "/spells/stage/csv/Spell.csv", D.JOINT + "/spells/stage/csv/Spell.csv",
                        *[D.stage_of(m) + "/spells/stage/csv/Spell.csv" for m in D.before(S.map)])
    lost = {n: w for n, w in names["SPELL"].items() if n not in spells and n != "0"}
    for kind, table in (("NPC", "creature_template"), ("GO", "gameobject_template")):
        want = {n for n in names[kind] if n != "0"}
        lost.update({n: names[kind][n] for n in want - templates(table, want)} if want else {})
    whole = "\n".join(text.values())
    made = set(re.findall(r"\b(?:Register\w+|new|class|struct)\W+(\w+)", whole)) | set(re.findall(r'"([a-z]\w+)"', whole))
    # SCRIPT_NAMES: name -> creature or creatures; GO_SCRIPT_NAMES: object -> name
    bound = set(S.data.get("SCRIPT_NAMES", {})) | set(map(str, S.data.get("GO_SCRIPT_NAMES", {}).values())) | set(S.data.get("SPELL_SCRIPTS", {})) | {S.data.get("INSTANCE", {}).get("script")} - {None}
    unmade = sorted(b for b in bound if b not in made and not re.search(r"\b%s\b" % re.escape(b), whole))
    spell_scripts = set(re.findall(r"Register(?:Spell|SpellAndAura)Script(?!WithArgs)\w*\(\s*(\w+)", whole)) | \
        set(re.findall(r'ScriptWithArgs\(\s*\w+,\s*"(\w+)"', whole))          # there the name is the second word, not the class
    unbound = sorted(x for x in spell_scripts if x not in bound)
    print("numbers: %d spells, %d creatures, %d objects named; without a row %d" % (len(names["SPELL"]), len(names["NPC"]), len(names["GO"]), len(lost)))
    for n, w in sorted(lost.items(), key=lambda x: x[1]):
        print("      %s = %s" % (w, n))
    for what, xs in (("bound but in no file", unmade), ("spell scripts without a SPELL_SCRIPTS entry", unbound)):
        if xs:
            print("  %s: %s" % (what, ", ".join(xs)))
    if lost or unmade or unbound:
        BAD.append("numbers")


def traps(files):
    n = 0
    for f in files:
        for i, x in enumerate(read(f).split("\n"), 1):
            code = x.split("//")[0]
            if re.match(r"^\s{4,8}(Player|Creature|Unit|GameObject|DynamicObject|TempSummon)\s?(const)?\*\s*_?\w+( = nullptr)?;", code) or \
                    re.search(r"\b(Yield|GetMessage|SendMessage|GetObject|min|max)\(", code) and "std::" not in code or \
                    re.search(r"std::(vector|list|set|map)<[^>]*(Player|Creature|Unit|GameObject)\*>\s+_?\w+;", code) and re.match(r"^ {4,8}std", code):
                n += 1
                print("  look: %s:%d %s" % (f[len(CPP) + 1:], i, x.strip()[:140]))
    print("traps: %d lines to look at" % n)


def fights(files):
    flags = {0x2: "not attackable", 0x80: "not attackable", 0x100: "immune to players", 0x10000: "not attackable", 0x2000000: "not selectable"}
    text, n, table_rows = [read(f) for f in files], 0, d_base.rows_tool()
    want = {int(e) for e in S.data.get("BOSSES", ())} | {int(e) for e in S.data.get("FIGHTS", ())}
    for p in glob.glob("%s/sql/%s/02_templates.sql" % (S.stage, S.folder)):
        for r in table_rows(read(p), "creature_template"):
            if int(r["entry"]) in want:
                why = [w for f, w in flags.items() if int(r["unit_flags"]) & f] + ["faction 35"] * (str(r["faction"]) == "35")
                own = [x for x in text if re.search(r"^ \*   \w+\s+creature [\d, ]*\b%s\b" % r["entry"], x, re.M)]
                frees = any(re.search(r"RemoveUnitFlag|ReplaceAllUnitFlags|SetImmuneTo\w+\(|SetFaction|RestoreFaction|SetUntouchable", x) for x in own)
                if why:
                    n += 1
                    print("  look: %s %s is %s; its script %s" % (r["entry"], r["name"], ", ".join(why), "changes that somewhere" if frees else "NEVER CHANGES THAT"))
    print("fights: %d of %d bosses and FIGHTS start untouchable" % (n, len(want)))


def main():
    files = sources()
    only = [f for f in files if f.endswith(".cpp") and (len(sys.argv) < 3 or os.path.basename(f) in sys.argv[2:])]
    syntax(only)
    if len(sys.argv) < 3:
        style()
        numbers(files)
        traps(files)
        fights(files)
    print("RESULT " + ("ok" if not BAD else "FAILED: " + ", ".join(sorted(set(BAD)))))
    sys.exit(1 if BAD else 0)


if __name__ == "__main__":
    main()
