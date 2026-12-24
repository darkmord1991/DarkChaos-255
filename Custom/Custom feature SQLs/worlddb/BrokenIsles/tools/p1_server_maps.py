#!/usr/bin/env python3
"""Broken Isles terrain: server data (maps, vmaps, mmaps) of map 1220 from the staged client tree. STAGE ONLY.

    python p1_server_maps.py maps       .map files                  -> K:/tmp/legion_step1/servermaps/server/maps
    python p1_server_maps.py vmaps      collision tiles and models  -> .../server/vmaps
    python p1_server_maps.py mmaps [--threads 12] [--only 17,31 ...]   navmesh -> .../server/mmaps
    python p1_server_maps.py gentle     after-work on the navmesh: doorsteps tagged steep become plain ground, seams between the
                                        generator's pieces are joined, the ocean of buildings is water and not
                                        magma, the boxes of GENTLE (mmaps does it too)
    python p1_server_maps.py ground --set server_ground   the set "server" again with the ground that the .map lacks beside holes
    python p1_server_maps.py report     counts, sizes, new model files -> .../server_maps.json
    python p1_server_maps.py check      every staged tile has its .map, .vmtile (where it places a building or a model with
                                        collision) and .mmtile -> .../tiles_without.json
    python p1_server_maps.py adopt      server_new (see --set) takes the place of server, which is kept as server_until_<date>

--set server_new    builds and checks in that folder instead of "server", so the finished set stays whole meanwhile

Reads the staged tree (p1_client_stage.py), the test client (hard links to its archives, opened read-only) and the Windows
server's vmaps for comparison. Writes only below K:/tmp/legion_step1/servermaps. Same programs and rules as
Pandaria's p1_jf_terrain.py: an overlay archive (one-row Map.dbc, empty GameObjectDisplayInfo.dbc, tiles, buildings,
models) wins over the client's archives; the scratch client of hard links is removed afterwards.
GameObjectModels.dtree is NOT made here: it is one file for all maps and is rebuilt when the object displays are in.
"""
import argparse
import ctypes
import glob
import hashlib
import json
import os
import shutil
import struct
import subprocess
import sys
import time

MAP, FOLDER, NAME = 1220, "DCBrokenIsles", "Broken Isles"
GRID = 533.3333333
CLIENT = "K:/tmp/legion_step1/terrain/client"
W = "K:/tmp/legion_step1/servermaps"
DATA = "K:/WoWDecompDark/Data"
REPO = "K:/Dark-Chaos/DarkChaos-255-Master"
BIN = REPO + "/build/bin/RelWithDebInfo"
PY = REPO + "/.venv/Scripts/python.exe"
PACK = "K:/Dark-Chaos/wow.export-main/tools/mpq_stormlib_pack.py"
SET = "server"                                     # --set: the folder below W that is built or checked
STORM = "K:/Dark-Chaos/Release2.3.01/x64/StormLib.dll"
WIN = "K:/Dark-Chaos/Server/data"
LOCK = "K:/tmp/pandaria_step2/.bake_lock"          # one terrain bake or navmesh run at a time, over all sessions
LOW = getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0)
# Bots refuse navmesh polygons tagged steep (50-60 degrees, NAV_GROUND_STEEP) outside dungeons; NPCs and players take them. In
# these places of the floating Dalaran only a doorstep or a splinter of the mesh is tagged so, and it cuts off whole rooms. All over the
# islands such splinters cut off caves, ruins and hills (670 NPCs in Suramar, 240 in Val'sharah), so the rule is general: touching
# steep polygons that together are not higher than the step the generator itself takes (header field walkableClimb, 1.07 yd) are a
# doorstep, no slope. GENTLE holds the places where the splinter is higher.
# tile x, y -> boxes (min x, min y, min z, max x, max y, max z) in world coordinates
GENTLE = {(23, 33): [(-866, 4562, 726, -850, 4567, 730),          # foot of the stairs of the Violet Citadel
                     (-858, 4378, 721, -853, 4384, 724),          # sewer: way to the pool
                     (-827, 4581, 707, -819, 4586, 710),          # sewer: warlocks' room
                     (-880, 4570, 707, -874, 4576, 710),          # sewer: side room
                     (-775, 4554, 730, -772, 4557, 732),          # stairs and doorstep of the jewel shop
                     (-768, 4549, 728, -762, 4555, 730.2)],
          # splinters that touch a real slope, so the general rule leaves them
          (19, 28): [(1821.5, 6849.8, 16, 1823.1, 6851.2, 17.2)],                 # Val'sharah: mouth of the den in Smolderhide Thicket
          (24, 26): [(3033.4, 4027.3, 1478, 3035.5, 4029, 1479.5)],               # Highmountain Peak: way to the Frostcrag
          (24, 29): [(1496.5, 3868, 15.8, 1499.1, 3870.5, 17)],                   # Suramar: kerbs before the Menagerie
          (20, 29): [(1239.5, 6100, 99, 1243.5, 6104.2, 101.2)],                  # Azsuna: Ael'Yith's path (37861, 37862), 32 degrees on foot
          (22, 29): [(1210.5, 5125, 45, 1212.6, 5128.6, 49), (1216.4, 5129.2, 47, 1221.2, 5137.2, 55),
                     (1227.1, 5150, 57, 1228.4, 5151, 58.5)],                     # Suramar: Vengeful Warglaive (40307), 35 degrees on foot
          # short real slopes (3 to 7 yd high) that are the only way from a graveyard: a bot that revives there must get off
          (29, 24): [(4195.4, 1308.5, 168, 4201.1, 1311.3, 176)],                 # Stormheim, Storm's Reach North
          (28, 24): [(3898, 1600.5, 193, 3900.6, 1604.8, 197)],                   # Stormheim, Storm's Reach South
          (19, 33): [(-542.6, 6467, 211, -536.6, 6469.5, 219), (-568.2, 6431, 222, -558.8, 6448.6, 235)]}    # Azsuna, El'dranil Peak
