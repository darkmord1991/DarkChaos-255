#!/usr/bin/env python3
"""Broken Isles (map 1220): the pictures of the map window and the fog pieces of the zone maps. STAGE ONLY.

    python w_worldmap.py        about 20 seconds; after w_retail_tables.sh (pictures) and p1_map_rows.py (areas, map rows)

Writes K:/tmp/legion_step3/world/
  map_rows/WorldMapOverlay.csv, map_rows/check/WorldMapOverlay.dbc      the new rows; the whole table compiled and read back
  client/Interface/WorldMap/<map>/...      base pictures, fog pieces, glow of the zones, floors of Dalaran
  client/Interface/WorldMap/BrokenIsles.zmp                             which zone lies where on the continent map
  client/Interface/TaxiFrame/TaxiMap1220.blp                            the flight map
  worldmap.md                              counts and notes;  preview/*.png  every map with all its pieces

Everything comes from the local retail client. Rules are Pandaria's (p1_worldmap.py, p1_worldmap_zones.py):
  * a piece needs an area with an exploration bit below 4096: the old client takes any other area for explored;
  * retail has no hit rects (it asks the picture's alpha); here a piece gets the largest rectangle inside its opaque part;
  * the last row and column of a piece are cut to the size WorldMapFrame.lua reads;
  * the continent picture has Argus in its sky. The retail client covers it with a second picture until the player has been
    there; here that cover is painted in for good, and the flight map is cut from the same picture (Blizzard's own
    taximap1220 is an unfinished satellite picture with white squares);
  * Blizzard's zone grid is used as it is (it agrees with the area ids of our tiles). Only Dalaran's cells go to Azsuna,
    like Dalaran in Northrend: its map row has no bounds, and one gets to the city's map from Azsuna's.
"""
import csv
import io
import json
import os
import shutil
import struct
import sys
from collections import Counter

import numpy as np
from PIL import Image, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.abspath(os.path.join(HERE, "..", "..", "Pandaria", "tools")))
import p1_map_rows as MR  # noqa: E402
import p1_worldmap as wm  # noqa: E402
import p1_worldmap_continents as wc  # noqa: E402

MR.LEAVE_OUT = True                                   # rows of ours that are in the shared CSVs already count as new

W, RET, ART = MR.WORLD, MR.WORLD + "/retail", MR.WORLD + "/art_src"
CLIENT, PREVIEW = W + "/client", W + "/preview"
UIMAP = {1225: 619, 1227: 630, 1228: 634, 1229: 641, 1230: 646, 1231: 650, 1232: 680, 1236: 790}   # map row -> retail UiMap
ARGUS_COVER = 4940                      # retail WorldMapOverlay on the continent, shown until the player has been on Argus
ZMP, ZMP_NORTHREND = 1092881, 804939
LETTERING = (686, 535, 112, 115)        # the part of the title on the continent picture that reaches into the flight map


