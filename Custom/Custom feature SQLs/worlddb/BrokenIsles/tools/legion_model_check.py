#!/usr/bin/env python3
"""Broken Isles looks: every known fault of converted models, checked on the staged models. Reads only.

    python legion_model_check.py [<model folder>]      default K:/tmp/legion_step1/looks/models/baked

Runs the retroport_tools checkers on every model and adds, per model:
  texture     a file named in the model that neither the client nor the staged folder has (draws green)
  white slot  a texture slot that a batch uses, without a file name and of a type 3.3.5 cannot fill (draws white)
  0x130       the array that starts there while the combiner flag 0x8 is set (freezes loops)
  skins       bone palettes and indices of every .skin (spikes), with dc_m2_skin_consistency's rules
  animations  an external .anim that is missing or shorter than the tracks that read it
  layers      particle emitters with several textures (the client needs a wxl-particle-layers.tsv row for these)
"""
import collections
import os
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

from legion_common import STAGE

RT = "K:/Dark-Chaos/retroport_tools/"
LOOKS = STAGE + "/looks"
ROOT = sys.argv[1] if len(sys.argv) > 1 else LOOKS + "/models/baked"
FILLED = {0, 1, 2, 6, 7, 8, 10, 11, 12, 13}
FILES = [("sequence bounds", ["dc_m2_sequence_bounds_repair.py", "--tree", ROOT], False),
         ("sequence lookup", ["m2_seqlookup_check.py", ROOT], False), ("arrays", ["_m2validate.py"], True),
         ("references", ["_m2_deep_audit.py"], True), ("skins", ["_m2_skin_audit.py"], True),
         ("tracks", ["_m2_track_audit.py"], True), ("null tracks", ["_m2_null_ptr_census.py"], True),
         ("particle refs", ["_m2_particle_sweep.py"], True), ("particle arrays", ["_m2_particle_inner_audit.py"], True)]


def norm(p):
    return p.replace("\\", "/").lower()


def client_files():
    with open(os.environ.get("LEGION_CLIENT_INV", LOOKS + "/client_inv.csv"), encoding="utf-8", errors="replace") as fh:
        next(fh)
        return {norm(line.split(";")[1].strip()) for line in fh if line.count(";")}


def own(path, have):
    m = open(path, "rb").read()
    out = []

    def arr(at):
        return struct.unpack_from("<II", m, at)
    if m[:4] != b"MD20" or struct.unpack_from("<I", m, 4)[0] & 0xFFFFFF != 264:
        return ["not a 264 model"], collections.Counter()
    nt, ot = arr(0x50)
    nc, oc = arr(0x80)
    used = set(struct.unpack_from("<%dH" % nc, m, oc))
    kinds = collections.Counter()
    for i in range(nt):
        kind, _flags, n, o = struct.unpack_from("<4I", m, ot + 16 * i)
        name = m[o:o + n].split(b"\0")[0].decode("latin1") if n else ""
        kinds["type %d" % kind] += 1
        if kind == 0 and name and norm(name) not in have:
            out.append("texture missing: %s%s" % (name, "" if i in used else " (no batch uses it)"))
        if not name and i in used and (kind not in FILLED or kind == 0):
            out.append("white slot %d type %d" % (i, kind))
    if struct.unpack_from("<I", m, 0x10)[0] & 8:
        for at in (0x08, 0x14, 0x1C, 0x24, 0x2C, 0x3C):
            if arr(at)[0] and 0x128 < arr(at)[1] < 0x138:
                out.append("0x130 overlap with the array at header 0x%X" % at)
    np_, op = arr(0x128)
    kinds["multi-layer emitters"] = sum(1 for i in range(np_)
                                        if struct.unpack_from("<I", m, op + 476 * i + 4)[0] & 0x10000000)
    kinds["emitters"] = np_
    return out, kinds


class Tree:
    """the staged folder in the place of dc_m2_skin_consistency's archive chain"""
    def read(self, name):
        p = os.path.join(ROOT, name)
        if not os.path.exists(p):
            return None, None
        with open(p, "rb") as fh:
            return "staged", fh.read()


