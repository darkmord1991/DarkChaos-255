#!/usr/bin/env python3
"""Broken Isles (map 1220): can one walk to the flight masters, inns, yards and doors? Some minutes (start it in the background).

    python w_reach.py

Puts every point of the world layer on the navmesh of the staged server maps (walk_check.py's reader) and names those that are not on
the big walking part of the island, once for bots (they refuse steep polygons) and once for players. Writes reach.md. Reads only.
"""
import collections
import json
import pickle
import re
import sys

import w_common as C

sys.path.insert(0, "K:/tmp/legion_step1/terrain/tools")
import walk_check as WK  # noqa: E402

xyz = lambda r: tuple(float(r[k]) for k in ("position_x", "position_y", "position_z"))  # noqa: E731


def points():
    out = []
    for f, what in (("W03_flight_masters", "flight master"), ("W04_graveyards", "healer")):
        t = open("%s/%s.sql" % (C.SQL_OUT, f), encoding="utf-8").read()
        out += [(what, "%s %s" % (r["guid"], r.get("Comment", "")), xyz(r)) for r in C.table_rows(t, "creature")]
        if f.startswith("W04"):
            out += [("graveyard", "%s %s" % (r["ID"], r["Comment"]), (float(r["x"]), float(r["y"]), float(r["z"]))) for r in C.table_rows(t, "game_graveyard")]
    Z = C.zones()
    T = Z["creature_template"]
    for c in Z["creature"]:
        flag = int(T[c["id"]]["npcflag"]) if c["id"] in T else 0
        for bit, what in ((C.INNKEEPER, "innkeeper"), (C.FLIGHTMASTER, "flight master")):
            if flag & bit:
                out.append((what, "%s %s" % (c["guid"], T[c["id"]]["name"]), xyz(c)))
    for d in json.load(open(C.WORLD + "/doors.json")):
        out += [("door", "%d %s, way in" % (d["map"], d["name"]), tuple(d["in"])), ("door", "%d %s, exit point" % (d["map"], d["name"]), tuple(d["out"]))]
    return out


def main():
    pts = points()
    res = {}
    for who, allow in (("bots", 1 | 4 | 8), ("players", 1 | 4 | 8 | 16)):
        m = WK.Mesh([(x, y) for x in range(64) for y in range(64)], allow)
        size = collections.Counter(m.root(i) for i, p in enumerate(m.poly) if p)
        res[who] = [(k is not None) and (m.root(k), size[m.root(k)]) for k in (m.find(*p) for _w, _n, p in pts)]
        print(who, len(m.poly), "polygons, biggest parts", size.most_common(6), flush=True)
        res[who + " parts"] = size.most_common(12)
    pickle.dump((pts, res), open(C.KEEP + "/reach.pkl", "wb"))
    with open(C.WORLD + "/reach.md", "w", encoding="utf-8", newline="\n") as fh:
        for who in ("bots", "players"):
            main_part = res[who + " parts"][0][0]
            fh.write("\n# %s: points not on the main walking part (%d polygons)\n\n" % (who, res[who + " parts"][0][1]))
            tot = collections.Counter(w for w, _n, _p in pts)
            bad = [(w, n, p, r) for (w, n, p), r in zip(pts, res[who]) if not r or r[0] != main_part]
            cnt = collections.Counter(b[0] for b in bad)
            fh.write(", ".join("%s %d of %d" % (w, tot[w] - cnt[w], tot[w]) for w in tot) + " are on it.\n\n")
            for w, n, p, r in bad:
                fh.write("- %s %s (%.0f %.0f %.0f): %s\n" % (w, re.sub(r"\s+", " ", n), *p, "no polygon" if not r else "part of %d polygons" % r[1]))
    print("reach.md written")


if __name__ == "__main__":
    main()