HOLES = os.path.dirname(CLIENT) + "/holes_retail.json"
# Off-mesh links (jumps, climbs): tile -> [(name, start in that tile, end, radius, both ways)], world x, y, z on the navmesh.
# They come from a file, so that the list can grow without a change here: links_1220.json of the terrain helper
LINKS_FILE = os.path.dirname(CLIENT) + "/links_1220.json"
RAW_MAGIC = b"VMAP048\0"
KEEP = (".adt", ".wdt", ".wdl", ".wmo", ".m2", ".skin")


def run(cmd, cwd, log):
    t = time.time()
    os.makedirs(W + "/logs", exist_ok=True)
    with open(W + "/logs/" + log, "wb") as fh:
        rc = subprocess.run(cmd, cwd=cwd, stdin=subprocess.DEVNULL, stdout=fh, stderr=subprocess.STDOUT, creationflags=LOW).returncode
    print("%s: exit %d, %.0f s" % (log, rc, time.time() - t), flush=True)
    assert rc == 0, log


def client_dbc(name):
    from ctypes import wintypes as w
    dll = ctypes.WinDLL(STORM, use_last_error=True)
    dll.SFileOpenArchive.argtypes = [ctypes.c_wchar_p, w.DWORD, w.DWORD, ctypes.POINTER(ctypes.c_void_p)]
    dll.SFileOpenFileEx.argtypes = [ctypes.c_void_p, ctypes.c_char_p, w.DWORD, ctypes.POINTER(ctypes.c_void_p)]
    dll.SFileGetFileSize.argtypes = [ctypes.c_void_p, ctypes.POINTER(w.DWORD)]
    dll.SFileReadFile.argtypes = [ctypes.c_void_p, ctypes.c_void_p, w.DWORD, ctypes.POINTER(w.DWORD), ctypes.c_void_p]
    dll.SFileCloseFile.argtypes = [ctypes.c_void_p]
    dll.SFileCloseArchive.argtypes = [ctypes.c_void_p]
    h, f = ctypes.c_void_p(), ctypes.c_void_p()
    assert dll.SFileOpenArchive(DATA + "/patch-4.MPQ", 0, 0x100, ctypes.byref(h))
    assert dll.SFileOpenFileEx(h, ("DBFilesClient\\" + name).encode(), 0, ctypes.byref(f)), name
    n = dll.SFileGetFileSize(f, None)
    b, got = ctypes.create_string_buffer(n), w.DWORD()
    dll.SFileReadFile(f, b, n, ctypes.byref(got), None)
    dll.SFileCloseFile(f)
    dll.SFileCloseArchive(h)
    return b.raw[:got.value]


def map_row(data, like=870):
    """Map.dbc with one row: the client's row of map 870 with our id, folder and name"""
    _m, n, nf, rs, ss = struct.unpack_from("<4s4I", data, 0)
    row = next(bytearray(data[20 + rs * i:20 + rs * (i + 1)]) for i in range(n) if struct.unpack_from("<I", data, 20 + rs * i)[0] == like)
    strings = data[20 + rs * n:20 + rs * n + ss]
    struct.pack_into("<I", row, 0, MAP)
    struct.pack_into("<I", row, 4, len(strings))
    struct.pack_into("<I", row, 20, len(strings) + len(FOLDER) + 1)
    strings += FOLDER.encode() + b"\0" + NAME.encode() + b"\0"
    return struct.pack("<4s4I", b"WDBC", 1, nf, rs, len(strings)) + bytes(row) + strings


def client_names():
    """the building and model files that the client's archives hold, lower case with /"""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import p1_client_release as RELEASE
    inv, _stamp = RELEASE.inventory(DATA)
    RELEASE.close_all()
    return {n for n in inv if n.endswith((".wmo", ".m2", ".skin"))}


def overlay(work, exts):
    ov = work + "/overlay"
    n = 0
    # a building or model that the client holds under the same name stays the client's (p1_client_release.py ships only what it
    # lacks), so its collision has to be the client's too; our own files that went in already are the same bytes either way
    have = client_names() if ".wmo" in exts else set()
    print("buildings and models left to the client's own files:", sum(os.path.relpath(os.path.join(dp, f), CLIENT).replace("\\", "/").lower() in have
                                                                      for dp, _dn, fn in os.walk(CLIENT) for f in fn), flush=True)
    for dp, _dn, fn in os.walk(CLIENT):
        rel = os.path.relpath(dp, CLIENT)
        for f in fn:
            if f.lower().endswith(exts) and os.path.join(rel, f).replace("\\", "/").lower() not in have:
                os.makedirs(os.path.join(ov, rel), exist_ok=True)
                os.link(os.path.join(dp, f), os.path.join(ov, rel, f))
                n += 1
    os.makedirs(ov + "/DBFilesClient", exist_ok=True)
    with open(ov + "/DBFilesClient/Map.dbc", "wb") as fh:
        fh.write(map_row(client_dbc("Map.dbc")))
    g = client_dbc("GameObjectDisplayInfo.dbc")
    with open(ov + "/DBFilesClient/GameObjectDisplayInfo.dbc", "wb") as fh:
        fh.write(struct.pack("<4s4I", b"WDBC", 0, *struct.unpack_from("<2I", g, 8), 1) + b"\0")
    print("overlay files", n, flush=True)
    return ov


