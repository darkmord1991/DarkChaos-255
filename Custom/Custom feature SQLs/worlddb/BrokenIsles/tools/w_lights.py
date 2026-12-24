#!/usr/bin/env python3
"""Broken Isles, world layer: sky, fog, sun and water colours of map 1220 from the 7.3.5 tables. STAGE ONLY.

    python w_lights.py          writes the rows and checks them (seconds)

Writes K:/tmp/legion_step3/world/map_rows/ Light, LightParams, LightintBand, LightfloatBand, LightSkybox .csv and
CDBC/ZoneLight.csv, CDBC/ZoneLightPoint.csv (the zones' outlines; only the test client reads them), sky/want.txt (sky models the
test client lacks, for w_skyboxes_bake.sh) and lights.json (which rows the Azsuna release needs: w_azsuna_client.py).

The conversion is darkclient335's make_zone_lights.py, whose functions are used here; the tool itself is not run, because it
renumbers other sessions' outlines and knows one source map only. LightData's columns mean the same in 7.3.5: against the params
our table and Legion's share, the columns agree with our 18 bands in 470 of 473 to 116 of 116 comparable cases.

Ids: Light 7000 up, LightParams 24000 up (bands by the formula (param - 1) * 18 and * 6), LightSkybox Legion's own ids (free: ours
end at 230), outlines behind our last one, those of the Azsuna release first, because the numbers have to be without gaps.
"""
import collections
import csv
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, "K:/Dark-Chaos/darkclient335/Tools/DarkChaosZoneLights"]
import make_zone_lights as Z  # noqa: E402
import p1_map_rows as MR  # noqa: E402

MR.LEAVE_OUT = True                         # rows of ours that are in the shared CSVs already count as new

MAP, WORLD = 1220, "K:/tmp/legion_step3/world"
OUT = WORLD + "/map_rows"
WAGO = "K:/tmp/legion_step0/wago_735/"
RELEASE = "K:/tmp/legion_step3/terrain/azsuna_release/tiles.json"     # the tiles that go into the test client first
CENSUS = "K:/tmp/legion_step1/terrain/census.json"
LISTFILE = "K:/Dark-Chaos/wow.export-main/tools/.casc-cache/community-listfile.csv"
FIRST_LIGHT, FIRST_PARAM = 7000, 24000
SEE = 100.0                                        # a light counts where the camera stands inside its reach; this much more for safety
CHECKS = "K:/Dark-Chaos/darkclient335/Tools/DarkChaosChecks"


