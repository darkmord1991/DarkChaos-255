#!/usr/bin/env python3
"""World quests of the Broken Isles: the quest files (q_<zone>.py) and the zones' staged rows -> staged SQL.

    python q_common.py snapshot        first: copies of the zones' newest staged SQL
    python q_build.py [--places]       -> <stage>/sql/WorldQuests/01..06, <stage>/out/review_<zone>.txt, <stage>/looks_needed.csv
                                       --places: work the places out again instead of taking the kept ones (out/places.json)

What it makes of each quest: own copies (level 253-255) of the enemies in phase bit 18, a spawn list bound to the day's event, the quest
row with its texts, map areas, offer condition, phase rule and field turn-in. Numbers come from the place in the plan (zone, day, slot),
so they stay when texts or goals change. Rules and reasons: 11_WORLD_QUESTS.md.
"""
import collections
import csv
import hashlib
import importlib
import json
import math
import os
import re
import sys

import legion_band as LB
import q_common as Q
from q_common import AREA, MAP, PHASE, STAGE

ORDER = ("Azsuna", "Valsharah", "Highmountain", "Stormheim", "Suramar")
NICE = {"Azsuna": "Azsuna", "Valsharah": "Val'sharah", "Highmountain": "Highmountain", "Stormheim": "Stormheim", "Suramar": "Suramar"}
PAIRS = (("Azsuna", "Valsharah"), ("Highmountain", "Stormheim"), ("Suramar", "Azsuna"), ("Valsharah", "Highmountain"), ("Stormheim", "Suramar"))
CYCLE, EVENT = 15, 232                                    # events 232-246, one per day (221-231 are the world bosses)
START = "2026-12-%02d 06:00:00"                           # day 1 of the cycle: 12-01
ENTRY, GUID = 8450000, 6080000
PER_ENTRY, PER_GUID = 100, 45
SCOUT = {z: ENTRY + 1 + k for k, z in enumerate(ORDER)}
DALARAN, FINISHED = ENTRY + 6, ENTRY + 10
MENU_ZONE, MENU_CITY = ENTRY + 1, ENTRY + 2
LOOT = {0: ENTRY + 21, 1: ENTRY + 22, 4: ENTRY + 23, 2: ENTRY + 24}
CHANCE = {0: (1.2, 0.1), 1: (6.0, 0.3), 4: (20.0, 1.0), 2: (35.0, 3.0)}     # gear 805-813, world epic 821: the zones' own numbers
FACTION = {"Azsuna": 1900, "Valsharah": 1883, "Highmountain": 1828, "Stormheim": 1948, "Suramar": 1859}
KIRIN_TOR = 1090
MONEY = {"field": 388000, "wanted": 582000, "danger": 776000}
WMA = {"Azsuna": 1227, "Stormheim": 1228, "Valsharah": 1229, "Highmountain": 1231, "Suramar": 1232}
# health (times a player's), damage (share of a player's health a swing takes), rank, levels, respawn
TIER = {"normal": (2.5, 0.045, 0, 253, 255, 90), "minus": (0.6, 0.030, 0, 253, 255, 75), "named": (5.0, 0.055, 0, 255, 255, 150),
        "big": (5.0, 0.060, 1, 254, 255, 120), "wanted": (8.0, 0.070, 4, 255, 255, 180), "danger": (25.0, 0.110, 2, 255, 255, 300)}
EASE = {"Suramar": (0.75, 0.8)}                             # there the zone's own enemies (249-253) still join a fight at 255
SUBNAME = {"wanted": "Wanted", "danger": "Danger"}
UNIT_KEEP = 0xFFFFFFFF & ~(0x2 | 0x100 | 0x200 | 0x1000 | 0x20000 | 0x40000 | 0x2000000 | 0x4000000 | 0x8 | 0x80000)
# A group enemy that came without spells gets three stock ones that count in weapon damage: (event, spell, target, words).
LOW = (2, 0, 30, 0, 0)
KITS = {"brute": (((0, 6000, 9000, 9000, 13000), 28168, 2, "Arcing Smash"), ((0, 14000, 18000, 19000, 25000), 37592, 2, "Knockdown"), (LOW, 8599, 1, "Enrage")),
        "warrior": (((0, 5000, 8000, 7000, 11000), 15496, 2, "Cleave"), ((0, 10000, 14000, 14000, 18000), 13737, 2, "Mortal Strike"), (LOW, 8599, 1, "Enrage")),
        "whirl": (((0, 7000, 10000, 11000, 15000), 15576, 1, "Whirlwind"), ((0, 12000, 15000, 14000, 18000), 13737, 2, "Mortal Strike"), (LOW, 8599, 1, "Enrage")),
        "beast": (((0, 5000, 8000, 8000, 12000), 3391, 1, "Thrash"), ((0, 14000, 18000, 19000, 25000), 37592, 2, "Knockdown"), (LOW, 8599, 1, "Enrage"))}
KIT_OF = {41695: "whirl", 41685: "beast", 41686: "brute", 41703: "brute", 41816: "brute", 42798: "whirl", 42864: "warrior", 42963: "warrior", 42964: "whirl",
          42785: "beast", 42806: "brute", 42797: "whirl", 44121: "brute", 44122: "brute", 42870: "beast"}
SAFE_EVENTS, SAFE_ACTIONS = {0, 2, 4, 9, 13, 14, 16}, {1, 11, 25}
PROGRESS = ("You are back early. Is it done?", "The list still has your name on it, and nothing crossed out.",
            "Come to me when it is finished. The day is long.", "Not yet? Mind the hour: tomorrow others need you.",
            "I can wait. What is out there will not.")
WEEKLY = {44175: "head", 44160: "chest", 44162: "weapon"}   # 44175 is Blizzard's; the other two numbers are free in every source
WEEKLY_COUNT = 15
FIELD_ROOM, FIELD_LEAST = 60, 90                            # yards round the outermost target; no field is smaller than this
KIND = {"field": 0, "wanted": 1, "danger": 2}
NO_LIMIT = 1 | 8                                            # SpecialFlags: repeatable, and on the list of done dailies that has no limit of 25
FIELD_TABLE = """CREATE TABLE IF NOT EXISTS `dc_world_quest` (
    `quest` INT UNSIGNED NOT NULL,
    `kind` TINYINT UNSIGNED NOT NULL DEFAULT 0 COMMENT '0 field, 1 WANTED, 2 DANGER; Legion Assault: 3 field, 4 elite, 5 closing battle, 6 the assault itself',
    `map` SMALLINT UNSIGNED NOT NULL,
    `x` FLOAT NOT NULL COMMENT 'middle of the field',
    `y` FLOAT NOT NULL,
    `z` FLOAT NOT NULL,
    `radius` FLOAT NOT NULL COMMENT 'yards; whoever enters gets the quest (addon DC-WorldQuests); 0: no field',
    `players` TINYINT UNSIGNED NOT NULL DEFAULT 1 COMMENT 'how many it is meant for',
    `comment` VARCHAR(255) NOT NULL DEFAULT '',
    PRIMARY KEY (`quest`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DC world quests: their fields, see WorldQuests.h';
"""


def text(s):
    return "'" + s.replace("\\", "\\\\").replace("'", "''") + "'"


def lit(v):
    if v is None:
        return "NULL"
    if isinstance(v, str):
        return text(v)
    if isinstance(v, float):
        s = ("%.6f" % v).rstrip("0").rstrip(".")
        return s if s not in ("", "-0") else "0"
    return str(v)


