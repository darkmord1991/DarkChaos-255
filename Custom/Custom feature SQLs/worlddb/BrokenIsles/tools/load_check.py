#!/usr/bin/env python3
"""Offline copy of the checks the worldserver makes at load, for the staged Broken Isles rows.

    python load_check.py [zone folder ...]        default Azsuna; writes sim/load_check.txt, exit code 1 with faults

Read: the staged SQL (the files of sim_stage.order, INSERT and one-row UPDATE), the live world database (ids only,
read-only), the repo's client tables (Custom/CSV DBC) and the client tables staged for step 1. Rules: ObjectMgr.cpp,
LootMgr.cpp, CreatureTextMgr.cpp, SmartScriptMgr.cpp, ConditionMgr.cpp, PoolMgr.cpp. The importer already mirrors the
shape of a SmartAI row; here are the references, and smartai_bools.py for the yes/no parameters.

Three lists: FAULT (the server would complain or drop the row), PENDING (needs a file of a later part of step 1: map and
areas, model info, displays), NOTE (no complaint at load, but the row does nothing in game).
"""
import collections
import csv
import glob
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
P = os.path.abspath(os.path.join(HERE, "..", "..", "Pandaria", "tools"))
sys.path[:0] = [HERE, P, os.path.abspath(os.path.join(HERE, "..", "..", "Uldum", "tools"))]
import pandaria_common as PC  # noqa: E402
import sim_stage as SS  # noqa: E402
from sqlrows_lite import TOK, table_rows  # noqa: E402

REPO = os.path.abspath(os.path.join(HERE, *[".."] * 5))
STAGED_CSV = (SS.STAGE + "/spells/stage/csv/", SS.STAGE + "/dbc_closure/stage/csv/")
MAP, AREAS_PENDING = 1220, "map 1220 and its areas are not in Map / AreaTable yet"
OUT = {k: collections.OrderedDict() for k in ("FAULT", "PENDING", "NOTE")}


def say(kind, rule, what):
    OUT[kind].setdefault(rule, []).append(str(what))


# ---- the staged rows ------------------------------------------------------------------------------------------------
def staged(zones):
    pk = collections.defaultdict(list)
    for line in open(SS.SIM + "/cols.tsv", encoding="utf-8"):
        t, c, k = line.rstrip("\n").split("\t")[:3]
        if k == "PRI":
            pk[t].append(c)
    rows = collections.defaultdict(dict)
    for f in SS.order(zones):
        text = open(SS.SQL + "/" + f, encoding="utf-8").read()
        for t in sorted(set(re.findall(r"(?:INSERT|REPLACE) INTO `(\w+)`", text))):
            for n, r in enumerate(table_rows(text, t)):
                rows[t][tuple(r.get(c) for c in pk[t]) or (f, n)] = r
        for t, body, key, num in re.findall(r"^UPDATE `(\w+)` SET (.*) WHERE `(\w+)` = (\d+);$", text, re.M):
            r = rows[t].get((int(num),))
            if r is None:
                r = rows[t][(int(num),)] = {key: int(num), "_partial": True}
            for c, v in re.findall(r"`(\w+)` = (%s)" % TOK.pattern, body):
                r[c] = v[1:-1] if v[0] == "'" else float(v) if "." in v else int(v)
        for t, ai, ids in re.findall(r"^UPDATE `(\w+)` SET `AIName` = '(\w+)' WHERE `entry` IN \(([^)]*)\)", text, re.M):
            for i in re.findall(r"\d+", ids):
                rows[t].setdefault((int(i),), {"entry": int(i), "_partial": True})["AIName"] = ai
    return {t: list(v.values()) for t, v in rows.items()}


# ---- ids that exist -------------------------------------------------------------------------------------------------
def table(name, cols=("ID",), staged_too=True):
    """{first column: tuple of the others} of a client table, the staged version over the repo's"""
    out = {}
    paths = [os.path.join(REPO, "Custom", "CSV DBC", name + ".csv")] + [d + name + ".csv" for d in STAGED_CSV if staged_too]
    for p in paths:
        if os.path.exists(p):
            with open(p, encoding="utf-8-sig", newline="") as fh:
                rd = csv.reader(fh)
                head = next(rd)
                at = [head.index(c) for c in cols]
                for r in rd:
                    if r:
                        out[int(r[at[0]])] = tuple(r[k] for k in at[1:])
    return out


class Live:
    """ids of the live world database, asked for in one query per table and list"""

    def __init__(self):
        self.db, self.seen = PC.connect(), {}

    def have(self, tab, col, ids):
        got = self.seen.setdefault((tab, col), {})
        ask = {int(i) for i in ids if i} - set(got)
        found = {int(r[0]) if not isinstance(r, dict) else int(list(r.values())[0]) for r in PC.in_chunks(
            self.db, "SELECT DISTINCT `%s` FROM `%s` WHERE `%s` IN (%%s)" % (col, tab, col), ask, 3000)} if ask else set()
        got.update({i: i in found for i in ask})
        return {i for i, ok in got.items() if ok}

    def rows(self, tab, cols, key, ids):
        q = "SELECT %s FROM `%s` WHERE `%s` IN (%%s)" % (", ".join("`%s`" % c for c in cols), tab, key)
        return [tuple(r.values()) if isinstance(r, dict) else tuple(r) for r in PC.in_chunks(self.db, q, ids, 3000)]