def scratch(work, target, exts):
    """a client folder of hard links; target = where the overlay archive goes (it must be the last one opened)"""
    assert not glob.glob(DATA + "/enUS/patch-enUS-Z.MPQ")
    sc = work + "/client"
    os.makedirs(sc + "/Data/enUS")
    for sub in ("", "enUS/"):
        for p in glob.glob(DATA + "/" + sub + "*.MPQ"):
            if target != "Data/" + sub + os.path.basename(p):
                os.link(p, sc + "/Data/" + sub + os.path.basename(p))
    mpq = work + "/overlay.MPQ"
    run([PY, "-I", "-B", "-X", "utf8", PACK, "--dir", overlay(work, exts), "--mpq", mpq], work, "pack_%s.log" % os.path.basename(work))
    os.rename(mpq, sc + "/" + target)
    return sc


def fresh(name):
    work = W + "/" + name
    if os.path.isdir(work):
        shutil.rmtree(work)
    os.makedirs(work)
    return work


def out_dir(name):
    d = "%s/%s/%s" % (W, SET, name)
    if os.path.isdir(d):
        shutil.rmtree(d)
    os.makedirs(d)
    return d


def maps():
    work = fresh("maps_work")
    sc = scratch(work, "Data/patch-Z.MPQ", (".adt", ".wdt", ".wdl"))
    os.makedirs(work + "/out")
    run([BIN + "/map_extractor.exe", "-i", sc, "-o", work + "/out", "-e", "1", "-m", str(MAP)], work, "map_extractor.log")
    shutil.rmtree(sc)
    made = sorted(glob.glob(work + "/out/maps/%d*.map" % MAP))
    want = sorted("%d%02d%02d.map" % (MAP, int(y), int(x)) for x, y in (
        os.path.basename(p)[:-4].split("_")[-2:] for p in glob.glob("%s/world/maps/%s/*.adt" % (CLIENT, FOLDER))))
    assert [os.path.basename(p) for p in made] == want, (len(made), len(want))
    d = out_dir("maps")
    for p in made:
        shutil.move(p, d)
    print(".map files:", len(made))


def scale_buildings(path):
    """Since Legion a building's placement (MODF, last two bytes) carries a size, 1024 = as built. The 64-bit client draws it
    (darkclient335 Map.cpp, CreateMapObjDef), the vmap extractor always writes 1.0: this puts the size into the extractor's list,
    for the building and for what stands in it (as in d_map.py). The box in the list is Legion's and has the size already."""
    size = {}
    for p in glob.glob("%s/world/maps/%s/*.adt" % (CLIENT, FOLDER)):
        with open(p, "rb") as fh:
            b = fh.read()
        o = 0
        while o + 8 <= len(b):
            n = struct.unpack_from("<I", b, o + 4)[0]
            for k in range(o + 8, o + 8 + n, 64) if b[o:o + 4] == b"FDOM" else ():
                x, y, z = struct.unpack_from("<3f", b, k + 8)
                size[struct.pack("<3f", z, x, y) + b[k + 20:k + 32]] = struct.unpack_from("<H", b, k + 62)[0] / 1024 or 1.0
            o += 8 + n
    with open(path, "rb") as fh:
        d = bytearray(fh.read())
    o, s, at, tile, n = 0, 1.0, None, None, [0, 0]
    while o < len(d):                                 # map, tile x, y, flags, u16 name set, id, place, turn, size, [box], name
        flags = struct.unpack_from("<I", d, o + 12)[0]
        if tile != d[o:o + 12]:
            tile, s, at = d[o:o + 12], 1.0, None      # a tile begins with the models of the ground
        if flags & 4:                                 # a building; the small models after it stand in it
            s, at = size[bytes(d[o + 22:o + 46])], struct.unpack_from("<3f", d, o + 22)
        if s != 1.0 and flags & 5 and at:
            if flags & 1:
                struct.pack_into("<3f", d, o + 22, *(a + s * (q - a) for a, q in zip(at, struct.unpack_from("<3f", d, o + 22))))
            struct.pack_into("<f", d, o + 46, s * struct.unpack_from("<f", d, o + 46)[0])
            n[flags & 1] += 1
        o += 50 + (24 if flags & 4 else 0)
        o += 4 + struct.unpack_from("<I", d, o)[0]
    with open(path, "wb") as fh:
        fh.write(d)
    print("placements of buildings with a size of their own: %d, models in them: %d" % tuple(n))


