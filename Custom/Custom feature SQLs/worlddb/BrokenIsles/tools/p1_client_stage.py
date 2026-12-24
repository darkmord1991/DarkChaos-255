#!/usr/bin/env python3
"""Broken Isles terrain: the client tree of the baked tiles under our own folder name. STAGE ONLY.

    python p1_client_stage.py [bake name ..., default azsuna eye] [--first-wins] [--shine] [--liquids] [--plants] [--wmo-minimaps] [--clean-bak]
    python p1_client_stage.py --all           every bake of the map in the order of ALL, with the five options

--azsuna-fixes  NOT part of --all: also changes the pilot's own files (terrain/azsuna_joins: soft joins between building and
                ground; terrain/liquid/azsuna: green fel, no water where retail has fog). Server maps have to follow.
--first-wins    a file that two bakes hold in different versions is taken from the bake named first (the finished ones
                come first, so their files never change); the list goes into client_differ.txt. Without it: an error.
--shine         ground textures: the "_s.blp" the bake made is a copy without alpha, which the client draws as a glaring
                patch. Takes the retail file with the real shine mask instead (terrain/shine/out, shine_masks.py).
--liquids       fel pools green instead of orange lava, ground fog no longer a sheet of water, in files that only the zones
                after the pilot have (terrain/liquid/new, liquid_fix.py; the pilot's own ones are in liquid/azsuna).
--plants        the grass and stones of the tiles' ground effects (terrain/ground_effects/baked, ground_effects.py); they
                need the rows of terrain/ground_effects/csv too.
--wmo-minimaps  the indoor minimap tiles of the buildings (terrain/wmo_minimaps, wmo_minimaps.py) and their lines in
                md5translate.trs.
The new tree is built as client_new and takes the place of client at the end.

Reads  K:/tmp/legion_step1/terrain/bake/<name>     (downport-map.js output, client folder "Troll Raid"); a file two
                                                   bakes share must be the same in both, only the WDT differs: its
                                                   tile flags are joined
Writes K:/tmp/legion_step1/terrain/client          the same files under the folder DCBrokenIsles, hard links where the
                                                   content does not change, no .bak, no .csv / .txt / .athb
       K:/tmp/legion_step1/terrain/client_stage.json   counts, references changed, checks
Also   K:/tmp/legion_step1/terrain/casc_extra/out      the "_h" height maps the tiles use (wxlheight/) and the two
                                                   loading screens, both as the local retail client has them
       extracted with: NODE_OPTIONS="--require K:/tmp/legion_step1/terrain/tools/nocdn.js" node casc-extract.js extract
       --install "K:/UntouchedClients/World of Warcraft 12.07" --product wow --listfile <terrain>/casc_extra/list.csv
       --all --out <terrain>/casc_extra/out
The height table (wxl-terrain-height.athb in the bake folder) is NOT staged: it has to be merged into the client's own
table, never copied over it.

What names the folder (checked in every file of the bake): the tile, WDT and WDL file names, the minimap folder and
md5translate.trs. Nothing inside a tile, a building or a model does. Map.dbc's Directory column must say DCBrokenIsles
when the row comes. The world map art (Interface/WorldMap/BrokenIsles) follows WorldMapArea.AreaName and keeps its name.
--solid         only: buildings marked "destroyable" in a tile (SOLID) become buildings like any other, in the finished tree;
                every run that makes the tree does it at its end too. The tiles as they were: terrain/solid_before.
--clean-bak removes the .bak files of the bake, each only if the finished file stands next to it and both were written
by that bake run.
"""
import json
import os
import re
import shutil
import struct
import sys

W = "K:/tmp/legion_step1/terrain"
OLD, NEW = "Troll Raid", "DCBrokenIsles"
args = [a for a in sys.argv[1:] if not a.startswith("--")]
ALL = ["azsuna", "eye", "dalaran", "valsharah", "highmountain", "stormheim", "suramar", "brokenshore", "sea"]
EVERY = "--all" in sys.argv
BAKES = args or (ALL if EVERY else ["azsuna", "eye"])
FIRST, SHINE, INDOOR, LIQUID, PLANTS = (EVERY or o in sys.argv for o in (
    "--first-wins", "--shine", "--wmo-minimaps", "--liquids", "--plants"))
FINAL = W + "/client"
DST = W + "/client_new"
SKIP = (".bak", ".csv", ".txt", ".athb")
EXTRA = W + "/casc_extra/out"
SCREENS = {"interface/glues/loadingscreens/loadingscreen_brokenisles_wide.blp":
           "interface/glues/loadingscreens/loadscreenbrokenisleswide.blp"}         # the client adds "wide" to the name


# unique ids of placements (MODF) with flag 1, "destroyable": client and vmap extractor leave such a building to an object of type 33 of
# the server. Broken Shore's three building sites have none in our port nor in the source, so they would be missing.
SOLID = {17283359, 17578766, 17283357}


def rel_new(rel):
    return re.sub("troll raid", NEW, rel, flags=re.I)


def walk(root):
    for dp, _dn, fn in os.walk(root):
        for f in fn:
            yield os.path.relpath(os.path.join(dp, f), root).replace("\\", "/")