class Sql:
    """one file: DELETE before INSERT, one row a line"""

    def __init__(self, name, title):
        self.name, self.parts = name, ["-- Broken Isles, world quests (level 255): " + title,
                                       "-- Generated by BrokenIsles/tools/q_build.py; run it again instead of editing this file.", ""]

    def rows(self, table, where, rows, note=""):
        if note:
            self.parts.append("-- " + note)
        self.parts += ["DELETE FROM `%s` WHERE %s;" % (table, w) for w in ([where] if isinstance(where, str) else where)]
        if rows:
            cols = list(rows[0])
            assert all(list(r) == cols for r in rows), table
            self.parts.append("INSERT INTO `%s` (%s) VALUES" % (table, ", ".join("`%s`" % c for c in cols)))
            self.parts.append(",\n".join("(" + ", ".join(lit(v) for v in r.values()) + ")" for r in rows) + ";")
        self.parts.append("")

    def write(self):
        with open("%s/sql/%s/%s" % (STAGE, Q.FOLDER, self.name), "w", encoding="utf-8", newline="\n") as fh:
            fh.write("\n".join(self.parts).rstrip("\n") + "\n")


def load_specs():
    out, seen = [], {}
    for zi, z in enumerate(ORDER):
        try:
            m = importlib.import_module("q_" + z.lower())
        except ModuleNotFoundError:
            continue
        assert m.ZONE == z and len(m.DAYS) == 6, z
        days = [d for d in range(CYCLE) if z in PAIRS[d % 5]]
        for k, quests in enumerate(m.DAYS):
            assert [q["kind"] for q in quests] == ["field"] * 3 + ["wanted", "danger"], (z, k)
            for s, q in enumerate(quests):
                n = zi * 30 + k * 5 + s
                assert q["id"] not in seen, q["id"]
                seen[q["id"]] = q
                q.update(zone=z, day=days[k], slot=s, n=n, entry=ENTRY + 100 + n * PER_ENTRY, guid=GUID + 100 + n * PER_GUID)
                out.append(q)
    return out, {z: importlib.import_module("q_" + z.lower()).SCOUT for z in ORDER if any(q["zone"] == z for q in out)}


