#!/usr/bin/env python3
"""Shared constants and readers of the Broken Isles (map 1220, levels 230-255) port. Reads only.

Sources, all as local copies so that the live game host is not used:
  * db/bfa.sqlite       HavenCore bfa_world dump (07-08)            primary for spawns, templates, loot, SmartAI
  * db/reforged.sqlite  LegionCore-Reforged world dump, 5 files     primary for Suramar's story and all phases
  * db/argus.sqlite     ArgusCore ADB_735.01 (12-12)                checking source
  * wago_735/*.csv      client tables of build 7.3.5.26972 (wago.tools)
  * the C++ trees of LegionCore-7.3.5, LegionCore-Reforged and ArgusCore
Rebuild the SQLite files with dump_to_sqlite.py (about a minute each, they can run at the same time).
"""
import csv
import os
import re
import sqlite3
import struct
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", ".."))
CSV_DIR = os.path.join(REPO, "Custom", "CSV DBC")
SERVER_DBC = "K:/Dark-Chaos/Server/data/dbc"
WORK = "K:/tmp/legion_step0"
# where the generated files go. A zone that is being worked on has a stage of its own (zone_stage.py): set LEGION_STAGE
STAGE = os.environ.get("LEGION_STAGE", "K:/tmp/legion_step1").replace("\\", "/").rstrip("/")
WAGO = WORK + "/wago_735"
OUT = WORK + "/out"
LEGION = "K:/Dark-Chaos/legion stuff"
CORES = {"L735": LEGION + "/LegionCore-7.3.5", "REF": LEGION + "/LegionCore-Reforged", "ARG": LEGION + "/ArgusCore"}
MAP = 1220
# Legion's ore and herb nodes on the isles; legion_setup.py says which of our nodes each becomes
NODES = {241726: ("ore", "leystone"), 245324: ("ore", "leystone"), 253280: ("ore", "leystone"),
         241743: ("ore", "felslate"), 245325: ("ore", "felslate"), 255344: ("ore", "felslate"),
         244774: ("herb", "aethril"), 244775: ("herb", "dreamleaf"), 244776: ("herb", "dreamleaf"),
         241641: ("herb", "foxflower"), 244777: ("herb", "fjarnskaggl"), 244778: ("herb", "starlight"),
         244786: ("herb", "felwort")}

# zone id -> (name, band low, band high): the caps of the plan (2026-12-23)
ZONES = {7334: ("Azsuna", 230, 234), 7558: ("Val'sharah", 234, 238), 7503: ("Highmountain", 238, 244),
         7541: ("Stormheim", 244, 248), 7637: ("Suramar", 248, 255)}
HUB = 7502                      # Dalaran
# map id -> (name, folder name in LegionCore-7.3.5 and Reforged, folder in ArgusCore, kind, zone id the way in lies in)
INSTANCES = {
    1456: ("Eye of Azshara", "EyeofAzshara", "BrokenIsles/EyeOfAzshara", "dungeon", 7334),
    1493: ("Vault of the Wardens", "VaultoftheWardens", None, "dungeon", 7334),
    1466: ("Darkheart Thicket", "DarkHeartThicket", None, "dungeon", 7558),
    1501: ("Black Rook Hold", "BlackRookHoldDungeon", "BrokenIsles/BlackRookHold", "dungeon", 7558),
    1544: ("Violet Hold", "VioletHoldLegion", None, "dungeon", 7502),
    1458: ("Neltharion's Lair", "NeltharionsLair", None, "dungeon", 7503),
    1477: ("Halls of Valor", "HallsofValor", None, "dungeon", 7541),
    1492: ("Maw of Souls", "MawofSouls", "BrokenIsles/MawOfSouls", "dungeon", 7541),
    1571: ("Court of Stars", "CourtofStars", None, "dungeon", 7637),
    1516: ("The Arcway", "TheArcway", None, "dungeon", 7637),
    1651: ("Return to Karazhan", "ReturnToKarazhan", "EasternKingdoms/ReturnToKarazhan", "dungeon", 0),
    1677: ("Cathedral of Eternal Night", "CathedralEternalNight", None, "dungeon", 0),
    1753: ("Seat of the Triumvirate", "TheSeatOfTheTriumvirate", None, "dungeon", 0),
    1520: ("Emerald Nightmare", "TheEmeraldNightmare", "BrokenIsles/EmeraldNightmare", "raid", 7558),
    1648: ("Trial of Valor", "TrialOfValor", "BrokenIsles/TrialOfValor", "raid", 7541),
    1530: ("The Nighthold", "TheNighthold", None, "raid", 7637),
    1676: ("Tomb of Sargeras", "TombOfSargeras", None, "raid", 0),
    1712: ("Antorus", "AntorusTheBurningThrone", "Argus/AntorusTheBurningThrone", "raid", 0),
}
ALLIANCE_RACES = 1 | 4 | 8 | 64 | 1024 | 2097152 | 16777216
HORDE_RACES = 2 | 16 | 32 | 128 | 256 | 512 | 33554432
QUEST_FLAGS_DAILY, QUEST_FLAGS_WEEKLY, SPECIAL_REPEATABLE = 0x1000, 0x8000, 1
XP_RATE_QUEST = 2
# QuestInfo ids that are not world quests, bonus goals, invasions or hidden trackers: normal, group, dungeon, raid, class
STORY_INFO = {0, 1, 21, 62, 81, 82, 83, 84, 85, 88, 89, 98, 102, 104, 107, 146}
OBJ = {0: "monster", 1: "item", 2: "object", 3: "talk", 4: "currency", 5: "spell", 6: "min rep", 7: "max rep", 8: "money",
       9: "players", 10: "areatrigger", 11: "npc pet battle", 12: "pet battle", 13: "pvp pet battle", 14: "criteria tree",
       15: "progress bar", 16: "have currency", 17: "get currency", 18: "rep", 19: "area enter", 20: "area exit"}


