#!/usr/bin/env python3
"""Broken Isles five-mans: the map of one instance, from the local retail client to staged client and server files. STAGE ONLY.

    .venv/Scripts/python.exe -B -X utf8 d_map.py 1456 bake </dev/null        one or more steps
    .venv/Scripts/python.exe -B -X utf8 d_map.py 1456 all  </dev/null        every step in this order:

  bake      terrain, buildings, models, minimap, world map art out of the local retail client (downport-map.js, no network,
            one bake at a time on this machine: lock K:/tmp/pandaria_step2/.bake_lock)       -> terrain/bake/map
  height    the "_h" height maps of the ground textures; rows for wxl-terrain-height.athb    -> terrain/casc_extra, terrain/height
  shine     retail's own shine masks instead of the bake's copies (the ground glares)        -> terrain/shine
  liquid    liquid types against retail's: fel pools green, ground fog out                   -> terrain/liquid
  indoor    indoor minimap tiles of the buildings the map places                             -> terrain/wmo_minimaps
  screen    the loading screen (retail keeps only the 16:9 picture)                          -> terrain/screen
  sky       models of the sky that Legion's lights of the map name                           -> terrain/sky
  art       floors of the map window, pictures of the group finder and the journal           -> terrain/art
  client    all of this as one client tree (run again after "plants"); models that lost a picture in the conversion are
            converted again, buildings with a size of their own become copies in that size   -> terrain/client
  plants    models and rows of the ground effects, then the client tree again                -> terrain/ground_effects
  check     every reference of the tree, white building colours, placement numbers           -> terrain/client_check.json
  release   which files the instance needs and which the test client and the island lack     -> terrain/release/map.*.txt
  server    maps, vmaps, mmaps, then the checks (p1_server_maps.py)                          -> servermaps/server
  floor     every spawn of the source against the floor, corrected heights                   -> servermaps/floor.{csv,txt}, floor.json
  walk      which spawns are joined with the entrance by the navmesh                         -> servermaps/walk_floor.txt

Every step may be repeated. Hand-made data per instance: tools/dungeons/map_<map>.py. The client rows (Map, AreaTable, ...) are
made by d_map_rows.py. The tools of the island (K:/tmp/legion_step1/terrain/tools) are used as copies with our paths in them;
nothing is written into the island's stage.
"""
import collections
import csv
import glob
import importlib.util
import json
import os
import shutil
import sqlite3
import struct
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
import d_setup as D  # noqa: E402

JT = D.JOINT + "/terrain"                    # the island's terrain stage: read only
LOCK = "K:/tmp/pandaria_step2/.bake_lock"
MMAPS_LOCK = "K:/tmp/legion_step3/dungeons/.mmaps_lock"
WAGO = "K:/tmp/legion_step0/wago_735/"        # tables of Legion 7.3.5
BAKER = "K:/Dark-Chaos/dc-wotlkextensions/build/downport/Release/wxl-baker.exe"
RETAIL = "K:/UntouchedClients/World of Warcraft 12.07"
LISTFILE = "C:/Users/flori/AppData/Local/wxl-downport/community-listfile.csv"
RET = "K:/tmp/legion_step3/world/retail"      # tables of the local retail client (w_retail_tables.sh): read only
CASC = "K:/Dark-Chaos/wow.export-main/tools/casc-extract.js"
CSVS = "K:/Dark-Chaos/DarkChaos-255-Master/Custom/CSV DBC/"
BAKES = '"azsuna", "eye", "dalaran", "valsharah", "highmountain", "stormheim", "suramar", "brokenshore", "sea"'
PY = [sys.executable, "-B", "-X", "utf8"]
SKIP = (".bak", ".csv", ".txt", ".athb")


class M:
    """The instance: map, folder names, paths."""


def setup(map_id):
    M.map = map_id
    M.folder, M.zone, M.lo, M.hi = D.INFO[map_id]
    M.stage = D.stage_of(map_id)
    M.T = M.stage + "/terrain"
    M.S = M.stage + "/servermaps"
    M.R = M.stage + "/map_rows"
    for d in (M.T, M.S, M.R, M.T + "/logs", M.T + "/tools"):
        os.makedirs(d, exist_ok=True)
    spec = importlib.util.spec_from_file_location("map_data", "%s/dungeons/map_%d.py" % (HERE, map_id))
    M.d = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(M.d)
    M.dir = M.d.DIR                          # Blizzard's own folder name, also in our client
    old = M.T + "/bake/world"                # layout of the first runs
    if os.path.isdir(old):
        os.rename(M.T + "/bake", M.T + "/bake_")
        os.makedirs(M.T + "/bake")
        os.rename(M.T + "/bake_", M.T + "/bake/map")
        os.rename(M.T + "/work", M.T + "/bake/work_map")


def node_env():
    return dict(os.environ, NODE_OPTIONS="--require %s/tools/nocdn.js" % JT, RAID_W=M.T)


def run(cmd, log, show=30, ok=(0,)):
    """a program with its output in logs/<log>; stops here when it fails"""
    t = time.time()
    with open("%s/logs/%s.log" % (M.T, log), "w", encoding="utf-8") as fh:
        r = subprocess.run(cmd, env=node_env(), stdin=subprocess.DEVNULL, stdout=fh, stderr=subprocess.STDOUT, cwd=M.T)
    with open("%s/logs/%s.log" % (M.T, log), encoding="utf-8", errors="replace") as fh:
        text = fh.read()
    if show:
        print("\n".join("    " + x[:220] for x in text.rstrip().split("\n")[-show:]))
    assert r.returncode in ok, (log, r.returncode, "%s/logs/%s.log" % (M.T, log))
    print("  %s: %.0f s" % (log, time.time() - t), flush=True)
    return text


