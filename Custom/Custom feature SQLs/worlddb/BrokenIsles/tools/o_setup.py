#!/usr/bin/env python3
"""World bosses of the Broken Isles: the zone tools (legion_*.py, sim_stage.py, load_check.py) pointed at the stage of the eleven.

    import o_setup as O;  S = O.activate()      first, before any legion_* module
    python o_run.py <tool.py> [args]            any zone tool with this in place

The bosses stand in five zones, but they go live together. So they are one pseudo zone, 122000, on map 1220, with the hand-made file
o_bosses.py; the work is d_setup.py's, which does the same for a five-man. Only what differs from there is written here.

Numbers (free on live, in the shared tables and in the staged files on 2026-12-23):
  spawns 6,090,001 up    copies 8,600,000 up    items 461,000 up    references 880,600 up    game events 221-231
  displays 890,401 up and spell visuals 119,000-119,499, only for an id that we use for something else (d_setup.py's next place)
"""
import csv
import os
import re
import runpy
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
import d_setup as D  # noqa: E402

MAP, ZONE, FOLDER, NAME = 1220, 122000, "WorldBosses", "World bosses of the Broken Isles"
STAGE = os.environ.get("O_STAGE", "K:/tmp/legion_step3/worldbosses/stage")
STEP3 = "K:/tmp/legion_step3"
DATA = os.path.join(HERE, "o_bosses.py")
# the newest staged SQL of the five zones
ZONES = {z: D.JOINT + "/sql/" + z for z in ("Azsuna", "Valsharah", "Highmountain", "Stormheim", "Suramar")}      # joint stage, since 12-24
S = D.S


def zone_files():
    """[(zone, path)] of the zones' staged SQL, in the order they are applied; only read."""
    return [(z, "%s/%s" % (d, f)) for z, d in ZONES.items() if os.path.isdir(d)
            for f in sorted(os.listdir(d)) if re.match(r"\d\d_.*(?<!_revert)\.sql$", f)]


def own_looks(looks):
    """LOOK of o_bosses.py: a visual made of Legion's own kits, in our copy of Legion's visual tables (legion_visuals.py reads that first)."""
    src, out = "K:/tmp/legion_step0/wago_735/", STAGE + "/visuals/wago_735/"
    number = {s: 119400 + n for n, s in enumerate(looks)}
    done = {}
    for name in ("SpellVisual", "SpellVisualEvent", "SpellXSpellVisual"):
        with open("%s%s.csv" % (src if os.path.exists("%s%s.csv" % (src, name)) else D.JOINT + "/visuals/wago_735/", name), encoding="utf-8-sig",
                  newline="") as fh:
            rd = csv.DictReader(fh)
            done[name] = rd.fieldnames, list(rd)
    of = {}
    for r in done["SpellXSpellVisual"][1]:
        if r["DifficultyID"] == "0":
            of.setdefault(int(r["SpellID"]), r)
    base = {int(r["ID"]): r for r in done["SpellVisual"][1]}
    for s, (like, events) in looks.items():
        like = like if like is not None else int(of[s]["SpellVisualID"]) if s in of else 0
        done["SpellVisual"][1].append(dict(base[like] if like else base[3759], ID=number[s]))      # 3759: the plain ice trap
        for r in [r for r in done["SpellVisualEvent"][1] if like and int(r["SpellVisualID"]) == like]:
            done["SpellVisualEvent"][1].append(dict(r, ID=0, SpellVisualID=number[s]))
        for a, b, t, kit in events:
            done["SpellVisualEvent"][1].append(dict(done["SpellVisualEvent"][1][0], ID=0, StartEvent=a, EndEvent=b, TargetType=t,
                                                    SpellVisualKitID=kit, SpellVisualID=number[s]))
        if s in of:
            of[s]["SpellVisualID"] = number[s]
        else:
            done["SpellXSpellVisual"][1].append(dict(next(iter(of.values())), ID=0, SpellID=s, SpellVisualID=number[s]))
    for name, (head, rows) in done.items():
        with open(out + name + ".csv.tmp", "w", encoding="utf-8", newline="") as fh:
            w = csv.DictWriter(fh, head)
            w.writeheader()
            w.writerows(rows)
        os.replace(out + name + ".csv.tmp", out + name + ".csv")


def activate(looks=False):
    assert not any(m.startswith(("legion_", "pandaria_", "gen_pandaria")) for m in sys.modules), "activate() has to come first"
    D.ORDER += (MAP,)
    D.INFO[MAP] = (FOLDER, ZONE, 255, 255)
    stage_of = D.stage_of
    D.stage_of = lambda m: STAGE if m == MAP else stage_of(m)
    D.before = lambda _map: []               # a five-man brings nothing the bosses need
    n = D.ORDER.index(MAP)
    S.map, S.zone, S.folder, S.lo, S.hi, S.index, S.name, S.stage = MAP, ZONE, FOLDER, 255, 255, n, NAME, STAGE
    S.num = {"guid": 6090000, "pool": 95101, "clone": 8600000, "look": 890401}
    os.environ["LEGION_STAGE"] = STAGE
    for d in ("out", "sql/" + FOLDER, "db", "sim", "cpp", "looks", "sounds", "visuals", "spells", "floor"):
        os.makedirs("%s/%s" % (STAGE, d), exist_ok=True)
    db = STAGE + "/db/legion548.sqlite"
    if not os.path.exists(db):               # the zones' converted sources hold every boss; a link, nobody writes into it
        os.link(D.JOINT + "/db/legion548.sqlite", db)

    asked = ["looks/client_inv.csv", "sounds/map.json", "sounds/dbc_rows/SoundEntries.csv", "visuals/work/not_local.txt",
             "out/ladder/ladder_item_csv_rows.csv"]
    asked += ["visuals/wago_735/" + f for f in os.listdir(D.JOINT + "/visuals/wago_735")]
    for f in asked:                          # what legion_visuals.py and load_check.py read besides our own work
        a, b = "%s/%s" % (D.JOINT, f), "%s/%s" % (STAGE, f)
        if os.path.exists(a) and (not os.path.exists(b) or os.path.getmtime(a) > os.path.getmtime(b)):
            os.makedirs(os.path.dirname(b), exist_ok=True)
            shutil.copy2(a, b)

    import legion_common as LC
    import legion_zones as LZ
    LC.MAP, LC.ZONES, LC.HUB = MAP, {ZONE: (NAME, 255, 255)}, 0
    LC.OUT = STAGE + "/out/p0"
    LZ.DIR, LZ.ORDER, LZ.FOLDER = os.path.join(HERE, "none"), (ZONE,), {ZONE: FOLDER}
    LZ.HAND_GUID, LZ.VARIANT = {ZONE: (6090001, 6094999)}, {ZONE: (461000, 461999)}
    S.data = runpy.run_path(DATA, init_globals={"D": S})
    if looks:
        own_looks(S.data.get("LOOK", {}))
    LZ.files = lambda _kind, _ext: []
    LZ.module = lambda _kind, _zone: {"AREA_TIER": {}}
    LZ.jsons = lambda kind: {ZONE: D.EMPTY.get(kind, {})}
    D._applied(LC, LZ, MAP, FOLDER)
    D._setup(LC)
    return S