def I(v):
    try:
        return int(v)
    except (TypeError, ValueError):
        try:
            return int(float(v))
        except (TypeError, ValueError):
            return 0


class Db:
    def __init__(self, name):
        self.name = name
        self.con = sqlite3.connect("file:%s/db/%s.sqlite?mode=ro" % (WORK, name), uri=True)
        self.con.row_factory = sqlite3.Row

    def q(self, sql, args=()):
        return self.con.execute(sql, args).fetchall()

    def has(self, table):
        return bool(self.con.execute("SELECT 1 FROM sqlite_master WHERE type = 'table' AND name = ?", (table,)).fetchone())

    def in_(self, sql, ids, chunk=5000):
        """`sql` with one %s for a comma list of ints."""
        ids = sorted({I(x) for x in ids})
        out = []
        for k in range(0, len(ids), chunk):
            out += self.q(sql % ",".join(map(str, ids[k:k + chunk])))
        return out

    def spawns(self, table, map_id):
        """Rows as dicts with one shape for all three dumps; `phases` is a set of phase ids (empty = no phase)."""
        out = []
        for r in self.q("SELECT * FROM %s WHERE map = ?" % table, (map_id,)):
            p = r["PhaseId"]
            phases = {I(x) for x in str(p or "").split()} - {0}
            keys = r.keys()
            if "PhaseGroup" in keys and I(r["PhaseGroup"]):
                phases.add(-I(r["PhaseGroup"]))
            out.append({"guid": r["guid"], "id": r["id"], "zone": r["zoneId"], "area": r["areaId"], "phases": phases,
                        "x": r["position_x"], "y": r["position_y"], "z": r["position_z"], "o": r["orientation"],
                        "npcflag": I(r["npcflag"]) if "npcflag" in keys else 0})
        return out

    def displays(self, entries):
        """entry -> set of creature display ids."""
        out = defaultdict(set)
        if self.has("creature_template_model"):
            for r in self.in_("SELECT CreatureID e, CreatureDisplayID d FROM creature_template_model WHERE CreatureID IN (%s)",
                              entries):
                if I(r["d"]):
                    out[r["e"]].add(I(r["d"]))
        else:
            for r in self.in_("SELECT Entry e, Displayid1 a, Displayid2 b, Displayid3 c, Displayid4 d "
                              "FROM creature_template_wdb WHERE Entry IN (%s)", entries):
                out[r["e"]] |= {I(r[k]) for k in "abcd"} - {0}
        return out


def wago(name):
    with open("%s/%s.csv" % (WAGO, name), encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


def dc_ids(name, column="ID"):
    with open(os.path.join(CSV_DIR, name), encoding="utf-8-sig", newline="") as fh:
        rd = csv.reader(fh)
        ci = next(rd).index(column)
        return {int(r[ci]) for r in rd if len(r) > ci and r[ci].strip().lstrip("-").isdigit()}


def xp_needed(lo, hi):
    return sum(334160 + 10000 * (lv - 80) for lv in range(lo, hi))


def quest_xp_table():
    with open(os.path.join(SERVER_DBC, "QuestXP.dbc"), "rb") as fh:
        data = fh.read()
    _m, nrec, nfield, size, _s = struct.unpack_from("<4s4I", data, 0)
    rows = [struct.unpack_from("<%dI" % nfield, data, 20 + i * size) for i in range(nrec)]
    return {r[0]: r[1:] for r in rows}


def quest_xp(table, level, difficulty):
    """Quest::XPValue of this core for a player at the quest's level (as in pandaria_common.quest_xp)."""
    exp = table.get(level)
    if not exp or not 0 <= difficulty <= 9:
        return 0
    xp = 10 * exp[difficulty] // 10
    for top, step in ((100, 5), (500, 10), (1000, 25), (1 << 60, 50)):
        if xp <= top:
            return step * ((xp + step // 2) // step)


NUM = re.compile(r"(?<![\w.])(\d{5,6})(?![\w.])")


def number_index(core, sub, exts, need=None):
    """number -> {file: first line number} for every 5-6 digit number under a folder; `need`: only lines that match."""
    out = defaultdict(dict)
    root = os.path.join(CORES[core], sub)
    for d, _s, fs in os.walk(root):
        for f in fs:
            if not f.endswith(exts):
                continue
            p = os.path.join(d, f)
            rel = os.path.relpath(p, CORES[core]).replace("\\", "/")
            with open(p, encoding="utf-8", errors="replace") as fh:
                for n, line in enumerate(fh, 1):
                    if need and not need.search(line):
                        continue
                    for m in NUM.findall(line):
                        out[int(m)].setdefault(rel, n)
    return out
