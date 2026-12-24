#!/usr/bin/env python3
"""Models of a converted map that lost a picture (glow, second layer) in the conversion: find them and convert them again. STAGE ONLY.

    python p1_model_pictures.py scan  [<terrain folder>]     compare every model of <folder>/client with retail's own skin 00
    python p1_model_pictures.py fix   [<terrain folder>]     convert the models concerned again and put them into <folder>/client
    default folder: K:/tmp/legion_step1/terrain; a five-man: K:/tmp/legion_step3/dungeons/<name>/terrain

Why: downport-map.js runs wxl-skinfix over every model. That writes the batches in the old scheme (flag 0x8 and a list of operations);
for a retail effect it has no entry for (0xe, 0x1c, 0x4006, 0x800a ...) it writes effect 0 with ONE picture. The baker's own output
("staged", version 0x40000108) keeps retail's batches, the 64-bit client draws them (M2RetailEffects.cpp, up to three pictures), and
the old client's DLL finishes them when it loads the model, as with every creature model since patch-G. So only the models that lose
something are taken from the baker without wxl-skinfix; the others stay as they are.

Measure: a batch counts when ours has fewer pictures than min(retail, 3). Retail's files: <folder>/bake/work_* (the unpacked source of
the bake). fix writes <folder>/pictures/baked first, checks it (nothing lost, same vertices, triangles and textures as before), and
then replaces .m2 and .skin in <folder>/client file by file (the tree is made of hard links: a file is replaced, never written into).
"""
import collections
import glob
import json
import os
import re
import shutil
import struct
import subprocess
import sys

BAKER = "K:/Dark-Chaos/dc-wotlkextensions/build/downport/Release/wxl-baker.exe"
LISTFILE = "K:/Dark-Chaos/wow.export-main/tools/.casc-cache/community-listfile.csv"
DESEAM = "K:/Dark-Chaos/wow.export-main/tools/m2-anim-deseam.js"
BOUNDS = "K:/Dark-Chaos/retroport_tools/dc_m2_sequence_bounds_repair.py"
LOW = getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0)


def load(p):
    with open(p, "rb") as fh:
        return fh.read()


def batches(p):
    k = load(p)
    assert k[:4] == b"SKIN", p
    n, o = struct.unpack_from("<2I", k, 0x24)
    return [struct.unpack_from("<BbHHHhHHHHHHH", k, o + 24 * i) for i in range(n)]


def facts(p):
    """vertices, bones, triangles of skin 00 and the texture names: what a new conversion must not change"""
    d, k = load(p), load(p[:-3] + "00.skin")
    assert d[:4] == b"MD20", p
    nt, ot = struct.unpack_from("<2I", d, 0x50)
    tex = []
    for i in range(nt):
        kind, _f, n, o = struct.unpack_from("<4I", d, ot + 16 * i)
        tex.append((kind, d[o:o + n].split(b"\0")[0].lower().replace(b"/", b"\\") if n else b""))
    return struct.unpack_from("<I", d, 0x3C)[0], struct.unpack_from("<I", d, 0x2C)[0], struct.unpack_from("<I", k, 12)[0], tuple(tex)


def sources(folder):
    """model path -> retail's file in the first work folder that has the model and its skin 00"""
    out = {}
    for s in sorted(glob.glob(folder + "/bake/work_*")) or sorted(glob.glob(folder + "/bake/work")):
        for dp, _dn, fn in os.walk(s):
            for f in fn:
                if f.lower().endswith(".m2") and os.path.exists(os.path.join(dp, f[:-3] + "00.skin")):
                    p = os.path.join(dp, f).replace("\\", "/")
                    out.setdefault(p[len(s) + 1:].lower(), (s.replace("\\", "/"), p[len(s.replace("\\", "/")) + 1:]))
    return out


def scan(folder, tree):
    src = sources(folder)
    lost, n, none, other, effects = {}, 0, [], [], collections.Counter()
    for dp, _dn, fn in os.walk(tree):
        for f in fn:
            if not f.lower().endswith(".m2"):
                continue
            p = os.path.join(dp, f).replace("\\", "/")
            r = p[len(tree) + 1:].lower()
            if r not in src or not os.path.exists(p[:-3] + "00.skin"):
                none.append(r)
                continue
            s, name = src[r]
            a, b = batches("%s/%s00.skin" % (s, name[:-3])), batches(p[:-3] + "00.skin")
            n += 1
            # the old scheme draws a batch in two passes at times (more batches than retail): then compare the sum per surface
            if len(a) == len(b):
                k = [(hex(x[2]), x[8], y[8]) for x, y in zip(a, b) if y[8] < min(x[8], 3)]
            else:
                other.append(r)
                have, want = collections.Counter(), collections.Counter()
                for x in a:
                    want[x[3]] += min(x[8], 3)
                for y in b:
                    have[y[3]] += y[8]
                k = [("surface %d" % q, c, have[q]) for q, c in want.items() if have[q] < c]
            if k:
                lost[r] = k
                effects.update({q[0] for q in k if q[0].startswith("0x")})
    print("%s: %d models compared, %d without retail's file, %d with another number of batches; lost a picture: %d models" % (tree, n, len(none), len(other), len(lost)))
    return lost, src, effects


