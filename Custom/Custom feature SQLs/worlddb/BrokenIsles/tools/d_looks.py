#!/usr/bin/env python3
"""Broken Isles five-mans, step 4: looks, NPC skins, sounds and spell visuals of one instance, staged. After d_zone.py (and d_map.py).

    .venv/Scripts/python.exe -B -X utf8 d_looks.py 1456 [step ...] </dev/null        no step = all of them, in this order:

  base      the client this instance is added to: today's tables + the zones + earlier instances (d_base.py); shared material copied in
  lists     which look needs what, which models, skins and spell models are missing
  models    those models from the local retail client to 3.3.5. Waits for the bake lock. Skipped when the lists have not changed
  skins     the skins of character NPCs, nightborne models of their own, hair colours
  rows      gear, table rows, sounds, spell visuals. Twice through, because looks and visuals name sounds and sounds come from them
  spells    legion_spells.py once more, so the spells carry their visuals
  check     models, visuals, sounds, particles; then all client rows of the instance (legion_client_rows.py)

The zone tools do the work (run_looks, legion_heads, legion_sounds, legion_visuals* ...), started by d_run.py --base. Logs: looks/logs/.
Made again after every change of the import: `d_looks.py <map>`; without new models that takes about a minute and a half.
In release order every instance has to be run once more before it goes live: what an earlier one brings is then left out of the later one.
"""
import csv
import glob
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor

import d_setup as D

S = D.activate(int(sys.argv[1]))
import d_base  # noqa: E402

LOOKS, LOGS = S.stage + "/looks", S.stage + "/looks/logs"
NOCDN = "K:/tmp/pandaria_step2/shadopan/tools/nocdn.js"
WE = "K:/Dark-Chaos/wow.export-main"
INSTALL = "K:/UntouchedClients/World of Warcraft 12.07"
LOCK = "K:/tmp/pandaria_step2/.bake_lock"
BASH = "C:/Program Files/Git/bin/bash.exe"
STEPS = ("base", "lists", "models", "skins", "rows", "spells", "check")
FAILED = []


def run(name, cmd, keep=r"^$", may_fail=False):
    t = time.time()
    with open("%s/%s.log" % (LOGS, name), "w", encoding="utf-8") as fh:
        code = subprocess.run(cmd, stdin=subprocess.DEVNULL, stdout=fh, stderr=subprocess.STDOUT, cwd=D.HERE,
                              env=dict(os.environ, NODE_OPTIONS="--require " + NOCDN)).returncode
    with open("%s/%s.log" % (LOGS, name), encoding="utf-8", errors="replace") as fh:
        lines = [x.rstrip() for x in fh if x.strip()]
    print("%s: exit %d, %.0f s" % (name, code, time.time() - t), flush=True)
    for x in [x for x in lines if re.search(keep, x)][:12] or lines[-2:]:
        print("    " + x[:300])
    if code:
        if not may_fail:
            print("\n".join("    " + x[:300] for x in lines[-12:]))
            sys.exit("%s failed: %s/%s.log" % (name, LOGS, name))
        FAILED.append(name)
    return code


def tool(name, *args, keep=r"^$", may_fail=False, log=None, base=True):
    return run(log or name[:-3] + "".join("_" + a.strip("-") for a in args[:1]),
               [sys.executable, "-B", "-X", "utf8", D.HERE + "/d_run.py", *["--base"] * base, str(S.map), name, *args], keep, may_fail)


def shell(name, keep=r"^$"):
    """one of the bake scripts with this instance's folder in place of the zones' """
    with open("%s/%s.sh" % (D.HERE, name), encoding="utf-8") as fh:
        text = fh.read()
    assert D.JOINT in text, name
    text = text.replace(D.JOINT, S.stage).replace('cd "$(dirname "$0")"', 'cd "%s"' % D.HERE.replace("\\", "/"))
    path = "%s/%s.sh" % (LOGS, name)
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(text)
    run(name, [BASH, path], keep)


def lines_of(path):
    if not os.path.exists(path):
        return []
    with open(path, encoding="utf-8") as fh:
        return [x.strip() for x in fh if x.strip()]


def load(path, default):
    return D._load(path, default)


def save(path, obj):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(obj, fh, indent=1, sort_keys=True)


