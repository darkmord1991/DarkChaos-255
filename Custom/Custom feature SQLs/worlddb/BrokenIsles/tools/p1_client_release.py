#!/usr/bin/env python3
"""Broken Isles terrain: one release of the staged client tree (p1_client_stage.py) as a tree for ONE client's archives.

    python p1_client_release.py plan  <release> [--client test|live]    what this client lacks -> <work>/tree + lists. Writes no client
    python p1_client_release.py apply <release> [--client test]         into the archives (shared write lock, backups, read back)
    python p1_client_release.py apply <stage> [--client test]           a finished tree of another helper (STAGES); its tables are compared
                                                                        with the client's under the lock: no row may get lost
    python p1_client_release.py verify <release> [--client test]        every shipped file against the archives, every old file against
                                                                        the backups; reads only

    python p1_client_release.py rehearse                                copies of the test client's archives into REHEARSAL (50 GB); then
                                                                        plan and apply with --client rehearsal: a dry run with exact sizes

    python p1_client_release.py apply <name> --tree <folder> [--root <folder>] [--into patch-8.MPQ=patch-J.MPQ]
                                                                        the same for a tree that STAGES does not name

A release is a set of zones (RELEASES). Azsuna's holds the Eye of Azshara and the sea within four tiles, no other zone.

plan    walks tile -> ground textures (+ _s, + height map), plants, buildings -> groups, textures, props, models -> textures, skins,
        animations. A file the client has under the same name stays the client's (shared by other maps), and what only our version of
        it would ask for is not shipped. Only a file that an earlier release of ours brought and nobody has changed since is brought
        again when the joint tree holds a newer version (refreshed.txt). Merged into the client's own version: md5translate.trs, wxl-terrain-height.athb,
        wxl-particle-layers.tsv. The WDT flags only the tiles of this release and of those before it.
        <work>/ship.txt  path, size, archive | kept.txt  the client's own files with other content | merged.txt | summary.json
apply   refuses while K:/tmp/dc_shared_write.lock exists, while a program of this client runs, or when the tree was planned against
        another state of the archives. Files go where dc_mpq_layout.dest_for() sends them (dc_mpq_deploy.py); replaced files are
        removed first. The live client is refused here: it needs the owner's word (LIVE_ALLOWED).
Work folder: K:/tmp/legion_step3/terrain/client_release/<release>_<client>
"""
import argparse
import collections
import csv
import ctypes
import glob
import hashlib
import importlib.util
import json
import os
import shutil
import struct
import subprocess
import sys
import time
import zlib
from concurrent.futures import ProcessPoolExecutor
from ctypes import wintypes as w

TOOLS = "K:/tmp/legion_step1/terrain/tools"
RETRO = "K:/Dark-Chaos/retroport_tools"
WOWEXPORT = "K:/Dark-Chaos/wow.export-main/tools"
sys.path[:0] = [TOOLS, RETRO]
import tree_check as TC                                                # noqa: E402
from dc_mpq_layout import dest_for, is_blizzard_archive                # noqa: E402

T = "K:/tmp/legion_step1/terrain/"
R = T + "client/"
OUT = "K:/tmp/legion_step3/terrain/client_release/"
REPO = "K:/Dark-Chaos/DarkChaos-255-Master"
PY = REPO + "/.venv/Scripts/python.exe"
REHEARSAL = "K:/tmp/legion_step3/terrain/rehearsal"                      # COPIES of the test client's archives, for a dry run with exact sizes
CLIENTS = {"test": "K:/WoWDecompDark", "live": "K:/WoW_3.3.5a_ 255 Fun", "rehearsal": REHEARSAL + "/client"}
LIVE_ALLOWED = False
LOCK = "K:/tmp/dc_shared_write.lock"
OWNER = "terrain helper, Broken Isles: %s into the test client"
RELEASES = {"azsuna": (["azsuna", "eye"], 4), "dalaran": (["dalaran"], 0),       # zones, rings of sea around them
            "suramar": (["suramar"], 4), "valsharah": (["valsharah"], 4), "highmountain": (["highmountain"], 4),
            "stormheim": (["stormheim"], 4),
            "zones3": (["valsharah", "highmountain", "stormheim"], 4),             # if Suramar went in alone
            # the four in one write, and the Broken Shore as SCENERY: ground and buildings only, no quests, NPCs, flight points, map window
            "zones5": (["suramar", "valsharah", "highmountain", "stormheim", "brokenshore"], 4)}
STAGES = {"azsuna_rows": "K:/tmp/legion_step3/world/azsuna_client/client",       # finished trees: apply, verify
          **{r + "_rows": "K:/tmp/legion_step3/terrain/rows/%s/client" % r for r in ("dalaran", "suramar", "zones3", "zones5")}}     # (p1_client_rows.py)
TRS = "textures/minimap/md5translate.trs"
ATHB = "wxl-terrain-height.athb"
LAYERS = "wxl-particle-layers.tsv"
LAYER_TOOL = "K:/Dark-Chaos/darkclient335/Tools/DarkChaosParticleLayers/make_particle_layers.py"
CAP, MARGIN = 2 ** 32, 60 * 10 ** 6                                   # what stays free in an archive after a write
NONE = 0xFFFFFFFF
DLL = ctypes.WinDLL("K:/Dark-Chaos/Release2.3.01/x64/StormLib.dll", use_last_error=True)
DLL.SFileOpenArchive.argtypes = [ctypes.c_wchar_p, w.DWORD, w.DWORD, ctypes.POINTER(ctypes.c_void_p)]
DLL.SFileOpenFileEx.argtypes = [ctypes.c_void_p, ctypes.c_char_p, w.DWORD, ctypes.POINTER(ctypes.c_void_p)]
DLL.SFileGetFileSize.argtypes = [ctypes.c_void_p, ctypes.POINTER(w.DWORD)]
DLL.SFileGetFileSize.restype = w.DWORD
DLL.SFileReadFile.argtypes = [ctypes.c_void_p, ctypes.c_void_p, w.DWORD, ctypes.POINTER(w.DWORD), ctypes.c_void_p]
DLL.SFileCloseFile.argtypes = [ctypes.c_void_p]
DLL.SFileCloseArchive.argtypes = [ctypes.c_void_p]
_open = {}


