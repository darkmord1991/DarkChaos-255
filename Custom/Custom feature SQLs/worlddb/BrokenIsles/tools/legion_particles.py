#!/usr/bin/env python3
"""Broken Isles looks: the rows of wxl-particle-layers.tsv for the staged models. Writes only looks/particles.

    python legion_particles.py          after bake_looks.sh; the real table is not touched

darkclient335 draws the second and third texture of retail's multi-texture particle emitters from that table, because a
downported model keeps only the first one (white flames). The functions are the ones of darkclient335's
Tools/DarkChaosParticleLayers/make_particle_layers.py; here the baked model comes from looks/models/baked and the
retail original from looks/models/modern instead of from the client's archives.

Output: wxl-particle-layers.azsuna.tsv (same columns, no comment lines: rows to append to the real table when the models
go into the client, or run the real generator again after that), report.txt, needed_textures.txt.
"""
import importlib.util
import os
import sys

from legion_common import STAGE

LOOKS = STAGE + "/looks"
BAKED, MODERN, OUT = LOOKS + "/models/baked", LOOKS + "/models/modern", LOOKS + "/particles"
TOOL = "K:/Dark-Chaos/darkclient335/Tools/DarkChaosParticleLayers/make_particle_layers.py"
WOWEXPORT = "K:/Dark-Chaos/wow.export-main"
REAL = "K:/Dark-Chaos/DarkChaos-255-Master/Custom/Client patches needed/_native/wxl-particle-layers.tsv"

sys.dont_write_bytecode = True
_spec = importlib.util.spec_from_file_location("make_particle_layers", TOOL)
L = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(L)


def norm(p):
    return p.replace("\\", "/").lower()


def client_files():
    with open(LOOKS + "/client_inv.csv", encoding="utf-8", errors="replace") as fh:
        next(fh)
        return {norm(line.split(";")[1].strip()) for line in fh if ";" in line}


def main():
    os.makedirs(OUT, exist_ok=True)
    _by_name, by_id, _by_base, _by_helm = L.load_listfile(WOWEXPORT)
    staged = {}
    for d, _s, fs in os.walk(BAKED):
        for f in fs:
            p = os.path.join(d, f)
            staged[norm(os.path.relpath(p, BAKED))] = p
    rows, bad, notes, textures, models, emitters = [], [], [], {}, 0, 0
    for name in sorted(n for n in staged if n.endswith(".m2")):
        with open(staged[name], "rb") as fh:
            baked = L.baked_facts(fh.read())
        if not baked:
            continue
        models += 1
        n = sum(1 for e in baked["emitters"] if e[0] & L.MULTI)
        emitters += n
        src = os.path.join(MODERN, name)
        if not os.path.exists(src):
            bad.append("%s: no retail original in models/modern" % name)
            continue
        with open(src, "rb") as fh:
            retail = L.retail_facts(fh.read())
        found, why = L.match(baked, retail, by_id) if retail else (None, "retail file unreadable")
        if not found:
            bad.append("%s: %s" % (name, why))
            continue
        for r in found:
            rows.append([name.replace("/", "\\")] + r)
            for t in r[1:3]:
                kind, _flags, tex = baked["textures"][t]
                if kind == 0:
                    textures.setdefault(norm(tex), set()).add(name)
                else:
                    say = "%s emitter %d: layer texture %d is a skin slot (type %d), the client draws only its first layer" % (name, r[0], t, kind)
                    if say not in notes:
                        notes.append(say)
    have = client_files()
    missing = sorted(t for t in textures if t not in staged and t not in have)
    with open(REAL, encoding="utf-8") as fh:
        real = [x.rstrip("\n").split("\t") for x in fh if not x.startswith("#")]
    width, known = {len(r) for r in real}, {r[0] for r in real}
    twice = sorted({r[0] for r in rows} & known)
    assert not rows or width == {len(r) for r in rows}, (width, {len(r) for r in rows})
    with open(OUT + "/wxl-particle-layers.azsuna.tsv", "w", encoding="utf-8", newline="\n") as fh:
        fh.writelines("\t".join(L.number(v) for v in r) + "\n" for r in rows)
    with open(OUT + "/needed_textures.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.writelines(t + "\n" for t in missing)
    text = ["models with multi-layer emitters: %d, emitters %d" % (models, emitters),
            "rows: %d for %d models" % (len(rows), len({r[0] for r in rows})),
            "textures of the layers: %d, neither staged nor in the client: %d" % (len(textures), len(missing)),
            "models the real table already has: %s" % (twice or "none"), "notes: %d" % len(notes)] + notes + ["problems: %d" % len(bad)] + bad
    with open(OUT + "/report.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(text) + "\n")
    print("\n".join(text))
    return 1 if bad or missing else 0


if __name__ == "__main__":
    sys.exit(main())