def table(path):
    with open(path, encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


# ------------------------------------------------------------------ steps
def base():
    d_base.build(S)
    for src, dst in (("looks/db2", "looks/db2"), ("looks/heads/maps", "looks/heads/maps"), ("visuals/wago_735", "visuals/wago_735"),
                     ("sounds/dl735", "sounds/dl735")):
        if not os.path.isdir("%s/%s" % (S.stage, dst)):
            shutil.copytree("%s/%s" % (D.JOINT, src), "%s/%s" % (S.stage, dst))
    os.makedirs(LOOKS + "/custom", exist_ok=True)
    shutil.copyfile(D.JOINT + "/looks/custom/custom.json", LOOKS + "/custom/custom.json")
    own = d_base.sources(S)
    # numbers given before: sounds, model numbers, special character models
    m, ids, chars = {"CreatureSoundData": {}, "NPCSounds": {}, "SoundEntries": {}}, {}, {"race": {}, "model": {}, "hair": {}, "worn": {}}
    for s in own:
        for k, v in load(s + "/sounds/map.json", {}).items():
            m.setdefault(k, {}).update(v)
        for k, v in load(s + "/looks/chars/chars.json", {}).items():
            chars.setdefault(k, {}).update(v)
        ids.update(load(s + "/looks/model_ids.json", {}))
    ids.update(load(D.HERE + "/client_model_ids.json", {}))
    save(LOOKS + "/base/sounds_map.json", m)
    save(LOOKS + "/base/chars.json", chars)
    ids.update(load(LOOKS + "/model_ids.json", {}))
    save(LOOKS + "/model_ids.json", ids)
    if not os.path.exists(S.stage + "/sounds/map.json"):
        save(S.stage + "/sounds/map.json", m)
    os.makedirs(S.stage + "/sounds/dbc_rows", exist_ok=True)
    for t in ("SoundEntries", "CreatureSoundData", "NPCSounds", "FootstepTerrainLookup"):       # until legion_sounds.py has made them
        path = "%s/sounds/dbc_rows/%s.csv" % (S.stage, t)
        if not os.path.exists(path):
            with open("%s/%s.csv" % (d_base.CSV_DIR, t), encoding="utf-8-sig") as a, open(path, "w", encoding="utf-8", newline="\n") as b:
                b.write(a.readline().rstrip("\r\n") + "\n")
    if not os.path.exists(LOOKS + "/chars/chars.json"):
        save(LOOKS + "/chars/chars.json", chars)


def lists():
    tool("run_looks.py", "inv", str(S.zone), keep="displays|Distinct")
    tool("run_looks.py", "assets", keep="models")
    tool("legion_visuals.py", keep="models|spells", log="visuals_0")


def signature(*paths):
    h = hashlib.md5()
    for p in paths:
        h.update("\n".join(lines_of(p)).encode() + b"|")
    return h.hexdigest()


def models():
    m, v = LOOKS + "/models", S.stage + "/visuals"
    want = signature(m + "/m2list.txt", m + "/texlist.txt")
    todo = want != "".join(lines_of(m + "/done.txt")) and (lines_of(m + "/m2list.txt") or lines_of(m + "/texlist.txt"))
    lost = set(lines_of(v + "/work/not_local.txt"))
    spell = [x for x in lines_of(v + "/work/want_models.txt") if x not in lost and not os.path.exists("%s/bake/baked/%s" % (v, x))]
    if not todo and not spell:
        print("models: nothing new")
        return
    t = time.time()
    while True:
        try:
            os.mkdir(LOCK)
            break
        except FileExistsError:
            if time.time() - t < 1:
                print("models: waiting for the bake lock", flush=True)
            time.sleep(10)
    try:
        if todo:
            shell("bake_looks", keep="^baked|down,|still")
            with open(m + "/done.txt", "w") as fh:
                fh.write(want)
        if spell:
            os.makedirs(v + "/work", exist_ok=True)
            shell("legion_visuals_bake", keep="^baked|^models|still|not in")
    finally:
        os.rmdir(LOCK)


def nightborne():
    """Looks of the nightborne the zones' model has no hair set for get a model of this instance (legion_char_models.py says why)."""
    with_base = load(LOOKS + "/base/chars.json", {})
    d_base.install(S)
    import legion_char_models as CM
    every = CM.looks()
    CM.SRC, CM.BAKED = D.JOINT + "/looks/chars/src/character", D.JOINT + "/looks/chars/baked/character"
    out = with_base
    pictures, arch = set(), None
    for e, (race, sex) in every.items():
        if race == 16 and sex == 0:
            out["model"][str(e)] = "character/vrykul/male/vrykulmale_hd.m2"
        elif race == 13:
            out["model"][str(e)] = "character/naga_/%s/naga_%s_hd.m2" % (CM.SEX[sex], CM.SEX[sex])
    for sex in (0, 1):
        new = {e for e, k in every.items() if k == (27, sex) and str(e) not in out["hair"]}
        if not new:
            continue
        arch = arch or CM.H.archives()
        dressed, sets, free, wear = CM.worn(new), {}, CM.styles(sex), {}
        for e in sorted(dressed):
            sets.setdefault((tuple(dressed[e][0]), dressed[e][1]), []).append(e)
        assert len(sets) <= len(free), "nightborne: more looks than night elf hairstyles"
        name = "character/nightborne/%s/nightborne%s_%d" % (CM.SEX[sex], CM.SEX[sex], S.map)
        for (geosets, colour), who in sorted(sets.items()):
            style, shape, tint = free.pop(0)
            wear[shape] = geosets, colour
            for e in who:
                out["hair"][str(e)], out["worn"][str(e)] = [style, tint], [shape, list(geosets), colour]
                out["model"][str(e)], out["race"][str(e)] = name + ".m2", [4, sex]
        m2, skin, files, _x = CM.nightborne(sex, arch, wear)
        at = "%s/models/baked/%s" % (LOOKS, name)
        CM.write(at + ".m2", m2)
        CM.write(at + "00.skin", skin)
        n, lost = CM.animations(arch, sex, m2, at)
        pictures |= set(files)
        print("nightborne %s: %d looks in %d sets, %d animation files, missing %s" % (CM.SEX[sex], len(new), len(sets), n, lost))
    for p in sorted(pictures):
        p = p.replace("\\", "/").lower().split("/", 1)[1]
        os.makedirs(os.path.dirname("%s/models/baked/character/%s" % (LOOKS, p)), exist_ok=True)
        shutil.copyfile("%s/%s" % (CM.SRC, p), "%s/models/baked/character/%s" % (LOOKS, p))
    save(LOOKS + "/chars/chars.json", out)
    # hair colours: rows of the zones' tool, its list is shared by all stages
    import legion_npc_custom as NC
    rows = NC.hair(NC.tools())
    head = list(NC.tools().G.table("CharSections")[0])
    have = {r["ID"] for r in table(D.JOINT + "/looks/custom/CharSections.csv")}
    shutil.copyfile(D.JOINT + "/looks/custom/CharSections.csv", LOOKS + "/custom/CharSections.csv")
    with open(LOOKS + "/custom/CharSections.csv", "a", encoding="utf-8", newline="") as fh:
        wr = csv.writer(fh, lineterminator="\n", quoting=csv.QUOTE_ALL)
        new = [r for r in rows if str(r[0]) not in have]
        wr.writerows(new)
    assert len(head) == 10, head
    print("hair rows new:", len(new))


def skins():
    want = set()
    with open("%s/out/p2_looks_%d.json" % (LOOKS, S.zone), encoding="utf-8") as fh:
        for v in json.load(fh)["creature_displays"].values():
            if v["verdict"] == "character":
                want |= set(v["hd_bake"][:1]) | set(v["bake"][:1])
    want |= {p[:-4] + "_e.blp" for p in want}
    src = LOOKS + "/bakes/src"
    os.makedirs(src, exist_ok=True)
    todo = sorted(p for p in want if not os.path.exists("%s/%s" % (src, p)))
    print("NPC skins wanted %d, to fetch %d (glow pictures included, most looks have none)" % (len(want), len(todo)), flush=True)
    if todo:
        names = LOOKS + "/bakes/names.txt"
        with open(names, "w", encoding="utf-8", newline="\n") as fh:
            fh.write("\n".join(todo) + "\n")
        with open(LOGS + "/skins_fetch.log", "w", encoding="utf-8") as fh:
            subprocess.run(["node", "tools/casc-extract.js", "extract", "--install", INSTALL, "--product", "wow", "--names-file", names, "--out", src],
                           cwd=WE, stdin=subprocess.DEVNULL, stdout=fh, stderr=subprocess.STDOUT,
                           env=dict(os.environ, NODE_OPTIONS="--require " + NOCDN))
    run("nightborne", [sys.executable, "-B", "-X", "utf8", D.HERE + "/d_looks.py", str(S.map), "nightborne"], keep="nightborne|hair|picture")
    if want:
        tool("legion_heads.py", "bakes", keep="^skins|^problems")
    else:
        save(LOOKS + "/bakes/bakes.json", {"extras": {}, "problems": []})


def fill(log):
    """pictures retail's row leaves empty or names although no file is there: FILL of legion_client_release.py, as the client package puts it in"""
    import legion_client_release as R
    n = 0
    for t in ("CreatureDisplayInfo", "ItemDisplayInfo"):
        path = "%s/dbc_rows/%s.csv" % (LOOKS, t)
        if not os.path.exists(path):
            continue
        with open(path, encoding="utf-8", newline="") as fh:
            head, *old = csv.reader(fh)
        new = [R.filled(t, head, r) for r in old]
        n += sum(a != b for a, b in zip(old, new))
        if new != old:
            with open(path + ".new", "w", encoding="utf-8", newline="") as fh:
                w = csv.writer(fh, quoting=csv.QUOTE_ALL, lineterminator="\n")
                w.writerow(head)
                w.writerows(new)
            os.replace(path + ".new", path)
    seen = lines_of("%s/%s.log" % (LOGS, log))
    start = [i for i, x in enumerate(seen) if x.startswith("Problems:")]
    left = [x for x in seen[start[-1] + 1:] if x.startswith("- ")] if start else ["no line 'Problems' in " + log]
    known = {i for t, i in R.FILL if t == "CreatureDisplayInfo"}
    left = [x for x in left if not (": texture nowhere:" in x and x.split()[2].rstrip(":") in known)]
    print("    rows filled by hand: %d\n    Problems: %d" % (n, len(left)))
    for x in left:
        print("    " + x)


def rows():
    keep = "FAIL|^- used DC displays"
    tool("run_looks.py", "gear", keep="needed files")
    for k in (1, 2):
        tool("run_looks.py", "gen", "--write", keep=keep, log="gen_%d" % k)
        fill("gen_%d" % k)
        if k == 1:
            tool("legion_visuals_models.py", keep="FAIL|models|problems", may_fail=True)
        for s in ("plan", "files", "rows") if k == 1 else ():
            tool("legion_sounds.py", s, keep="problems|PROBLEM|staged", may_fail=s == "rows")
        tool("legion_visuals.py", keep="models|spells", log="visuals_%d" % k)
    m, own = load(LOOKS + "/base/sounds_map.json", {}), load(S.stage + "/sounds/map.json", {})
    for k, v in own.items():
        m.setdefault(k, {}).update(v)
    save(S.stage + "/sounds/map.json", m)


def spells():
    tool("legion_spells.py", str(S.zone), keep="spells|rows", base=False)          # as d_zone.py starts it


def check():
    if os.path.isdir(LOOKS + "/models/baked"):
        with ThreadPoolExecutor(2) as ex:
            list(ex.map(lambda t: tool(t, may_fail=True, keep="FAIL|problem|PROBLEM|faults|models|rows"), ("legion_model_check.py", "legion_particles.py")))
    tool("legion_visuals_check.py", "--spells", S.stage + "/spells/stage/csv/Spell.csv", keep="^FAIL|FAILURES", may_fail=True)
    tool("legion_client_rows.py", keep="^Errors|^- ", may_fail=True)


def main():
    os.makedirs(LOGS, exist_ok=True)
    steps = sys.argv[2:] or STEPS
    for s in steps:
        t = time.time()
        globals()[s]()
        if s != "nightborne":
            print("== %s: %.0f s" % (s, time.time() - t), flush=True)
    if FAILED:
        print("CHECK FAILED: " + ", ".join(sorted(set(FAILED))))
        sys.exit(1)


if __name__ == "__main__":
    main()