def md5(b):
    return hashlib.md5(b).hexdigest()


def load(p):
    with open(p, "rb") as fh:
        return fh.read()


def save(p, b):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p + ".new", "wb") as fh:
        fh.write(b)
    os.replace(p + ".new", p)


def text(p, lines):
    save(p, "".join(x + "\n" for x in lines).encode("utf-8"))


# ---- archives, read only -------------------------------------------------------------------------------------------------------
def rank(path):
    """the order in which the client asks: root patch letters, locale patch-4.., stock patches, stock bases"""
    n = os.path.basename(path).lower()
    loc = "/enus/" in path.lower() or "/engb/" in path.lower()
    if is_blizzard_archive(n):
        base = {"patch-3.mpq": 9, "patch-2.mpq": 8, "patch.mpq": 7, "lichking.mpq": 4, "expansion.mpq": 3, "common-2.mpq": 2, "common.mpq": 1}
        return (0, base.get(n, 5 if n.startswith("patch") else 0), n)
    return (1 if loc else 2, 0, n)


def archives(data):
    l = glob.glob(data + "/*.MPQ") + glob.glob(data + "/enUS/*.MPQ") + glob.glob(data + "/enGB/*.MPQ")
    return sorted((p.replace("\\", "/") for p in l), key=rank, reverse=True)


def handle(path):
    if path not in _open:
        h = ctypes.c_void_p()
        assert DLL.SFileOpenArchive(path, 0, 0x100, ctypes.byref(h)) and h.value, path
        _open[path] = h
    return _open[path]


def close_all():
    for h in _open.values():
        DLL.SFileCloseArchive(h)
    _open.clear()


def read(path, name):
    f = ctypes.c_void_p()
    if not DLL.SFileOpenFileEx(handle(path), name.replace("/", "\\").encode("cp1252", "replace"), 0, ctypes.byref(f)) or not f.value:
        return None
    n = DLL.SFileGetFileSize(f, None)
    if n == NONE:
        DLL.SFileCloseFile(f)
        return None
    b, got = ctypes.create_string_buffer(max(n, 1)), w.DWORD()
    DLL.SFileReadFile(f, b, n, ctypes.byref(got), None)
    DLL.SFileCloseFile(f)
    return b.raw[:got.value]


def names(path):
    b = read(path, "(listfile)") or b""
    return [n for n in b.decode("cp1252").replace("\r", "").split("\n") if n.strip()]


def inventory(data):
    """lower case path -> the archives that hold it, the winning one first; and the archives' stamps"""
    inv, stamp = collections.defaultdict(list), {}
    for p in archives(data):
        s = os.stat(p)
        stamp[p] = [s.st_size, s.st_mtime_ns]
        for n in names(p):
            inv[n.replace("\\", "/").lower()].append(p)
    return inv, stamp


# ---- the files of a release ----------------------------------------------------------------------------------------------------
def tiles_of(release):
    zones, rings = RELEASES[release]
    z = json.load(open(T + "zone_tiles.json"))
    p = lambda t: tuple(map(int, t.split("_")))
    land = [t for k in zones for t in z[k]]
    sea = [t for t in z["sea"] if min(max(abs(p(t)[0] - p(a)[0]), abs(p(t)[1] - p(a)[1])) for a in land) <= rings]
    return land, sea


def tree():
    return {q.lower(): q for q in (os.path.relpath(os.path.join(dp, f), R).replace("\\", "/") for dp, _d, fn in os.walk(R) for f in fn)}


def plants():
    rd = lambda f: list(csv.DictReader(open(f, encoding="utf-8-sig", newline="")))
    d = {r["ID"]: "world/nodxt/detail/" + TC.norm(r["Doodadpath"]).rsplit("/", 1)[-1].rsplit(".", 1)[0] + ".m2"
         for r in rd(REPO + "/Custom/CSV DBC/GroundEffectDoodad.csv")}
    return {int(r["ID"]): [d[r["DoodadId_%d" % k]] for k in range(1, 5) if r["DoodadId_%d" % k] != "0"]
            for r in rd(T + "ground_effects/csv/GroundEffectTexture.csv")}


def refs(rel):
    kind, r = TC.one((R, rel))[1:]
    out = []
    for t in r.get("tex", ()):
        t = TC.norm(t)
        out += [t, t[:-4] + "_s.blp", "wxlheight/" + t[:-4] + "_h.blp"] if kind == "adt" else [t]
    for t in r.get("m2", ()):
        t = TC.norm(t)
        out.append(t[:-4] + ".m2" if t.endswith((".mdx", ".mdl")) else t)
    out += [TC.norm(x) for x in r.get("wmo", ())] + [x.lower() for x in r.get("skin", []) + r.get("anim", [])]
    return rel.lower(), out, list(r.get("eff", ()))