def tool(name, *subs):
    """a tool of the island as a copy with this instance's paths"""
    with open("%s/tools/%s" % (JT, name), encoding="utf-8") as fh:
        t = fh.read()
    if name not in ("mpq_read.py", "nocdn.js"):
        t = t.replace("K:/tmp/legion_step1/terrain", M.T).replace(BAKES, '"map",').replace("troll raid", M.dir.lower())
        t = t.replace(M.T + "/tools/nocdn.js", JT + "/tools/nocdn.js")
    for a, b in subs:
        assert a in t, (name, a)
        t = t.replace(a, b)
    out = "%s/tools/%s" % (M.T, name)
    with open(out, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(t)
    return out


def extract(how, out, log):
    """files of the local retail client; how: ["--listfile", <csv>, "--all"] or ["--names-file", <txt>] or ["--ids", "1,2"]"""
    os.makedirs(out, exist_ok=True)
    return run(["node", CASC, "extract", "--install", RETAIL, "--product", "wow", *how, "--out", out], log, 3)


def walk(root):
    for dp, _dn, fn in os.walk(root):
        for f in fn:
            yield os.path.relpath(os.path.join(dp, f), root).replace("\\", "/")


def link(src, dst):
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    if os.path.exists(dst):
        os.remove(dst)
    os.link(src, dst)


def rows(path):
    with open(path, encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


def write_csv(path, head, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, quoting=csv.QUOTE_ALL, lineterminator="\n")
        w.writerow(head)
        w.writerows(data)


# ---- client files ----------------------------------------------------------------------------------------------------
def bake():
    if os.path.exists(M.T + "/bake.done"):
        print("  done before (delete %s/bake.done to do it again)" % M.T)
        return
    for d in ("sandbox/Custom/CSV DBC", "sandbox/Custom/DBCs", "sandbox/_dbc", "data/_dbc", "bake"):
        os.makedirs("%s/%s" % (M.T, d), exist_ok=True)
    shutil.copyfile(JT + "/sandbox/Custom/CSV DBC/LoadingScreens.csv", M.T + "/sandbox/Custom/CSV DBC/LoadingScreens.csv")
    for f in os.listdir(JT + "/bake/_dbc"):      # decoded tables of the local client: Map, UiMap ...
        shutil.copyfile("%s/bake/_dbc/%s" % (JT, f), "%s/data/_dbc/%s" % (M.T, f))
    t = time.time()
    while True:
        try:
            os.mkdir(LOCK)
            break
        except FileExistsError:
            time.sleep(5)
    try:
        wait = time.time() - t
        run(["node", JT + "/tools/raid_bake.js", str(M.map), "--data-root", M.T + "/data", "--work", M.T + "/bake/work_map", "--out", M.T + "/bake/map",
             "--no-register"], "bake", 12)
    finally:
        os.rmdir(LOCK)
    with open(M.T + "/bake.done", "w") as fh:
        fh.write("%.0f s, waited %.0f s for the lock\n" % (time.time() - t - wait, wait))


def height():
    for f in ("wxl-terrain-height-textures.txt", "wxl-terrain-height.athb"):
        if not os.path.exists("%s/bake/map/%s" % (M.T, f)):
            print("  no ground texture of this map has a height map")
            return
    os.makedirs(M.T + "/casc_extra", exist_ok=True)
    t = tool("height_maps.py", ("wxl-terrain-height.brokenisles.athb", "wxl-terrain-height.map.athb"))
    run([*PY, t], "height")
    if os.path.getsize(M.T + "/casc_extra/list_more.csv"):
        extract(["--listfile", M.T + "/casc_extra/list_more.csv", "--all"], M.T + "/casc_extra/out", "height_extract")
        run([*PY, t], "height2", 3)


# a ground picture that is not DXT1 (1651: tileset/generic/black.blp has a palette) gets a mask without any shine
FLAT_SHINE = (
    '    assert b[:4] == b"BLP2" and b[8] == 2 and b[9] == 0, p\n',
    '    if b[8] != 2 or b[9]:\n'
    '        w, h = struct.unpack_from("<2I", b, 12)\n'
    '        ns = [max(1, (w >> i) + 3 >> 2) * max(1, (h >> i) + 3 >> 2) * 16 if max(w, h) >> i else 0 for i in range(16)]\n'
    '        no = [148 + 1024 + sum(ns[:i]) if ns[i] else 0 for i in range(16)]\n'
    '        out = bytearray(b[:148]) + bytearray(1024 + sum(ns))\n'
    '        out[8:12] = bytes((2, 8, 1, 1))\n'
    '        struct.pack_into("<16I", out, 20, *no)\n'
    '        struct.pack_into("<16I", out, 84, *ns)\n'
    '        return bytes(out)\n')


def shine():
    t = tool("shine_masks.py", FLAT_SHINE)
    run([*PY, t, "plan"], "shine_plan")
    if os.path.getsize(M.T + "/shine/names.txt") > 1:
        extract(["--names-file", M.T + "/shine/names.txt"], M.T + "/shine/raw", "shine_extract")
        run([*PY, t, "build"], "shine_build")


# a chunk with a real water beside a fog (Darkheart Thicket has one): only the fog's layer goes, not the assertion's stop
BESIDE_FOG = (
    ("assert len(fog) == len(mine), (t, c, mine)      # never a real water beside a fog in one chunk",
     "keep = [bytes(d[o + f + 24 * q:o + f + 24 * q + 24]) for q, r in enumerate(mine) if r[1] not in FOG]"),
    ("struct.pack_into(\"<2I\", d, o + 12 * c, 0, 0); gone += len(fog)",
     "d[o + f:o + f + 24 * len(keep)] = b\"\".join(keep); struct.pack_into(\"<2I\", d, o + 12 * c, f if keep else 0, len(keep)); gone += len(fog)"))


def liquid():
    os.makedirs(M.T + "/liquid", exist_ok=True)
    run(["node", tool("liquid_layers.js"), M.T + "/liquid_layers.json"], "liquid_layers")
    t = tool("wmo_liquids.py")
    run([*PY, t, "list"], "liquid_wmo")
    run(["node", tool("wmo_liquids.js")], "liquid_wmo_retail")
    run([*PY, t, "compare"], "liquid_wmo_compare")
    run([*PY, tool("liquid_map.py", ("bake/[a-v]*/", "bake/map/"))], "liquid_map")
    run([*PY, tool("liquids.py"), "map"], "liquid_depth")
    run([*PY, tool("liquid_fix.py", ('pilot = b in ("azsuna", "eye")', "pilot = False"), *BESIDE_FOG)], "liquid_fix")


def indoor():
    tool("mpq_read.py")
    run(["node", tool("census.js"), M.T + "/census.json"], "census")
    with open(M.T + "/census.json", encoding="utf-8") as fh:
        tiles = sorted(json.load(fh)["tiles"])
    with open(M.T + "/zone_tiles.json", "w", encoding="utf-8") as fh:
        json.dump({"map": tiles}, fh)
    t = tool("wmo_minimaps.py")
    run([*PY, t, "plan"], "indoor_plan")
    if os.path.getsize(M.T + "/wmo_minimaps/names.txt") > 1:
        extract(["--names-file", M.T + "/wmo_minimaps/names.txt"], M.T + "/wmo_minimaps/raw", "indoor_extract")
    run([*PY, t, "build"], "indoor_build")


def screen():
    """our picture is loadscreen<folder>.blp; the client adds "wide" to the name on wide screens. Retail has the wide one only."""
    out = M.T + "/screen"
    shutil.rmtree(out, ignore_errors=True)
    r = next(r for r in rows(M.T + "/data/_dbc/Map.csv") if r["ID"] == str(M.map))
    s = next(s for s in rows(M.T + "/data/_dbc/LoadingScreens.csv") if s["ID"] == r["LoadingScreenID"])
    ids = [s[k] for k in ("NarrowScreenFileDataID", "WideScreenFileDataID", "MainImageFileDataID", "WideScreen169FileDataID") if int(s[k])]
    extract(["--ids", ",".join(ids)], out + "/raw", "screen")
    got = sorted(walk(out + "/raw"))
    print("  screen", s["ID"], ids, got)
    wide = "%s/raw/%s" % (out, got[-1])
    b = "%s/out/interface/glues/loadingscreens/loadscreen%s" % (out, M.dir.lower())
    link(wide, b + "wide.blp")
    link(wide if len(got) == 1 else "%s/raw/%s" % (out, got[0]), b + ".blp")
    with open(wide, "rb") as fh:
        h = fh.read(20)
    print("  picture", h[:4], "encoding", list(h[8:12]), struct.unpack_from("<2I", h, 12))


def sky_names():
    """{Legion's LightSkybox id: (name of the model as in our table, flags)} of the map's Light rows in 7.3.5"""
    par = {int(r["LightParamsID_%d" % k]) for r in rows(WAGO + "Light.csv") if int(r["ContinentID"]) == M.map for k in range(8)}
    box = {int(r["LightSkyboxID"]) for r in rows(WAGO + "LightParams.csv") if int(r["ID"]) in par} - {0}
    want = [r for r in rows(WAGO + "LightSkybox.csv") if int(r["ID"]) in box and r["Name"]]
    label = {r["SkyboxFileDataID"]: r for r in want if "\\" not in r["Name"] and "/" not in r["Name"]}      # "Argus stage 2": the file number tells
    if label:
        with open(LISTFILE, encoding="utf-8", errors="replace") as fh:
            for i, _s, p in (x.strip().partition(";") for x in fh):
                if i in label:
                    label[i]["Name"] = p.replace("/", "\\")
    return {int(r["ID"]): (os.path.splitext(r["Name"].lower())[0] + ".mdx", int(r["Flags"]) & 7) for r in want}


def sky():
    """the route of w_skyboxes_bake.sh: model out of the local client, wxl-baker, then what the baker missed"""
    ours = {r["Name"].lower() for r in rows(CSVS + "LightSkybox.csv")}
    d, want = M.T + "/sky", sorted(os.path.splitext(n)[0].replace("\\", "/") + ".m2" for n, _f in sky_names().values() if n not in ours)
    shutil.rmtree(d, ignore_errors=True)
    if not want:
        print("  Legion's lights of this map name no sky model that we lack")
        return
    os.makedirs(d + "/baked")
    for k in range(1, 5):
        with open(d + "/get.txt", "w", encoding="utf-8", newline="\n") as fh:
            fh.write("\n".join(want) + "\n")
        extract(["--names-file", d + "/get.txt"], d + "/modern", "sky_extract%d" % k)
        if k == 1:
            shutil.copyfile(d + "/get.txt", d + "/models.txt")
        text = run([BAKER, "--in", d + "/modern", "--out", d + "/baked", "--deps", "--no-update", "--listfile", LISTFILE, "--list", d + "/models.txt"],
                   "sky_bake%d" % k, 0, (0, 1))           # 1: something was missing
        want = sorted({x.split(None, 1)[1].strip() for x in text.split("\n") if x.startswith("  MISS")})
        if not want:
            break
    print("  still missing:", want[:9])
    for rel in walk(d + "/modern"):
        if rel.lower().endswith((".skin", ".anim", ".blp")) and not os.path.exists("%s/baked/%s" % (d, rel)):
            link("%s/modern/%s" % (d, rel), "%s/baked/%s" % (d, rel))
    n = collections.Counter(x.rsplit(".", 1)[-1] for x in walk(d + "/baked"))
    print("  sky models:", dict(n), round(sum(os.path.getsize("%s/baked/%s" % (d, x)) for x in walk(d + "/baked")) / 1e6, 1), "MB")


def art():
    """floors of the map window (Interface/WorldMap/<art>/<art><floor>_1..12.blp), group finder and journal pictures. A map
    without FLOORS keeps the bake's <art>1..12.blp."""
    out = M.T + "/art"
    shutil.rmtree(out + "/out", ignore_errors=True)
    want = {}
    if M.d.FLOORS:
        ui = {r["UiMapID"]: r["UiMapArtID"] for r in rows(RET + "/UiMapXMapArt.csv") if r["PhaseID"] == "0"}
        for floor, (uimap, _n) in M.d.FLOORS.items():
            t = [r for r in rows(RET + "/UiMapArtTile.csv") if r["UiMapArtID"] == ui[str(uimap)]]
            assert len(t) == 12, (uimap, len(t))
            for r in t:
                want["Interface/WorldMap/%s/%s%d_%d.blp" % (M.d.ART, M.d.ART, floor, int(r["RowIndex"]) * 4 + int(r["ColIndex"]) + 1)] = r["FileDataID"]
    retail = getattr(M.d, "ART_RETAIL", {"": M.d.ART})     # Blizzard's name in finder and journal where it is not ART; "lfgicon": of the icon, "ui-lfg-background": of the finder's background
    names = {n: "interface/" + n % retail.get(n.split("/")[1][:-3], retail[""]).lower() + ".blp" for n in (
        "lfgframe/lfgicon-%s", "lfgframe/ui-lfg-background-%s", "encounterjournal/ui-ej-background-%s",
        "encounterjournal/ui-ej-lorebg-%s", "encounterjournal/ui-ej-dungeonbutton-%s")}
    with open(LISTFILE, encoding="utf-8", errors="replace") as fh:
        ids = {p.strip().lower(): i for i, _s, p in (x.partition(";") for x in fh) if p.lower().startswith("interface/")}
    for n, p in names.items():
        if p in ids:
            a, b = n.replace("ui-ej-background", "UI-EJ-BACKGROUND").replace("lfgicon", "LFGIcon").replace("ui-lfg-background", "UI-LFG-BACKGROUND").split("/")
            want["Interface/%s/%s.blp" % ({"lfgframe": "LFGFrame", "encounterjournal": "EncounterJournal"}[a], b % M.d.ART)] = ids[p]
        else:
            print("  not in the list of file names:", p)
    extract(["--ids", ",".join(sorted(set(want.values())))], out + "/raw", "art")
    have, kinds = {os.path.basename(f)[:-4]: f for f in walk(out + "/raw")}, collections.Counter()
    for p, i in want.items():
        with open("%s/raw/%s" % (out, have[i]), "rb") as fh:
            h = fh.read(20)
        kinds[os.path.basename(p).split("-")[0] if "-" in p else "map", *h[8:12], *struct.unpack_from("<2I", h, 12)] += 1
        link("%s/raw/%s" % (out, have[i]), "%s/out/%s" % (out, p))
    print("  pictures", len(want), dict(kinds))


def minimap_dir():
    """folder of the outdoor minimap tiles: Blizzard's own, or a short one where <folder>\\map00_00.blp has more than 39 characters"""
    return M.dir if len(M.dir) <= 26 else "dc%d" % M.map


def solid(root):
    """SOLID of the data file: buildings whose placement (MODF) carries flag 1, "destroyable". The client and the vmap extractor leave
    those to an object of the server, so 1492's ship was missing in both; without the flag it is a building like any other."""
    n = 0
    for f in glob.glob("%s/world/maps/%s/*.adt" % (root, M.dir)) if getattr(M.d, "SOLID", ()) else ():
        with open(f, "rb") as fh:
            b = bytearray(fh.read())
        at, i = {}, 0
        while i + 8 <= len(b):
            at.setdefault(bytes(b[i:i + 4])[::-1], (i + 8, struct.unpack_from("<I", b, i + 4)[0]))
            i += 8 + struct.unpack_from("<I", b, i + 4)[0]
        old = n
        for k in range(at[b"MODF"][0], sum(at[b"MODF"]), 64) if b"MODF" in at else ():
            o = at[b"MWMO"][0] + struct.unpack_from("<I", b, at[b"MWID"][0] + 4 * struct.unpack_from("<I", b, k)[0])[0]
            if b[k + 56] & 1 and os.path.basename(b[o:b.index(b"\0", o)].decode().replace("\\", "/")).lower() in M.d.SOLID:
                b[k + 56] &= 0xFE
                n += 1
        if n > old:                                  # the bake's file is a hard link: a new file takes its place
            with open(f + ".tmp", "wb") as fh:
                fh.write(b)
            os.replace(f + ".tmp", f)
    return n


def client():
    src, new = M.T + "/bake/map", M.T + "/client_new"
    shutil.rmtree(new, ignore_errors=True)       # hard links and one rewritten file, made here only
    n = collections.Counter()
    for rel in walk(src):
        if rel.lower().endswith(SKIP) or rel.lower().startswith(("custom/", "interface/worldmap/") if M.d.FLOORS else "custom/"):
            continue
        link("%s/%s" % (src, rel), "%s/%s" % (new, rel))
        n["files of the bake"] += 1
    for name, root in (("shine masks", "/shine/out"), ("liquids repaired", "/liquid/new")):
        for rel in walk(M.T + root):
            if os.path.exists("%s/%s" % (new, rel)):
                link("%s%s/%s" % (M.T, root, rel), "%s/%s" % (new, rel))
                n[name] += 1
    for name, root in (("height maps", "/casc_extra/out"), ("loading screens", "/screen/out"), ("sky models", "/sky/baked"), ("map window, finder, journal", "/art/out"), ("plants", "/ground_effects/baked")):
        for rel in walk(M.T + root):
            if not os.path.exists("%s/%s" % (new, rel)):
                link("%s%s/%s" % (M.T, root, rel), "%s/%s" % (new, rel))
                n[name] += 1
    n["buildings made solid"] += solid(new)
    trs = new + "/textures/minimap/md5translate.trs"
    text = b""
    if os.path.exists(trs):
        with open(trs, "rb") as fh:
            text = fh.read().replace(b"\r\n", b"\n").rstrip(b"\n") + b"\n"
        os.remove(trs)
    if minimap_dir() != M.dir and os.path.isdir("%s/textures/minimap/%s" % (new, M.dir)):
        os.rename("%s/textures/minimap/%s" % (new, M.dir), "%s/textures/minimap/%s" % (new, minimap_dir()))
        text = text.replace(b"\t" + M.dir.encode() + b"\\", b"\t" + minimap_dir().encode() + b"\\")
    for rel in walk(M.T + "/wmo_minimaps/tiles"):
        link("%s/wmo_minimaps/tiles/%s" % (M.T, rel), "%s/textures/minimap/%s" % (new, rel))
        n["indoor minimap tiles"] += 1
    if os.path.exists(M.T + "/wmo_minimaps/md5translate_add.trs"):
        with open(M.T + "/wmo_minimaps/md5translate_add.trs", "rb") as fh:
            text += fh.read().rstrip(b"\n") + b"\n"
    os.makedirs(os.path.dirname(trs), exist_ok=True)
    with open(trs, "wb") as fh:
        fh.write(text.replace(b"\n", b"\r\n"))
    out = sorted(walk(new))
    have = {f.lower() for f in out}
    assert len(have) == len(out), "two files with one name"
    pairs = [x.split("\t") for x in text.decode("latin1").split("\n") if "\t" in x]
    assert all(len(b.strip()) <= 39 for _a, b in pairs), "the client keeps 39 characters of a minimap file's name"
    lost = [b for _a, b in pairs if ("textures/minimap/" + b.replace("\\", "/")).strip().lower() not in have]
    d = "world/maps/%s/%s" % (M.dir, M.dir)
    with open("%s/%s.wdt" % (new, d.lower() if d.lower() + ".wdt" in out else d), "rb") as fh:
        wdt = fh.read()
    at = wdt.index(b"NIAM") + 8
    flagged = {(k % 64, k // 64) for k in range(4096) if struct.unpack_from("<I", wdt, at + 8 * k)[0] & 1}
    tiles = {tuple(map(int, f[:-4].split("_")[-2:])) for f in out if f.endswith(".adt")}
    res = {"files": len(out), **n, "minimap lines": len(pairs), "minimap files missing": lost, "tiles": len(tiles), "tiles flagged in the WDT": len(flagged)}
    with open(M.T + "/client_stage.json", "w", encoding="utf-8") as fh:
        json.dump(res, fh, indent=1)
    print(" ", json.dumps(res))
    assert not lost and flagged == tiles, (lost[:3], sorted(flagged ^ tiles)[:5])
    shutil.rmtree(M.T + "/client", ignore_errors=True)
    os.rename(new, M.T + "/client")
    pictures()
    sizes()


def pictures():
    """models that lost their glow or second layer in the conversion are converted again (p1_model_pictures.py); part of client"""
    import p1_model_pictures as P
    if not P.scan(M.T, M.T + "/client")[0]:
        return
    while True:                                  # one bake at a time on this machine
        try:
            os.mkdir(LOCK)
            break
        except FileExistsError:
            time.sleep(5)
    try:
        P.fix(M.T)
    finally:
        os.rmdir(LOCK)


def sizes():
    """buildings that Legion places in a size of their own become copies in that size (p1_sized_buildings.py); part of client"""
    import p1_sized_buildings as P
    P.LIST = M.T + "/sized_buildings.json"
    P.make(M.T + "/client")


def check():
    tool("mpq_read.py")
    run([*PY, tool("tree_check.py")], "check")
    run([*PY, "K:/tmp/pandaria_step2/release14/grey96.py", M.T + "/client"], "check_white")
    import p1_model_pictures as P
    import p1_sized_buildings as Z
    lost = P.scan(M.T, M.T + "/client")[0]
    left = {k: v for k, v in getattr(M.d, "PICTURES_LOST", {}).items() if k in lost}      # {model: why it has to stay so}
    for k, v in sorted(left.items()):
        print("  fewer pictures than retail, looked at by hand: %s: %s" % (k, v))
    lost = sorted(set(lost) - set(left))
    assert not lost, ("CHECK FAILED: models that lost a picture (step client, terrain/pictures/fixed.json)", len(lost), lost[:5])
    assert Z.check(M.T + "/client"), "CHECK FAILED: buildings with a size of their own"


def ground_base():
    """our tables plus the staged rows of the island and of the other instances, so that no id is given twice"""
    for t in ("GroundEffectTexture", "GroundEffectDoodad"):
        r = rows(CSVS + t + ".csv")
        have = {x["ID"] for x in r}
        more = [JT + "/ground_effects/csv/%s.csv" % t] + sorted(glob.glob(os.path.dirname(M.stage) + "/*/terrain/ground_effects/csv/%s.csv" % t))
        for f in more:
            if os.path.exists(f) and not f.replace("\\", "/").startswith(M.stage + "/"):
                for x in rows(f):
                    if x["ID"] not in have:
                        have.add(x["ID"])
                        r.append(x)
        write_csv(M.T + "/ground_effects/base/%s.csv" % t, list(r[0]), [list(x.values()) for x in r])


def plants():
    ground_base()
    tool("mpq_read.py")
    seen, tree = M.T + "/client_check.json", M.T + "/client_stage.json"      # which effects the tiles use: counted by the step check
    if not os.path.exists(seen) or os.path.getmtime(seen) < os.path.getmtime(tree):
        run([*PY, tool("tree_check.py")], "check")
    t = tool("ground_effects.py", (CSVS, M.T + "/ground_effects/base/"))
    run([*PY, t, "plan"], "plants_plan")
    shutil.rmtree(M.T + "/ground_effects/baked", ignore_errors=True)
    if os.path.getsize(M.T + "/ground_effects/modern_names.txt") > 1:
        run(["bash", tool("bake_detail.sh")], "plants_bake")
    run([*PY, t, "rows"], "plants_rows")
    client()


def release():
    for t in ("GroundEffectDoodad", "GroundEffectTexture"):
        r = rows(M.T + "/ground_effects/base/%s.csv" % t)
        new = rows(M.T + "/ground_effects/csv/%s.csv" % t)
        write_csv(M.T + "/ground_effects/all/%s.csv" % t, list(r[0]), [list(x.values()) for x in r + new])
    for f in ("mpq_read.py", "tree_check.py"):
        tool(f)
    t = tool("release_files.py", ('zone["azsuna"] += zone.pop("eye")', "pass"),
             ('"azsuna", "dalaran", "valsharah", "highmountain", "stormheim", "suramar", "brokenshore", "sea"', '"map"'),
             (CSVS + "GroundEffectDoodad.csv", M.T + "/ground_effects/all/GroundEffectDoodad.csv"),
             ('not p.startswith("interface/")', 'not p.startswith(("interface/", "environments/stars/"))'),
             ('W + "ground_effects/csv/GroundEffectTexture.csv"', 'W + "ground_effects/all/GroundEffectTexture.csv"'),
             ("world/maps/dcbrokenisles/dcbrokenisles_%s.adt", "world/maps/%s/%s_%%s.adt" % ((M.dir.lower(),) * 2)),
             ('seen |= {"textures/minimap/dcbrokenisles/map%s_%s.blp" % tuple("%02d" % int(v) for v in t.split("_")) for t in zone[z]}',
              'seen |= {p for p in real if p.startswith("textures/minimap/%s/")}' % minimap_dir().lower()))
    run([*PY, t], "release")
    isl = {f.lower(): os.path.getsize("%s/client/%s" % (JT, f)) for f in walk(JT + "/client")}
    n = collections.Counter()
    with open(M.T + "/release/map.lacks.txt", encoding="utf-8") as fh, open(M.T + "/release/map.own.txt", "w", encoding="utf-8", newline="\n") as own:
        for x in fh:
            p, size, _a = x.rstrip("\n").split("\t")
            k = "in the island's tree too" if isl.get(p.lower()) == int(size) else "in the island's tree, other size" if p.lower() in isl else "only here"
            n[k] += 1
            n[k + " MB"] += int(size) / 1e6
            if k != "in the island's tree too":
                own.write(x)
    print("  files the test client lacks:", {k: round(v) for k, v in n.items()})


# ---- server files ----------------------------------------------------------------------------------------------------
def server_module():
    import p1_server_maps as P
    P.MAP, P.FOLDER, P.NAME, P.CLIENT, P.W, P.SET, P.GENTLE = M.map, M.dir, M.d.NAME, M.T + "/client", M.S, "server", {}
    # holes and links are lists of the island; an instance has its own or none
    P.HOLES, P.LINKS_FILE = M.T + "/holes_retail.json", M.T + "/links.json"
    if not os.path.exists(P.HOLES):
        P.ground_pieces = lambda _buildings: None
    return P


def scale_buildings(path):
    """WMO_SCALE of the data file: since Legion a building's placement (MODF, last two bytes) carries a size, 1024 = as built. Our
    client draws it, the vmap extractor writes 1.0: this puts the size into the extractor's list, for the building and what stands in it."""
    size = {}
    for p in glob.glob("%s/client/world/maps/%s/*.adt" % (M.T, M.dir)):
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
    print("  buildings with a size of their own: %d, models in them: %d" % tuple(n))


def server():
    P = server_module()
    plain = P.run
    if getattr(M.d, "WMO_SCALE", False):
        P.run = lambda cmd, cwd, log: ("assembler" in cmd[0] and scale_buildings(cwd + "/Buildings/dir_bin"), plain(cmd, cwd, log))
    P.maps()
    P.vmaps()

    def with_links(cmd, cwd, log):                    # OFFMESH of the data file into the generator's own list
        if "mmaps_generator" in cmd[0] and M.d.OFFMESH:
            f = cwd + "/mmaps-config.yaml"
            with open(f, encoding="utf-8") as fh:
                t = fh.read()
            assert t.count("  offmeshConnections:\n") == 1
            add = "".join('    - "%d %d,%d (%.3f %.3f %.3f) (%.3f %.3f %.3f) %.1f"\n' % (
                M.map, 32 - a[1] / 533.33333, 32 - a[0] / 533.33333, *a, *b, r) for a, b, r in M.d.OFFMESH)
            with open(f, "w", encoding="utf-8", newline="\n") as fh:
                fh.write(t.replace("  offmeshConnections:\n", "  offmeshConnections:\n" + add))
        plain(cmd, cwd, log)

    P.run, P.LOCK = with_links, MMAPS_LOCK            # one navmesh of a five-man at a time
    while True:
        try:
            P.mmaps(6, None)
            break
        except FileExistsError:                       # another session holds the lock
            time.sleep(5)
    P.report()
    P.check()
    walk_tool()
    run([*PY, tool("mm_limits.py")], "mm_limits")


def walk_tool():
    return tool("walk_check.py", ("allow=1 | 4 | 8", "allow=1 | 4 | 8 | 16"), ("K:/tmp/legion_step1/servermaps/", M.S + "/"), ("%s/mmaps/1220%02d%02d.mmtile", "%%s/mmaps/%d%%02d%%02d.mmtile" % M.map),
                ('open("K:/tmp/legion_step3/world/map_rows/AreaTable.csv"', 'open("%s/AreaTable.csv"' % M.R),
                ('os.path.exists("K:/tmp/legion_step3/world/map_rows/AreaTable.csv")', 'os.path.exists("%s/AreaTable.csv")' % M.R))


def source_db():
    """the instance's spawns before the floor step's corrections (d_build.py leaves them), else its database, else the dump"""
    raw, own = M.stage + "/db/floor_raw.sqlite", M.stage + "/db/legion548.sqlite"
    return raw if os.path.exists(raw) and os.path.exists(own) else own if os.path.exists(own) else "K:/tmp/legion_step0/db/bfa.sqlite"


def spawns():
    """every creature and object of the map in the source, plus the points of the instance's data file"""
    path = source_db()
    db = sqlite3.connect("file:%s?mode=ro" % path, uri=True)
    out = []
    for kind, t in (("creature", "creature"), ("object", "gameobject")):
        cols = {r[1] for r in db.execute("PRAGMA table_info(%s_template)" % t)}
        extra = ", IFNULL(t.InhabitType, 3)" if "InhabitType" in cols and kind == "creature" else ", t.type" if kind == "object" else ", 3"
        area = "c.areaId" if "areaId" in {r[1] for r in db.execute("PRAGMA table_info(%s)" % t)} else "0"
        for g, e, n, x, y, z, a, c in db.execute("SELECT c.guid, c.id, t.name, c.position_x, c.position_y, c.position_z, %s%s FROM %s c "
                                                  "LEFT JOIN %s_template t ON t.entry = c.id WHERE c.map = %d" % (area, extra, t, t, M.map)):
            out.append(dict(kind=kind, cls="type %s" % c if kind == "object" else "flyer" if int(c or 3) & 4 else "swimmer" if int(c or 3) == 2 else "npc", entry=e, name=n or "?", guid=g, pt="",
                            x=float(x), y=float(y), z=float(z), area=a, map=M.map, note=""))
    for n, (x, y, z, *_o) in M.d.POINTS.items():
        out.append(dict(kind="point", cls="own", entry=0, name=n, guid=0, pt="", x=x, y=y, z=z, area=None, map=M.map, note=""))
    return out


def used_floor():
    """The corrections that are in the instance's database already: d_build.py leaves the file it used as db/floor_used.json. The
    rows look right because of them, so the step has to hand them on."""
    used, now = M.stage + "/db/floor_used.json", M.S + "/floor.json"
    if source_db() != M.stage + "/db/legion548.sqlite":
        return {"inhabit": {}, "spawns": []}
    if not os.path.exists(used) and os.path.exists(now) and os.path.getmtime(now) < os.path.getmtime(source_db()):
        used = now                               # a database from before 12-24 02:00
    if not os.path.exists(used):
        return {"inhabit": {}, "spawns": []}
    with open(used, encoding="utf-8") as fh:
        return json.load(fh)


def floor():
    import numpy as np
    import p1_floor_check as F
    F.MAP, F.SRV = M.map, M.S + "/server"
    pts = spawns()
    tiles = {}
    for p in glob.glob("%s/maps/%d????.map" % (F.SRV, M.map)):
        n = os.path.basename(p)[len(str(M.map)):-4]
        tiles[int(n[:2]), int(n[2:])] = F.Tile(p)
    hits = F.model_floors(np.array([[p["x"], p["y"], p["z"]] for p in pts], float))
    keys = ["kind", "cls", "entry", "name", "guid", "pt", "x", "y", "z", "terrain", "floor", "on", "off", "water", "area", "garea", "tile", "note", "state"]
    for p, h in zip(pts, hits):
        t = tiles.get((int(32 - p["x"] / F.GRID), int(32 - p["y"] / F.GRID)))
        p.update(terrain=None, water=None, garea=None, floor=None, off=None, on="", tile=bool(t))
        if t:
            p["terrain"], p["water"], p["garea"] = t.at(p["x"], p["y"])
            f = [(z, n) for z, n in h] + ([(p["terrain"], "terrain")] if p["terrain"] is not None else [])
            if f:
                p["floor"], p["on"] = min(f, key=lambda q: abs(q[0] - p["z"]))
                p["off"] = p["z"] - p["floor"]
        o = p["off"]
        p["state"] = "outside the tiles" if not t else "no floor at all" if o is None else "ok" if abs(o) <= M.d.LIMIT else \
            "in water" if p["water"] is not None and o > 0 and p["z"] <= p["water"] + 1.5 else "above" if o > 0 else "below"
    tab = collections.Counter((p["kind"], p["cls"], p["state"]) for p in pts)
    lines = ["Floor check of map %d %s: %d points of %s, limit %.1f yd" % (M.map, M.d.NAME, len(pts), source_db(), M.d.LIMIT), ""]
    lines += ["%-10s %-9s %-18s %d" % (*k, v) for k, v in sorted(tab.items())]
    for p in sorted(pts, key=lambda p: (p["state"], p["kind"], p["entry"], str(p["guid"]))):
        if p["state"] != "ok" or p["kind"] == "point":
            lines.append("%-15s %-9s %-7s %7s %-34s guid %-10s (%.1f, %.1f, %.1f) %s%s" % (
                p["state"], p["kind"], p["cls"], p["entry"], p["name"][:34], p["guid"], p["x"], p["y"], p["z"],
                "" if p["floor"] is None else "floor %.2f (%s) off %+.1f" % (p["floor"], p["on"][:44], p["off"]),
                "" if p["water"] is None else " water %.1f" % p["water"]))
    fix = {"inhabit": {}, "spawns": []}
    home = collections.defaultdict(list)
    for p in pts:
        if p["kind"] == "creature":
            home[p["entry"], p["name"], p["cls"]].append(p["water"] is None or p["water"] < p["z"] - 1)
        z = getattr(M.d, "SETZ", {}).get(p["entry"])
        if z is not None and p["kind"] == "creature" and p["state"] != "ok":
            fix["spawns"].append({"table": "creature", "entry": p["entry"], "x": round(p["x"], 2), "y": round(p["y"], 2),
                                  "why": "%s, %.1f yd %s the floor, put on it by hand" % (p["name"], abs(p["off"]), p["state"]), "z": z})
        elif p["kind"] != "point" and p["cls"] not in ("flyer", "type 11", "type 35") and p["state"] in ("above", "below", "no floor at all") and p["entry"] not in M.d.FLOATS:
            f = {"table": "creature" if p["kind"] == "creature" else "gameobject", "entry": p["entry"], "x": round(p["x"], 2), "y": round(p["y"], 2)}
            if p["floor"] is None or abs(p["off"]) > 10:
                f.update(why="%s, %s" % (p["name"], "no floor under it" if p["floor"] is None else "nearest floor %.0f yd away" % abs(p["off"])), drop=True)
            else:
                f.update(why="%s, %.1f yd %s the floor" % (p["name"], abs(p["off"]), p["state"]), z=round(p["floor"], 2))
            fix["spawns"].append(f)
    for (e, n, c), dry in sorted(home.items()):
        if c == "swimmer" and any(dry):
            fix["inhabit"][str(e)] = [3, "%s: source has 'water only' (InhabitType 2), but %d of %d stand on dry ground" % (n, sum(dry), len(dry))]
    key = lambda f: (f["table"], f["entry"], round(f["x"]), round(f["y"]))  # noqa: E731
    new, old, back = {key(f) for f in fix["spawns"]}, used_floor(), 0
    here = {("creature" if p["kind"] == "creature" else "gameobject", p["entry"], round(p["x"]), round(p["y"])) for p in pts}
    for f in old["spawns"]:                      # corrected before; FLOATS takes one back, also a creature that was left out
        if key(f) not in new and f["entry"] not in M.d.FLOATS and (f.get("drop") or key(f) in here):
            fix["spawns"].append(f)
            back += 1
    fix["inhabit"] = {**old["inhabit"], **fix["inhabit"]}
    was = {"inhabit": {}, "spawns": []}
    if os.path.exists(M.S + "/floor.json"):
        with open(M.S + "/floor.json", encoding="utf-8") as fh:
            was = {**was, **json.load(fh)}
        shutil.copyfile(M.S + "/floor.json", M.S + "/floor.last.json")
    now = {key(f): (f.get("drop"), f.get("z")) for f in fix["spawns"]}
    lost = ["%s %s at %s, %s (%s)" % (f["table"], f["entry"], f["x"], f["y"], f.get("why")) for f in was["spawns"] if key(f) not in now]
    lost += ["%s %s: another height, %s -> %s" % (f["table"], f["entry"], f.get("z"), now[key(f)][1]) for f in was["spawns"]
             if key(f) in now and not f.get("drop") and abs((f.get("z") or 0) - (now[key(f)][1] or 0)) > 0.5]
    lost += ["movement kind of %s" % e for e in was["inhabit"] if e not in fix["inhabit"]]
    with open(M.S + "/floor.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump(fix, fh, indent=1, ensure_ascii=False)
    with open(M.S + "/floor.csv", "w", encoding="utf-8", newline="") as fh:         # as they will stand: with the corrections
        w = csv.DictWriter(fh, keys)
        w.writeheader()
        for p in pts:
            drop, z = now.get(("creature" if p["kind"] == "creature" else "gameobject", p["entry"], round(p["x"]), round(p["y"])), (None, None))
            if not drop:
                w.writerow({k: ("" if v is None else round(v, 2) if isinstance(v, float) else v) for k, v in ((k, z if k == "z" and z is not None else p[k]) for k in keys)})
    lines += ["", "floor.json: %d movement kinds, %d spawns, %d of them corrected before" % (len(fix["inhabit"]), len(fix["spawns"]), back)]
    if lost:                                     # a height set by hand belongs into SETZ
        lines += ["In the last floor.json (now floor.last.json) and not found again:"] + ["  " + x for x in lost]
    with open(M.S + "/floor.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")
    print("\n".join("  " + x[:230] for x in (lines if len(lines) < 91 else lines[:60] + ["..."] + lines[-30:])))


def walk_step():
    a = [tuple(map(int, os.path.basename(p)[:-4].split("_")[-2:])) for p in glob.glob("%s/client/world/maps/%s/*.adt" % (M.T, M.dir))]
    box = "%d,%d-%d,%d" % (min(x for x, _y in a), min(y for _x, y in a), max(x for x, _y in a), max(y for _x, y in a))
    t = run([*PY, walk_tool(), box, M.S + "/floor.csv"], "walk", 0)
    with open(M.S + "/walk_floor.txt", encoding="utf-8") as fh:
        print("\n".join("  " + x.rstrip()[:200] for x in fh if x.startswith(("part", "on no")) or "polygons," in x)[:3000])
    spec = importlib.util.spec_from_file_location("walk_check_%d" % M.map, M.T + "/tools/walk_check.py")
    w = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(w)
    m = w.Mesh(a)
    for a_, b_, _r in M.d.OFFMESH:                  # the links are in the mesh, but not among its ordinary polygons
        i, j = m.find(*a_, 2, 1), m.find(*b_, 2, 1)
        assert i is not None and j is not None, ("a link ends beside the mesh", a_, b_, i, j)
        m.join(i, j)
    start = m.root(m.find(*M.d.POINTS["arrival"][:3]))
    size = collections.Counter(m.root(i) for i, p in enumerate(m.poly) if p)
    print("  part of the arrival point: %d polygons" % size[start])
    for r in rows(M.S + "/floor.csv"):
        if r["kind"] == "point" or int(r["entry"]) in M.d.BOSSES:
            i = m.find(float(r["x"]), float(r["y"]), float(r["z"]))
            print("  %-28s %7s (%s, %s, %s) %s" % (r["name"], r["entry"], r["x"], r["y"], r["z"], "on no polygon" if i is None else
                  "joined with the arrival" if m.root(i) == start else "in another part, %d polygons" % size[m.root(i)]))


STEPS = {"bake": bake, "height": height, "shine": shine, "liquid": liquid, "indoor": indoor, "screen": screen, "sky": sky, "art": art, "client": client, "check": check,
         "plants": plants, "check2": check, "release": release, "server": server, "floor": floor, "walk": walk_step}


def main():
    if os.name == "nt":                               # somebody works at this PC: we and all our programs below normal priority
        import ctypes
        k = ctypes.WinDLL("kernel32")
        k.GetCurrentProcess.restype = ctypes.c_void_p
        assert k.SetPriorityClass(ctypes.c_void_p(k.GetCurrentProcess()), 0x4000)
    setup(int(sys.argv[1]))
    for s in STEPS if sys.argv[2] == "all" else sys.argv[2:]:
        t = time.time()
        print("== %d %s" % (M.map, s), flush=True)
        STEPS[s]()
        with open(M.stage + "/map_steps.txt", "a", encoding="utf-8") as fh:
            fh.write("%s\t%s\t%.0f s\n" % (time.strftime("%Y-%m-%d %H:%M:%S"), s, time.time() - t))


if __name__ == "__main__":
    main()