def wago(name):
    with open(WAGO + name + ".csv", encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


def write(name, rows):
    path = "%s/%s.csv" % (OUT, name)
    bom, header, _ = MR.read("%s/%s.csv" % (MR.LC.CSV_DIR, name))
    assert all(len(r) == len(header) for r in rows), name
    MR.write(path, bom, header, [[str(v) for v in r] for r in rows])


def ids_of(name):
    return {int(r[0]) for r in MR.ours(name)[2]}


def client_has():
    here = os.getcwd()
    os.chdir(CHECKS)
    sys.path.insert(0, CHECKS)
    try:
        from dcchecks import chain, common, mpq
        cfg = common.Config()
        c = cfg.client("test")
        return chain.Chain(mpq.StormLib(cfg["stormlib"]), c["data"], c["locale"], "test").exists
    finally:
        os.chdir(here)


def tile_distance(x, y, tiles):
    """yards from a world point to the nearest of the tiles"""
    px, py = (Z.HALF_WORLD - y) / Z.TILE, (Z.HALF_WORLD - x) / Z.TILE
    return min((max(tx - px, 0, px - tx - 1) ** 2 + max(ty - py, 0, py - ty - 1) ** 2) ** 0.5 for tx, ty in tiles) * Z.TILE


def main():
    tiles = sorted({tuple(map(int, t.split("_"))) for v in json.load(open(RELEASE)).values() for t in v})
    lights = sorted((r for r in wago("Light") if int(r["ContinentID"]) == MAP), key=lambda r: int(r["ID"]))
    params = {int(r["ID"]): r for r in wago("LightParams")}
    data, boxes = collections.defaultdict(list), {int(r["ID"]): r for r in wago("LightSkybox")}
    for r in wago("LightData"):
        data[int(r["LightParamID"])].append(r)
    points = collections.defaultdict(list)
    for r in wago("ZoneLightPoint"):
        points[int(r["ZoneLightID"])].append(r)
    zones = sorted((r for r in wago("ZoneLight") if int(r["MapID"]) == MAP), key=lambda r: int(r["ID"]))
    slots = lambda r: [int(r["LightParamsID_%d" % k]) for k in range(8)]  # noqa: E731

    # --- outlines, and what the release needs ---
    outline, near = {}, {}
    for z in zones:
        p = sorted(points[int(z["ID"])], key=lambda r: (int(r["PointOrder"]), int(r["ID"])))
        outline[z["ID"]] = [(Z.HALF_WORLD - float(q["Pos_1"]), Z.HALF_WORLD - float(q["Pos_0"])) for q in p]
        assert len(p) >= 3 and any(l["ID"] == z["LightID"] for l in lights), z
        near[z["ID"]] = any(Z.inside((tx + (i + .5) / 16) * Z.TILE, (ty + (j + .5) / 16) * Z.TILE, outline[z["ID"]])
                            for tx, ty in tiles for i in range(16) for j in range(16))
    first = [r for r in lights if not float(r["GameCoords_0"]) and not float(r["GameCoords_1"])]
    assert len(first) == 1, "Legion has one row for the whole map"
    want = {first[0]["ID"]} | {z["LightID"] for z in zones if near[z["ID"]]}
    want |= {r["ID"] for r in lights if r not in first and tile_distance(float(r["GameCoords_0"]), float(r["GameCoords_1"]), tiles)
             <= max(float(r["GameFalloffEnd"]), 0) + SEE}

    # --- params, bands, sky models ---
    used = sorted({p for r in lights for p in slots(r)} - {0})
    assert all(p in params and data.get(p) for p in used), "a param without colours"
    new = {p: FIRST_PARAM + i for i, p in enumerate(used)}
    fb = MR.read(MR.LC.CSV_DIR + "/LightfloatBand.csv")[2]
    fixed = {}
    for band in Z.FLOAT_FIXED:                     # Legion has no such column: the value most stock params have
        seen = collections.Counter(r[2 + Z.KEYS_MOST] for r in fb if int(r[0]) <= 6000 and (int(r[0]) - 1) % 6 == band and int(r[1]) > 0)
        fixed[band] = seen.most_common(1)[0][0]
    names = {}
    need = {int(boxes[int(params[p]["LightSkyboxID"])]["SkyboxFileDataID"]) for p in used if int(params[p]["LightSkyboxID"])}
    with open(LISTFILE, encoding="utf-8") as fh:
        for line in fh:
            a, _, b = line.partition(";")
            if int(a) in need:
                names[int(a)] = b.strip()
    ours = {r[1].lower(): int(r[0]) for r in MR.ours("LightSkybox")[2]}
    exists, sky, sky_rows, bake = client_has(), {}, [], []
    for s in sorted({int(params[p]["LightSkyboxID"]) for p in used} - {0}):
        m2 = names[int(boxes[s]["SkyboxFileDataID"])]
        name = (m2[:-3] + ".mdx").replace("/", "\\")
        if not exists(m2.replace("/", "\\")) or os.path.exists("%s/sky/baked/%s" % (WORLD, m2)):   # ours, released or not
            bake.append(m2)
        if name in ours:
            sky[s] = ours[name]
        else:
            sky[s] = s
            sky_rows.append([s, name, int(boxes[s]["Flags"]) & 7])
    p_rows, i_rows, f_rows = [], [], []
    for p in used:
        r, d, keys = params[p], new[p], sorted(data[p], key=lambda q: int(q["Time"]))
        assert all(0 <= int(q["Time"]) < Z.DAY for q in keys)
        p_rows.append([d, int(float(r["HighlightSky"])), sky.get(int(r["LightSkyboxID"]), 0), r["CloudTypeID"]]
                      + [Z.num(float(r[c])) for c in ("Glow", "WaterShallowAlpha", "WaterDeepAlpha", "OceanShallowAlpha", "OceanDeepAlpha")])
        for b, col in enumerate(Z.INT_BANDS):
            i_rows.append(Z.band_row((d - 1) * 18 + b + 1, [(int(q["Time"]), Z.Colour(q[col])) for q in keys]))
        for b in range(6):
            if b in Z.FLOAT_BANDS:
                f_rows.append(Z.band_row((d - 1) * 6 + b + 1, [(int(q["Time"]), Z.Number(q[Z.FLOAT_BANDS[b]])) for q in keys]))
            else:
                f_rows.append([(d - 1) * 6 + b + 1, 1] + ["0"] * Z.KEYS_MOST + [fixed[b]] + ["0"] * (Z.KEYS_MOST - 1))

    # --- lights and outlines ---
    order = first + [r for r in lights if r not in first and r["ID"] in want] + [r for r in lights if r["ID"] not in want]
    lid = {r["ID"]: FIRST_LIGHT + i for i, r in enumerate(order)}
    l_rows = []
    for r in order:
        x, y, z = (float(r["GameCoords_%d" % k]) for k in range(3))
        at = [0, 0, 0, 0, 0] if r in first else [Z.num(v) for v in (
            (Z.HALF_WORLD - y) * 36, z * 36, (Z.HALF_WORLD - x) * 36, float(r["GameFalloffStart"]) * 36, float(r["GameFalloffEnd"]) * 36)]
        l_rows.append([lid[r["ID"]], MAP] + at + [new.get(p, 0) for p in slots(r)])
    zid, pid = max(ids_of("CDBC/ZoneLight")) + 1, max(ids_of("CDBC/ZoneLightPoint")) + 1
    z_rows, q_rows = [], []
    for z in sorted(zones, key=lambda z: (not near[z["ID"]], int(z["ID"]))):
        z_rows.append([zid, z["Name"], MAP, lid[z["LightID"]]])
        for k, (px, py) in enumerate(outline[z["ID"]], 1):
            q_rows.append([pid, zid, Z.num(px), Z.num(py), k])
            pid += 1
        zid += 1

    new_rows = {"Light": l_rows, "LightParams": p_rows, "LightintBand": i_rows, "LightfloatBand": f_rows, "LightSkybox": sky_rows,
                "CDBC/ZoneLight": z_rows, "CDBC/ZoneLightPoint": q_rows}
    os.makedirs(OUT + "/CDBC", exist_ok=True)
    for t, rows in new_rows.items():
        assert not {int(r[0]) for r in rows} & ids_of(t), (t, "ids taken")
        write(t, rows)
    os.makedirs(WORLD + "/sky", exist_ok=True)
    with open(WORLD + "/sky/want.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("".join(b + "\n" for b in bake))
    n = sum(near.values())
    rel_params = {new[p] for r in lights if r["ID"] in want for p in slots(r) if p}
    rel_sky = {sky[int(params[p]["LightSkyboxID"])] for p in used if new[p] in rel_params and int(params[p]["LightSkyboxID"])}
    with open(OUT + "/lights.json", "w", encoding="utf-8") as fh:
        json.dump({"Light": sorted(lid[i] for i in want), "LightParams": sorted(rel_params), "LightSkybox": sorted(rel_sky),
                   "ZoneLight": [r[0] for r in z_rows[:n]], "models": {str(sky[s]): names[int(boxes[s]["SkyboxFileDataID"])] for s in sky}}, fh, indent=1)
    for t, rows in new_rows.items():
        print("%-22s %5d rows, %s..%s" % (t, len(rows), rows[0][0], rows[-1][0]))
    print("the Azsuna release needs %d lights, %d params, %d sky models, %d outlines; sky models that are not stock: %d of %d"
          % (len(want), len(rel_params), len(rel_sky), n, len(bake), len(sky)))
    print("float bands 2, 4, 5 take", [fixed[b] for b in Z.FLOAT_FIXED])


if __name__ == "__main__":
    main()