def minimap_index(b):
    """md5translate.trs -> [(directory, [lines])], line ends kept out"""
    out = []
    for l in b.decode("latin1").replace("\r", "").split("\n"):
        if l.startswith("dir: "):
            out.append((l[5:].strip(), []))
        elif l.strip():
            out[-1][1].append(l)
    return out


def height_rows(d):
    assert d[:8] == b"BHTA\1\0\0\0"
    o, out = 12, {}
    for _ in range(struct.unpack_from("<I", d, 8)[0]):
        a, c = d[o + 9], d[o + 10]
        out[d[o + 11:o + 11 + a].lower()] = d[o:o + 11 + a + c]
        o += 11 + a + c
    assert o == len(d)
    return out


def particle_rows(models, real, table, there):
    """rows of wxl-particle-layers.tsv for the new models: the functions of darkclient335's make_particle_layers.py on our baked
    file and the retail file it was baked from"""
    spec = importlib.util.spec_from_file_location("make_particle_layers", LAYER_TOOL)
    tool = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(tool)
    by_id = tool.load_listfile(os.path.dirname(WOWEXPORT))[1]
    known = {l.split("\t")[0] for l in table.decode("utf-8").splitlines() if not l.startswith("#")}
    width = {l.count("\t") for l in table.decode("utf-8").splitlines() if not l.startswith("#")}
    raw = sorted(glob.glob(T + "bake/work_*/")) + [T + "ground_effects/modern/"]
    rows, bad = [], []
    for p in sorted(models):
        b = tool.baked_facts(load(R + real[p]))
        name = p.replace("/", "\\")
        if not b or name in known:
            continue
        src = [d + p for d in raw if os.path.exists(d + p)]
        found, why = None, "no retail file"
        for q in src:
            facts = tool.retail_facts(load(q))
            found, why = tool.match(b, facts, by_id) if facts else (None, "retail file unreadable")
            if found:
                break
        if not found:
            bad.append("%s: %s" % (p, why))
            continue
        for r in found:
            rows.append("\t".join([name] + [tool.number(v) for v in r]))
            for t in r[1:3]:
                if b["textures"][t][0] == 0 and TC.norm(b["textures"][t][2]) not in there:
                    bad.append("%s: layer texture %s is nowhere" % (p, b["textures"][t][2]))
    assert not rows or {r.count("\t") for r in rows} == width, width
    return rows, bad


def outdated(client, inv, real):
    """files of our earlier releases that the joint tree has in a newer version: (to bring again, changed by somebody else since)"""
    ours = {}
    done = [d for c in {client, "test" if client == "rehearsal" else client} for d in glob.glob("%s*_%s/installed*/tree" % (OUT, c))]
    for d in sorted(done, key=os.path.getmtime):
        if os.path.basename(os.path.dirname(os.path.dirname(d))).rsplit("_", 1)[0] not in RELEASES:
            continue
        for dp, _d, fn in os.walk(d):
            for f in fn:
                q = os.path.join(dp, f)
                ours[os.path.relpath(q, d).replace("\\", "/").lower()] = q
    again, other = set(), set()
    for p, q in ours.items():
        if p.endswith((".trs", ".wdt")) or p not in real or p not in inv:
            continue
        new = load(R + real[p])
        now = read(inv[p][0], p)
        if new != now:
            (again if now == load(q) else other).add(p)
    return again, other