def main():
    zones = sys.argv[1:] or ["Azsuna"]
    R = collections.defaultdict(list, staged(zones))
    L = Live()
    ids = lambda t, c: {r[c] for r in R[t]}  # noqa: E731
    need = collections.defaultdict(lambda: collections.defaultdict(list))        # kind -> id -> [where]

    def ref(kind, i, where):
        if i:
            need[kind][abs(int(i))].append(where)

    J = json.load(open(SS.STAGE + "/out/staged_ids.json", encoding="utf-8"))
    item_csv = table("Item", ("ID", "ClassID", "SubclassID", "Sound_Override_Subclassid", "Material", "DisplayInfoID",
                              "InventoryType", "SheatheType"))
    for p in glob.glob(SS.STAGE + "/out/variant_item_csv_rows_*.csv") + [SS.STAGE + "/out/ladder/ladder_item_csv_rows.csv"]:
        with open(p, encoding="utf-8-sig", newline="") as fh:
            for r in [x for x in csv.reader(fh) if x and x[0].isdigit()]:
                item_csv[int(r[0])] = tuple(r[1:])
    csvs = {"spell": "Spell", "display": "CreatureDisplayInfo", "godisplay": "GameObjectDisplayInfo", "lock": "Lock",
            "faction template": "FactionTemplate", "faction": "Faction", "vehicle": "Vehicle", "emote": "Emotes",
            "spell focus": "SpellFocusObject", "sound": "SoundEntries", "area": "AreaTable", "map": "Map",
            "extended cost": "ItemExtendedCost", "item set": "ItemSet", "skill": "SkillLine", "family": "CreatureFamily"}
    exist = {k: set(table(f)) for k, f in csvs.items()}
    for k, f in csvs.items():                    # the merged staged rows of all parts (legion_client_rows.py)
        p = "%s/client_rows/%s.csv" % (SS.STAGE, f)
        if os.path.exists(p):
            with open(p, encoding="utf-8", newline="") as fh:
                exist[k] |= {int(r[0]) for r in csv.reader(fh) if r and r[0].isdigit()}
    exist["Item.csv row"] = set(item_csv)
    ours = {"creature": ("creature_template", "entry"), "object": ("gameobject_template", "entry"),
            "item": ("item_template", "entry"), "quest": ("quest_template", "ID"), "npc text": ("npc_text", "ID"),
            "gossip menu": ("gossip_menu", "MenuID"), "gossip text": ("gossip_menu", "MenuID"), "loot reference": ("reference_loot_template", "Entry"),
            "page text": ("page_text", "entry"), "broadcast text": ("broadcast_text", "ID"),
            "poi": ("points_of_interest", "ID"), "path": ("waypoint_data", "id"), "escort path": ("waypoints", "entry"),
            "spawn": ("creature", "guid"), "object spawn": ("gameobject", "guid"), "pool": ("pool_template", "entry"),
            "model info": ("creature_model_info", "DisplayID")}

    ct = {r["entry"]: r for r in R["creature_template"] if "_partial" not in r}
    gt = {r["entry"]: r for r in R["gameobject_template"] if "_partial" not in r}

    # creature_template and its side tables
    models = collections.defaultdict(list)
    for r in R["creature_template_model"]:
        models[r["CreatureID"]].append(r)
        w = "creature %d" % r["CreatureID"]
        ref("creature", r["CreatureID"], "creature_template_model")
        ref("display", r["CreatureDisplayID"], w)
        ref("model info", r["CreatureDisplayID"], w)
        if r["Idx"] > 3:
            say("FAULT", "more than 4 displays (the client reads 4)", w)
    for e, r in ct.items():
        w = "creature %d %s" % (e, r["name"])
        ref("faction template", r["faction"], w)
        if not r["faction"]:
            say("FAULT", "faction template 0", w)
        for c in ("KillCredit1", "KillCredit2"):
            ref("creature", r[c], w + " " + c)
        ref("vehicle", r["VehicleId"], w)
        ref("gossip text", r["gossip_menu_id"], w)
        if r["family"]:
            ref("family", r["family"], w)
        for bad, text in ((not models[e], "no display"), (r["unit_class"] not in (1, 2, 4, 8), "unit_class"),
                          (r["dmgschool"] > 6, "dmgschool"), (not r["speed_walk"] or not r["speed_run"], "speed 0"),
                          (r["type"] > 13, "creature type"), (r["HoverHeight"] < 0, "HoverHeight"),
                          (r["MovementType"] > 2, "MovementType"), (r["minlevel"] > r["maxlevel"], "level range"),
                          (r["gossip_menu_id"] and not r["npcflag"] & 1, "gossip menu without the gossip flag"),
                          (r["ScriptName"], "ScriptName set: " + str(r["ScriptName"])),
                          (r["AIName"] not in ("", None, "SmartAI", "NullCreatureAI", "PassiveAI", "AggressorAI",
                                               "ReactorAI", "TotemAI", "TriggerAI", "GuardAI", "CombatAI", "ArcherAI",
                                               "TurretAI", "VehicleAI"), "AIName")):
            if bad:
                say("FAULT", "creature_template: " + text, w)
    for r in R["creature_template_spell"]:
        ref("creature", r["CreatureID"], "creature_template_spell")
        ref("spell", r["Spell"], "creature_template_spell %d" % r["CreatureID"])
    for r in R["creature_template_movement"]:
        ref("creature", r["CreatureId"], "creature_template_movement")
    hand = {13, 14, 15, 17, 21, 22, 23, 25, 26}
    equip = set()
    for r in R["creature_equip_template"]:
        ref("creature", r["CreatureID"], "creature_equip_template")
        equip.add((r["CreatureID"], r["ID"]))
        for c in ("ItemID1", "ItemID2", "ItemID3"):
            i = r[c]
            ref("Item.csv row", i, "equipment of creature %d" % r["CreatureID"])
            if i in item_csv and int(item_csv[i][5]) not in hand:
                say("FAULT", "equipment item cannot be held", "creature %d item %d" % (r["CreatureID"], i))
    addon = {r["guid"]: r for r in R["creature_addon"]}
    for kind, rows, key in (("spawn", R["creature_addon"], "guid"), ("creature", R["creature_template_addon"], "entry")):
        for r in rows:
            w = "%s %d (addon)" % (kind, r[key])
            ref(kind, r[key], w)
            ref("display", r["mount"], w + " mount")
            ref("emote", r["emote"], w)
            ref("path", r["path_id"], w)
            a = [int(x) for x in re.findall(r"\d+", r["auras"] or "")]
            for x in a:
                ref("spell", x, w)
            if len(a) != len(set(a)):
                say("FAULT", "an aura twice in an addon row", w)
            if r["visibilityDistanceType"] > 5:
                say("FAULT", "visibilityDistanceType", w)

    # spawns; a raid may set a spawn (its chests) for single difficulties, bits 1 2 4 8
    RAIDS = (1520, 1530, 1648, 1676, 1712)
    for r in R["creature"]:
        w = "spawn %d (creature %d)" % (r["guid"], r["id"])
        ref("creature", r["id"], w)
        ref("map", r["map"], w)
        ref("area", r["zoneId"], w)
        ref("area", r["areaId"], w)
        if r["equipment_id"] not in (0, -1) and (r["id"], r["equipment_id"]) not in equip:
            need["equipment"][r["id"]].append(w)
        a = addon.get(r["guid"], {})
        for bad, text in ((r["phaseMask"] == 0, "phaseMask 0"), (not 0 < r["spawnMask"] < (16 if r["map"] in RAIDS else 2), "spawnMask"),
                          (r["MovementType"] == 1 and not r["wander_distance"], "MovementType 1 without a distance"),
                          (r["MovementType"] == 0 and r["wander_distance"], "a distance with MovementType 0"),
                          (r["MovementType"] > 2, "MovementType"),
                          (r["MovementType"] == 2 and not a.get("path_id"), "MovementType 2 without a path")):
            if bad:
                say("FAULT", "creature: " + text, w)
    for r in R["gameobject"]:
        w = "spawn %d (object %d)" % (r["guid"], r["id"])
        ref("object", r["id"], w)
        ref("map", r["map"], w)
        ref("area", r["zoneId"], w)
        ref("area", r["areaId"], w)
        q = [r["rotation%d" % k] for k in range(4)]
        t = gt.get(r["id"])
        gone = t and ((t["type"] == 3 and t["Data3"]) or (t["type"] == 10 and t["Data5"]))
        for bad, text in ((r["phaseMask"] == 0, "phaseMask 0"), (not 0 < r["spawnMask"] < (16 if r["map"] in RAIDS else 2), "spawnMask"), (r["state"] > 2, "state"),
                          (any(abs(x) > 1 for x in q), "rotation out of range"),
                          (abs(sum(x * x for x in q) - 1) >= 1e-5, "rotation is not a unit quaternion"),
                          (not r["spawntimesecs"] and gone, "spawntimesecs 0 on a consumable object")):
            if bad:
                say("FAULT", "gameobject: " + text, w)

    # gameobject_template
    lock_at = {0: 1, 1: 1, 2: 0, 3: 0, 6: 0, 10: 0, 12: 0, 13: 0, 24: 0, 25: 4, 26: 0}
    spell_at = {6: (3,), 10: (10,), 18: (1, 2, 4), 22: (0,), 24: (1, 2)}
    trap_at = {1: 3, 3: 7, 8: 2, 10: 12}
    for e, r in gt.items():
        w, t = "object %d %s" % (e, r["name"]), r["type"]
        ref("godisplay", r["displayId"], w)
        if not r["displayId"] and t not in (6, 8, 10, 12, 3, 5, 29):
            say("NOTE", "object without a display", w)
        if t in lock_at:
            ref("lock", r["Data%d" % lock_at[t]], w)
        for k in spell_at.get(t, ()):
            ref("spell", r["Data%d" % k], w)
        if t in trap_at:
            ref("object", r["Data%d" % trap_at[t]], w + " linked trap")
        if t == 8:
            ref("spell focus", r["Data0"], w)
        if t == 10:
            ref("page text", r["Data7"], w)
            ref("quest", r["Data1"], w)
        if t == 9:
            ref("page text", r["Data0"], w)
        if r["AIName"] not in ("", None, "SmartGameObjectAI") or r["ScriptName"]:
            say("FAULT", "gameobject_template: AIName or ScriptName", w)
    for r in R["gameobject_template_addon"]:
        ref("object", r["entry"], "gameobject_template_addon")
        ref("faction template", r["faction"], "object %d (addon)" % r["entry"])

    # items
    it = {r["entry"]: r for r in R["item_template"]}
    for e, r in it.items():
        if "_partial" in r:
            ref("item", e, "UPDATE item_template")
            continue
        w = "item %d %s" % (e, r["name"])
        ref("Item.csv row", e, w)
        c = item_csv.get(e)
        if c:
            mine = (r["class"], r["subclass"], r["SoundOverrideSubclass"], r["Material"], r["displayid"], r["InventoryType"],
                    r["sheath"])
            for n, a, b in zip(("class", "subclass", "SoundOverrideSubclass", "Material", "displayid", "InventoryType",
                                "sheath"), mine, c):
                if int(a) != int(b):
                    say("FAULT", "item_template differs from Item.csv in " + n, "%s: %s, csv %s" % (w, a, b))
        for k in range(1, 6):
            ref("spell", max(0, r["spellid_%d" % k] or 0), w)
        for col, kind in (("lockid", "lock"), ("PageText", "page text"), ("startquest", "quest"), ("itemset", "item set"),
                          ("RequiredSkill", "skill"), ("RequiredReputationFaction", "faction"), ("requiredspell", "spell"),
                          ("area", "area")):
            ref(kind, r.get(col), w + " " + col)
        for bad, text in ((r["Quality"] > 7, "Quality"), (r["bonding"] > 5, "bonding"), (r["InventoryType"] > 28, "InventoryType"),
                          (not r["stackable"], "stackable 0"), (not r["BuyCount"], "BuyCount 0")):
            if bad:
                say("FAULT", "item_template: " + text, w)

    # loot
    loot = {t: R[t] for t in R if t.endswith("_loot_template")}
    for t, rows in loot.items():
        groups = collections.defaultdict(lambda: [0.0, 0])
        for r in rows:
            w = "%s %d" % (t.replace("_loot_template", ""), r["Entry"])
            if r["Reference"]:
                ref("loot reference", r["Reference"], w)
                if not r["Chance"] and not r["GroupId"]:
                    say("FAULT", "loot: reference with chance 0 outside a group", w)
            else:
                ref("item", r["Item"], w)
                if not r["Chance"] and not r["GroupId"]:
                    say("FAULT", "loot: chance 0 outside a group", "%s item %d" % (w, r["Item"]))
                if r["MaxCount"] < r["MinCount"]:
                    say("FAULT", "loot: MaxCount below MinCount", "%s item %d" % (w, r["Item"]))
            if not r["MinCount"] or not r["LootMode"] or r["GroupId"] > 127 or r["MaxCount"] > 255:
                say("FAULT", "loot: MinCount, LootMode, GroupId or MaxCount", "%s item %d" % (w, r["Item"]))
            if r["GroupId"]:
                g = groups[(r["Entry"], r["GroupId"])]
                g[0] += r["Chance"]
                g[1] += not r["Chance"]
        for (e, g), (chance, equal) in groups.items():
            if chance > 101 or (chance >= 100 and equal):
                say("FAULT", "loot: chance of a group", "%s %d group %d: %.1f" % (t, e, g, chance))
    owners = (("creature_loot_template", "lootid", "creature_template", "entry"),
              ("skinning_loot_template", "skinloot", "creature_template", "entry"),
              ("pickpocketing_loot_template", "pickpocketloot", "creature_template", "entry"))
    for t, col, _o, _k in owners:
        used = {r[col]: e for e, r in ct.items() if r[col]}
        have = {r["Entry"] for r in loot.get(t, ())}
        for i in sorted(set(used) - have - L.have(t, "Entry", set(used) - have)):
            say("FAULT", "%s missing" % t, "creature %d uses %d" % (used[i], i))
        for i in sorted(have - set(used) - L.have("creature_template", col, have - set(used))):
            say("FAULT", "%s without an owner" % t, i)
    used = {r["Data1"]: e for e, r in gt.items() if r["type"] in (3, 25) and r["Data1"]}
    have = {r["Entry"] for r in loot.get("gameobject_loot_template", ())}
    for i in sorted(set(used) - have - L.have("gameobject_loot_template", "Entry", set(used) - have)):
        say("FAULT", "gameobject_loot_template missing", "object %d uses %d" % (used[i], i))
    for i in sorted(have - set(used)):
        if not L.rows("gameobject_template", ("entry",), "Data1", [i]):
            say("FAULT", "gameobject_loot_template without an owner", i)
    for i in sorted({r["Entry"] for r in loot.get("item_loot_template", ())}):
        f = it[i]["Flags"] if i in it and "Flags" in it[i] else next(iter(L.rows("item_template", ("Flags",), "entry", [i])), (0,))[0]
        if not int(f) & 4:
            say("FAULT", "item_loot_template of an item without the loot flag", i)
    for i in {r["Entry"] for r in loot.get("fishing_loot_template", ())}:
        ref("area", i, "fishing_loot_template")

    # quests
    qt = {r["ID"]: r for r in R["quest_template"] if "_partial" not in r}
    for i, r in qt.items():
        w = "quest %d" % i
        ref("area" if r["QuestSortID"] > 0 else "", max(0, r["QuestSortID"]), w)
        for k in range(1, 5):
            n, c = r["RequiredNpcOrGo%d" % k], r["RequiredNpcOrGoCount%d" % k]
            ref("creature" if n > 0 else "object", n, w + " goal")
            if bool(n) != bool(c):
                say("FAULT", "quest: goal and count do not match", w)
            ref("item", r["ItemDrop%d" % k], w)
            ref("item", r["RewardItem%d" % k], w + " reward")
            if bool(r["RewardItem%d" % k]) != bool(r["RewardAmount%d" % k]):
                say("FAULT", "quest: reward item and count do not match", w)
        for k in range(1, 7):
            ref("item", r["RequiredItemId%d" % k], w + " goal")
            ref("item", r["RewardChoiceItemID%d" % k], w + " choice")
            if bool(r["RequiredItemId%d" % k]) != bool(r["RequiredItemCount%d" % k]) or \
                    bool(r["RewardChoiceItemID%d" % k]) != bool(r["RewardChoiceItemQuantity%d" % k]):
                say("FAULT", "quest: item and count do not match", w)
        for k in range(1, 6):
            ref("faction", r["RewardFactionID%d" % k], w)
            if abs(r["RewardFactionValue%d" % k]) > 9:
                say("FAULT", "quest: RewardFactionValue", w)
        ref("spell", r["RewardDisplaySpell"], w)
        ref("spell", r["RewardSpell"], w)
        ref("item", r["StartItem"], w + " StartItem")
        ref("quest", r["RewardNextQuest"], w + " RewardNextQuest")
    qa = {r["ID"]: r for r in R["quest_template_addon"]}
    for i, r in qa.items():
        w = "quest %d" % i
        ref("quest", i, "quest_template_addon")
        for c in ("PrevQuestID", "NextQuestID", "BreadcrumbForQuestId"):
            ref("quest", r[c], w + " " + c)
        for c in ("RequiredMinRepFaction", "RequiredMaxRepFaction"):
            ref("faction", r[c], w)
        ref("spell", r["SourceSpellID"], w)
        ref("skill", r["RequiredSkillID"], w)
        if r["BreadcrumbForQuestId"] and (r["NextQuestID"] or r["ExclusiveGroup"]):
            say("FAULT", "quest: breadcrumb with NextQuestID or ExclusiveGroup", w)
    for i, r in qt.items():
        if bool(r["StartItem"]) != bool(qa.get(i, {}).get("ProvidedItemCount", 0)):
            say("FAULT", "quest: StartItem and ProvidedItemCount do not match", "quest %d" % i)
    for t in ("quest_details", "quest_offer_reward", "quest_request_items"):
        for i in ids(t, "ID"):
            ref("quest", i, t)
    for i in {r["QuestID"] for t in ("quest_poi", "quest_poi_points") for r in R[t]}:
        ref("quest", i, "quest_poi")
    pts = {(r["QuestID"], r["Idx1"]) for r in R["quest_poi_points"]}
    for r in R["quest_poi"]:
        if (r["QuestID"], r["id"]) not in pts:
            say("FAULT", "quest_poi without points", "quest %d poi %d" % (r["QuestID"], r["id"]))
    flag2 = {e for e, r in ct.items() if r["npcflag"] & 2}
    other = {r["id"] for t in ("creature_queststarter", "creature_questender") for r in R[t]} - set(ct)
    flag2 |= {e for e, f in L.rows("creature_template", ("entry", "npcflag"), "entry", other) if f & 2}
    for t, kind in (("creature_queststarter", "creature"), ("creature_questender", "creature"),
                    ("gameobject_queststarter", "object"), ("gameobject_questender", "object")):
        for r in R[t]:
            ref(kind, r["id"], t)
            ref("quest", r["quest"], t)
            if kind == "creature" and r["id"] not in flag2:
                say("FAULT", t + ": creature without the quest giver flag", "%d quest %d" % (r["id"], r["quest"]))
    for t, kind, c in (("creature_questitem", "creature", "CreatureEntry"), ("gameobject_questitem", "object", "GameObjectEntry")):
        for r in R[t]:
            ref(kind, r[c], t)
            ref("Item.csv row", r["ItemId"], "%s %d" % (t, r[c]))

    # vendors, gossip, texts, spell clicks
    seen = collections.Counter()
    vend = {r["entry"] for r in R["npc_vendor"]}
    flag = {e: ct[e]["npcflag"] for e in vend if e in ct}
    flag.update(dict(L.rows("creature_template", ("entry", "npcflag"), "entry", vend - set(ct))))
    for r in R["npc_vendor"]:
        w = "vendor %d" % r["entry"]
        ref("creature", r["entry"], "npc_vendor")
        ref("item", max(0, r["item"]), w)
        ref("extended cost", r["ExtendedCost"], w)
        seen[(r["entry"], r["item"], r["ExtendedCost"])] += 1
        if bool(r["maxcount"]) != bool(r["incrtime"]):
            say("FAULT", "npc_vendor: maxcount and incrtime do not match", "%s item %d" % (w, r["item"]))
        if not flag.get(r["entry"], 0) & 128:
            say("FAULT", "npc_vendor: creature without the vendor flag", w)
    for k, n in seen.items():
        if n > 1:
            say("FAULT", "npc_vendor: the same item twice", k)
    for e, n in collections.Counter(r["entry"] for r in R["npc_vendor"]).items():
        if n > 150:
            say("FAULT", "npc_vendor: more than 150 items", e)
    for r in R["gossip_menu"]:
        ref("npc text", r["TextID"], "menu %d" % r["MenuID"])
    for r in R["npc_text"]:
        for k in range(8):
            ref("broadcast text", r.get("BroadcastTextID%d" % k), "npc_text %d" % r["ID"])
    options = set()
    for r in R["gossip_menu_option"]:
        w = "menu %d option %d" % (r["MenuID"], r["OptionID"])
        options.add((r["MenuID"], r["OptionID"]))
        ref("broadcast text", r["OptionBroadcastTextID"], w)
        ref("broadcast text", r["BoxBroadcastTextID"], w)
        ref("poi", r["ActionPoiID"], w)
        ref("gossip menu", r["ActionMenuID"], w)
        if r["OptionIcon"] > 20 or r["OptionType"] > 20:
            say("FAULT", "gossip_menu_option: icon or type", w)
        if not r["OptionType"] or not r["OptionNpcFlag"]:
            say("NOTE", "gossip option of type 0 or flag 0 is never shown", w)
    texts = collections.defaultdict(set)
    for r in R["creature_text"]:
        w = "text %d/%d/%d" % (r["CreatureID"], r["GroupID"], r["ID"])
        texts[r["CreatureID"]].add(r["GroupID"])
        ref("creature", r["CreatureID"], "creature_text")
        ref("sound", r["Sound"], w)
        ref("emote", r["Emote"], w)
        ref("broadcast text", r["BroadcastTextId"], w)
        if r["Language"] not in (0, 1, 2, 3, 6, 7, 8, 9, 10, 11, 12, 13, 14, 33, 35, 36, 37, 38) or r["TextRange"] > 4 \
                or r["Type"] not in (12, 13, 14, 15, 16, 41, 42, 0, 1, 6, 10):
            say("FAULT", "creature_text: type, language or range", "%s: %s %s %s" % (w, r["Type"], r["Language"], r["TextRange"]))
    click = {r["npc_entry"] for r in R["npc_spellclick_spells"]}
    for r in R["npc_spellclick_spells"]:
        ref("creature", r["npc_entry"], "npc_spellclick_spells")
        ref("spell", r["spell_id"], "npc_spellclick_spells %d" % r["npc_entry"])
    for e, r in ct.items():
        if r["npcflag"] & 0x1000000 and e not in click:
            say("FAULT", "spell click flag without a row", "creature %d" % e)

    # scripts
    sai = R["smart_scripts"]
    lists = {r["entryorguid"] for r in sai if r["source_type"] == 9}
    group = {(r["entryorguid"], r["source_type"], r["id"]): r for r in sai}
    linked = {(r["entryorguid"], r["source_type"], r["link"]) for r in sai if r["link"]}
    ai = {(0, e) for e, r in ct.items() if r["AIName"] == "SmartAI"} | {(1, e) for e, r in gt.items() if r["AIName"] == "SmartGameObjectAI"}
    ai |= {(k, r["entry"]) for t, k in (("creature_template", 0), ("gameobject_template", 1)) for r in R[t]
           if str(r.get("AIName", "")).startswith("Smart")}
    has = {(r["source_type"], r["entryorguid"]) for r in sai}
    by = {(k, r["guid"]): r["id"] for t, k in (("creature", 0), ("gameobject", 1)) for r in R[t]}
    has |= {(k, by[(k, -e)]) for k, e in has if (k, -e) in by}                         # rows of a single spawn
    for k, e in sorted(ai - has):
        say("FAULT", "AIName without smart_scripts rows", "%s %d" % (("creature", "object")[k], e))
    for k, e in sorted(x for x in has - ai if x[0] < 2):
        if e < 0:
            ref("spawn" if k == 0 else "object spawn", -e, "smart_scripts")
        else:
            say("NOTE", "smart_scripts rows on a template that does not name them (AIName)", "%s %d" % (("creature", "object")[k], e))
    speak = collections.defaultdict(list)
    sspell = {11: 1, 28: 1, 75: 1, 85: 1, 86: 1, 134: 1}
    for r in sai:
        w = "%d/%d/%d %s" % (r["entryorguid"], r["source_type"], r["id"], (r["comment"] or "")[:90])
        ev, ac, tg = r["event_type"], r["action_type"], r["target_type"]
        e, a, t = ([r["%s%d" % (n, k)] for k in range(1, m)] for n, m in (("event_param", 7), ("action_param", 7), ("target_param", 5)))
        if r["link"] and (r["entryorguid"], r["source_type"], r["link"]) not in group:
            say("FAULT", "SmartAI: link to a row that does not exist", w)
        if r["link"] == r["id"] and r["link"]:
            say("FAULT", "SmartAI: link to itself", w)
        if ev == 61 and (r["entryorguid"], r["source_type"], r["id"]) not in linked:
            say("NOTE", "SmartAI: a linked row that nothing links to", w)
        if ac in sspell:
            ref("spell", a[0], w)
        if ev in (8, 31, 23, 24):
            ref("spell", e[0], w)
        if ev in (19, 20):
            ref("quest", e[0], w)
        if ac in (7, 15, 26, 6):
            ref("quest", a[0], w)
        if ac in (12, 33, 36):
            ref("creature", a[0], w)
        if ac == 12 and a[1] not in range(1, 9):
            say("FAULT", "SmartAI: summon type", w)
        if ac == 50:
            ref("object", a[0], w)
        if ac == 56:
            ref("item", a[0], w)
        if ac in (5, 17):
            ref("emote", a[0], w)
        if ac == 4:
            ref("sound", a[0], w)
        if ac == 2:
            ref("faction template", a[0], w)
        if ac in (3, 43):
            ref("creature", a[0], w)
            ref("display", a[1], w)
        if ac == 53:
            ref("escort path", a[1], w)
        if ac == 72 and tg != 7:
            say("NOTE", "SmartAI: closes the gossip of a target that is not the player", w)
        for x in (a[:1] if ac == 80 else a if ac == 87 else range(a[0], a[1] + 1) if ac == 88 else ()):
            if x and x not in lists:
                need["action list"][x].append(w)
        if tg in (9, 11, 19):
            ref("creature", t[0], w + " target")
        if tg in (13, 14, 15, 20):
            ref("object", t[0 if tg != 14 else 1], w + " target")
        if ac == 1:
            who = t[0] if tg in (9, 11, 19) else r["entryorguid"] if r["source_type"] == 0 and r["entryorguid"] > 0 else 0
            if r["source_type"] == 9 and tg == 1:
                who = r["entryorguid"] // 100
            if ev == 52:
                who = who if tg in (9, 11, 19) else e[1]
            if who:
                speak[(who, a[0])].append(w)
    live_text = collections.defaultdict(set)
    for c, g in L.rows("creature_text", ("CreatureID", "GroupID"), "CreatureID", {k[0] for k in speak} - set(texts)):
        live_text[c].add(g)
    for (c, g), w in sorted(speak.items()):
        if g not in (texts.get(c) or live_text.get(c) or ()):
            say("FAULT", "SmartAI: Talk of a text group that does not exist", "creature %d group %d: %s" % (c, g, w[0]))
    r = subprocess.run([sys.executable, "-B", "-X", "utf8", P + "/smartai_bools.py"] + [SS.SQL + "/" + z for z in zones],
                       stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, text=True, encoding="utf-8")
    for x in r.stdout.strip().split("\n")[:-1]:
        say("FAULT", "SmartAI: yes/no parameter", x.split("sql: ")[-1])
    for i, rows in ((k, [r["pointid"] for r in R["waypoints"] if r["entry"] == k]) for k in ids("waypoints", "entry")):
        if sorted(rows) != list(range(1, len(rows) + 1)):
            say("FAULT", "waypoints: point numbers have a gap", i)

    # conditions
    for r in R["conditions"]:
        s, w = r["SourceTypeOrReferenceId"], "condition %d/%d/%d" % (r["SourceTypeOrReferenceId"], r["SourceGroup"], r["SourceEntry"])
        c, v = r["ConditionTypeOrReference"], r["ConditionValue1"]
        kind = {1: "spell", 2: "item", 8: "quest", 9: "quest", 14: "quest", 25: "spell", 28: "quest", 47: "quest", 48: "quest",
                5: "faction", 7: "skill", 4: "area", 23: "area", 22: "map"}.get(c)
        ref(kind or "", v if kind else 0, w)
        if s == 15 and (r["SourceGroup"], r["SourceEntry"]) not in options:
            if not [1 for o in L.rows("gossip_menu_option", ("OptionID",), "MenuID", [r["SourceGroup"]]) if o[0] == r["SourceEntry"]]:
                say("FAULT", "condition on a gossip option that does not exist", w)
        if s in (19, 20):
            ref("quest", r["SourceEntry"], w)
        if s in (1, 4, 10, 5):
            t = {1: "creature", 4: "gameobject", 10: "reference", 5: "item"}[s] + "_loot_template"
            if not [1 for x in R[t] if x["Entry"] == r["SourceGroup"] and x["Item"] == r["SourceEntry"]]:
                say("FAULT", "condition on a loot row that does not exist", w)
        if s == 22:
            k = (r["SourceEntry"], r["SourceId"], r["SourceGroup"] - 1)
            if k not in group:
                say("FAULT", "condition on a script row that does not exist", w)

    # pools, paths, spells
    size = {r["entry"]: r["max_limit"] for r in R["pool_template"]}
    member = collections.Counter()
    pchance = collections.defaultdict(float)
    spawn_go = {r["guid"]: r["id"] for r in R["gameobject"]}
    for r in R["pool_gameobject"]:
        ref("object spawn", r["guid"], "pool %d" % r["pool_entry"])
        ref("pool", r["pool_entry"], "pool_gameobject")
        member[r["pool_entry"]] += 1
        pchance[r["pool_entry"]] += r["chance"]
        t = gt.get(spawn_go.get(r["guid"]), {}).get("type")
        if t not in (None, 3, 10, 25):
            say("FAULT", "pool member that is not a chest, goober or fishing hole", r["guid"])
    for r in R["pool_creature"]:
        ref("spawn", r["guid"], "pool %d" % r["pool_entry"])
        ref("pool", r["pool_entry"], "pool_creature")
        member[r["pool_entry"]] += 1
    for i, n in size.items():
        if not n or not member[i]:
            say("FAULT", "pool empty or with limit 0", i)
        if pchance[i] > 100:
            say("FAULT", "pool chances above 100", i)
    names = {}
    for r in R["spell_script_names"]:
        ref("spell", abs(r["spell_id"]), "spell_script_names")
        names.setdefault(r["ScriptName"], r["spell_id"])
    if names:
        src = subprocess.run(["git", "-C", REPO, "grep", "-h", "-o", "-w"] + [x for n in names for x in ("-e", n)] +
                             ["--", "src/server/scripts", "modules"], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, text=True).stdout
        for n in names:
            if n not in src:
                say("FAULT", "spell script not in the source", n)
    for r in R["spell_target_position"]:
        ref("spell", r["ID"], "spell_target_position")
        ref("map", r["MapID"], "spell_target_position %d" % r["ID"])

    # ---- references: staged, live or client table -------------------------------------------------------------------
    for kind, want in need.items():
        if not kind:
            continue
        miss = set(want) - exist.get(kind, set())
        if kind in ours:
            t, c = ours[kind]
            miss -= {r[c] for r in R[t] if "_partial" not in r}
            miss -= L.have(t, c, miss)
        elif kind == "spell":
            miss -= ids("spell_dbc", "ID")
            miss -= L.have("spell_dbc", "ID", miss)
        elif kind == "equipment":
            miss -= {e for e, i in L.rows("creature_equip_template", ("CreatureID", "ID"), "CreatureID", miss) if i == 1}
        elif kind == "action list":
            miss -= {x for x, s in L.rows("smart_scripts", ("entryorguid", "source_type"), "entryorguid", miss) if s == 9}
        late = {"display": set(J["creature_displays"]), "godisplay": set(J["go_displays"]), "model info": set(miss),
                "map": {MAP}, "area": set(miss)}.get(kind, set())
        for i in sorted(miss):
            w = want[i]
            say("PENDING" if i in late else "NOTE" if kind == "gossip text" else "FAULT", "%s does not exist%s" % (
                kind, ": " + AREAS_PENDING if kind in ("map", "area") and i in late else ""),
                "%d (%d x, %s)" % (i, len(w), w[0]))

    lines = ["%d staged rows in %d tables, %d kinds of references checked (%d ids)" % (
        sum(map(len, R.values())), len(R), len([k for k in need if k]), sum(len(v) for k, v in need.items() if k))]
    for k, rules in OUT.items():
        lines.append("\n%s: %d in %d rules" % (k, sum(map(len, rules.values())), len(rules)))
        for rule, xs in rules.items():
            lines.append("  %s: %d" % (rule, len(xs)))
            lines += ["      " + x for x in xs]
    open(SS.SIM + "/load_check.txt", "w", encoding="utf-8", newline="\n").write("\n".join(lines) + "\n")
    for x in lines:
        if not x.startswith("      "):
            print(x)
    print("wrote %s/load_check.txt" % SS.SIM)
    return bool(OUT["FAULT"])


if __name__ == "__main__":
    sys.exit(main())
