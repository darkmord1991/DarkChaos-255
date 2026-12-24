#!/usr/bin/env python3
"""Broken Isles: fog distances of the lights taken from Legion (map 1220, the five-mans and raids).

    python w_fog.py          shows what it would change
    python w_fog.py --go     writes LightfloatBand.csv (the staged rows of the shared table) and the compiled table to --out

Legion does not use LightData.FogEnd: its fog is exp(-FogDensity / 1000 * (distance - FogScaler * far clip)), and the column holds
leftovers (0 or 40 = one yard in 171 of our 287 params). Our client reads FogEnd as the distance where everything is fog, so those
places were one flat colour (owner's picture, Azsuna, 2026-12-24). The distance written instead has its half way point where
Legion's fog has it: 2 * ln 2 * 1000 / density yards. For density 3 that is 462 yards; the rows where Blizzard kept both values
have 444 in the middle. Limits keep places playable: LIMITS below. A key that already had a longer distance keeps it.
"""
import collections
import csv
import math
import os
import subprocess
import sys

sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), "K:/Dark-Chaos/darkclient335/Tools/DarkChaosZoneLights"]
import make_zone_lights as Z  # noqa: E402

CSVS = "K:/Dark-Chaos/DarkChaos-255-Master/Custom/CSV DBC/"
WAGO = "K:/tmp/legion_step0/wago_735/"
MAPS = [1220, 1456, 1458, 1466, 1477, 1492, 1493, 1501, 1516, 1520, 1530, 1544, 1571, 1648, 1651, 1676, 1677, 1712, 1753]
SHORT = 100.0                                                    # yards; a param with a shorter key is taken for a leftover
LIMITS = {"open": (300, 700), "inside": (180, 500), "water": (60, 300)}


def read(name):
    with open(CSVS + name + ".csv", encoding="utf-8-sig", newline="") as fh:
        return list(csv.reader(fh))[1:]


def used():
    """param -> open / inside / water, for the maps of the Broken Isles"""
    use = collections.defaultdict(set)
    for r in read("Light"):
        for i, p in enumerate(r[7:15]):
            if p != "0" and int(r[1]) in MAPS:
                use[int(p)].add("water" if i in (1, 3) else "open" if r[1] == "1220" else "inside")
    return {p: "open" if "open" in v else "inside" if "inside" in v else "water" for p, v in use.items()}


def sources():
    """the rows a Legion param gives (18 colours, fog distance, fog scaler) -> its keys"""
    data = collections.defaultdict(list)
    with open(WAGO + "LightData.csv", encoding="utf-8-sig", newline="") as fh:
        for q in csv.DictReader(fh):
            data[q["LightParamID"]].append(q)
    out = {}
    for ks in data.values():
        ks.sort(key=lambda q: int(q["Time"]))
        if any(not 0 <= int(q["Time"]) < Z.DAY for q in ks):
            continue
        cols = [(Z.Colour, c) for c in Z.INT_BANDS] + [(Z.Number, "FogEnd"), (Z.Number, "FogScaler")]
        out.setdefault(tuple(tuple(map(str, Z.band_row(0, [(int(q["Time"]), k(q[c])) for q in ks])[1:])) for k, c in cols), ks)
    return out


def at(keys, t):
    """value at a time of day between the keys of a band"""
    for (t0, v0), (t1, v1) in zip(keys, keys[1:]):
        if t0 <= t <= t1:
            return v0 + (v1 - v0) * (t - t0) / max(t1 - t0, 1)
    return keys[-1][1] if t > keys[-1][0] else keys[0][1]


def rows():
    fl, col, src, new = {int(r[0]): r for r in read("LightfloatBand")}, {int(r[0]): r for r in read("LightintBand")}, sources(), {}
    for p, kind in sorted(used().items()):
        r = fl[(p - 1) * 6 + 1]
        n = int(r[1])
        old = [(int(t), float(v) / 36) for t, v in zip(r[2:2 + n], r[2 + Z.KEYS_MOST:2 + Z.KEYS_MOST + n])]
        if min(v for _t, v in old) >= SHORT:
            continue
        ks = src.get(tuple([tuple(col[(p - 1) * 18 + b + 1][1:]) for b in range(18)] + [tuple(fl[(p - 1) * 6 + b][1:]) for b in (1, 2)]))
        assert ks, ("no Legion param gives these rows", p)
        lo, hi = LIMITS[kind]
        keys = []
        for q in ks:
            d, t = float(q["FogDensity"]), int(q["Time"])
            keys.append((t, Z.Number(str(round(36 * max(min(at(old, t), hi), min(max(2000 * math.log(2) / d if d else hi, lo), hi)))))))
        new[r[0]] = (p, kind, old, [str(x) for x in Z.band_row(int(r[0]), keys)])
    return new


def main():
    new = rows()
    for k, (p, kind, old, r) in new.items():
        n = int(r[1])
        print("%6s %-6s %s -> %s" % (p, kind, [round(v) for _t, v in old][:6], [round(float(v) / 36) for v in r[18:18 + n]]))
    print(len(new), "params;", collections.Counter(v[1] for v in new.values()))
    if "--go" not in sys.argv:
        return
    path = CSVS + "LightfloatBand.csv"
    b = open(path, "rb").read()
    eol = b"\r\n" if b"\r\n" in b[:4000] else b"\n"
    ls, n = b.split(eol), 0
    for i, line in enumerate(ls):
        k = line.split(b",")[0].strip(b'"').decode("utf-8", "replace")
        if k in new:
            cells = next(csv.reader([line.decode("utf-8")]))
            r = new[k][3]
            assert len(cells) == len(r), k
            ls[i] = (",".join('"%s"' % v for v in r) if line.startswith(b'"') else ",".join(r)).encode()
            n += 1
    assert n == len(new)
    open(path, "wb").write(eol.join(ls))
    out = sys.argv[sys.argv.index("--out") + 1]
    print(subprocess.run([sys.executable, "-B", "-X", "utf8", "K:/Dark-Chaos/wow.export-main/tools/csv2wdbc.py", "--csv", path, "--out", out,
                          "--table", "LightFloatBand"], capture_output=True, text=True, stdin=subprocess.DEVNULL))


if __name__ == "__main__":
    main()