def plan(release, client):
    data = CLIENTS[client] + "/Data"
    work = "%s%s_%s/" % (OUT, release, client)
    if os.path.isdir(work + "tree"):
        shutil.rmtree(work + "tree")
    os.makedirs(work + "tree")
    if os.path.isdir(work + "root"):
        shutil.rmtree(work + "root")
    inv, stamp = inventory(data)
    print("client", client, len(stamp), "archives,", len(inv), "names", flush=True)
    real, grow = tree(), plants()
    land, sea = tiles_of(release)
    with ProcessPoolExecutor(8) as ex:
        dep = {a: (b, c) for a, b, c in ex.map(refs, [p for q, p in real.items() if q.endswith((".adt", ".wmo", ".m2"))], chunksize=64)}
    mdir = "world/maps/dcbrokenisles/dcbrokenisles"
    again, other = outdated(client, inv, real)
    todo = ["%s_%s.adt" % (mdir, t) for t in land + sea] + [mdir + ".wdl"] + sorted(again)
    seen, ship, kept, lost, parent = set(), set(), set(), collections.Counter(), {}
    for t in land + sea:
        todo.append("textures/minimap/dcbrokenisles/map%02d_%02d.blp" % tuple(map(int, t.split("_"))))
    while todo:
        p = todo.pop()
        if p in seen:
            continue
        seen.add(p)
        if p in inv and p not in again:
            if p in real:
                kept.add(p)
            continue                                                   # the client's own file, with all that belongs to it
        if p not in real:
            if not p.startswith("wxlheight/") and not p.endswith("_s.blp"):
                lost[p] += 1
            continue
        ship.add(p)
        d, eff = dep.get(p, ((), ()))
        for q in list(d) + [m for e in eff for m in grow.get(e, ())]:
            parent.setdefault(q, p)
            todo.append(q)
    # indoor minimap: the lines and pictures of the buildings this release places, where the client has none yet
    cur = {n: read(inv[n][0], n) for n in (TRS, ATHB, LAYERS) if n in inv}
    loose = CLIENTS[client] + "/" + ATHB                              # the height table lies beside the program, in no archive
    assert ATHB not in inv
    cur[ATHB] = load(loose)
    inv[ATHB].append(loose)
    cur_index = minimap_index(cur[TRS])
    known = {l.split("\t")[0].lower() for _d, ls in cur_index for l in ls}
    base = {p[len("world/"):-4] for p in seen if p.endswith(".wmo") and p in real}
    add = collections.OrderedDict()
    for d, ls in minimap_index(load(R + real[TRS])):
        for l in ls:
            a, b = l.split("\t")
            k = a.replace("\\", "/").lower()
            tile = k.startswith("dcbrokenisles/")
            if tile and "textures/minimap/" + k not in ship or not tile and k.rsplit("_", 3)[0] not in base or a.lower() in known:
                continue
            q = "textures/minimap/" + b.replace("\\", "/").lower()
            assert q in real, q
            add.setdefault(d, []).append(l)
            if q not in inv:
                ship.add(q)
    eol = b"\r\n" if b"\r\n" in cur[TRS] else b"\n"
    end = cur[TRS] if cur[TRS].endswith(b"\n") else cur[TRS] + eol
    dirs = {d.lower() for d, _l in cur_index}
    new_trs = end + b"".join(("dir: " + d).encode("latin1") + eol + b"".join(l.encode("latin1") + eol for l in ls) for d, ls in add.items())
    # height table: rows of ground textures whose height map is there or comes now; the client's own rows stay
    crow, ours = height_rows(cur[ATHB]), height_rows(load(T + "height/wxl-terrain-height.brokenisles.athb"))
    grounds = {q for p in ship if p.endswith(".adt") for q in dep[p][0] if q.startswith("tileset/") and not q.endswith("_s.blp")}
    more = {k: r for k, r in ours.items() if k not in crow and TC.norm(k.decode("latin1")) in grounds}
    # a row counts for the texture on every map: one for a texture that this client drew without a row stays out
    side_h = sorted(k for k in more if TC.norm(k.decode("latin1")) in inv)
    for k in side_h:
        more.pop(k)
        ship.discard("wxlheight/" + TC.norm(k.decode("latin1"))[:-4] + "_h.blp")
    n0, = struct.unpack_from("<I", cur[ATHB], 8)
    new_athb = cur[ATHB][:8] + struct.pack("<I", n0 + len(more)) + cur[ATHB][12:] + b"".join(more.values())
    assert len(height_rows(new_athb)) == len(crow) + len(more)
    # the WDT: only tiles this client has or gets
    b = bytearray(load(R + "world/maps/DCBrokenIsles/DCBrokenIsles.wdt"))
    at = b.index(b"NIAM") + 8
    on = set(land + sea) | {n.rsplit("/", 1)[1][len("dcbrokenisles_"):-4] for n in inv if n.startswith(mdir + "_") and n.endswith(".adt")}
    for k in range(4096):
        if "%d_%d" % (k % 64, k // 64) not in on:
            struct.pack_into("<2I", b, at + 8 * k, 0, 0)
    assert sum(struct.unpack_from("<I", b, at + 8 * k)[0] & 1 for k in range(4096)) == len(on)
    # what else on this client changes with the new files
    side = [p for p in ship if p.startswith("tileset/") and p.endswith("_s.blp") and p[:-6] + ".blp" in inv]
    # the tree
    for p in ship:
        q = work + "tree/" + real[p]
        os.makedirs(os.path.dirname(q), exist_ok=True)
        os.link(R + real[p], q)
    wdt = "world/maps/DCBrokenIsles/DCBrokenIsles.wdt"
    merged = {wdt: bytes(b), "textures/minimap/md5translate.trs": new_trs}
    if add == {} and wdt.lower() in inv:
        merged.pop("textures/minimap/md5translate.trs")
    for q, v in merged.items():
        if q.lower() in inv and read(inv[q.lower()][0], q) == v:
            continue
        save(work + "tree/" + q, v)
    save(work + "root/" + ATHB, new_athb)
    rows, bad = particle_rows([p for p in ship if p.endswith(".m2")], real, cur[LAYERS], set(ship) | set(inv))
    eol = "\r\n" if b"\r\n" in cur[LAYERS] else "\n"
    save(work + "root/" + LAYERS, cur[LAYERS] + "".join(r + eol for r in rows).encode("utf-8"))
    # the client's own files under the same names: how many differ
    differ, same = [], 0
    for p in sorted(kept):
        x, y = read(inv[p][0], p), load(R + real[p])
        if x == y:
            same += 1
        else:
            differ.append("%s\t%s\t%d\t%d\t%s" % (p, os.path.basename(inv[p][0]), len(x or b""), len(y), parent.get(p, "")))
    size = collections.defaultdict(lambda: [0, 0])
    lines = []
    for dp, _d, fn in os.walk(work + "tree"):
        for f in fn:
            p = os.path.join(dp, f)
            q = os.path.relpath(p, work + "tree").replace("\\", "/")
            a = dest_for(q.replace("/", "\\"))
            n = os.path.getsize(p)
            size[a][0] += 1
            size[a][1] += n
            lines.append("%s\t%d\t%s" % (q, n, a))
    text(work + "ship.txt", sorted(lines))
    text(work + "kept.txt", differ)
    text(work + "refreshed.txt", ["brought again\t" + p for p in sorted(again)] + ["left, somebody changed it since\t" + p for p in sorted(other)])
    text(work + "side.txt", ["shine picture for a ground texture the client had without one\t" + p for p in sorted(side)] +
         ["left out: height row for a ground texture the client has without one\t" + k.decode("latin1") for k in side_h])
    res = {"release": release, "client": client, "land tiles": len(land), "sea tiles": len(sea), "tiles flagged": len(on),
           "files": len(lines), "brought again in a newer version": len(again), "ours, but changed by somebody since, left": len(other), "per archive (files, bytes)": dict(size), "kept, same content": same, "kept, other content": len(differ),
           "asked for but nowhere": dict(lost.most_common(60)), "minimap lines added": sum(map(len, add.values())),
           "minimap directories that exist already": sorted(d for d in add if d.lower() in dirs),
           "height rows": [n0, len(more)], "shine beside a texture of the client": len(side), "height rows left out": len(side_h), "particle rows": [len(rows), len({r.split("\t")[0] for r in rows})],
           "particle models without a row": bad,
           "merged base md5": {n: [inv[n][0], md5(v)] for n, v in cur.items()}, "stamp": stamp}
    save(work + "summary.json", json.dumps(res, indent=1).encode())
    print(json.dumps({k: v for k, v in res.items() if k != "stamp"}, indent=1))


# ---- into the archives ---------------------------------------------------------------------------------------------------------
def free(path):
    """can the file be opened for writing with nobody else in it? writes nothing"""
    k = ctypes.WinDLL("kernel32", use_last_error=True)
    k.CreateFileW.restype = w.HANDLE
    k.CreateFileW.argtypes = [w.LPCWSTR, w.DWORD, w.DWORD, w.LPVOID, w.DWORD, w.DWORD, w.HANDLE]
    h = k.CreateFileW(path, 0xC0000000, 0, None, 3, 0, None)
    if h == w.HANDLE(-1).value:
        return False
    k.CloseHandle(h)
    return True


def running(client):
    """programs that run from this client's folder or from its smoke copy (<client>-smoke, its archives are links to these)"""
    r = subprocess.run(["powershell", "-NoProfile", "-Command", "Get-Process | Where-Object { $_.Path } | ForEach-Object { $_.Path }"],
                       stdin=subprocess.DEVNULL, capture_output=True, text=True, timeout=120)
    assert r.returncode == 0 and r.stdout.strip(), r.stderr
    root = CLIENTS[client].replace("/", "\\").lower() + "\\"
    return [x for x in r.stdout.splitlines() if x.strip().lower().startswith((root, root[:-1] + "-smoke\\"))]


def packed(path):
    """bytes a file takes in an archive: zlib per sector of 4 KB, a sector that does not shrink stays as it is (all our archives)"""
    b = load(path)
    return 4 * (len(b) // 4096 + 2) + sum(min(len(b[i:i + 4096]), len(zlib.compress(b[i:i + 4096], 6)) + 1) for i in range(0, len(b), 4096))


def rehearse():
    """the rehearsal folder: copies of our archives, hard links to Blizzard's (read only), the height table. No lock of the shared kind"""
    src, dst = CLIENTS["test"], CLIENTS["rehearsal"]
    assert not os.path.exists(dst), "there already: " + dst
    assert not os.path.exists(LOCK), "somebody writes into the client"
    for p in archives(src + "/Data"):
        q = dst + p[len(src):]
        os.makedirs(os.path.dirname(q), exist_ok=True)
        if is_blizzard_archive(p):
            os.link(p, q)
        else:
            shutil.copy2(p, q)
            assert os.path.getsize(q) == os.path.getsize(p) and os.stat(q).st_nlink == 1, q
        print(q, os.path.getsize(q), flush=True)
    shutil.copy2(src + "/" + ATHB, dst + "/" + ATHB)
    assert not os.path.exists(LOCK), "somebody wrote into the client meanwhile"


def file_md5(p):
    h = hashlib.md5()
    with open(p, "rb") as fh:
        while c := fh.read(1 << 24):
            h.update(c)
    return h.hexdigest()


def take_lock(paths, client, text_, wait):
    end = time.time() + wait
    while True:
        busy = [p for p in paths if not free(p)]
        prog = running(client)
        if not busy and not prog and not os.path.exists(LOCK):
            try:
                fd = os.open(LOCK, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
                os.write(fd, (text_ + "\n").encode())
                os.close(fd)
                if not running(client) and all(free(p) for p in paths):
                    print("lock taken", time.strftime("%H:%M:%S"), flush=True)
                    return
                os.remove(LOCK)
            except FileExistsError:
                pass
        if time.time() > end:
            sys.exit("not written: lock there %s, in use %s, programs %s" % (os.path.exists(LOCK), busy, prog))
        time.sleep(5)


def tool(cmd):
    r = subprocess.run([PY, "-B", "-X", "utf8"] + cmd, stdin=subprocess.DEVNULL, capture_output=True, text=True, encoding="utf-8", errors="replace")
    print((r.stdout + r.stderr).strip()[-2500:], flush=True)
    return r.returncode


def table(b):
    m, n, nf, rs, ss = struct.unpack_from("<4s4I", b, 0)
    assert m == b"WDBC" and 20 + n * rs + ss <= len(b), m
    t = b[20 + n * rs:]
    return nf, [b[20 + rs * i:20 + rs * (i + 1)] for i in range(n)], t


def no_row_lost(new, old):
    """(rows more, texts that only get back a space at their end); every row of the old table has to be in the new one, in the same
    order and with the same content (texts compared as texts: their places move)"""
    if old[:4] != b"WDBC":                                             # .cdbc: the old records, ours behind them
        a, b = struct.unpack_from("<4s4I", old, 0), struct.unpack_from("<4s4I", new, 0)
        assert a[0] == b[0] and a[2:4] == b[2:4], (a, b)
        size = a[1] * a[3]
        assert new[20:20 + size] == old[20:20 + size], "records differ"
        return b[1] - a[1], 0
    (f0, r0, t0), (f1, r1, t1) = table(old), table(new)
    assert f0 == f1 and len(r0[0]) == len(r1[0]), "other columns"
    cut = lambda t, o: t[o:t.index(b"\0", o)]
    i, spaces = 0, 0
    for a in r0:
        while i < len(r1) and r1[i][:4] != a[:4]:
            i += 1
        assert i < len(r1), "row %d is gone or stands elsewhere" % struct.unpack_from("<I", a)
        b = r1[i]
        i += 1
        if a == b:
            continue
        for k in range(0, len(a) // 4 * 4, 4):
            x, y = struct.unpack_from("<I", a, k)[0], struct.unpack_from("<I", b, k)[0]
            if x == y and (x == 0 or x >= len(t0)):
                continue
            ok = x < len(t0) and y < len(t1) and (x == 0 or t0[x - 1] == 0) and (y == 0 or t1[y - 1] == 0)
            if x == y and not ok:
                continue
            if x != y:
                assert ok and cut(t0, x).rstrip() == cut(t1, y).rstrip(), "row %d field %d: %d, %d" % (struct.unpack_from("<I", a)[0], k // 4, x, y)
                spaces += cut(t0, x) != cut(t1, y)
        assert a[len(a) // 4 * 4:] == b[len(a) // 4 * 4:]
    return len(r1) - len(r0), spaces


def more_lines(new, old, name):
    """rows more in a merged table of the client's root or in the minimap index; nothing of the old one may be missing"""
    if name == ATHB:
        a, b = height_rows(old), height_rows(new)
        assert all(b.get(k) == v for k, v in a.items()), "a height row of the client is lost"
        return len(b) - len(a)
    if name == LAYERS:                                                 # the order of a model's rows counts: ours stand behind the old ones
        a, b = old.replace(b"\r", b"").rstrip(b"\n"), new.replace(b"\r", b"").rstrip(b"\n")
        assert b == a or b.startswith(a + b"\n"), "a particle row of the client is lost or moved"
        return b.count(b"\n") - a.count(b"\n")
    a, b = ({(d.lower(), l) for d, ls in minimap_index(x) for l in ls} for x in (old, new))
    assert a <= b, "%d minimap lines of the client are lost" % len(a - b)
    return len(b) - len(a)


def shipment(work):
    """archive path (lower case, /) -> (staged file, archive's file name); --into sends an archive's NEW names into another one"""
    out = {}
    into = json.load(open(work + "into.json")) if os.path.exists(work + "into.json") else {}
    for dp, _d, fn in os.walk(work + "tree"):
        for f in fn:
            p = os.path.join(dp, f).replace("\\", "/")
            q = os.path.relpath(p, work + "tree").replace("\\", "/")
            a = dest_for(q.replace("/", "\\"))
            out[q.lower()] = (p, into.get(a, a))
    return out


def create(path, files):
    """an empty archive of format 2 with room for twice the files (the hash table never grows)"""
    f = DLL.SFileCreateArchive
    f.argtypes = [ctypes.c_wchar_p, w.DWORD, w.DWORD, ctypes.POINTER(ctypes.c_void_p)]
    h = ctypes.c_void_p()
    assert not os.path.exists(path) and not is_blizzard_archive(path)
    assert f(path, 0x01000000 | 0x00100000, max(65536, 2 * files), ctypes.byref(h)) and h.value, path
    DLL.SFileCloseArchive(h)


def apply(release, client, wait, root=None, into=None):
    global LOCK
    assert client != "live" or LIVE_ALLOWED, "the live client needs the owner's word"
    if client == "rehearsal":
        LOCK = REHEARSAL + "/lock"
    data, work = CLIENTS[client] + "/Data", "%s%s_%s/" % (OUT, release, client)
    os.makedirs(work, exist_ok=True)
    save(work + "into.json", json.dumps(into or {}).encode())
    if release in STAGES:
        for f, src in (("tree", STAGES[release]), ("root", root)):
            if os.path.isdir(work + f):
                shutil.rmtree(work + f)
            if src:
                shutil.copytree(src, work + f)
        res = {"release": release, "particle rows": [0, 0], "height rows": [0, 0], "tables": {},
               "per archive (files, bytes)": dict.fromkeys(sorted({a for _p, a in shipment(work).values()}))}
        for f in ("kept.txt", "side.txt", "refreshed.txt"):
            text(work + f, [])
        text(work + "ship.txt", sorted("%s\t%d\t%s" % (q, os.path.getsize(p), a) for q, (p, a) in shipment(work).items()))
    else:
        res = json.load(open(work + "summary.json"))
    targets = [data + "/" + a for a in sorted({a for _p, a in shipment(work).values()} | {"patch-6.MPQ"})]
    targets = [p for p in targets if os.path.exists(p)]                # a new archive is made below
    assert not any(is_blizzard_archive(p) for p in targets)
    assert client != "rehearsal" or all(os.stat(p).st_nlink == 1 for p in targets), "a hard link is the real client's archive"
    take_lock(targets, client, OWNER % release, wait)
    done, touched = False, False
    try:
        if release in STAGES:
            held = inventory(data)[0]
            for q, (p, a) in shipment(work).items():
                if q in held and q.endswith((".dbc", ".cdbc")):
                    assert os.path.basename(held[q][0]) == a, "%s is read from %s" % (q, held[q][0])
                    more, spaces = no_row_lost(load(p), read(held[q][0], q))
                    res["tables"][q] = [more, spaces]
                    print("%-46s %5d rows more, none lost, %d texts get back a space at their end" % (q, more, spaces), flush=True)
                elif q in held and q == TRS:
                    res["tables"][q] = [more_lines(load(p), read(held[q][0], q), q), 0]
                    print("%-46s %5d lines more, none lost" % (q, res["tables"][q][0]), flush=True)
                elif q in held and load(p) != read(held[q][0], q):
                    sys.exit("the client holds %s with other content" % q)
                if q in held and load(p) == read(held[q][0], q):
                    os.remove(p)                                       # there already
            for f, k, i in ((LAYERS, "particle rows", 0), (ATHB, "height rows", 1)):
                if os.path.exists(work + "root/" + f):
                    old = read(held[f][0], f) if f == LAYERS else load(CLIENTS[client] + "/" + f)
                    res[k][i] = more_lines(load(work + "root/" + f), old, f)
                    print("%-46s %5d rows more, none lost" % (f, res[k][i]), flush=True)
            close_all()
            save(work + "summary.json", json.dumps(res, indent=1).encode())
        elif {p: [os.stat(p).st_size, os.stat(p).st_mtime_ns] for p in archives(data)} != res["stamp"]:
            print("the archives changed since the plan: planned again", flush=True)
            plan(release, client)
            close_all()
            res = json.load(open(work + "summary.json"))
        ship = shipment(work)
        if into:                                                       # only new names: an old copy elsewhere would win or be hidden
            held = inventory(data)[0]
            close_all()
            wrong = [q for q, (p, a) in ship.items() if a in into.values() and a != dest_for(q.replace("/", "\\")) and q in held
                     and {os.path.basename(x) for x in held[q]} != {a}]
            assert not wrong, "not new in the client: %s" % wrong[:5]
        layers_new = load(work + "root/" + LAYERS) if res["particle rows"][0] else None
        height_new = load(work + "root/" + ATHB) if res["height rows"][1] else None
        if not ship and not layers_new and not height_new:
            print("nothing to do: the client has everything")
            done = True
            return
        grow = collections.Counter()
        with ProcessPoolExecutor(8) as ex:
            for (p, a), n in zip(ship.values(), ex.map(packed, [p for p, _a in ship.values()], chunksize=32)):
                grow[data + "/" + a] += n
        if layers_new:
            grow[data + "/patch-6.MPQ"] += len(layers_new)
        for p, n in grow.items():
            assert os.path.exists(p) or into and os.path.basename(p) in into.values(), p
            z = os.path.getsize(p) if os.path.exists(p) else 0
            print("%s: %d bytes, about %d come, %d MB stay free" % (os.path.basename(p), z, n, (CAP - z - n) / 1e6), flush=True)
            assert z + n + MARGIN < CAP, "%s: no room with a margin for %d bytes" % (p, n)
        assert shutil.disk_usage("K:/").free > 60 * 10 ** 9
        tag = ".pre-bi-%s-%s.bak" % (release, time.strftime("%Y%m%d"))
        fresh = sorted(p for p in grow if not os.path.exists(p))
        old = sorted(set(grow) - set(fresh)) + ([CLIENTS[client] + "/" + ATHB] if height_new else [])
        back = []
        for p in old:
            b = p + tag
            assert not os.path.exists(b), b
            h = file_md5(p)
            shutil.copy2(p, b)
            assert file_md5(b) == h == file_md5(p), b
            back.append([p, b, os.path.getsize(b), h])
            print("backup", b, os.path.getsize(b), h, flush=True)
        text(work + "way_back.txt", ["# no client program open, shared lock taken; then in PowerShell:"] +
             ["Copy-Item -LiteralPath '%s' -Destination '%s' -Force   # %d bytes, md5 %s" % (b, p, n, h) for p, b, n, h in back] +
             ["Remove-Item -LiteralPath '%s'   # new with this write" % p for p in fresh])
        save(work + "backups.json", json.dumps(back, indent=1).encode())
        inv = {os.path.basename(p): {n.replace("\\", "/").lower(): n for n in names(p)} for p in set(grow) - set(fresh)}
        close_all()
        touched = True
        for p in fresh:
            create(p, sum(1 for _f, a in ship.values() if a == os.path.basename(p)))
            inv[os.path.basename(p)] = {}
        for p in sorted(grow):                                         # a name that is there already: out first, then in again
            a = os.path.basename(p)
            gone = [inv[a][q] for q, (_f, b) in ship.items() if b == a and q in inv[a]]
            if layers_new and a == "patch-6.MPQ" and LAYERS in inv[a]:
                gone.append(inv[a][LAYERS])
            if gone:
                text(work + "remove.txt", gone)
                print("replaced in", a, gone, flush=True)
                assert tool([WOWEXPORT + "/mpq_stormlib_remove.py", "--mpq", p, "--list-file", work + "remove.txt", "--no-backup"]) == 0
        if ship and not into:
            assert tool([RETRO + "/dc_mpq_deploy.py", "--stage", work + "tree", "--data", data, "--apply"]) == 0
        elif ship:                                                     # one tree of hard links per archive
            shutil.rmtree(work + "by_archive", ignore_errors=True)
            for p, a in ship.values():
                q = "%sby_archive/%s/%s" % (work, a, os.path.relpath(p, work + "tree"))
                os.makedirs(os.path.dirname(q), exist_ok=True)
                os.link(p, q)
            for a in sorted({a for _p, a in ship.values()}):
                assert tool([RETRO + "/dc_mpq_deploy.py", "--stage", work + "by_archive/" + a, "--data", data, "--archive", a, "--apply"]) == 0
            shutil.rmtree(work + "by_archive")
        if layers_new:
            assert tool([WOWEXPORT + "/mpq_stormlib_patch.py", "--mpq", data + "/patch-6.MPQ", "--set", "%sroot/%s=%s" % (work, LAYERS, LAYERS),
                         "--no-backup"]) == 0
        if height_new:
            save(CLIENTS[client] + "/" + ATHB, height_new)
        done = tool([os.path.abspath(__file__), "verify", release, "--client", client]) == 0
        assert done, "the read back found faults"
        save(work + "installed.json", json.dumps({"when": time.strftime("%Y-%m-%d %H:%M:%S"), "files": {q: a for q, (_p, a) in sorted(ship.items())},
                                                  "particle table": bool(layers_new), "height table": bool(height_new)}, indent=1).encode())
        keep = work + time.strftime("installed_%Y%m%d_%H%M%S")         # lists and tree of what went in; the next plan starts empty
        os.makedirs(keep)
        for f in ("into.json", "ship.txt", "kept.txt", "refreshed.txt", "side.txt", "summary.json", "backups.json", "way_back.txt", "installed.json"):
            shutil.copy2(work + f, keep + "/" + f)
        for f in ("tree", "root"):
            if os.path.isdir(work + f):
                os.rename(work + f, keep + "/" + f)
    finally:
        if done or not touched:
            os.remove(LOCK)
            print("lock given back", time.strftime("%H:%M:%S"), "OK" if done else "NOTHING WRITTEN", flush=True)
        else:
            print("LOCK LEFT IN PLACE: the client is half written, way back in", work + "way_back.txt", flush=True)


def _same(job):
    new, old, part = job
    return [n for n in part if read(new, n) != read(old, n)]


def verify(release, client):
    """in a process of its own: the staged files against the archives, everything else against the backups"""
    data, work = CLIENTS[client] + "/Data", "%s%s_%s/" % (OUT, release, client)
    ship, back = shipment(work), json.load(open(work + "backups.json"))
    res = json.load(open(work + "summary.json"))
    bad = [q for q, (p, a) in ship.items() if read(data + "/" + a, q) != load(p)]
    print("shipped files read back:", len(ship) - len(bad), "of", len(ship), bad[:10])
    faults = len(bad)
    if res["particle rows"][0]:
        ok = read(data + "/patch-6.MPQ", LAYERS) == load(work + "root/" + LAYERS)
        print("particle table", "same" if ok else "DIFFERS")
        faults += not ok
    if res["height rows"][1]:
        ok = load(CLIENTS[client] + "/" + ATHB) == load(work + "root/" + ATHB)
        print("height table", "same" if ok else "DIFFERS")
        faults += not ok
    for p, b, n, h in back:
        if not p.endswith(".MPQ"):
            continue
        a = os.path.basename(p)
        assert os.path.getsize(b) == n
        was, now = names(b), names(p)
        lw, ln = {x.replace("\\", "/").lower() for x in was}, {x.replace("\\", "/").lower() for x in now}
        mine = {q for q, (_f, d) in ship.items() if d == a} | ({LAYERS} if a == "patch-6.MPQ" and res["particle rows"][0] else set())
        rest = [x for x in was if x.replace("\\", "/").lower() not in mine]
        close_all()
        with ProcessPoolExecutor(6) as ex:
            diff = [x for l in ex.map(_same, [(p, b, rest[i::6]) for i in range(6)]) for x in l]
        wrong = len(diff) + len(lw - ln) + len((ln - lw) ^ (mine - lw)) + (len(now) != len(ln)) + (os.path.getsize(p) >= CAP)
        faults += wrong
        print("%s: %d names before, %d now, lost %d, new %d (expected %d), other files compared %d, different %d, size %d, room %d MB%s"
              % (a, len(lw), len(ln), len(lw - ln), len(ln - lw), len(mine - lw), len(rest), len(diff), os.path.getsize(p),
                 (CAP - os.path.getsize(p)) / 1e6, "  FAULT" if wrong else ""), flush=True)
    print("faults:", faults)
    return 1 if faults else 0


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("step", choices=("plan", "apply", "verify", "rehearse"))
    ap.add_argument("release", nargs="?", help="%s; or any new name with --tree" % ", ".join(sorted(RELEASES) + sorted(STAGES)))
    ap.add_argument("--tree", help="apply: a finished tree of another helper, folders as in the client")
    ap.add_argument("--root", help="apply: folder with that helper's merged wxl-particle-layers.tsv and wxl-terrain-height.athb")
    ap.add_argument("--into", action="append", default=[], metavar="patch-8.MPQ=patch-J.MPQ",
                    help="apply: NEW names of the first archive go into the second one, which is made if it is missing")
    ap.add_argument("--client", choices=sorted(CLIENTS), default="test")
    ap.add_argument("--wait", type=int, default=600, help="apply: seconds to wait for the lock and for a closed client")
    a = ap.parse_args()
    if a.tree:
        assert a.release not in RELEASES and a.release not in STAGES, "the name is taken"
        STAGES[a.release] = a.tree.replace("\\", "/").rstrip("/")
    assert a.step == "rehearse" or a.release in STAGES or a.release in RELEASES or a.step == "verify", a.release
    if a.step == "rehearse":
        rehearse()
    elif a.step == "apply":
        apply(a.release, a.client, a.wait, a.root, dict(x.split("=") for x in a.into))
    else:
        sys.exit({"plan": plan, "verify": verify}[a.step](a.release, a.client))