def raw_model(path, vert, idx):
    """a small model as the extractor writes it (Model::ConvertToVMAPModel): one group, no box"""
    with open(path, "wb") as fh:
        fh.write(RAW_MAGIC + struct.pack("<2I", len(vert) // 12, 1) + bytes(12 + 24 + 4) + b"GRP " + struct.pack("<3I", 8, 1, len(idx) // 2))
        fh.write(b"INDX" + struct.pack("<2I", 4 + len(idx), len(idx) // 2) + idx + b"VERT" + struct.pack("<2I", 4 + len(vert), len(vert) // 12) + vert)


def raw_of_set(vm, buildings):
    """dir_bin and raw files out of finished vmaps, so that the assembler can make the tiles and the tree again without the
    client. Only the small models get their triangles (it needs them for the boxes); the buildings' .vmo stay the set's."""
    names = {}
    with open(buildings + "/dir_bin", "wb") as out:
        for p in sorted(glob.glob("%s/%d_*.vmtile" % (vm, MAP))):
            x, y = map(int, os.path.basename(p)[:-7].split("_")[1:])
            with open(p, "rb") as fh:
                b = fh.read()
            o = 12
            for _ in range(struct.unpack_from("<I", b, 8)[0]):
                flags = struct.unpack_from("<I", b, o)[0]
                e = o + 38 + 24
                assert flags in (4, 5), (p, flags)
                n, = struct.unpack_from("<I", b, e)
                out.write(struct.pack("<4I", MAP, x, y, flags & 1 or 4) + b[o + 4:o + 38] + (b"" if flags & 1 else b[o + 38:e]) + b[e:e + 4 + n])
                names.setdefault(b[e + 4:e + 4 + n], flags & 1)
                o = e + 8 + n
    for n, small in names.items():
        cut = n.split(b"\0")[0].decode("latin-1")
        vert = idx = b""
        if small:
            with open(vm + "/" + cut + ("" if b"\0" in n else ".vmo"), "rb") as fh:
                b = fh.read()
            assert b[20:24] == b"GMOD" and b[24:28] == b"\1\0\0\0" and b[60:64] == b"VERT", cut
            v, = struct.unpack_from("<I", b, 68)
            vert, o = b[72:72 + 12 * v], 72 + 12 * v
            assert b[o:o + 4] == b"TRIM", cut
            k, = struct.unpack_from("<I", b, o + 8)
            idx = struct.pack("<%dH" % (3 * k), *struct.unpack_from("<%dI" % (3 * k), b, o + 12))
        raw_model(buildings + "/" + cut, vert, idx)
    return names


def ground():
    """a new set out of "server": the same files and the ground that the .map lacks beside holes (ground_pieces). The navmesh tiles
    of the changed places are left out: "mmaps --only" makes them, the list is in ground_tiles.txt."""
    base = W + "/server"
    assert SET != "server" and not os.path.exists("%s/%s" % (W, SET))
    work = fresh("ground_work")
    for step in ("same", "new"):                      # first without the ground: that must give the old set again
        b, v = work + "/" + step + "/Buildings", work + "/" + step + "/vmaps"
        os.makedirs(b)
        os.makedirs(v)
        raw_of_set(base + "/vmaps", b)
        if step == "new":
            for sub in ("maps", "vmaps", "mmaps"):
                os.makedirs("%s/%s/%s" % (W, SET, sub))
            for f in os.listdir(base + "/maps"):
                os.link(base + "/maps/" + f, "%s/%s/maps/%s" % (W, SET, f))
            ground_pieces(b)
        run([BIN + "/vmap4_assembler.exe", "Buildings", "vmaps"], work + "/" + step, "ground_%s.log" % step)
    same = lambda a, b: open(a, "rb").read() == open(b, "rb").read()
    trees = [f for f in os.listdir(base + "/vmaps") if f.endswith((".vmtile", ".vmtree"))]
    other = [f for f in trees if not same(base + "/vmaps/" + f, work + "/same/vmaps/" + f)]
    small = [f for f in os.listdir(work + "/same/vmaps") if ".m2" in f.lower() and not same(base + "/vmaps/" + f, work + "/same/vmaps/" + f)]
    print("made again without the ground: %d tiles and trees, other than before %d; small models other than before %d" % (len(trees), len(other), len(small)))
    assert not other and not small, (other[:5], small[:5])
    new = {f for f in os.listdir(work + "/new/vmaps") if f.endswith((".vmtile", ".vmtree")) or "_ground_" in f}
    for f in os.listdir(base + "/vmaps"):
        if f not in new:
            os.link(base + "/vmaps/" + f, "%s/%s/vmaps/%s" % (W, SET, f))
    for f in new:
        shutil.move(work + "/new/vmaps/" + f, "%s/%s/vmaps/%s" % (W, SET, f))
    tiles = sorted(f[5:10] for f in new if f.endswith(".vmtile") and b"_ground_" in open("%s/%s/vmaps/%s" % (W, SET, f), "rb").read())
    for f in os.listdir(base + "/mmaps"):
        if f[4:8].isdigit() and "%s_%s" % (f[6:8], f[4:6]) in tiles:
            continue
        os.link(base + "/mmaps/" + f, "%s/%s/mmaps/%s" % (W, SET, f))
    with open(W + "/ground_tiles.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write(" ".join("%d,%d" % tuple(map(int, t.split("_"))) for t in tiles) + "\n")
    shutil.rmtree(work)
    print("vmap files %d, of them new %d; navmesh tiles to make: %d" % (len(os.listdir("%s/%s/vmaps" % (W, SET))), sum("_ground_" in f for f in new), len(tiles)))


def ground_pieces(buildings):
    """Retail cuts holes in squares of 4.17 yards (8 x 8 per chunk), the .map knows only blocks of 2 x 2 squares: ground that the
    64-bit client draws is missing for creatures and in the navmesh, often right before a cave or a door. These squares become
    collision models, one per tile, made of the terrain's own heights in the .map; they are written the way the extractor writes
    a small model (Model::ConvertToVMAPModel, Doodad::Extract). HOLES comes from terrain/tools/holes.js."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    from p1_floor_check import Tile
    with open(HOLES, encoding="utf-8") as fh:
        holes = json.load(fh)
    grid = 533.33333
    g = grid / 128
    squares = files = 0
    with open(buildings + "/dir_bin", "ab") as out:
        for k, chunks in sorted(holes.items()):
            x, y = map(int, k.split("_"))
            t = Tile("%s/%s/maps/%d%02d%02d.map" % (W, SET, MAP, y, x))
            px, py = (y + .5) * grid, (x + .5) * grid        # the extractor's axes: 32 tiles minus the world's x and y
            vert, tri, seen, near = [], [], {}, {(x, y)}

            def corner(key, a, b, z):
                if key not in seen:
                    seen[key] = len(vert)
                    vert.append((y * grid + a * g - px, x * grid + b * g - py, float(z)))
                return seen[key]

            for ix, iy, bits in chunks:
                fine, coarse = bytes.fromhex(bits), int(t.holes[iy * 16 + ix])
                for r in range(8):
                    for c in range(8):
                        if not coarse >> (r // 2 * 4 + c // 2) & 1 or fine[r] >> c & 1:
                            assert not fine[r] >> c & 1 or coarse >> (r // 2 * 4 + c // 2) & 1, (k, ix, iy)
                            continue
                        a, b = iy * 8 + r, ix * 8 + c
                        q = [corner((a + i, b + j), a + i, b + j, t.v9[a + i, b + j]) for i, j in ((0, 0), (1, 0), (1, 1), (0, 1))]
                        m = corner((a, b, 0), a + .5, b + .5, t.v8[a, b])
                        tri += [(q[i], m, q[(i + 1) % 4]) for i in range(4)]
                        squares += 1
                        # a tile's navmesh looks a little over its edge
                        near |= {(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1) if (not i or b == (0 if i < 0 else 127)) and (not j or a == (0 if j < 0 else 127))}
            if not tri:
                continue
            assert len(vert) < 65536
            name = ("%s_ground_%02d_%02d.m2" % (FOLDER, x, y)).lower().encode()
            idx = struct.pack("<%dH" % (3 * len(tri)), *(i for f in tri for i in f))
            raw_model(buildings + "/" + name.decode(), b"".join(struct.pack("<3f", *v) for v in vert), idx)
            for i, j in sorted(near):
                if os.path.exists("%s/%s/maps/%d%02d%02d.map" % (W, SET, MAP, j, i)):
                    out.write(struct.pack("<4IHI7fI", MAP, i, j, 1, 0, 0x70000000 + 64 * y + x, px, py, 0, 0, 0, 0, 1, len(name)) + name)
            files += 1
    print("ground the .map lacks beside holes: %d squares in %d models" % (squares, files))


def vmaps():
    work = fresh("vmaps_work")
    sc = scratch(work, "Data/enUS/patch-enUS-Z.MPQ", KEEP)
    run([BIN + "/vmap4_extractor.exe", "-d", sc + "/Data/"], work, "vmap4_extractor.log")
    shutil.rmtree(sc)
    os.makedirs(work + "/vmaps")
    scale_buildings(work + "/Buildings/dir_bin")
    ground_pieces(work + "/Buildings")
    run([BIN + "/vmap4_assembler.exe", "Buildings", "vmaps"], work, "vmap4_assembler.log")
    d = out_dir("vmaps")
    for p in glob.glob(work + "/vmaps/*"):
        if not p.lower().endswith("gameobjectmodels.dtree"):
            shutil.move(p, d)
    shutil.rmtree(work + "/Buildings")
    shutil.rmtree(work + "/overlay")
    print("vmap files:", len(os.listdir(d)))


def mmaps(threads, only):
    os.mkdir(LOCK)                                   # raises when another bake or navmesh run holds it
    try:
        work = W + "/mmaps_work"
        if not only:
            work = fresh("mmaps_work")
            os.makedirs(work + "/mmaps")
        for sub in ("maps", "vmaps"):                    # with --only too: the set may have new ones
            if os.path.isdir(work + "/" + sub):
                shutil.rmtree(work + "/" + sub)
            os.makedirs(work + "/" + sub)
            for p in glob.glob("%s/%s/%s/*" % (W, SET, sub)):
                os.link(p, "%s/%s/%s" % (work, sub, os.path.basename(p)))
        with open(BIN + "/mmaps-config.yaml", encoding="utf-8") as fh:
            cfg = fh.read()
        assert cfg.count('dataDir: "./"') == 1
        with open(work + "/mmaps-config.yaml", "w", encoding="utf-8", newline="\n") as fh:
            assert cfg.count("  offmeshConnections:\n") == 1
            lines = ['    - "%d %s (%s) (%s) %s"\n' % (MAP, t, " ".join(map(str, a)), " ".join(map(str, b)), r)
                     for t, l in links().items() for _n, a, b, r, _both in l]
            fh.write(cfg.replace('dataDir: "./"', 'dataDir: "%s/"' % work).replace("  offmeshConnections:\n", "  offmeshConnections:\n" + "".join(lines)))
        cmd = [BIN + "/mmaps_generator.exe", str(MAP), "--threads", str(threads), "--config", work + "/mmaps-config.yaml", "--silent"]
        if only:
            for t in only:
                x, y = t.split(",")
                f = "%s/mmaps/%d%02d%02d.mmtile" % (work, MAP, int(y), int(x))
                if os.path.exists(f):
                    os.remove(f)                     # the generator skips a tile that exists
                if len(only) <= threads:
                    run(cmd + ["--tile", t], work, "mmaps_%s_%s.log" % (x, y))
            if len(only) > threads:                  # many tiles: the whole map once, it makes only what is missing, all threads busy
                run(cmd, work, "mmaps_missing.log")
        else:
            run(cmd, work, "mmaps.log")
        d = out_dir("mmaps")
        for p in glob.glob(work + "/mmaps/*"):
            os.link(p, d + "/" + os.path.basename(p))
        print("mmap files:", len(os.listdir(d)))
        gentle()
    finally:
        os.rmdir(LOCK)


def links():
    if not os.path.exists(LINKS_FILE):
        return {}
    with open(LINKS_FILE, encoding="utf-8") as fh:
        res = json.load(fh)
    for t, l in res.items():
        for n, a, _b, r, _both in l:
            assert t == "%d,%d" % (int(32 - a[1] / GRID), int(32 - a[0] / GRID)) and .3 <= r <= 2, n     # the start lies in the keyed tile
    return res


def link_polygons(d, at, first, poly, mine):
    """The generator gives a link all flags (0xFF, area 63) and always both ways. A bot's filter refuses lava, slime and steep ground,
    so it refuses every such link: it becomes plain ground (1), and a jump that nobody can climb goes one way."""
    ncon, base = struct.unpack_from("<2i", d, at + 52)
    size = struct.unpack_from("<8i", d, at + 24)                                     # polygons, corners, links, detail meshes, corners, triangles, nodes
    o = first + 32 * len(poly) + 16 * size[2] + 12 * size[3] + 12 * size[4] + 4 * size[5] + 16 * size[6]
    assert ncon == len(mine) and o + 36 * ncon == len(d), (ncon, len(mine), o + 36 * ncon, len(d))
    for k in range(ncon):
        *pos, rad, pn, fl, _side, _uid = struct.unpack_from("<7fHBBI", d, o + 36 * k)
        i = base + k
        assert pn == i and poly[i][14] >> 6 == 1 and poly[i][13] == 2
        near = [m for m in mine if max(abs(pos[0] - m[1][1]), abs(pos[1] - m[1][2]), abs(pos[2] - m[1][0])) < .01]
        assert len(near) == 1, pos
        struct.pack_into("<HBB", d, first + 32 * i + 28, 1, 2, 1 | 1 << 6)
        struct.pack_into("<B", d, o + 36 * k + 30, fl | 1 if near[0][4] else fl & ~1)


def doorsteps(poly, vert, climb):
    """indices of the steep polygons whose touching group (within the tile) is not higher than one step"""
    steep = {i for i, p in enumerate(poly) if p[12] == 0x10 and p[14] >> 6 == 0}
    out, seen = [], set()
    for i in steep:
        if i in seen:
            continue
        seen.add(i)
        group, todo = [], [i]
        while todo:
            k = todo.pop()
            group.append(k)
            for e in poly[k][6:6 + poly[k][13]]:                 # 0 = wall, 0x8000 = edge of the tile, else neighbour + 1
                if e and not e & 0x8000 and e - 1 in steep and e - 1 not in seen:
                    seen.add(e - 1)
                    todo.append(e - 1)
        h = [vert[3 * v + 1] for k in group for v in poly[k][:poly[k][13]]]
        if max(h) - min(h) <= climb + .01:
            out += group
    return out


def seams(poly, vert, climb):
    """The generator builds a tile in 25 x 25 pieces and joins two pieces only where edges have the same two corners. Beside a small
    obstacle the corners differ by a cell, and the ground is cut although it goes on (Trueshot Lodge, half of the islands' odd holes).
    Pairs of free edges on such a border, one on each side, that lie over each other, are not more than one step apart in height and
    stick out by 2 yd at most: [(polygon, edge, polygon, edge)], the longest common part first, each edge once."""
    side = GRID / 25
    lines = {}
    for i, p in enumerate(poly):
        if not p[12] or p[14] >> 6:
            continue
        n = p[13]
        for k in range(n):
            if p[6 + k]:
                continue
            a, b = (vert[3 * v:3 * v + 3] for v in (p[k], p[(k + 1) % n]))
            for ax, al in ((0, 2), (2, 0)):
                at = round(a[ax] / side)
                if abs(a[ax] - b[ax]) < .01 and abs(a[ax] - at * side) < .02 and abs(a[al] - b[al]) > .2:
                    mid = sum(vert[3 * v + ax] for v in p[:n]) / n
                    lines.setdefault((ax, at), ([], []))[mid > a[ax]].append((i, k, a, b, al))
    found = []
    for low, high in lines.values():
        for i, k, a, b, al in low:
            for j, m, c, d, _al in high:
                q, r = max(min(a[al], b[al]), min(c[al], d[al])), min(max(a[al], b[al]), max(c[al], d[al]))
                if r - q < .25 or max(abs(a[al] - b[al]), abs(c[al] - d[al])) - (r - q) > 2:
                    continue
                h = [[u[1] + (v[1] - u[1]) * (t - u[al]) / (v[al] - u[al]) for t in (q, r)] for u, v in ((a, b), (c, d))]
                if max(abs(h[0][0] - h[1][0]), abs(h[0][1] - h[1][1])) <= climb:
                    found.append((r - q, i, k, j, m))
    out, taken = [], set()
    for _len, i, k, j, m in sorted(found, reverse=True):
        if not {(i, k), (j, m)} & taken:
            taken |= {(i, k), (j, m)}
            out.append((i, k, j, m))
    return out


def false_magma(poly, vert, x, y):
    """The generator takes the liquid of a building as type & 3, so the "WMO Ocean" (14) of 24 caves and ruins became magma, which no
    bot enters: the caves were cut at their pools. Magma that lies on no magma of the ground is water. (Real magma in buildings, 19,
    comes out as slime, and slime, 20, as water; both are left alone.)"""
    lava = [i for i, p in enumerate(poly) if p[12] == 2 and p[14] >> 6 == 0]
    if not lava:
        return []
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    from p1_floor_check import Tile
    liq = Tile("%s/%s/maps/%d%02d%02d.map" % (W, SET, MAP, y, x)).liq
    out = []
    for i in lava:
        v = poly[i][:poly[i][13]]
        wx, wy = (sum(vert[3 * k + a] for k in v) / len(v) for a in (2, 0))
        cx, cy = (max(0, min(127, int(128 * (32 - w / GRID) - 128 * t))) for w, t in ((wx, y), (wy, x)))
        if not liq or not (liq[0] if liq[1] is None else int(liq[1][(cx // 8) * 16 + cy // 8])) & 4:
            out.append(i)
    return out


def gentle():
    """doorsteps, false magma, seams and the boxes of GENTLE in the set's navmesh tiles; a file is replaced, not written in place (hard links)"""
    steps = touched = joined = wet = linked = 0
    link = links()
    for f in sorted(glob.glob("%s/%s/mmaps/%d*.mmtile" % (W, SET, MAP))):
        t = os.path.basename(f)[:-7]
        x, y = int(t[-2:]), int(t[-4:-2])
        boxes = GENTLE.get((x, y), [])
        with open(f, "rb") as fh:
            d = bytearray(fh.read())
        at = d.index(b"VAND")
        npoly, nvert = struct.unpack_from("<2i", d, at + 24)
        climb = struct.unpack_from("<f", d, at + 68)[0]
        assert .5 < climb < 2, (f, climb)
        first = at + 100 + 12 * nvert
        vert = struct.unpack_from("<%df" % (3 * nvert), d, at + 100)
        poly = [q[1:] for q in struct.iter_unpack("<I6H6HHBB", bytes(d[first:first + 32 * npoly]))]
        plain = set(doorsteps(poly, vert, climb))
        steps += len(plain)
        n = [0] * len(boxes)
        for i, p in enumerate(poly):
            if not boxes or i in plain or p[12] != 0x10 or p[14] >> 6:
                continue
            v = p[:p[13]]
            c = [sum(vert[3 * k + a] for k in v) / len(v) for a in (2, 0, 1)]       # Detour y, z, x -> world x, y, z
            for k, b in enumerate(boxes):
                if all(b[a] <= c[a] <= b[a + 3] for a in range(3)):
                    plain.add(i)
                    n[k] += 1
                    break
        if boxes:
            print("boxes of %d_%d, polygons per box (0 = already plain or a doorstep):" % (x, y), n)
        pairs = seams(poly, vert, climb)
        joined += len(pairs)
        water = false_magma(poly, vert, x, y)
        wet += len(water)
        mine = link.get("%d,%d" % (x, y), [])
        if mine or struct.unpack_from("<i", d, at + 52)[0]:
            before = bytes(d)
            link_polygons(d, at, first, poly, mine)
            linked += len(mine) if d != before else 0
        else:
            before = None
        if not plain and not pairs and not water and (before is None or before == d):
            continue
        for i, k, j, m in pairs:                          # an edge's neighbour is stored as its number + 1
            struct.pack_into("<H", d, first + 32 * i + 16 + 2 * k, j + 1)
            struct.pack_into("<H", d, first + 32 * j + 16 + 2 * m, i + 1)
        for i in plain:
            struct.pack_into("<HBB", d, first + 32 * i + 28, 1, poly[i][13], 1)
        for i in water:
            struct.pack_into("<HBB", d, first + 32 * i + 28, 8, poly[i][13], 8)
        with open(f + ".new", "wb") as fh:
            fh.write(d)
        os.replace(f + ".new", f)
        touched += 1
    print("doorsteps made plain ground: %d polygons; false magma made water: %d; seams joined: %d; links opened for bots: %d; %d tiles written" % (steps, wet, joined, linked, touched))


def report():
    res = {"map": MAP, "folder": FOLDER, "programs": {}}
    for n in ("map_extractor", "vmap4_extractor", "vmap4_assembler", "mmaps_generator"):
        with open("%s/%s.exe" % (BIN, n), "rb") as fh:
            res["programs"][n] = hashlib.md5(fh.read()).hexdigest()[:8]
    for sub in ("maps", "vmaps", "mmaps"):
        fs = [os.path.join(W, SET, sub, f) for f in os.listdir("%s/%s/%s" % (W, SET, sub))] if os.path.isdir("%s/%s/%s" % (W, SET, sub)) else []
        res[sub] = {"files": len(fs), "MB": round(sum(os.path.getsize(f) for f in fs) / 1e6, 1)}
    v = "%s/%s/vmaps/" % (W, SET)
    win = {f.lower(): f for f in os.listdir(WIN + "/vmaps")}
    models = [f for f in os.listdir(v) if not f.lower().endswith((".vmtile", ".vmtree"))]
    new = [f for f in models if f.lower() not in win]
    diff = [f for f in models if f.lower() in win and open(v + f, "rb").read() != open(WIN + "/vmaps/" + win[f.lower()], "rb").read()]
    res["vmaps"].update({"tiles": len(glob.glob(v + "*.vmtile")), "models": len(models), "models new on the server": len(new),
                         "models that differ from the server's": sorted(diff)})
    with open(W + "/server_maps.json", "w", encoding="utf-8") as fh:
        json.dump(res, fh, indent=1)
    with open(W + "/new_models.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(sorted(new)) + "\n")
    print(json.dumps(res, indent=1)[:3000])
    assert not diff, "a model file is shared by every map that places it: these would change live maps"


def deep_sea(path):
    """a .map without a hole whose whole ground lies more than 100 yards under one level of water"""
    with open(path, "rb") as fh:
        d = fh.read()
    h = struct.unpack_from("<11I", d, 0)
    _m, _fl, _lo, hi = struct.unpack_from("<IIff", d, h[5])
    if not h[7] or h[10]:
        return False, hi, None
    level, = struct.unpack_from("<f", d, h[7] + 12)
    return hi < level - 100, hi, level


def check():
    """tiles of the client tree against the three server parts; (x, y) as in the tile's file name; .map and .mmtile
    are named y then x, .vmtile x then y"""
    tiles = sorted(tuple(map(int, os.path.basename(p)[:-4].split("_")[-2:])) for p in glob.glob("%s/world/maps/%s/*.adt" % (CLIENT, FOLDER)))
    d = "%s/%s" % (W, SET)
    res = {"tiles": len(tiles), "without a .map": [], "without a .vmtile, though it places something": [], "without a .vmtile, empty": [],
           "without a .mmtile": [], "of these deep sea": []}
    for x, y in tiles:
        with open("%s/world/maps/%s/%s_%d_%d.adt" % (CLIENT, FOLDER, FOLDER, x, y), "rb") as fh:
            b = fh.read()
        placed, o = 0, 0
        while o + 8 <= len(b):
            n, = struct.unpack_from("<I", b, o + 4)
            placed += n // {b"FDDM": 36, b"FDOM": 64}.get(b[o:o + 4], n + 1)
            o += 8 + n
        t = "%d_%d" % (x, y)
        f = "%s/maps/%d%02d%02d.map" % (d, MAP, y, x)
        if not os.path.exists(f):
            res["without a .map"].append(t)
        if not os.path.exists("%s/vmaps/%d_%02d_%02d.vmtile" % (d, MAP, x, y)):
            res["without a .vmtile, though it places something" if placed else "without a .vmtile, empty"].append(t if not placed else [t, placed])
        if not os.path.exists("%s/mmaps/%d%02d%02d.mmtile" % (d, MAP, y, x)):
            res["without a .mmtile"].append(t)
            if os.path.exists(f) and deep_sea(f)[0]:
                res["of these deep sea"].append(t)
    known = {"%d%02d%02d" % (MAP, y, x) for x, y in tiles}
    res["server files of no tile"] = [f for sub in ("maps", "mmaps") for f in sorted(os.listdir("%s/%s" % (d, sub)))
                                      if f[4:5].isdigit() and f.split(".")[0] not in known]
    with open(W + "/tiles_without.json", "w", encoding="utf-8") as fh:
        json.dump(res, fh, indent=1)
    print({k: v if isinstance(v, int) else len(v) for k, v in res.items()})
    assert not res["without a .map"] and not res["server files of no tile"]


def adopt():
    assert SET != "server" and all(os.listdir("%s/%s/%s" % (W, SET, sub)) for sub in ("maps", "vmaps", "mmaps"))
    old = W + time.strftime("/server_until_%Y%m%d_%H%M")
    assert not os.path.exists(old)
    for a, b in ((W + "/server", old), ("%s/%s" % (W, SET), W + "/server")):
        for k in range(600):                             # Windows refuses while another program reads a file in there
            try:
                if os.path.isdir(a):
                    os.rename(a, b)
                break
            except PermissionError:
                time.sleep(0.5)
        else:
            raise SystemExit("in use for five minutes, not renamed: " + a)
    print("the old set is kept in", old)


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("step", choices=("maps", "vmaps", "mmaps", "ground", "gentle", "report", "check", "adopt"))
    ap.add_argument("--threads", type=int, default=12)
    ap.add_argument("--only", nargs="*")
    ap.add_argument("--set", default=SET)
    a = ap.parse_args()
    SET = a.set
    {"maps": maps, "vmaps": vmaps, "ground": ground, "gentle": gentle, "report": report, "check": check, "adopt": adopt, "mmaps": lambda: mmaps(a.threads, a.only)}[a.step]()