class Builder:
    def __init__(self, fresh):
        self.z, self.cls, self.warn = Q.Zones(), {}, []
        for r in Q.live("SELECT level, class, basehp2, damage_exp2 FROM creature_classlevelstats WHERE level IN (254, 255)"):
            self.cls[int(r[0]), int(r[1])] = float(r[2]), float(r[3])
        self.src = {}
        self.keep_file = STAGE + "/out/places.json"
        self.keep = {} if fresh or not os.path.exists(self.keep_file) else json.load(open(self.keep_file, encoding="utf-8"))
        self.areas = {}
        import legion_common as LC
        for r in LC.wago("AreaTable"):
            self.areas[int(r["ID"])] = r.get("AreaName_lang") or r.get("AreaName_lang[0]") or r["ZoneName"]
        self.out = collections.defaultdict(list)
        self.looks = {}
        self.sizes = self.converted()

    # ---- where the originals stand ------------------------------------------------------------------------------
    def source(self, table, e):
        import legion_common as LC
        for s in ("bfa", "reforged", "argus"):
            db = self.src.setdefault(s, LC.Db(s))
            r = db.con.execute("SELECT position_x, position_y, position_z, orientation FROM %s WHERE map = ? AND id = ?" % table, (MAP, e)).fetchall()
            if len(r) >= (3 if s != "argus" else 1):
                return [dict(x=a[0], y=a[1], z=a[2], o=a[3], e=e, wander=0, equip=0, area=0) for a in r]
        for s in ("reforged", "bfa", "argus"):
            r = self.src[s].con.execute("SELECT position_x, position_y, position_z, orientation FROM %s WHERE map = ? AND id = ?" % table, (MAP, e)).fetchall()
            if r:
                return [dict(x=a[0], y=a[1], z=a[2], o=a[3], e=e, wander=0, equip=0, area=0) for a in r]
        return []

    def staged(self, table, e):
        wild = "wander_distance w, MovementType m, equipment_id q" if table == "creature" else "0 w, 0 m, 0 q"
        return [dict(x=r["position_x"], y=r["position_y"], z=r["position_z"], o=r["orientation"], e=e, wander=r["w"] or (4 if r["m"] else 0),
                     equip=r["q"], area=r["areaId"]) for r in self.z.q(
                         "SELECT position_x, position_y, position_z, orientation, areaId, %s FROM `%s` WHERE map = ? AND id = ? ORDER BY guid" % (wild, table), MAP, e)]

    def converted(self):
        """the looks helper's rows for the server: display -> size and reach"""
        import load_check as L
        f = Q.LOOKS + "/sql/03_creature_model_info.sql"
        rows = L.table_rows(open(f, encoding="utf-8").read().replace("`,\n", "`, "), "creature_model_info") if os.path.exists(f) else ()
        rows = [{k.strip("` "): v for k, v in r.items()} for r in rows]
        return {r["DisplayID"]: r for r in rows}

    def candidates(self, g):
        at = g.get("at")
        if isinstance(at, tuple):
            return [dict(x=at[0], y=at[1], z=at[2], o=at[3] if len(at) > 3 else 0.0, e=0, wander=0, equip=0, area=0)]
        if isinstance(at, str):
            kind, e = at.split(":")
            got = self.source({"ref": "creature", "go": "gameobject"}[kind], int(e))
        elif at:
            got = [p for e in at for p in self.staged("creature", e)]
            if g["kind"] == "one":                       # of all these places the one with the fewest others around
                around = lambda p: self.z.q("SELECT COUNT(*) n FROM creature WHERE map = ? AND ABS(position_x - ?) < 35 AND ABS(position_y - ?) < 35 AND "  # noqa: E731
                                            "ABS(position_z - ?) < 15", MAP, p["x"], p["y"], p["z"])[0]["n"]
                got = sorted(got, key=around)[:1]
        elif g["kind"] == "use":
            got = self.staged("gameobject", g["look"])
        else:
            got = [p for e in g["entries"] for p in self.staged("creature", e)]
        assert got, ("no places", g)
        return got

    def need(self, g):
        if "copies" in g:
            return g["copies"]
        return 1 if g["kind"] == "one" else g["n"] + 2 if g.get("big") else math.ceil(g["n"] * 1.6) + 1

    def center(self, q, cands):
        """the point where most of what the quest needs stands within 130 yards"""
        if q.get("center"):
            x, y = q["center"]
            pts = sorted((math.dist((x, y), (p["x"], p["y"])), p["z"]) for c in cands for p in c)
            return x, y, pts[0][1]
        singles = [c[0] for c, g in zip(cands, q["goals"]) if len(c) == 1]
        best = None
        for p in singles or [p for c in cands for p in c]:
            score = far = 0.0
            for g, c in zip(q["goals"], cands):
                d = sorted(math.dist((p["x"], p["y"], p["z"]), (o["x"], o["y"], o["z"])) for o in c)[:self.need(g)]
                score += min(1.0, sum(1 for v in d if v < 130) / self.need(g))
                far += sum(min(v, 400) for v in d) / len(d)
            if best is None or (-round(score, 2), far) < best[0]:
                best = (-round(score, 2), far), p
        return best[1]["x"], best[1]["y"], best[1]["z"]

    def places(self, q):
        cands = [self.candidates(g) for g in q["goals"]]
        key = hashlib.md5(json.dumps([[(round(p["x"], 1), round(p["y"], 1), round(p["z"], 1)) for p in c] for c in cands] + [
            [self.need(g), g["kind"], g.get("tier"), 230] for g in q["goals"]] + [q.get("center")]).encode()).hexdigest()
        old = self.keep.get(str(q["id"]))
        if old and old["key"] == key:
            return old["goals"]
        import q_places
        cx, cy, cz = self.center(q, cands)
        picks = []
        for g, c in zip(q["goals"], cands):
            c = sorted(c, key=lambda p: math.dist((cx, cy, cz), (p["x"], p["y"], p["z"])))
            want, got = self.need(g), []
            near = [p for p in c if math.dist((cx, cy), (p["x"], p["y"])) < 230]
            if len(near) * 3 >= want:                    # rather two beside each other than one far away
                c = near
            for gap in (7, 4, 1.5):
                for p in c:
                    if len(got) < want and p not in got and all(math.dist((p["x"], p["y"], p["z"]), (o["x"], o["y"], o["z"])) >= gap for o in got):
                        got.append(p)
            k = 0
            while len(got) < want:                       # fewer originals than copies: a second one beside the first
                got.append(dict(got[k], again=1 + got[k].get("again", 0)))
                k += 1
            picks.append(got)
        far = max(math.dist((cx, cy), (p["x"], p["y"])) for c in picks for p in c)
        room = q_places.Places((cx, cy, cz), max(60, min(far, 400) + 40))
        out = []
        for g, c in zip(q["goals"], picks):
            step = {"one": 9.0 if g.get("tier") else 6.0, "use": 3.0, "talk": 3.0}.get(g["kind"], 4.0)
            rows = []
            for p in c:
                x, y, z, how = room.spot((p["x"], p["y"], p["z"]), step + 5 * p.get("again", 0),
                                         ground=g["kind"] in ("use", "talk") or bool(g.get("still")))
                rows.append(dict(p, x=x, y=y, z=z, how=how, area=p["area"] or room.area(x, y)))
            out.append(rows)
        self.keep[str(q["id"])] = dict(key=key, goals=out)
        with open(self.keep_file, "w", encoding="utf-8") as fh:
            json.dump(self.keep, fh)
        return out

    # ---- the copies ---------------------------------------------------------------------------------------------
    def creature(self, q, g, entry, base, first, level_to=None):
        z, new = self.z, g.get("new")
        t = z.one("creature_template", "entry", base)
        assert t, ("no staged template", base, q["title"])
        tier = g.get("tier") or ("named" if g["kind"] == "one" else "big" if g.get("big") else "minus" if g.get("minus") else "normal")
        hp, dmg, rank, lo, hi, respawn = TIER[tier]
        if tier in ("normal", "minus", "big"):
            hp, dmg = (a * b for a, b in zip((hp, dmg), EASE.get(q["zone"], (1, 1))))
        base_hp, base_dmg = self.cls[254 if lo < 255 else 255, t["unit_class"]]
        lv = 254 if lo < 255 else 255
        player = 13134 + (lv - 80) * 515
        t = dict(t, entry=entry, difficulty_entry_1=0, difficulty_entry_2=0, difficulty_entry_3=0, KillCredit1=0 if entry == first else first,
                 KillCredit2=0, gossip_menu_id=0, minlevel=lo, maxlevel=hi, exp=2, faction=14, npcflag=0, rank=rank, dynamicflags=0, IconName=None,
                 unit_flags=t["unit_flags"] & UNIT_KEEP, type_flags=t["type_flags"] & ~(0x1 | 0x4), lootid=LOOT[rank], pickpocketloot=0,
                 VehicleId=0, MovementType=0, ScriptName="", AIName="", RegenHealth=1, RacialLeader=0, ExperienceModifier=1.0, PetSpellDataId=0,
                 mingold=round(255 * 100 * {0: 1, 4: 5}.get(rank, 2.5)), maxgold=round(255 * 180 * {0: 1, 4: 5}.get(rank, 2.5)),
                 HealthModifier=round(hp * LB.health_factor(lv) * player / base_hp, 2), DamageModifier=round(dmg * player / (base_dmg * 1.25), 2),
                 flags_extra=t["flags_extra"] & ~(0x2 | 0x80 | 0x400 | 0x2000 | 0x8000 | 0x40000000), subname=SUBNAME.get(tier, "World Quest"), VerifiedBuild=1)
        if new:
            t["name"] = new["name"]
        if g["kind"] == "talk":
            t.update(faction=35, npcflag=1, unit_flags=0x300, subname="World Quest", rank=0, lootid=0, mingold=0, maxgold=0, HealthModifier=1.0,
                     DamageModifier=1.0, minlevel=255, maxlevel=255, flags_extra=2, AIName="SmartAI", skinloot=0, type_flags=0)
            respawn = 45
        models = z.q("SELECT * FROM creature_template_model WHERE CreatureID = ? ORDER BY Idx", base)
        if new and new.get("look") in self.sizes:          # the creature's own look is there (its sources give no other size)
            models = [dict(models[0], Idx=0, CreatureDisplayID=new["look"], DisplayScale=1.0, Probability=1.0)]
        elif new and new.get("display"):
            models = [dict(models[0], Idx=0, CreatureDisplayID=new["display"], DisplayScale=new.get("scale", 1.0), Probability=1.0)]
        assert models, ("no look", base)
        self.out["creature_template_model"] += [dict(m, CreatureID=entry, VerifiedBuild=1) for m in models]
        a = z.one("creature_template_addon", "entry", base)
        if a and not (new and new.get("display")):
            state = (a["bytes1"] or 0) & 0xFF
            self.out["creature_template_addon"].append(dict(a, entry=entry, path_id=0, emote=a["emote"] if g["kind"] == "talk" else 0,
                                                            bytes1=(a["bytes1"] or 0) - (state if state in (3, 7, 8) and g["kind"] != "talk" else 0)))
        for tab, col in (("creature_template_movement", "CreatureId"), ("creature_template_resistance", "CreatureID"), ("creature_equip_template", "CreatureID")):
            self.out[tab] += [dict(r, **{col: entry}) for r in z.q("SELECT * FROM `%s` WHERE `%s` = ?" % (tab, col), base)] if tab in z.tables else []
        if g["kind"] == "talk":
            self.talker(q, g, entry, first)
        elif g.get("still"):                              # eggs, nests, totems: they stand and do nothing
            t.update(AIName="PassiveAI", type=10 if t["type"] == 11 else t["type"], DamageModifier=0.1, lootid=0, mingold=0, maxgold=0, flags_extra=t["flags_extra"] | 0x40)
        else:
            self.fight(entry, base, t)
            if tier == "danger" and len({r["action_param1"] for r in self.out["smart_scripts"] if r["entryorguid"] == entry and r["action_type"] == 11}) < 2:
                n = sum(1 for r in self.out["smart_scripts"] if r["entryorguid"] == entry)
                for ev, spell, who, words in KITS[KIT_OF.get(q["id"], "beast" if t["type"] == 1 else "warrior")]:
                    self.smart(entry, n, 0, ev, [11, spell], [who], "World quest %d - %s - cast %s" % (q["id"], "at 30% health" if ev == LOW else "in combat", words),
                               flags=1 if ev == LOW else 0)
                    n += 1
                t["AIName"] = "SmartAI"
        self.out["creature_template"].append(t)
        if g.get("still"):
            self.out["creature_template_movement"] = [r for r in self.out["creature_template_movement"] if r["CreatureId"] != entry]
            self.out["creature_template_movement"].append(dict(CreatureId=entry, Ground=0, Swim=0, Flight=0, Rooted=1, Chase=0, Random=0, InteractionPauseTimer=0))
        return respawn, t

    def smart(self, entry, i, link, ev, act, target, comment, chance=100, flags=0, xyz=(0.0, 0.0, 0.0, 0.0), phase=0):
        pad = lambda v, n: list(v) + [0] * (n - len(v))  # noqa: E731
        ev, act, target = pad(ev, 7), pad(act, 7), pad(target, 5)
        row = dict(entryorguid=entry, source_type=0, id=i, link=link, event_type=ev[0], event_phase_mask=phase, event_chance=chance, event_flags=flags)
        row.update({"event_param%d" % (k + 1): ev[k + 1] for k in range(6)})
        row["action_type"] = act[0]
        row.update({"action_param%d" % (k + 1): act[k + 1] for k in range(6)})
        row["target_type"] = target[0]
        row.update({"target_param%d" % (k + 1): target[k + 1] for k in range(4)})
        row.update(target_x=xyz[0], target_y=xyz[1], target_z=xyz[2], target_o=xyz[3], comment=comment)
        self.out["smart_scripts"].append(row)

    def talker(self, q, g, entry, first):
        who = "World quest %d - %s" % (q["id"], g["what"])
        self.smart(entry, 0, 1, [64], [33, first], [7], who + " - on gossip hello - give credit", flags=1)
        self.smart(entry, 1, 2, [61], [72], [7], who + " - linked - close the gossip window")
        self.smart(entry, 2, 3, [61], [1, 0], [7], who + " - linked - say what happens")
        self.smart(entry, 3, 0, [61], [41, 2500], [1], who + " - linked - leave after 2.5 seconds")
        self.out["creature_text"].append(dict(CreatureID=entry, GroupID=0, ID=0, Text=g["say"], Type=16, Language=0, Probability=100.0, Emote=0,
                                              Duration=0, Sound=0, BroadcastTextId=0, TextRange=0, comment=who))
        self.condition(22, 1, entry, 0, 0, 9, q["id"], note="only for who has the quest")

    def fight(self, entry, base, t):
        """the original's script as far as it is casting and shouting in a fight"""
        rows = self.z.q("SELECT * FROM smart_scripts WHERE source_type = 0 AND entryorguid = ? ORDER BY id", base)
        rows = [r for r in rows if r["event_type"] in SAFE_EVENTS and r["action_type"] in SAFE_ACTIONS and not r["event_phase_mask"] and not (
            r["action_type"] == 11 and r["target_type"] not in (1, 2, 3, 4, 5, 6, 7)) and not (r["action_type"] == 1 and r["target_type"] not in (1, 7, 0))]
        said = set()
        for i, r in enumerate(rows):
            self.out["smart_scripts"].append(dict(r, entryorguid=entry, id=i, link=0, comment="World quest copy of %d - %s" % (
                base, (r["comment"] or "").split(" - ", 1)[-1][:120])))
            if r["action_type"] == 1:
                said.add(r["action_param1"])
        if rows:
            t["AIName"] = "SmartAI"
        for s in said:
            got = self.z.q("SELECT * FROM creature_text WHERE CreatureID = ? AND GroupID = ?", base, s)
            self.out["creature_text"] += [dict(r, CreatureID=entry) for r in got]

    def condition(self, kind, group, entry, sid, other, ctype, v1, v2=0, v3=0, neg=0, note=""):
        self.out["conditions"].append(dict(
            SourceTypeOrReferenceId=kind, SourceGroup=group, SourceEntry=entry, SourceId=sid, ElseGroup=other, ConditionTypeOrReference=ctype,
            ConditionTarget=0, ConditionValue1=v1, ConditionValue2=v2, ConditionValue3=v3, NegativeCondition=neg, ErrorType=0, ErrorTextId=0,
            ScriptName="", Comment="Broken Isles world quests: " + note + " (DC)"))

    def offered(self, kind, group, entry, other, day, note):
        """on the first of the day's two days: this event runs, the next one does not"""
        self.condition(kind, group, entry, 0, other, 12, EVENT + day, note=note)
        self.condition(kind, group, entry, 0, other, 12, EVENT + (day + 1) % CYCLE, neg=1, note=note)

    # ---- one quest ----------------------------------------------------------------------------------------------
    def quest(self, q):
        e, guid, event = q["entry"], q["guid"], EVENT + q["day"]
        q["targets"], q["spots"], targets = [], [], []
        for gi, (g, places) in enumerate(zip(q["goals"], self.places(q))):
            if g["kind"] == "use":
                look = g["look"]
                if isinstance(look, int):
                    o = self.z.one("gameobject_template", "entry", look)
                    look = o["name"], o["displayId"], o["size"]
                t = dict(entry=e, type=10, displayId=look[1], name=look[0], IconName="", castBarCaption="", unk1="", size=float(look[2]))
                t.update({"Data%d" % k: 0 for k in range(24)})
                t.update(Data0=1691, Data1=q["id"], Data3=1, Data5=1, AIName="", ScriptName="", VerifiedBuild=1)
                self.out["gameobject_template"].append(t)
                goal, respawn, ids = -e, 60, {0: e}
                names = [look[0]]
                e += 1
            else:
                if g.get("at") and not g.get("new"):
                    places = [dict(p, e=g["entries"][k % len(g["entries"])]) for k, p in enumerate(places)]
                bases = [g["new"]["base"]] if g.get("new") else list(dict.fromkeys(p["e"] for p in places))
                bases.sort(key=lambda b: -sum(1 for p in places if p["e"] == b))
                ids, names, goal = {}, [], e
                for b in bases:
                    respawn, t = self.creature(q, g, e, b, goal)
                    ids[b] = e
                    names.append("%s (%d, type %d, %s)" % (t["name"], b, t["type"], "SmartAI %d" % sum(
                        1 for r in self.out["smart_scripts"] if r["entryorguid"] == e) if t["AIName"] else "no script"))
                    e += 1
                for b in {p["e"] for p in places if p["how"] == "air"}:        # the core lets fly only who has a row for it
                    fly = ids.get(b) or next(iter(ids.values()))
                    row = next((r for r in self.out["creature_template_movement"] if r["CreatureId"] == fly), None)
                    if row is None:
                        self.out["creature_template_movement"].append(dict(CreatureId=fly, Ground=1, Swim=1, Flight=1, Rooted=0, Chase=0, Random=0,
                                                                           InteractionPauseTimer=None))
                    elif not row["Flight"]:
                        row["Flight"] = 1
            for p in places:
                entry = ids.get(p["e"]) or ids.get(0) or next(iter(ids.values()))
                row = dict(guid=guid, id=entry, map=MAP, zoneId=AREA[q["zone"]], areaId=p["area"] or AREA[q["zone"]], spawnMask=1, phaseMask=PHASE)
                note = "World quest %d %s" % (q["id"], q["title"])
                if g["kind"] == "use":
                    row.update(position_x=p["x"], position_y=p["y"], position_z=p["z"], orientation=round(p["o"], 4), rotation0=0.0, rotation1=0.0,
                               rotation2=round(math.sin(p["o"] / 2), 6), rotation3=round(math.cos(p["o"] / 2), 6), spawntimesecs=respawn, animprogress=100,
                               state=1, ScriptName="", VerifiedBuild=1, Comment=note)
                    self.out["gameobject"].append(row)
                    self.out["game_event_gameobject"].append(dict(eventEntry=event, guid=guid))
                else:
                    wander = float(min(p["wander"] or 0, 6)) if g["kind"] == "kill" and p["how"] != "same" and not g.get("still") else 0.0
                    arms = {r["ID"] for r in self.out["creature_equip_template"] if r["CreatureID"] == entry}
                    row.update(equipment_id=p["equip"] if p["equip"] in arms or p["equip"] == -1 and arms else 1 if arms and p["equip"] else 0, position_x=p["x"], position_y=p["y"], position_z=p["z"], orientation=round(p["o"], 4),
                               spawntimesecs=respawn, wander_distance=wander, currentwaypoint=0, curhealth=1, curmana=0, MovementType=1 if wander else 0,
                               npcflag=0, unit_flags=0, dynamicflags=0, ScriptName="", VerifiedBuild=1, CreateObject=0, Comment=note)
                    self.out["creature"].append(row)
                    self.out["game_event_creature"].append(dict(eventEntry=event, guid=guid))
                guid += 1
            assert guid <= q["guid"] + PER_GUID, ("too many spawns", q["title"], guid - q["guid"])
            targets.append((goal, g["n"]))
            q["targets"].append(names)
            if q.get("kind") in ("wanted", "danger"):       # the zone's own rare of that name makes way while its copy stands there (event below 0)
                for r in self.z.q("SELECT guid FROM creature WHERE map = %d AND id IN (%s) AND guid NOT IN (SELECT guid FROM pool_creature) ORDER BY guid" % (
                        MAP, ",".join(str(b) for b in ids if b))):
                    self.out["away"].append(dict(eventEntry=-event, guid=r["guid"]))
            q["spots"].append(places)
        assert e <= q["entry"] + PER_ENTRY
        self.quest_rows(q, targets)

    def quest_rows(self, q, targets):
        steps, objective = [], []
        for g, names in zip(q["goals"], q["targets"]):
            if g["kind"] == "one":
                verb, step = "kill", ("the " if g.get("the") else "") + re.sub("^The ", "the ", names[0].split(" (")[0])
                objective.append("")
            else:
                verb, step = g["verb"].lower(), "%d %s" % (g["n"], g["what"])
                objective.append(g.get("done") or "%s %s" % (g["what"][0].upper() + g["what"][1:], Q.PAST[g["verb"]]))
            if steps and steps[-1][0] == verb:                 # "slay 12 crabs and 3 siltwalkers"
                steps[-1][1].append(step)
            else:
                steps.append((verb, [step]))
        steps = [v + " " + ", ".join(s[:-1]) + (" and " if len(s) > 1 else "") + s[-1] for v, s in steps]
        log = ", ".join(steps[:-1]) + (", and " if len(steps) > 2 or any(" and " in s for s in steps[:-1]) else " and " if len(steps) > 1 else "") + (
            steps[-1] + " " + q["place"] + ".")
        q["log"], q["objective"] = log[0].upper() + log[1:], objective
        zone, kind = q["zone"], q["kind"]
        choice = [] if kind == "field" else self.gear[(q["n"] // 5 * 2 + (kind == "danger")) % len(self.gear)]
        q["choice"] = choice
        r = self.blank("quest_template")
        r.update(ID=q["id"], QuestType=2, QuestLevel=255, MinLevel=255, QuestSortID=AREA[zone], QuestInfoID=1 if kind == "danger" else 0,
                 SuggestedGroupNum=3 if kind == "danger" else 0, RewardXPDifficulty=0, RewardMoney=MONEY[kind], Flags=4096 | 8)
        for k in range(6):
            r["RewardChoiceItemID%d" % (k + 1)], r["RewardChoiceItemQuantity%d" % (k + 1)] = (choice[k], 1) if k < len(choice) else (0, 0)
        r.update(RewardFactionID1=FACTION[zone], RewardFactionValue1=5 if kind == "field" else 6, RewardFactionID2=KIRIN_TOR,
                 RewardFactionValue2=4 if kind == "field" else 5, LogTitle=q["title"], LogDescription=q["log"], QuestDescription=q["offer"], AreaDescription="",
                 QuestCompletionLog="Finish here, or report to the scout in %s or in Dalaran." % NICE[zone])
        for k in range(4):
            r["RequiredNpcOrGo%d" % (k + 1)], r["RequiredNpcOrGoCount%d" % (k + 1)] = targets[k] if k < len(targets) else (0, 0)
        for k in range(4):
            r["ObjectiveText%d" % (k + 1)] = objective[k] if k < len(objective) else ""
        r["VerifiedBuild"] = 1
        self.out["quest_template"].append(r)
        self.addon(q["id"], 0)
        self.words(q["id"], q["reward"], PROGRESS[q["n"] % len(PROGRESS)])
        self.givers(q["id"], (SCOUT[zone], DALARAN))
        self.offered(19, 0, q["id"], 0, q["day"], "offered on day %d of %d" % (q["day"] + 1, CYCLE))
        self.out["dc_quest_phase"].append(dict(map=MAP, phase_mask=PHASE, quest=q["id"], quest_status_mask=10, quest2=0, quest2_status_mask=0, team=0,
                                               comment="World quest taken: " + q["title"][:60]))
        self.out["dc_quest_auto_complete"].append(dict(quest_id=q["id"], enabled=1, comment="Broken Isles world quest"))
        s = self.scout_at[zone]
        self.poi(q["id"], 0, -1, WMA[zone], [(s[0], s[1])])
        for k, spots in enumerate(q["spots"]):
            self.poi(q["id"], k + 1, k, WMA[zone], hull([(p["x"], p["y"]) for p in spots]))

    def blank(self, table):
        """every column of the table, empty"""
        r = self.z.q("SELECT * FROM `%s` WHERE ID = (SELECT MAX(ID) FROM `%s` WHERE ID < 39999)" % (table, table))[0]
        kinds = {c["name"]: c["type"] for c in self.z.q("PRAGMA table_info(`%s`)" % table)}
        return {k: "" if isinstance(v, str) or "CHAR" in kinds[k].upper() or "TEXT" in kinds[k].upper() else 0 for k, v in r.items()}

    def addon(self, i, group):
        self.out["quest_template_addon"].append(dict(self.blank("quest_template_addon"), ID=i, ExclusiveGroup=group, SpecialFlags=1 if i in WEEKLY else NO_LIMIT))

    def words(self, i, reward, progress):
        self.out["quest_offer_reward"].append(dict(ID=i, Emote1=1, RewardText=reward, VerifiedBuild=1))
        self.out["quest_request_items"].append(dict(ID=i, EmoteOnComplete=1, EmoteOnIncomplete=1, CompletionText=progress, VerifiedBuild=1))

    def givers(self, i, who):
        for w in who:
            self.out["creature_queststarter"].append(dict(id=w, quest=i))
            self.out["creature_questender"].append(dict(id=w, quest=i))

    def poi(self, i, k, objective, wma, points):
        self.out["quest_poi"].append(dict(QuestID=i, id=k, ObjectiveIndex=objective, MapID=MAP, WorldMapAreaId=wma, Floor=0, Priority=0,
                                          Flags=2 if objective < 0 else 0, VerifiedBuild=1))
        self.out["quest_poi_points"] += [dict(QuestID=i, Idx1=k, Idx2=n, X=round(x), Y=round(y), VerifiedBuild=1) for n, (x, y) in enumerate(points)]

    # ---- gear: the staged ladder's own pieces of band 255 ---------------------------------------------------------
    def gear_sets(self, quality):
        rows = self.z.q("SELECT entry e, name n, class c, subclass s, InventoryType t, stat_type1 a, stat_type2 b, stat_type3 d, stat_type4 f FROM item_template "
                        "WHERE entry BETWEEN 446800 AND 447199 AND Quality = ? AND ItemLevel = ? ORDER BY entry", quality, 813 if quality == 3 else 821)
        assert len(rows) > 90, len(rows)

        def pick(sub, slots, stat, tank=False, nth=0, cls=4):
            got = [r for r in rows if r["c"] == cls and r["s"] in (sub if isinstance(sub, tuple) else (sub,)) and r["t"] in slots and stat in (
                r["a"], r["b"], r["d"]) and (12 in (r["d"], r["f"])) == tank]
            assert got, (quality, sub, slots, stat, tank)
            return got[nth % len(got)]["e"]

        out = {}
        for name, slots in (("head", (1,)), ("shoulder", (3,)), ("chest", (5, 20)), ("waist", (6,)), ("legs", (7,)), ("feet", (8,)), ("wrist", (9,)), ("hands", (10,))):
            out[name] = [pick(1, slots, 5), pick(2, slots, 3), pick(2, slots, 5), pick(3, slots, 3), pick(3, slots, 5), pick(4, slots, 4)]
            out[name + " 2"] = [pick(1, slots, 5, nth=1), pick(2, slots, 3), pick(3, slots, 3), pick(3, slots, 5, nth=1), pick(4, slots, 4, tank=True), pick(4, slots, 5)]
        if quality == 3:
            out["neck, cloak"] = [446867, 447016, 447017, 446869, 447028, 447029]
            out["ring, trinket"] = [446871, 447020, 447021, 446873, 447024, 447025]
            out["one hand"] = [446877, 447048, 447075, 446881, 447077, 447091]
            out["two hands"] = [446879, 447079, 447083, 446885, 447053, 446883]
            out["ranged, shield"] = [447085, 447087, 447089, 447093, 446865, 447033]
        else:
            out["weapon"] = [447168, 447192, 447176, 447174, 447178, 447196]
        have = {r["e"] for r in rows}
        assert all(len(set(v)) == 6 and set(v) <= have for v in out.values()), {k: v for k, v in out.items() if len(set(v)) != 6 or not set(v) <= have}
        return out


def circle(points):
    """(x, y, radius) of the smallest circle round the points: walk towards the farthest one with ever smaller steps"""
    x, y, step = sum(p[0] for p in points) / len(points), sum(p[1] for p in points) / len(points), 0.5
    for _ in range(4000):
        far = max(points, key=lambda p: math.dist(p, (x, y)))
        x, y, step = x + (far[0] - x) * step, y + (far[1] - y) * step, step * 0.995
    return x, y, max(math.dist(p, (x, y)) for p in points)


def field(q):
    """the row of dc_world_quest: every target with FIELD_ROOM yards round it"""
    spots = [p for s in q["spots"] for p in s]
    x, y, r = circle([(p["x"], p["y"]) for p in spots])
    z = [p["z"] for p in spots]
    return dict(quest=q["id"], kind=KIND[q["kind"]], map=MAP, x=round(x, 1), y=round(y, 1), z=round((min(z) + max(z)) / 2, 1),
                radius=float(max(FIELD_LEAST, math.ceil(r + 0.2 + FIELD_ROOM))), players=3 if q["kind"] == "danger" else 1,
                comment="%s, day %d: %s" % (NICE[q["zone"]], q["day"] + 1, q["title"]))


def hull(points):
    """the convex hull, at most 12 points"""
    pts = sorted(set((round(x), round(y)) for x, y in points))
    if len(pts) < 3:
        return pts
    cross = lambda o, a, b: (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0])  # noqa: E731
    lo, up = [], []
    for line, seq in ((lo, pts), (up, pts[::-1])):
        for p in seq:
            while len(line) > 1 and cross(line[-2], line[-1], p) <= 0:
                line.pop()
            line.append(p)
    out = lo[:-1] + up[:-1]
    while len(out) > 12:
        k = min(range(len(out)), key=lambda i: abs(cross(out[i - 1], out[i], out[(i + 1) % len(out)])))
        out.pop(k)
    return out


# ---- scouts, rotation, weekly quest, files -----------------------------------------------------------------------------
class World(Builder):
    def scouts(self, specs):
        import q_places
        path = STAGE + "/out/scouts.json"
        old = json.load(open(path, encoding="utf-8")) if os.path.exists(path) else {}
        self.scout_at = {}
        spots = {z: (self.z.q("SELECT position_x x, position_y y, position_z z FROM creature WHERE id = ? AND map = ?", s["near"], MAP)[0], 5.0)
                 for z, s in specs.items()}
        spots["Dalaran"] = (dict(x=-863.9, y=4298.4, z=745.345), 7.0)        # beside Aludane Whitecloud, the flight master of the hub
        for z, (p, far) in spots.items():
            key = "%.1f %.1f %.1f" % (p["x"], p["y"], p["z"])
            if old.get(z, {}).get("key") != key:
                at = (p["x"], p["y"], p["z"])
                room = q_places.Places(at, 60)
                if room.room.floor(*at, 2.0, 4.0) is None:                       # the city: its building is that of map 1413 until the tiles are staged
                    room.room = q_places.H.Room(1413, at, 60) if z == "Dalaran" else room.room
                near = self.z.q("SELECT position_x x, position_y y, position_z z FROM creature WHERE map = ? AND ABS(position_x - ?) < 30 AND "
                                "ABS(position_y - ?) < 30", MAP, p["x"], p["y"])
                room.used = [(n["x"], n["y"], n["z"]) for n in near]
                x, y, h, how = room.spot(at, far, 2.2)
                old[z] = dict(key=key, x=x, y=y, z=h, o=round(math.atan2(p["y"] - y, p["x"] - x) % (2 * math.pi), 3), how=how)
            self.scout_at[z] = old[z]["x"], old[z]["y"], old[z]["z"], old[z]["o"]
            print("scout %-13s %s %s" % (z, self.scout_at[z], old[z]["how"]))
        json.dump(old, open(path, "w", encoding="utf-8"), indent=1)
        looks = {"Azsuna": 70508, "Valsharah": 70509, "Highmountain": 48000, "Stormheim": 68480, "Suramar": 47999, "Dalaran": 70054}
        base = self.z.one("creature_template", "entry", 115684)                  # Kirin Tor Peacekeeper
        for k, z in enumerate(list(ORDER) + ["Dalaran"]):
            if z != "Dalaran" and z not in specs:
                continue
            name = specs[z]["name"] if z != "Dalaran" else "Ennaly Farglass"
            t = dict(base, entry=ENTRY + 1 + k, KillCredit1=0, name=name, subname="World Quests", gossip_menu_id=MENU_CITY if z == "Dalaran" else MENU_ZONE,
                     minlevel=255, maxlevel=255, faction=35, npcflag=3, rank=0, unit_flags=0x300, type_flags=0, lootid=0, pickpocketloot=0, skinloot=0,
                     mingold=0, maxgold=0, AIName="", ScriptName="", MovementType=0, HealthModifier=5.0, DamageModifier=1.0, flags_extra=2, VerifiedBuild=1)
            self.out["creature_template"].append(t)
            m = self.z.q("SELECT * FROM creature_template_model WHERE CreatureID = 115684 ORDER BY Idx")[0]
            self.out["creature_template_model"].append(dict(m, CreatureID=t["entry"], Idx=0, CreatureDisplayID=looks[z], DisplayScale=1.0, Probability=1.0, VerifiedBuild=1))
            self.looks[t["entry"]] = looks[z]
            x, y, h, o = self.scout_at[z]
            self.out["creature"].append(dict(
                guid=GUID + 1 + k, id=t["entry"], map=MAP, zoneId=AREA.get(z, 7502), areaId=AREA.get(z, 7502), spawnMask=1, phaseMask=1, equipment_id=0,
                position_x=x, position_y=y, position_z=h, orientation=o, spawntimesecs=300, wander_distance=0.0, currentwaypoint=0, curhealth=1, curmana=0,
                MovementType=0, npcflag=0, unit_flags=0, dynamicflags=0, ScriptName="", VerifiedBuild=1, CreateObject=0, Comment="World quests: the scout"))
        self.out["creature_template"].append(dict(
            base, entry=FINISHED, KillCredit1=0, name="World quest finished", subname=None, gossip_menu_id=0, minlevel=255, maxlevel=255, faction=35, npcflag=0,
            rank=0, unit_flags=0x2000300, type_flags=0, lootid=0, pickpocketloot=0, skinloot=0, mingold=0, maxgold=0, AIName="", ScriptName="",
            MovementType=0, HealthModifier=1.0, DamageModifier=1.0, flags_extra=0x82, VerifiedBuild=1))
        self.out["creature_template_model"].append(dict(m, CreatureID=FINISHED, Idx=0, CreatureDisplayID=11686, DisplayScale=1.0, Probability=1.0, VerifiedBuild=1))

    def menus(self, specs):
        city, field = "Ennaly Farglass", "a scout"
        first = {MENU_ZONE: "The Isles are wide, and the Kirin Tor are few. So we make a list every morning, and we pay whoever crosses something off.$B$B"
                            "The work is for those who have nothing left to learn here. Come back at level 255.",
                 MENU_CITY: "From up here the Isles look peaceful. The reports say otherwise.$B$BEvery morning the scouts send me their lists. The work is for "
                            "those at level 255."}
        for menu, plain in first.items():
            tid = ENTRY + (100 if menu == MENU_ZONE else 200)
            texts = [plain]
            for a, b in PAIRS:
                a, b = NICE[a], NICE[b]
                texts.append("Today it is %s and %s that need you, $n. The scout there has the list, and %s in Dalaran has all of it.$B$B"
                             "What you take today you can still finish tomorrow." % (a, b, city) if menu == MENU_ZONE else
                             "Today's reports come from %s and %s, $n. You can have them all from me, or from the scouts on the ground.$B$B"
                             "What you take today you can still finish tomorrow. The names marked as a danger are not for one alone." % (a, b))
            for k, s in enumerate(texts):
                self.out["npc_text"].append(dict(ID=tid + k, text0_0=s, text0_1=s, Probability0=1.0, VerifiedBuild=1))
                self.out["gossip_menu"].append(dict(MenuID=menu, TextID=tid + k))
                if k:
                    for other in range(3):
                        self.offered(14, menu, tid + k, other, other * 5 + k - 1, "which zones have quests today")
                        self.condition(14, menu, tid + k, 0, other, 27, 255, 0, note="which zones have quests today")

    def weekly(self, quests):
        sets = self.gear_sets(4)
        words = ("There is a second list, $n. It has no places on it, only a number.$B$BFinish %d world quests, wherever they are, whichever you like. The "
                 "Kirin Tor keep one good piece of %s a week for whoever gets that far." % (WEEKLY_COUNT, "%s"))
        for k, (i, name) in enumerate(WEEKLY.items()):
            r = dict(self.out["quest_template"][0])
            r.update(ID=i, QuestSortID=7502, QuestInfoID=0, SuggestedGroupNum=0, RewardMoney=1940000, Flags=32768, LogTitle="The World Awaits",
                     LogDescription="Finish %d world quests on the Broken Isles." % WEEKLY_COUNT, QuestDescription=words % {
                         "head": "headgear", "chest": "body armour", "weapon": "weaponry"}[name],
                     QuestCompletionLog="Report to Ennaly Farglass in Dalaran.", RewardFactionID1=KIRIN_TOR, RewardFactionValue1=7, RewardFactionID2=0,
                     RewardFactionValue2=0)
            for n in range(6):
                r["RewardChoiceItemID%d" % (n + 1)], r["RewardChoiceItemQuantity%d" % (n + 1)] = sets[name][n], 1
            for n in range(4):
                r["RequiredNpcOrGo%d" % (n + 1)], r["RequiredNpcOrGoCount%d" % (n + 1)] = (FINISHED, WEEKLY_COUNT) if not n else (0, 0)
                r["ObjectiveText%d" % (n + 1)] = "World quests finished" if not n else ""
            self.out["quest_template"].append(r)
            self.addon(i, min(WEEKLY))
            self.words(i, "I count them too, you know. %d. Take your pick, $n, you have earned the good chest." % WEEKLY_COUNT, "The number is on your list. I trust you to count.")
            self.givers(i, (DALARAN,))
            for other in range(5):
                self.offered(19, 0, i, other, k * 5 + other, "The World Awaits, piece %d of 3" % (k + 1))
            s = self.scout_at["Dalaran"]
            self.poi(i, 0, -1, 1232, [(s[0], s[1])])

    def loot(self):
        for rank, e in LOOT.items():
            gear, epic = CHANCE[rank]
            for item, chance, note in ((880255, gear, "255 gear ladder"), (880755, epic, "255 world epic")):
                self.out["creature_loot_template"].append(dict(Entry=e, Item=item, Reference=item, Chance=chance, QuestRequired=0, LootMode=1, GroupId=0,
                                                               MinCount=1, MaxCount=1, Comment="World quests: " + note))

    def write(self, quests):
        lo, hi = ENTRY, 8599999
        ids = ",".join(str(i) for i in sorted([q["id"] for q in quests] + list(WEEKLY)))
        guids = "BETWEEN %d AND %d" % (GUID, GUID + 9999)
        between = "BETWEEN %d AND %d" % (lo, hi)
        o = self.out
        f = Sql("01_events.sql", "one game event a day, %d days" % CYCLE)
        f.rows("game_event", "`eventEntry` BETWEEN %d AND %d" % (EVENT, EVENT + CYCLE - 1), [dict(
            eventEntry=EVENT + d, start_time=START % (d + 1), end_time="2037-12-30 06:00:00", occurence=CYCLE * 1440, length=2880, holiday=0, holidayStage=0,
            description="World quests, day %d of %d: %s and %s" % (d + 1, CYCLE, NICE[PAIRS[d % 5][0]], NICE[PAIRS[d % 5][1]]), world_event=0, announce=0)
            for d in range(CYCLE)], "Each runs two days: its quests are offered on the first, its enemies stay for both.")
        f.write()
        f = Sql("02_templates.sql", "the scouts, the copies at 255, the objects, their loot")
        for t, col in (("creature_template", "entry"), ("creature_template_model", "CreatureID"), ("creature_template_addon", "entry"),
                       ("creature_template_movement", "CreatureId"), ("creature_template_resistance", "CreatureID"), ("creature_equip_template", "CreatureID"),
                       ("gameobject_template", "entry"), ("creature_loot_template", "Entry"), ("npc_text", "ID"), ("gossip_menu", "MenuID"), ("creature_text", "CreatureID")):
            f.rows(t, "`%s` %s" % (col, between), o[t])
        if self.sizes:
            f.rows("creature_model_info", "`DisplayID` IN (%s)" % ", ".join(map(str, sorted(self.sizes))), [self.sizes[k] for k in sorted(self.sizes)],
                   "The %d looks made for the world quests: size and reach. Their client files (set rel_worldquests) must be in before." % len(self.sizes))
        f.write()
        f = Sql("03_spawns.sql", "where the copies stand: phase bit 18 of map 1220, each on the event of its day")
        for t in ("creature", "gameobject", "game_event_gameobject"):
            f.rows(t, "`guid` " + guids, o[t])
        f.rows("game_event_creature", ["`guid` " + guids, "`eventEntry` BETWEEN %d AND %d" % (-(EVENT + CYCLE - 1), -EVENT)], o["game_event_creature"] + o["away"],
               "Event numbers below 0: %d rares of the zones, gone while their copy of the same name is there." % len(o["away"]))
        f.write()
        f = Sql("04_quests.sql", "the quests")
        for t, col in (("quest_template", "ID"), ("quest_template_addon", "ID"), ("quest_offer_reward", "ID"), ("quest_request_items", "ID"), ("quest_poi", "QuestID"),
                       ("quest_poi_points", "QuestID"), ("creature_queststarter", "quest"), ("creature_questender", "quest"), ("dc_quest_auto_complete", "quest_id")):
            f.rows(t, "`%s` IN (%s)" % (col, ids), o[t])
        f.rows("dc_quest_phase", "`quest` IN (%s)" % ids, o["dc_quest_phase"], "Who has one of them (or has finished it and not handed it in) sees phase bit 18.")
        f.write()
        f = Sql("05_scripts.sql", "what the copies cast, who may take what on which day")
        f.rows("smart_scripts", "`source_type` = 0 AND `entryorguid` " + between, o["smart_scripts"])
        f.rows("conditions", ["`SourceTypeOrReferenceId` = 19 AND `SourceEntry` IN (%s)" % ids, "`SourceTypeOrReferenceId` = 14 AND `SourceGroup` IN (%d,%d)" % (
            MENU_ZONE, MENU_CITY), "`SourceTypeOrReferenceId` = 22 AND `SourceEntry` " + between], o["conditions"])
        f.write()
        f = Sql("06_world_quest_fields.sql", "where a player with the world quest window gets them: middle and radius of each field")
        f.parts.append(FIELD_TABLE)
        f.rows("dc_world_quest", "`quest` IN (%s)" % ids, [field(q) for q in quests], "All targets of the quest and %d yards round them." % FIELD_ROOM)
        f.write()
        f = Sql("06_world_quest_fields_revert.sql", "undo of 06_world_quest_fields.sql (the other files: undo_step1.sql)")
        f.parts.append("DROP TABLE IF EXISTS `dc_world_quest`;")
        f.write()

    def review(self, quests):
        for z in ORDER:
            mine = [q for q in quests if q["zone"] == z]
            if not mine:
                continue
            lines = []
            for q in mine:
                s = self.scout_at[z]
                lines += ["", "# %d %s  [%s, day %d, entries %d.., guids %d..]" % (q["id"], q["title"], q["kind"], q["day"] + 1, q["entry"], q["guid"]),
                          "  offer:  " + q["offer"].replace("$B$B", " / "), "  log:    " + q["log"], "  reward: " + q["reward"] + ("  choice %s" % q["choice"] if q["choice"] else "")]
                for g, names, spots, line in zip(q["goals"], q["targets"], q["spots"], q["objective"]):
                    xs, ys = [p["x"] for p in spots], [p["y"] for p in spots]
                    c = sum(xs) / len(xs), sum(ys) / len(ys)
                    how = collections.Counter(p["how"] for p in spots)
                    areas = collections.Counter(self.areas.get(p["area"], str(p["area"])) for p in spots)
                    lines.append("  - %s x%d \"%s\": %d stand around (%.0f, %.0f, %.0f), %.0f wide, %.0f yd from the scout, %s, areas %s" % (
                        g["kind"], g["n"], line, len(spots), c[0], c[1], spots[0]["z"], math.dist((min(xs), min(ys)), (max(xs), max(ys))), math.dist(c, s[:2]),
                        dict(how), dict(areas)))
                    lines += ["      " + n for n in names]
            with open("%s/out/review_%s.txt" % (STAGE, z), "w", encoding="utf-8", newline="\n") as fh:
                fh.write("\n".join(lines).lstrip("\n") + "\n")

    def wanted_looks(self, quests):
        rows = [(g["new"]["look"], g["new"]["name"], g["new"]["display"], q["id"], q["title"]) for q in quests for g in q["goals"]
                if g.get("new") and g["new"].get("look") and g["new"]["look"] not in self.sizes]
        with open(STAGE + "/looks_needed.csv", "w", encoding="utf-8", newline="") as fh:
            w = csv.writer(fh)
            w.writerow(("legion_display", "creature", "stand_in_display", "quest", "title"))
            w.writerows(sorted(rows))
        return len(rows)


def main():
    os.makedirs("%s/sql/%s" % (STAGE, Q.FOLDER), exist_ok=True)
    quests, specs = load_specs()
    b = World("--places" in sys.argv)
    b.gear = list(b.gear_sets(3).values())
    b.scouts(specs)
    for q in sorted(quests, key=lambda q: q["n"]):
        b.quest(q)
    b.menus(specs)
    b.weekly(quests)
    b.loot()
    b.write(quests)
    b.review(quests)
    looks = b.wanted_looks(quests)
    per = collections.Counter(q["day"] for q in quests)
    load = collections.Counter()
    for t in ("game_event_creature", "game_event_gameobject"):
        for r in b.out[t]:
            load[r["eventEntry"] - EVENT] += 1
    two = [load[d] + load[(d + 1) % CYCLE] for d in range(CYCLE)]
    how = collections.Counter(p["how"] for q in quests for s in q["spots"] for p in s)
    print("quests %d (+%d weekly), a day %s; copies %d creature entries, %d objects; spawns %d creatures, %d objects, at a time %d to %d; places %s; looks missing %d" % (
        len(quests), len(WEEKLY), sorted(set(per.values())), len(b.out["creature_template"]), len(b.out["gameobject_template"]), len(b.out["creature"]),
        len(b.out["gameobject"]), min(two), max(two), dict(how), looks))


if __name__ == "__main__":
    main()