def fix(folder):
    tree, work = folder + "/client", folder + "/pictures"
    lost, src, _e = scan(folder, tree)
    if not lost:
        return
    if os.path.isdir(work):
        shutil.rmtree(work)
    out = work + "/baked"
    os.makedirs(out)
    by = collections.defaultdict(list)
    for r in lost:
        by[src[r][0]].append(src[r][1])
    for i, (s, names) in enumerate(sorted(by.items())):
        lst = "%s/list_%d.txt" % (work, i)
        with open(lst, "w", encoding="utf-8", newline="\n") as fh:
            fh.write("\n".join(names) + "\n")
        r = subprocess.run([BAKER, "--in", s, "--out", out, "--no-update", "--listfile", LISTFILE, "--list", lst], stdin=subprocess.DEVNULL,
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT, creationflags=LOW)
        with open("%s/bake_%d.log" % (work, i), "wb") as fh:
            fh.write(r.stdout)
        for n in names:                                  # skins the baker does not write are retail's own, as in the looks' bake
            for q in glob.glob(glob.escape("%s/%s" % (s, n[:-3])) + "0?.skin"):
                t = out + q.replace("\\", "/")[len(s):]
                if not os.path.exists(t):
                    os.makedirs(os.path.dirname(t), exist_ok=True)
                    shutil.copyfile(q, t)
    for cmd in (["node", DESEAM, out, "--full-bone"], [sys.executable, "-B", BOUNDS, "--tree", out, "--apply"]):
        r = subprocess.run(cmd, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, creationflags=LOW)
        print("  %s: exit %d, %s" % (os.path.basename(cmd[1] if cmd[0] == "node" else cmd[2]), r.returncode, r.stdout.decode("utf-8", "replace").strip().splitlines()[-1:]))
    bad, done = {}, []
    index = {os.path.relpath(os.path.join(dp, f), out).replace("\\", "/").lower(): os.path.join(dp, f).replace("\\", "/")
             for dp, _dn, fn in os.walk(out) for f in fn}
    here = {os.path.relpath(os.path.join(dp, f), tree).replace("\\", "/").lower(): os.path.join(dp, f).replace("\\", "/")
            for dp, _dn, fn in os.walk(tree) for f in fn if f.lower().endswith((".m2", ".skin"))}
    for r in sorted(lost):
        s, name = src[r]
        if r not in index or r[:-3] + "00.skin" not in index:
            bad[r] = "the baker wrote no model"
            continue
        a, b = batches("%s/%s00.skin" % (s, name[:-3])), batches(index[r[:-3] + "00.skin"])
        if len(a) != len(b) or any(y[8] < min(x[8], 3) for x, y in zip(a, b)):
            bad[r] = "still fewer pictures"
        elif facts(index[r]) != facts(here[r]):
            bad[r] = "other vertices, bones, triangles or textures than before: %s / %s" % (facts(here[r])[:3], facts(index[r])[:3])
        else:
            done.append(r)
    for r in done:
        for q in [r] + ["%s0%d.skin" % (r[:-3], i) for i in range(4)]:
            if q in index:
                t = here.get(q) or here[r][:-3] + q[len(r) - 3:]
                shutil.copyfile(index[q], t + ".new")
                os.replace(t + ".new", t)
            elif q in here:                              # a skin of the old conversion that the new one does not have
                bad[q] = "skin only in the old conversion, left in place"
    print("  converted again and put in: %d models; not: %d" % (len(done), len(lost) - len(done)))
    for r, why in list(bad.items())[:20]:
        print("    ", r, why)
    with open(work + "/fixed.json", "w", encoding="utf-8") as fh:
        json.dump({"fixed": done, "not": bad, "lost": lost}, fh, indent=1)
    scan(folder, tree)


if __name__ == "__main__":
    what = sys.argv[1] if len(sys.argv) > 1 else "scan"
    where = re.sub(r"/+$", "", (sys.argv[2] if len(sys.argv) > 2 else "K:/tmp/legion_step1/terrain").replace("\\", "/"))
    if what == "fix":
        fix(where)
    else:
        found, _s, eff = scan(where, where + "/client")
        with open(where + "/pictures_lost.json", "w", encoding="utf-8") as out:
            json.dump(found, out, indent=1)
        print("  effects:", eff.most_common(40))
