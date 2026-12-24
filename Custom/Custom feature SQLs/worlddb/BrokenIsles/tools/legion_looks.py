#!/usr/bin/env python3
"""Broken Isles looks, the id half: which display id each Legion look gets here. Writes only K:/tmp/legion_step1/out.

    assign(pull)     called by gen_legion_import.py before each zone import
    main             python legion_looks.py 7334 ...   prints the counts and writes looks_<zone>.md

A Legion display id keeps its number when we have it with the same model, or do not have it at all (then the looks step
adds the row). An id we use for another model gets a fresh one from 880,001 up. A row that legion_client_release.py brought
into the shared tables (client_released.json) is ours, whatever its model is called: people get a model file of their own, and
its name would look like somebody else's. Fresh ids are kept in
p2_looks_map.json and never change once given. The importer reads that file and staged_ids.json (the display ids that
the looks step has to bring before the import may be applied).
"""
import csv
import json
import os
import re
import sys
from collections import Counter, defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import legion_common as LC  # noqa: E402

I = LC.I
OUT = LC.STAGE + "/out"
MAP_FILE, STAGED = OUT + "/p2_looks_map.json", OUT + "/staged_ids.json"
LISTFILE = "K:/Dark-Chaos/wow.export-main/tools/.casc-cache/community-listfile.csv"
FRESH = 880001
RELEASED = os.path.join(os.path.dirname(os.path.abspath(__file__)), "client_released.json")


def norm(p):
    p = (p or "").strip().replace("\\", "/").lower()
    return p[:-4] + ".m2" if p.endswith((".mdx", ".mdl")) else p


def model_stem(p):
    """Model file name without LOD and HD suffixes, as in p2_looks_inv.py: moth_low.m2 and moth.m2 are one creature."""
    return re.sub(r"(_low\d*|_hd)$", "", p.rsplit("/", 1)[-1].rsplit(".", 1)[0])


def dc_rows(name):
    with open(os.path.join(LC.CSV_DIR, name), encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


class Looks:
    def __init__(self):
        self.cdi = {I(r["ID"]): r for r in LC.wago("CreatureDisplayInfo")}
        self.cmd = {I(r["ID"]): I(r["FileDataID"]) for r in LC.wago("CreatureModelData")}
        self.gdi = {I(r["ID"]): I(r["FileDataID"]) for r in LC.wago("GameObjectDisplayInfo")}
        want = set(self.cmd.values()) | set(self.gdi.values())
        self.path = {}
        with open(LISTFILE, encoding="utf-8", errors="replace") as fh:
            for line in fh:
                a, _s, b = line.partition(";")
                if a.isdigit() and int(a) in want:
                    self.path[int(a)] = norm(b)
        m = {I(r["ID"]): norm(r["ModelName"]) for r in dc_rows("CreatureModelData.csv")}
        self.dc_c = {I(r["ID"]): m.get(I(r["ModelID"]), "") for r in dc_rows("CreatureDisplayInfo.csv")}
        self.dc_g = {I(r["ID"]): norm(r["ModelName"]) for r in dc_rows("GameObjectDisplayInfo.csv")}
        rel = _load(RELEASED, {}).values()
        self.ours = {k: {i for t in rel for i in map(int, t.get(n, ()))} for k, n in
                     (("c", "CreatureDisplayInfo"), ("g", "GameObjectDisplayInfo"))}

    def look(self, did, kind):
        """(verdict, model path): have | row | collision | no_source."""
        fid = self.cmd.get(I(self.cdi[did]["ModelID"]), 0) if kind == "c" and did in self.cdi else (
            self.gdi.get(did, 0) if kind == "g" else 0)
        path = self.path.get(fid, "fdid %d" % fid if fid else "")
        dc = (self.dc_c if kind == "c" else self.dc_g).get(did)
        if dc is None:
            return ("row" if fid else "no_source"), path
        if not fid or did in self.ours[kind] or os.path.basename(dc) == os.path.basename(path) or (
                kind == "c" and model_stem(dc) == model_stem(path)):
            return "have", path or dc
        return "collision", path


def wanted(pull):
    """({creature display: {users}}, {object display: {users}}) of a zone pull."""
    c, g = defaultdict(set), defaultdict(set)
    for r in pull["creature_template_model"]:
        c[r["CreatureDisplayID"]].add(r["CreatureID"])
    for r in pull["creature"]:
        d = (r.get("_raw") or {}).get("modelid", 0)
        if d:
            c[d].add(r["id"])
    for t, k in (("creature_addon", "guid"), ("creature_template_addon", "entry")):
        for r in pull[t]:
            if r["mount"]:
                c[r["mount"]].add("%s mount %d" % (t, r[k]))
    for r in pull["gameobject_template"]:
        if r["displayId"]:
            g[r["displayId"]].add(r["entry"])
    return c, g


def _load(path, default):
    if os.path.exists(path):
        with open(path, encoding="utf-8") as fh:
            return json.load(fh)
    return default


def assign(pull, looks=None):
    """Give every look of the pull its id; returns {"c" | "g": {display: (verdict, model, our id or 0, users)}}."""
    looks = looks or Looks()
    maps = _load(MAP_FILE, {"creature_display": {}, "gameobject_display": {}})
    staged = _load(STAGED, {})
    out = {}
    for kind, want, key, dkey in zip("cg", wanted(pull), ("creature_display", "gameobject_display"),
                                     ("creature_displays", "go_displays")):
        have = maps[key]
        used = {v for k, v in have.items() if v >= FRESH} | set(looks.dc_c if kind == "c" else looks.dc_g)
        nxt = FRESH
        out[kind] = {}
        st = set(staged.get(dkey, []))
        for d in sorted(want):
            v, path = looks.look(d, kind)
            if v == "no_source":
                have.pop(str(d), None)
                out[kind][d] = (v, path, 0, want[d])
                continue
            if v == "collision":
                if have.get(str(d), 0) < FRESH:
                    while nxt in used:
                        nxt += 1
                    have[str(d)] = nxt
                    used.add(nxt)
            else:
                have[str(d)] = d
            if v != "have":
                st.add(have[str(d)])
            out[kind][d] = (v, path, have[str(d)], want[d])
        staged[dkey] = sorted(st)
    for path, obj in ((MAP_FILE, maps), (STAGED, staged)):
        with open(path + ".tmp", "w", encoding="utf-8", newline="\n") as fh:
            json.dump(obj, fh, indent=0, sort_keys=True)
        os.replace(path + ".tmp", path)
    return out


def main(zones):
    import legion_setup as LS
    looks = Looks()
    for z in zones:
        got = assign(LS.PS.pull(LS.PS.Scope(zones=[z])), looks)
        md = ["# Looks of zone %d" % z, ""]
        for kind, name in (("c", "creature"), ("g", "object")):
            c = Counter(v[0] for v in got[kind].values())
            md.append("- %s displays %d: %s" % (name, len(got[kind]), dict(sorted(c.items()))))
            print(md[-1])
            for d, (v, path, new, users) in sorted(got[kind].items()):
                if v in ("collision", "no_source"):
                    md.append("  - %s %d %s -> %s, used by %s" % (
                        v, d, path, new or "nothing", sorted(map(str, users))[:6]))
        with open(OUT + "/looks_%d.md" % z, "w", encoding="utf-8", newline="\n") as fh:
            fh.write("\n".join(md) + "\n")


if __name__ == "__main__":
    main([int(a) for a in sys.argv[1:]] or [7334])
