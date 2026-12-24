#!/usr/bin/env python3
"""Return to Karazhan (1651): the Legion's two command ships of Viz'aduum's fight as fixed buildings of the map. STAGE ONLY.

    .venv/Scripts/python.exe -B -X utf8 dungeons/ships_1651.py </dev/null       (after "d_map.py 1651 bake", before "client")

Legion shows them as two phased objects (265486, kind 43, picture 34994: a building). An object gives the server no floor
for its navmesh, so they stand in the terrain files instead: client, height, line of sight and navmesh know them alike.
The building comes out of the local retail client (downport-wmo.js, no network) into terrain/ships/out; its files join
terrain/bake/map; every tile a ship reaches gets a placement (MODF) and its chunks the reference (MCRF).
"""
import glob
import math
import os
import shutil
import struct
import subprocess
import sys

sys.path.insert(0, "K:/Dark-Chaos/DarkChaos-255-Master/Custom/Custom feature SQLs/worlddb/Pandaria/tools")
import adt335  # noqa: E402
import p1_jf_terrain as P  # noqa: E402

W = "K:/tmp/legion_step3/dungeons/ReturnToKarazhan/terrain"
WMO = "world/wmo/brokenisles/legion/7lg_legion_commandcenter01_horizontal.wmo"
# Legion's two objects 265486: x, y, z, facing; ids of our own (placement ids are unique per map)
SHIPS = ((3960.62, -2007.71, 671.739, 4.03272, 1651001), (3496.74, -1959.66, 784.618, 5.803, 1651002))
MID, TILE = 17066.66656, 533.33333


def walk(root):
    for dp, _dn, fn in os.walk(root):
        for f in fn:
            yield os.path.relpath(os.path.join(dp, f), root).replace("\\", "/")


def bake():
    if os.path.exists("%s/ships/out/%s" % (W, WMO)):
        return
    env = dict(os.environ, NODE_OPTIONS="--require K:/tmp/legion_step1/terrain/tools/nocdn.js")
    subprocess.run(["node", "K:/Dark-Chaos/wow.export-main/tools/downport-wmo.js", WMO, "--out", W + "/ships/out", "--work", W + "/ships/work"],
                   env=env, stdin=subprocess.DEVNULL, check=True)


def box():
    with open("%s/ships/out/%s" % (W, WMO), "rb") as fh:
        d = fh.read()
    at = d.index(b"DHOM") + 8
    return struct.unpack_from("<6f", d, at + 36)


def extents(ship):
    """the box in the world, then in the terrain file's own axes"""
    x, y, z, o, _u = ship
    b = box()
    pts = [(x + px * math.cos(o) - py * math.sin(o), y + px * math.sin(o) + py * math.cos(o)) for px in (b[0], b[3]) for py in (b[1], b[4])]
    lo = (min(p[0] for p in pts), min(p[1] for p in pts), z + b[2])
    hi = (max(p[0] for p in pts), max(p[1] for p in pts), z + b[5])
    return lo, hi


def main():
    bake()
    n = 0
    for rel in walk(W + "/ships/out"):
        dst = "%s/bake/map/%s" % (W, rel)
        if not rel.lower().endswith((".csv", ".txt", ".athb", ".bak")) and not os.path.exists(dst):
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copyfile("%s/ships/out/%s" % (W, rel), dst)
            n += 1
    print("files of the building new in the bake:", n)
    todo = {}
    for s in SHIPS:
        lo, hi = extents(s)
        print("ship %d: x %.0f..%.0f y %.0f..%.0f z %.0f..%.0f" % (s[4], lo[0], hi[0], lo[1], hi[1], lo[2], hi[2]))
        for tx in range(int((MID - hi[1]) / TILE), int((MID - lo[1]) / TILE) + 1):
            for ty in range(int((MID - hi[0]) / TILE), int((MID - lo[0]) / TILE) + 1):
                todo.setdefault((tx, ty), []).append((s, lo, hi))
    os.makedirs(W + "/ships/before", exist_ok=True)
    for (tx, ty), ships in sorted(todo.items()):
        path = glob.glob("%s/bake/map/world/maps/karazahn1/karazahn1_%d_%d.adt" % (W, tx, ty))
        if not path:
            print("  no tile", tx, ty)
            continue
        keep = "%s/ships/before/%s" % (W, os.path.basename(path[0]))
        if not os.path.exists(keep):
            shutil.copyfile(path[0], keep)
        A = adt335.read(keep)
        blob, idx = bytes(A.payload("MWMO")), bytes(A.payload("MWID"))
        names = A.wmo_names()
        low = [x.lower().replace("\\", "/") for x in names]
        if WMO in low:
            nid = low.index(WMO)
        else:
            nid = len(names)
            idx += struct.pack("<I", len(blob))
            blob += WMO.replace("/", "\\").encode() + b"\0"
        modf = bytes(A.payload("MODF"))
        refs = [P.mcrf(A, i) for i in range(256)]
        refs = [(list(a), list(b)) for a, b in refs]
        for (x, y, z, o, uid), lo, hi in ships:
            k = len(modf) // 64
            assert uid not in [struct.unpack_from("<I", modf, 64 * j + 4)[0] for j in range(k)]
            modf += struct.pack("<II3f3f6f4H", nid, uid, MID - y, z, MID - x, 0.0, (math.degrees(o) + 180.0) % 360.0, 0.0,
                                MID - hi[1], lo[2], MID - hi[0], MID - lo[1], hi[2], MID - lo[0], 0, 0, 0, 0)
            hit = 0
            for i in range(256):
                cx0, cy0 = tx * TILE + (i % 16) * TILE / 16, ty * TILE + (i // 16) * TILE / 16
                if cx0 <= MID - lo[1] and cx0 + TILE / 16 >= MID - hi[1] and cy0 <= MID - lo[0] and cy0 + TILE / 16 >= MID - hi[0]:
                    refs[i][1].append(k)
                    hit += 1
            print("  tile %d_%d: ship %d is placement %d, %d chunks" % (tx, ty, uid, k, hit))
        out = P.rebuild(A, {"MWMO": blob, "MWID": idx, "MODF": modf}, refs)
        P.check_tile(out, (tx, ty))
        os.remove(path[0])
        with open(path[0], "wb") as fh:
            fh.write(out)


if __name__ == "__main__":
    main()