def clean_bak(src):
    files = sorted(walk(src))
    bak = [f for f in files if f.endswith(".bak")]
    t = [os.path.getmtime("%s/%s" % (src, f)) for f in files if not f.endswith(".bak")]
    lo, hi = min(t) - 1, max(t) + 1
    ok = [f for f in bak if os.path.exists("%s/%s" % (src, f[:-4])) and lo <= os.path.getmtime("%s/%s" % (src, f)) <= hi]
    size = sum(os.path.getsize("%s/%s" % (src, f)) for f in ok)
    for f in ok:
        os.remove("%s/%s" % (src, f))
    print("%s: removed %d of %d .bak files of the bake, %.0f MB" % (src, len(ok), len(bak), size / 1e6))


def join_wdt(parts):
    """The WDTs of several bakes of one map with the flags of all their tiles."""
    out = bytearray(parts[0])
    at = out.index(b"NIAM") + 8
    assert struct.unpack_from("<I", out, at - 4)[0] == 64 * 64 * 8
    for b in parts[1:]:
        assert len(b) == len(out) and b[:at] == out[:at] and b[at + 32768:] == out[at + 32768:], "WDTs differ outside MAIN"
        for k in range(0, 32768, 8):
            v = struct.unpack_from("<I", out, at + k)[0] | struct.unpack_from("<I", b, at + k)[0]
            struct.pack_into("<I", out, at + k, v)
    return bytes(out)


def solid(root):
    """flag 1 off for SOLID, each file written anew (they are hard links to the bakes); returns what changed"""
    done = []
    for f in sorted(os.listdir("%s/world/maps/%s" % (root, NEW))):
        if not f.endswith(".adt"):
            continue
        p = "%s/world/maps/%s/%s" % (root, NEW, f)
        with open(p, "rb") as fh:
            b = bytearray(fh.read())
        i, hit = 0, []
        while i + 8 <= len(b):
            tag, size = bytes(b[i:i + 4])[::-1], struct.unpack_from("<I", b, i + 4)[0]
            if tag == b"MODF":
                hit = [k for k in range(i + 8, i + 8 + size, 64) if struct.unpack_from("<I", b, k + 4)[0] in SOLID and b[k + 56] & 1]
                break
            i += 8 + size
        if hit:
            keep = "%s/solid_before/%s" % (W, f)
            if not os.path.exists(keep):
                os.makedirs(os.path.dirname(keep), exist_ok=True)
                shutil.copy2(p, keep)
            for k in hit:
                b[k + 56] &= 0xFE
                done.append((f, struct.unpack_from("<I", b, k + 4)[0]))
            with open(p + ".tmp", "wb") as fh:
                fh.write(b)
            os.replace(p + ".tmp", p)
    return done