def rows(name):
    with open("%s/%s.csv" % (RET, name), encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


def staged_rows(name):
    with open("%s/%s.csv" % (MR.OUT, name), encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


def art(fid):
    with open("%s/%s.blp" % (ART, fid), "rb") as fh:
        return fh.read()


class Stage:
    """client files, each name once"""
    def __init__(self):
        self.files = {}

    def put(self, rel, data):
        assert rel.lower() not in self.files, ("twice", rel)
        p = "%s/Interface/%s" % (CLIENT, rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, "wb") as fh:
            fh.write(data)
        self.files[rel.lower()] = len(data)


def blp512(img):
    """BLP2 DXT1 with all mips, any power-of-two size (TaxiMap870.blp has the same head)"""
    t = np.asarray(img.convert("RGBA")).astype(np.float64)
    h0, w0 = t.shape[:2]
    mips = []
    while True:
        mips.append(wc.dxt1(np.rint(t).astype(np.uint8)))
        if t.shape[0] == 1:
            break
        t = t.reshape(t.shape[0] // 2, 2, t.shape[1] // 2, 2, 4).mean((1, 3))
    head = bytearray(1172)
    head[0:4] = b"BLP2"
    struct.pack_into("<I4B2I", head, 4, 1, 2, 0, 0, 1, w0, h0)
    at = 1172
    for i, m in enumerate(mips):
        struct.pack_into("<I", head, 20 + 4 * i, at)
        struct.pack_into("<I", head, 84 + 4 * i, len(m))
        at += len(m)
    return bytes(head) + b"".join(mips)


def paste(canvas, data, xy):
    canvas.alpha_composite(wm.rgba(data), xy)


def main():
    for d in (CLIENT + "/Interface/WorldMap", CLIENT + "/Interface/TaxiFrame", PREVIEW):
        if os.path.isdir(d):
            shutil.rmtree(d)
        os.makedirs(d)
    st, notes = Stage(), []
    names = {int(a): os.path.basename(b) for a, b in
             (x.strip().split(";") for x in open(ART + "/names.txt", encoding="utf-8"))}
    wma = {int(r["ID"]): r for r in staged_rows("WorldMapArea")}
    areas = {int(r["ID"]): r for r in staged_rows("AreaTable")}
    ui_art = {int(r["UiMapID"]): int(r["UiMapArtID"]) for r in rows("UiMapXMapArt") if r["PhaseID"] == "0"}
    glow = {int(r["ID"]): int(r["HighlightFileDataID"]) for r in rows("UiMapArt")}
    base, pieces, tiles = {}, {}, {}
    for t in rows("UiMapArtTile"):
        base.setdefault(int(t["UiMapArtID"]), []).append(t)
    for o in rows("WorldMapOverlay"):
        pieces.setdefault(int(o["UiMapArtID"]), []).append(o)
    for t in rows("WorldMapOverlayTile"):
        tiles.setdefault(int(t["WorldMapOverlayID"]), []).append(t)
    floors = {f: ui for f, (ui, _name) in MR.FLOORS.items()}
    assert set(wma) - set(UIMAP) == {1226}, "a map row without a picture"

    # ---- base pictures
    pics = {}
    for key, ui, folder, stem in ([(k, UIMAP[k], wma[k]["AreaName"], wma[k]["AreaName"]) for k in UIMAP]
                                  + [((1226, f), ui, wma[1226]["AreaName"], "%s%d_" % (wma[1226]["AreaName"], f)) for f, ui in floors.items()]):
        tl = base[ui_art[ui]]
        assert len(tl) == 12, (key, len(tl))
        pic = Image.new("RGBA", (1024, 768))
        data = {}
        for t in tl:
            r, c = int(t["RowIndex"]), int(t["ColIndex"])
            data[r * 4 + c + 1] = b = art(t["FileDataID"])
            i = wm.blp_info(b, folder)
            assert (i["w"], i["h"]) == (256, 256), (folder, i)
            paste(pic, b, (c * 256, r * 256))
        if key == 1225:                       # Argus out of the sky: only the tiles it touches are packed anew
            o = next(o for o in pieces[ui_art[ui]] if int(o["ID"]) == ARGUS_COVER)
            ox, oy, w, h = (int(o[k]) for k in ("OffsetX", "OffsetY", "TextureWidth", "TextureHeight"))
            cover = Image.new("RGBA", (1024, 768))
            part = Image.new("RGBA", (1024, 1024))
            for t in tiles[ARGUS_COVER]:
                paste(part, art(t["FileDataID"]), (int(t["ColIndex"]) * 256, int(t["RowIndex"]) * 256))
            cover.paste(part.crop((0, 0, w, h)), (ox, oy))
            pic.alpha_composite(cover)
            touched = []
            for n in data:
                box = ((n - 1) % 4 * 256, (n - 1) // 4 * 256)
                box += (box[0] + 256, box[1] + 256)
                if cover.crop(box).getchannel("A").getextrema()[1]:
                    data[n] = blp512(pic.crop(box))
                    touched.append(n)
            notes.append("continent picture: tiles %s packed anew without Argus" % sorted(touched))
        for n, b in data.items():
            st.put("WorldMap/%s/%s%d.blp" % (folder, stem, n), b)
        pics[key] = pic
    for k, ui in UIMAP.items():
        f = glow[ui_art[ui]]
        if k != 1225:
            assert f, ("no glow", k)
            b = art(f)
            assert wm.blp_info(b, "glow")["w"] == 128, k
            st.put("WorldMap/%s/%sHighlight.blp" % (wma[k]["AreaName"], wma[k]["AreaName"]), b)

    # ---- fog pieces
    bom, header, have = MR.ours("WorldMapOverlay")
    next_id = max(int(r[0]) for r in have) + 1
    first_id, new, per_map, crops, no_area = next_id, [], {}, 0, Counter()
    for k in sorted(UIMAP):
        if k == 1225:
            continue
        folder, plain, textured, overlaps = wma[k]["AreaName"], [], [], 0
        for o in sorted(pieces.get(ui_art[UIMAP[k]], []), key=lambda r: int(r["ID"])):
            assert not int(o["PlayerConditionID"]), o
            ids = []
            for a in (int(o["AreaID[%d]" % n]) for n in range(4)):
                if a and a not in ids:
                    bit = int(areas[a]["AreaBit"]) if a in areas else 0
                    if 0 < bit < MR.BIT_LIMIT:
                        ids.append(a)
                    else:
                        no_area[a] += 1
            assert ids, ("piece without a usable area", o)
            w, h, ox, oy = (int(o[x]) for x in ("TextureWidth", "TextureHeight", "OffsetX", "OffsetY"))
            rect = [int(o["HitRect" + x]) for x in ("Top", "Left", "Bottom", "Right")]
            stem = ""
            if w:
                cols, rws = (w + 255) // 256, (h + 255) // 256
                tl = tiles[int(o["ID"])]
                assert len(tl) == cols * rws, (o["ID"], len(tl), w, h)
                canvas = Image.new("RGBA", (cols * 256, rws * 256))
                stems = set()
                for t in tl:
                    r, c, f = int(t["RowIndex"]), int(t["ColIndex"]), int(t["FileDataID"])
                    n = r * cols + c + 1
                    assert names[f].endswith("%d.blp" % n), (names[f], n)
                    stems.add(names[f][:-len("%d.blp" % n)])
                    b = art(f)
                    i = wm.blp_info(b, names[f])
                    fw, fh = wm.file_dim(w, c, cols), wm.file_dim(h, r, rws)
                    assert i["w"] >= fw and i["h"] >= fh, (names[f], i["w"], i["h"], fw, fh)
                    if (i["w"], i["h"]) != (fw, fh):
                        lost = wm.rgba(b)
                        lost.paste((0, 0, 0, 0), (0, 0, fw, fh))
                        assert not lost.getchannel("A").getextrema()[1], (names[f], "the cut part is not empty")
                        b = wm.blp_crop(b, fw, fh, names[f])
                        crops += 1
                    paste(canvas, b, (c * 256, r * 256))
                    st.put("WorldMap/%s/%s" % (folder, names[f]), b)
                assert len(stems) == 1, stems
                stem = stems.pop()
                part = canvas.crop((0, 0, w, h))
                pics[k].alpha_composite(part, (ox, oy))
                if not any(rect):
                    size, x0, y0, x1, y1 = wm.max_rect([v >= wm.ALPHA_MIN for v in part.getchannel("A").tobytes()], w, h)
                    assert size, (o["ID"], "nothing opaque")
                    rect = [oy + y0, ox + x0, oy + y1, ox + x1]
            assert rect[2] > rect[0] and rect[3] > rect[1] and rect[2] <= 768 and rect[3] <= 1024, (o["ID"], rect)
            (textured if w else plain).append(dict(
                MapAreaID=k, TextureName=stem, TextureWidth=w, TextureHeight=h, OffsetX=ox, OffsetY=oy, HitRectTop=rect[0],
                HitRectLeft=rect[1], HitRectBottom=rect[2], HitRectRight=rect[3],
                **{"AreaID_%d" % (n + 1): a for n, a in enumerate(ids)}))
        # the client takes the first rectangle under the mouse and paints in the order of the rows
        out = plain + textured
        for a in range(len(out)):
            for b in range(a):
                if min(out[a]["HitRectRight"], out[b]["HitRectRight"]) > max(out[a]["HitRectLeft"], out[b]["HitRectLeft"]) and \
                        min(out[a]["HitRectBottom"], out[b]["HitRectBottom"]) > max(out[a]["HitRectTop"], out[b]["HitRectTop"]):
                    overlaps += 1
        for r in out:
            new.append(MR.make(header, ID=next_id, **r))
            next_id += 1
        per_map[folder] = (len(out), len(textured), overlaps)
    MR.write(MR.OUT + "/WorldMapOverlay.csv", bom, header, new)
    n_old, n_new = MR.compile_check("WorldMapOverlay", header, new)
    ids = {int(r[0]) for r in new}
    for d in (MR.LC.REPO + "/Custom/DBCs", MR.LC.SERVER_DBC):
        assert not ids & MR.dbc_ids(d + "/WorldMapOverlay.dbc", "WorldMapOverlay"), ("ids taken", d)

    # ---- which zone lies where on the continent
    grid = list(struct.unpack("<16384I", open("%s/%d.zmp" % (ART, ZMP), "rb").read()))
    north = struct.unpack("<16384I", open("%s/%d.zmp" % (ART, ZMP_NORTHREND), "rb").read())
    assert not {4395, 4560, 4567, 4568, 4619, 4620, 4637, 4739, 4740} & set(north), "stock has Dalaran in the grid after all"

    def zone(a):
        return int(areas[a]["ParentAreaID"]) or a

    assert not {a for a in grid if a and a not in areas}, "a grid cell without an area row"
    moved = sum(1 for a in grid if a and zone(a) == MR.DALARAN)
    grid = [7334 if a and zone(a) == MR.DALARAN else a for a in grid]
    own = [0] * 16384
    for t, v in json.load(open(MR.CENSUS))["tiles"].items():
        x, y = map(int, t.split("_"))
        for q in range(4):
            c = Counter(v["area"][(q // 2 * 8 + j) * 16 + q % 2 * 8 + i] for j in range(8) for i in range(8))
            own[(y * 2 + q // 2) * 128 + x * 2 + q % 2] = c.most_common(1)[0][0]
    both = [(zone(a), zone(b)) for a, b in zip(grid, own) if a and b and a in areas and b in areas]
    assert sum(1 for a, b in zip(grid, own) if bool(a) != bool(b)) == 0, "the grid covers other tiles than ours"
    st.put("WorldMap/%s.zmp" % wma[1225]["AreaName"], struct.pack("<16384I", *grid))
    with_map = {int(r["AreaID"]) for r in wma.values()}
    cells = Counter(areas[zone(a)]["AreaName_Lang_enUS"] for a in grid if a and zone(a) in with_map)

    # ---- the flight map
    x0, y0, x1, y1 = MR.TAXI_CROP
    sea = pics[1225].convert("RGB")
    lx, ly, lw, lh = LETTERING                # the crop would cut "BROKEN ISLES" in two: the sea beside it goes over it
    mask = Image.new("L", (lw, lh))
    mask.paste(255, (8, 8, lw, lh - 8))
    sea.paste(sea.crop((lx - lw, ly, lx, ly + lh)), (lx, ly), mask.filter(ImageFilter.BoxBlur(6)))
    taxi = sea.resize((512, 512), Image.LANCZOS, box=(x0, y0, x1, y1))
    b = blp512(taxi)
    like = MR.LC.REPO + "/Custom/Client patches needed/Interface/TaxiFrame/TaxiMap870.blp"
    assert len(b) == os.path.getsize(like) and b[:20] == open(like, "rb").read(20), "not the format of TaxiMap870"
    st.put("TaxiFrame/TaxiMap1220.blp", b)

    for k, p in pics.items():
        p.convert("RGB").crop((0, 0, 1002, 668)).save("%s/%s.png" % (PREVIEW, "%d_%d" % k if isinstance(k, tuple) else k))
    wm.rgba(b).convert("RGB").resize((316, 352)).save(PREVIEW + "/taximap_as_shown.png")
    md = ["# Map window of the Broken Isles", "", "Written by tools/w_worldmap.py.", "",
          "WorldMapOverlay: %d rows, ids %d-%d; the compiled table has %d rows, the %d old ones unchanged." % (len(new), first_id, next_id - 1, n_new, n_old),
          "Client files: %d, %.1f MB. Tiles cut to the size the client reads: %d (the cut parts were empty)." % (
              len(st.files), sum(st.files.values()) / 1e6, crops), "",
          "| Map | pieces | with a picture | overlapping hit rectangles |", "|---|---|---|---|"]
    md += ["| %s | %d | %d | %d |" % ((k,) + v) for k, v in per_map.items()]
    md += ["", "Areas left out of the pieces (no terrain of their own, or no bit below 4096): %s" % ", ".join(
        "%d %s" % (a, areas[a]["AreaName_Lang_enUS"] if a in areas else "?") for a in sorted(no_area)), "",
           "Zone grid: %d of %d cells agree with the area ids of our tiles; %d cells of Dalaran now lead to Azsuna. Cells per map: %s" % (
               sum(a == b for a, b in both), len(both), moved, dict(cells)), ""] + ["- " + n for n in notes]
    with open(W + "/worldmap.md", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(md) + "\n")
    print("\n".join(md))


if __name__ == "__main__":
    main()