def anims(path):
    """external sequences: the file has to be there and hold every bone track (first track at offset 0 is right)"""
    m = open(path, "rb").read()
    ns, os_ = struct.unpack_from("<II", m, 0x1C)
    nb, ob = struct.unpack_from("<II", m, 0x2C)
    for i in range(ns):
        aid, var, _len, _speed, flags = struct.unpack_from("<HHIfI", m, os_ + 64 * i)
        if flags & 0x60:
            continue
        f = "%s%04d-%02d.anim" % (path[:-3], aid, var)
        if not os.path.exists(f):
            yield "animation file missing: %d-%d" % (aid, var)
            continue
        data = open(f, "rb").read()
        at = 0                                  # AFM2 alone is read; what a skeleton file brings lies in another part
        while data[at:at + 4] == b"AFM2":
            at += 8 + struct.unpack_from("<I", data, at + 4)[0]
        if data[at:at + 4] in (b"AFSA", b"AFSB"):
            yield "animation file of a kind the client does not read: %d-%d" % (aid, var)
        end = 0
        for k in range(nb):
            for track, size in ((16, 12), (36, 8), (56, 12)):
                for sub, each in ((4, 4), (12, size)):
                    n, o = struct.unpack_from("<II", m, ob + 88 * k + track + sub)
                    if i < n:
                        cn, co = struct.unpack_from("<II", m, o + 8 * i)
                        end = max(end, co + cn * each if cn else 0)
        if end > len(data) - (8 if data[:4] == b"AFM2" else 0):
            yield "animation file too short: %d-%d" % (aid, var)


def tool(job):
    name, args, each = job
    models = MODELS if each else []
    text = ""
    for k in range(0, len(models), 40) if each else [0]:
        r = subprocess.run([sys.executable, "-B", "-X", "utf8", RT + args[0]] + args[1:] + models[k:k + 40],
                           stdin=subprocess.DEVNULL, capture_output=True, text=True, encoding="utf-8", errors="replace")
        text += r.stdout + ("\n[exit %d] %s" % (r.returncode, r.stderr[-600:]) if r.returncode else "")
    return name, text


MODELS = sorted(os.path.join(d, f) for d, _s, fs in os.walk(ROOT) for f in fs if f.lower().endswith(".m2"))
if __name__ == "__main__":
    sys.path.insert(0, RT)
    import dc_m2_skin_consistency as SC
    have = client_files() | {norm(os.path.relpath(os.path.join(d, f), ROOT)) for d, _s, fs in os.walk(ROOT) for f in fs}
    total, layered = collections.Counter(), []
    faults = 0
    for p in MODELS:
        bad, kinds = own(p, have)
        total.update(kinds)
        if kinds["multi-layer emitters"]:
            layered.append(norm(os.path.relpath(p, ROOT)))
        for b in bad + list(anims(p)) + SC.check_model(Tree(), os.path.relpath(p, ROOT))[1]:
            faults += 1
            print("%-70s %s" % (norm(os.path.relpath(p, ROOT)), b))
    print("%d models, own checks: %d faults; %s" % (len(MODELS), faults, dict(sorted(total.items()))))
    print("models with multi-layer emitters: %d" % len(layered))
    if ROOT.startswith(LOOKS):
        with open(LOOKS + "/models/multilayer.txt", "w", encoding="utf-8", newline="\n") as fh:
            fh.write("\n".join(layered) + "\n")
    check = LOOKS + "/models/check" + ("" if ROOT.startswith(LOOKS) else "_other")
    os.makedirs(check, exist_ok=True)
    with ThreadPoolExecutor(8) as ex:
        for name, text in ex.map(tool, FILES):
            with open("%s/%s.txt" % (check, name.replace(" ", "_")), "w", encoding="utf-8") as fh:
                fh.write(text)
            lines = [x for x in text.splitlines() if x.strip()]
            print("== %s: %d lines, last: %s" % (name, len(lines), " | ".join(lines[-2:])[:300]))