def main():
    if "--solid" in sys.argv:
        print("destroyable flag off:", solid(FINAL))
        return
    if "--clean-bak" in sys.argv:
        for name in BAKES:
            clean_bak("%s/bake/%s" % (W, name))
        return
    if os.path.isdir(DST):
        shutil.rmtree(DST)                     # hard links and two rewritten files, made by this script only
    srcs = {}                                  # name in the bakes -> the files
    for name in BAKES:
        for rel in walk("%s/bake/%s" % (W, name)):
            if not rel.endswith(SKIP):
                srcs.setdefault(rel, []).append("%s/bake/%s/%s" % (W, name, rel))
    n, renamed, inside, seen, joined, differ = 0, 0, [], {}, [], []
    for rel, paths in sorted(srcs.items()):
        new = rel_new(rel)
        assert new.lower() not in seen, ("two files for one name", new, seen[new.lower()])
        seen[new.lower()] = rel
        renamed += new != rel
        dst = "%s/%s" % (DST, new)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        parts = []
        for p in paths:
            with open(p, "rb") as fh:
                parts.append(fh.read())
        data = parts[0]
        if rel.endswith(".wdt") and len(parts) > 1:
            data = join_wdt(parts)
            joined.append(rel)
        elif not all(b == data for b in parts):
            assert FIRST and not rel.endswith((".adt", ".trs")), ("the bakes disagree on a file", rel)
            differ.append(rel)
        if re.search(rb"troll raid", data, re.I):
            assert rel.endswith(".trs"), ("a file names the folder inside", rel)
            data, k = re.subn(rb"troll raid", NEW.encode(), data, flags=re.I)
            inside.append((rel, k))
        if data == parts[0]:
            os.link(paths[0], dst)
        else:
            with open(dst, "wb") as fh:
                fh.write(data)
        n += 1
    extra = sorted(walk(EXTRA)) if os.path.isdir(EXTRA) else []
    for rel in extra:
        new = SCREENS.get(rel.lower(), rel)
        assert new.lower() not in seen, ("two files for one name", new)
        seen[new.lower()] = rel
        os.makedirs(os.path.dirname("%s/%s" % (DST, new)), exist_ok=True)
        os.link("%s/%s" % (EXTRA, rel), "%s/%s" % (DST, new))
    shine = 0
    if SHINE:
        for rel in walk(W + "/shine/out"):
            dst = "%s/%s" % (DST, rel)
            if os.path.exists(dst):                      # only the masks of textures the tiles use
                os.remove(dst)                           # the link, not the file of the bake
                os.link("%s/shine/out/%s" % (W, rel), dst)
                shine += 1
    liquid = 0
    if LIQUID:
        for rel in walk(W + "/liquid/new"):
            dst = "%s/%s" % (DST, rel_new(rel))
            if os.path.exists(dst):
                os.remove(dst)                           # the link, not the file of the bake
                os.link("%s/liquid/new/%s" % (W, rel), dst)
                liquid += 1
    plants = 0
    if PLANTS:
        for rel in walk(W + "/ground_effects/baked"):
            dst = "%s/%s" % (DST, rel)
            if not os.path.exists(dst):
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                os.link("%s/ground_effects/baked/%s" % (W, rel), dst)
                plants += 1
    pilot = 0
    if "--azsuna-fixes" in sys.argv:
        new = {"world/maps/%s/%s" % (NEW, f): W + "/azsuna_joins/tiles/" + f for f in os.listdir(W + "/azsuna_joins/tiles")}
        new.update({rel_new(rel): "%s/liquid/azsuna/%s" % (W, rel) for rel in walk(W + "/liquid/azsuna")})
        for rel, src in new.items():
            os.remove("%s/%s" % (DST, rel))              # the link, not the file of the bake
            os.link(src, "%s/%s" % (DST, rel))
            pilot += 1
    indoor = 0
    if INDOOR:
        for rel in walk(W + "/wmo_minimaps/tiles"):
            os.link("%s/wmo_minimaps/tiles/%s" % (W, rel), "%s/textures/minimap/%s" % (DST, rel))
            indoor += 1
        with open(W + "/wmo_minimaps/md5translate_add.trs", "rb") as fh:
            add = fh.read()
        with open(DST + "/textures/minimap/md5translate.trs", "rb") as fh:
            old = fh.read()
        eol = b"\r\n" if b"\r\n" in old else b"\n"
        with open(DST + "/textures/minimap/md5translate.trs", "wb") as fh:      # already a file of its own (renamed inside)
            fh.write(old.rstrip(b"\r\n") + eol + eol.join(add.split(b"\n")).rstrip(b"\r\n") + eol)
    whole = solid(DST)
    want = set()
    for name in BAKES:
        with open("%s/bake/%s/wxl-terrain-height-textures.txt" % (W, name), encoding="utf-8") as fh:
            want |= {x.split("\t")[1].strip().replace("\\", "/").lower() for x in fh if "\t" in x and x[0] != "#"}
    out = sorted(walk(DST))
    left = [f for f in out if "troll raid" in f.lower()]
    trs = open(DST + "/textures/minimap/md5translate.trs", encoding="latin1").read().split("\n")
    pairs = [x.split("\t") for x in trs if "\t" in x]
    assert all(len(b.strip()) <= 39 for _a, b in pairs), "the client keeps 39 characters of a minimap file's name"
    have = {f.lower() for f in out}
    missing = [b for _a, b in pairs if ("textures/minimap/" + b.replace("\\", "/")).strip().lower() not in have]
    with open("%s/world/maps/%s/%s.wdt" % (DST, NEW, NEW), "rb") as fh:
        wdt = fh.read()
    at = wdt.index(b"NIAM") + 8
    flagged = {(k % 64, k // 64) for k in range(4096) if struct.unpack_from("<I", wdt, at + 8 * k)[0] & 1}
    tiles = {tuple(map(int, f[:-4].split("_")[-2:])) for f in out if f.endswith(".adt")}
    res = {"bakes": BAKES, "files": n, "renamed": renamed, "changed inside": inside, "joined": joined,
           "left with the old name": left, "minimap lines": len(pairs), "minimap files missing": missing[:5],
           "extra files": len(extra), "height maps missing": sorted(want - have), "tiles": len(tiles),
           "tiles flagged in the WDT": len(flagged), "flag and file disagree": sorted(flagged ^ tiles), "destroyable flag off": whole}
    if FIRST or SHINE or INDOOR or LIQUID or PLANTS:
        res.update({"files two bakes hold in different versions": len(differ), "shine masks": shine, "liquids repaired": liquid, "files of plants": plants, "pilot files changed": pilot,
                    "indoor minimap tiles": indoor})
        with open(W + "/client_differ.txt", "w", encoding="utf-8", newline="\n") as fh:
            fh.write("".join("%s\t%s\n" % (rel, " ".join(p.split("/bake/")[1].split("/")[0] for p in srcs[rel])) for rel in differ))
    with open(W + "/client_stage.json", "w", encoding="utf-8") as fh:
        json.dump(res, fh, indent=1)
    print(json.dumps(res))
    assert not left and not missing and flagged == tiles and not res["height maps missing"]
    if os.path.isdir(FINAL):
        shutil.rmtree(FINAL)
    os.rename(DST, FINAL)


if __name__ == "__main__":
    main()
