#!/usr/bin/env python3
"""Broken Isles, step 1: the Legion sources as ONE local SQLite file in the table layout of Pandaria's 5.4.8 dump.

    .venv/Scripts/python.exe -B -X utf8 build_legion548.py [--out K:/tmp/legion_step1/db/legion548.sqlite]

The Pandaria import tools (pandaria_sources, import_common, gen_pandaria_import) read that layout; legion_sources.py
points them at this file. So every rule paid for in Pandaria works here, and the conversion is in one place.

What goes in, and from where:
  * base: HavenCore bfa_world (db/bfa.sqlite): spawns of map 1220, templates, loot, vendors, quests;
  * picks: spawns of an entry a story quest needs (giver, ender, goal) and bfa_world does not spawn on 1220, from
    LegionCore-Reforged, else ArgusCore; quest relations those two have and bfa_world lacks for such quests;
  * quest map points: Reforged (its POIs carry the 7.3.5 WorldMapArea ids, bfa_world's the 8.x UiMap ids);
  * scripts, creature texts, gossip and conditions: Reforged's first, bfa_world's for the rest (legion_merge.py says why);
  * NPC texts: broadcast_text of the BfA hotfix dump, gaps from ArgusCore's;
  * items: the 7.3.5 client tables (ItemSparse, Item, ItemEffect).
Only story quests (step 0's list, out/p0_quests.json) are in quest_template: no world quests, area goals, trackers.

Spawn guids: the sources use numbers up to 3,530,000,000,003,055; 3.3.5 ends at 16,777,215. Here a guid is the rank of
the spawn among all spawns of map 1220 of its source, sorted by the source's guid: 1.. for bfa_world, 30,001.. for
Reforged, 80,001.. for ArgusCore. The dumps are fixed files, so the numbers never change. `guid_map` keeps the pairs.
"""
import csv
import json
import os
import re
import sqlite3
import sys
import time
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import legion_common as LC  # noqa: E402
import legion_merge  # noqa: E402
import legion_phases  # noqa: E402
import legion_zones as LZ  # noqa: E402

I = LC.I
SHAPE = LC.STAGE + "/out/shape548.json"
OUT = LC.STAGE + "/db/legion548.sqlite"
REPORT = LC.STAGE + "/out/build548.txt"
BASE = {"bfa": 0, "reforged": 30000, "argus": 80000}
PHASE_ALWAYS = {0, 169}          # 169 is Blizzard's "always seen" phase
LISTFILE = os.path.join(os.environ.get("LOCALAPPDATA", ""), "wxl-downport", "community-listfile.csv")
# 7.x / 8.x type ids of condition 51 (OBJECT_ENTRY_GUID) and 52 (TYPE_MASK) -> 3.3.5
TYPEID = {0: 0, 1: 1, 2: 2, 5: 3, 6: 4, 7: 4, 8: 5, 9: 6, 10: 7}
OBJ_OPTIONAL = 0x4
# maps a teleport may lead to: up to Pandaria (ours or stock), the Broken Isles, the 13 five-mans and the 5 raids of the plan
PORTED_MAPS = {1220, 1456, 1493, 1466, 1501, 1544, 1458, 1477, 1492, 1571, 1516, 1651, 1677, 1753, 1520, 1648, 1530, 1676, 1712}
# rows of the sources that name the wrong thing, zones/source_<zone>.py: [(statement, why)], {entry: why}
SOURCE_SLIPS, NO_CLICK = [], {}
for _z, _p in LZ.files("source", "py"):
    _m = LZ.module("source", _z)
    SOURCE_SLIPS += _m.get("SOURCE_SLIPS", ())
    NO_CLICK.update(_m.get("NO_CLICK", {}))
LEGION_ENTRY = 86000             # creature entries from here on are Legion's
# only the races of Legion: BfA's masks have further bits of both sides set, which made every one-sided quest open to all.
# With these the side of every quest of the five zones is the one ArgusCore has (checked 2026-12-23).
A_RACES = sum(1 << (r - 1) for r in (1, 3, 4, 7, 11, 22, 25))
H_RACES = sum(1 << (r - 1) for r in (2, 5, 6, 8, 9, 10, 26))
out_lines = []


T0 = time.time()


def say(*a):
    s = " ".join(str(x) for x in a)
    out_lines.append(s)
    print("%5.1f" % (time.time() - T0), s, flush=True)


def race_side(v):
    """A Legion or BfA race mask -> 0 (everybody) or Pandaria's whole-faction masks, which race_mask() turns into ours."""
    m = int(v or 0) & 0xFFFFFFFFFFFFFFFF
    if m in (0, 0xFFFFFFFFFFFFFFFF, 0xFFFFFFFF):
        return 0
    a, h = m & A_RACES, m & H_RACES
    if bool(a) == bool(h):
        return 0
    return LC.ALLIANCE_RACES if a else LC.HORDE_RACES


def ascii_text(s):
    return s if s and s.isascii() and s != "0" else ""


def english(mine, reforged, argus):
    """A name or caption: what the two other databases agree on; where bfa_world has none or a foreign one, theirs."""
    if argus and argus == reforged:
        return argus
    if mine and mine != "0" and mine.isascii():
        return mine
    return ascii_text(argus) or ascii_text(reforged) or mine or ""


def floor_fixes(T, say):
    """zones/floor_<zone>.json: what p1_floor_check.py found against the terrain, decided by hand. A spawn is named by its
    entry and place, never by its number; one that is not found is an error."""
    zones = LZ.jsons("floor")
    n = Counter()
    for zone in sorted(zones):
        for e, v in zones[zone]["inhabit"].items():
            c = T.con.execute("UPDATE creature_template SET InhabitType = ? WHERE entry = ?", (v[0], int(e)))
            assert c.rowcount == 1, ("floor_fixes: no template", e)
            n["movement kinds"] += 1
        for f in zones[zone]["spawns"]:
            near = "id = ? AND abs(position_x - ?) < 1 AND abs(position_y - ?) < 1"
            at = (f["entry"], f["x"], f["y"])
            if f.get("drop"):
                c = T.con.execute("DELETE FROM %s WHERE %s" % (f["table"], near), at)
            else:
                c = T.con.execute("UPDATE %s SET position_z = ? WHERE %s" % (f["table"], near), (f["z"],) + at)
            assert c.rowcount == 1, ("floor_fixes: %d spawns" % c.rowcount, f)
            n["spawns left out" if f.get("drop") else "spawns set on the floor"] += 1
    say("floor fixes:", dict(n))


class Target:
    def __init__(self, path, shape):
        if os.path.exists(path):
            os.remove(path)
        self.con = sqlite3.connect(path)
        self.con.execute("PRAGMA journal_mode=OFF")
        self.con.execute("PRAGMA synchronous=OFF")
        self.shape = shape
        for t, cols in shape.items():
            self.con.execute('CREATE TABLE "%s" (%s)' % (t, ", ".join('"%s"' % c[0] for c in cols)))
        self.defaults = {t: {c: self._default(d, f) for c, d, f, _k in cols} for t, cols in shape.items()}

    @staticmethod
    def _default(kind, f):
        if "char" in kind or "text" in kind or kind in ("set", "enum"):
            return f or ""
        try:
            return float(f or 0) if kind in ("float", "double", "decimal") else int(float(f or 0))
        except ValueError:
            return 0

    def put(self, table, rows):
        """Rows as dicts; a column the shape has and the row lacks takes the 5.4.8 default, an unknown one is an error."""
        rows = list(rows)
        if not rows:
            return 0
        base, cols = self.defaults[table], [c[0] for c in self.shape[table]]
        bad = {k for r in rows for k in r} - set(cols)
        if bad:
            raise SystemExit("%s: columns not in the 5.4.8 layout: %s" % (table, sorted(bad)))
        self.con.executemany('INSERT INTO "%s" VALUES (%s)' % (table, ",".join("?" * len(cols))),
                             [[r.get(c, base[c]) for c in cols] for r in rows])
        return len(rows)

    def index(self, table, *cols):
        self.con.execute('CREATE INDEX "ix_%s_%s" ON "%s" (%s)' % (table, "_".join(cols), table, ",".join(
            '"%s"' % c for c in cols)))


def main():
    out = sys.argv[sys.argv.index("--out") + 1] if "--out" in sys.argv else OUT
    with open(SHAPE, encoding="utf-8") as fh:
        shape = json.load(fh)
    T = Target(out, shape)
    bfa, ref, arg = LC.Db("bfa"), LC.Db("reforged"), LC.Db("argus")
    src = {"bfa": bfa, "reforged": ref, "argus": arg}
    hot = {}
    for name in ("argus_hotfixes", "bfa_hotfixes"):          # the BfA text wins
        h = LC.Db(name)
        snd = "SoundKitID1" if name.startswith("argus") else "SoundEntriesID1"
        for r in h.q("SELECT *, %s snd FROM broadcast_text" % snd):
            hot[I(r["ID"])] = r
    say("broadcast texts:", len(hot))

    # ---- quests: step 0's story list ----------------------------------------------------------------------------
    with open(LC.OUT + "/p0_quests.json", encoding="utf-8") as fh:
        story = {q["id"]: q for q in json.load(fh) if q["verdict"] != "area goal"}
    say("story quests:", len(story))

    # ---- guid map -------------------------------------------------------------------------------------------------
    T.con.execute("CREATE TABLE guid_map (kind TEXT, src TEXT, old INTEGER, new INTEGER)")
    gm = {"creature": {}, "gameobject": {}}
    for name, db in src.items():
        for kind in gm:
            olds = [r[0] for r in db.q("SELECT guid FROM %s WHERE map = ? ORDER BY guid" % kind, (LC.MAP,))]
            limit = 50000
            assert len(olds) < limit, (name, kind, len(olds))
            gm[kind][name] = {g: BASE[name] + n for n, g in enumerate(olds, 1)}
            T.con.executemany("INSERT INTO guid_map VALUES (?, ?, ?, ?)",
                              [(kind, name, o, n) for o, n in gm[kind][name].items()])
    cg, gg = gm["creature"]["bfa"], gm["gameobject"]["bfa"]

    # ---- quest rows -----------------------------------------------------------------------------------------------
    ids = sorted(story)
    qrow = {r["ID"]: r for r in bfa.in_("SELECT * FROM quest_template WHERE ID IN (%s)", ids)}
    qcols = [x[1] for x in bfa.con.execute("PRAGMA table_info(quest_template)")]
    qalt = {r["ID"]: r for db in (ref, arg) for r in db.in_("SELECT * FROM quest_template WHERE ID IN (%s)", ids)}
    addon = {r["ID"]: r for r in bfa.in_("SELECT * FROM quest_template_addon WHERE ID IN (%s)", ids)}
    addalt = {r["ID"]: r for db in (arg, ref) for r in db.in_("SELECT * FROM quest_template_addon WHERE ID IN (%s)", ids)}
    side = {}
    for name in ("quest_offer_reward", "quest_request_items", "quest_details"):
        side[name] = {}
        for db in (ref, arg, bfa):
            for r in db.in_("SELECT * FROM %s WHERE ID IN (%%s)" % name, ids):
                side[name][r["ID"]] = r
    objs = defaultdict(list)
    for db in (bfa, ref, arg):
        got = defaultdict(list)
        for r in db.in_("SELECT * FROM quest_objectives WHERE QuestID IN (%s)", ids):
            got[r["QuestID"]].append(dict(r))
        for k, rows in got.items():
            if k not in objs:
                objs[k] = rows
    said = {}                               # goal texts: bfa_world has them only in ten other languages
    for db in (ref, arg):
        said.update({I(r["ID"]): r["Description"].strip() for r in db.in_(
            "SELECT ID, Description FROM quest_objectives WHERE QuestID IN (%s)", ids) if (r["Description"] or "").strip()})
    qrows, orows, obj_index, dropped, kinds = [], [], {}, [], Counter()
    choice = {int(k): v["goals"] for k, v in LZ.join("goals").items()}      # quests with more goals than 3.3.5 can hold
    for k in ids:
        q = qrow.get(k) or qalt.get(k)
        if q is None:
            say("quest", k, "in no source")
            continue
        q = dict(q)
        if k not in qrow:                   # only in Reforged or ArgusCore: the columns those lack are 0
            gone = [c for c in qcols if c not in q]
            q.update({c: 0 for c in gone})
            say("quest", k, q["LogTitle"], "is not in bfa_world; columns set to 0:", gone)
        alt = dict(qalt.get(k) or {})
        a = addon.get(k) or addalt.get(k)
        a = dict(a) if a is not None else {}
        for col in ("LogTitle", "LogDescription", "QuestDescription", "AreaDescription", "QuestCompletionLog"):
            if not (q.get(col) or "").strip() and (alt.get(col) or "").strip():
                q[col] = alt[col]
        off, req, det = (side[n].get(k) for n in ("quest_offer_reward", "quest_request_items", "quest_details"))
        r = {"Id": k, "Method": I(q["QuestType"]), "Level": I(q["QuestLevel"]), "MinLevel": I(q["MinLevel"]),
             "MaxLevel": I(a.get("MaxLevel")), "ZoneOrSort": I(q["QuestSortID"]), "Type": I(q["QuestInfoID"]),
             "SuggestedPlayers": I(q["SuggestedGroupNum"]), "LimitTime": I(q.get("TimeAllowed")),
             "RequiredClasses": I(a.get("AllowableClasses")), "RequiredRaces": race_side(q["AllowableRaces"]),
             "RequiredSkillId": I(a.get("RequiredSkillID")), "RequiredSkillPoints": I(a.get("RequiredSkillPoints")),
             "RequiredMinRepFaction": I(a.get("RequiredMinRepFaction")),
             "RequiredMaxRepFaction": I(a.get("RequiredMaxRepFaction")),
             "RequiredMinRepValue": I(a.get("RequiredMinRepValue")), "RequiredMaxRepValue": I(a.get("RequiredMaxRepValue")),
             "PrevQuestId": I(a.get("PrevQuestID")), "NextQuestId": I(a.get("NextQuestID")),
             "ExclusiveGroup": I(a.get("ExclusiveGroup")), "NextQuestIdChain": I(q["RewardNextQuest"]),
             "RewardXPId": I(q["RewardXPDifficulty"]), "RewardOrRequiredMoney": I(q["RewardMoney"]),
             "RewardSpell": I(q.get("RewardDisplaySpell1")), "RewardSpellCast": I(q["RewardSpell"]),
             "RewardMailTemplateId": I(a.get("RewardMailTemplateID")), "RewardMailDelay": I(a.get("RewardMailDelay")),
             "SourceItemId": I(q["StartItem"]), "SourceSpellId": I(a.get("SourceSpellID")),
             "Flags": I(q["Flags"]), "SpecialFlags": I(a.get("SpecialFlags")), "RewardTitleId": I(q["RewardTitle"]),
             "RewardPackageItemId": I(q["QuestPackageID"]), "PointMapId": I(q["POIContinent"]), "PointX": q["POIx"],
             "PointY": q["POIy"], "PointOption": I(q["POIPriority"]), "Title": q["LogTitle"] or "",
             "Objectives": q["LogDescription"] or "", "Details": q["QuestDescription"] or "",
             "EndText": q["AreaDescription"] or "", "CompletedText": q["QuestCompletionLog"] or "",
             "OfferRewardText": (off["RewardText"] if off else "") or "",
             "RequestItemsText": (req["CompletionText"] if req else "") or ""}
        for n in range(1, 5):
            r["RewardItemId%d" % n], r["RewardItemCount%d" % n] = I(q["RewardItem%d" % n]), I(q["RewardAmount%d" % n])
            r["RequiredSourceItemId%d" % n] = I(q["ItemDrop%d" % n])
            r["RequiredSourceItemCount%d" % n] = I(q["ItemDropQuantity%d" % n])
            r["RewardCurrencyId%d" % n], r["RewardCurrencyCount%d" % n] = (I(q["RewardCurrencyID%d" % n]),
                                                                            I(q["RewardCurrencyQty%d" % n]))
            if off:
                r["OfferRewardEmote%d" % n], r["OfferRewardEmoteDelay%d" % n] = I(off["Emote%d" % n]), I(off["EmoteDelay%d" % n])
            if det:
                r["DetailsEmote%d" % n], r["DetailsEmoteDelay%d" % n] = I(det["Emote%d" % n]), I(det["EmoteDelay%d" % n])
        if req:
            r["EmoteOnComplete"], r["EmoteOnIncomplete"] = I(req["EmoteOnComplete"]), I(req["EmoteOnIncomplete"])
        for n in range(1, 7):
            r["RewardChoiceItemId%d" % n] = I(q["RewardChoiceItemID%d" % n])
            r["RewardChoiceItemCount%d" % n] = I(q["RewardChoiceItemQuantity%d" % n])
        for n in range(1, 6):
            r["RewardFactionId%d" % n], r["RewardFactionValueId%d" % n] = (I(q["RewardFactionID%d" % n]),
                                                                            I(q["RewardFactionValue%d" % n]))
            r["RewardFactionValueIdOverride%d" % n] = I(q["RewardFactionOverride%d" % n])
        qrows.append(r)
        n = 0
        goals = sorted(objs.get(k, []), key=lambda x: (I(x.get("Order", x["StorageIndex"])), I(x["ID"])))
        amount = {str(m): str(I(o["Amount"])) for m, o in enumerate(goals, 1)}
        for col in ("Objectives", "Details", "EndText", "CompletedText", "OfferRewardText", "RequestItemsText"):
            r[col] = re.sub(r"\$(\d+)oa", lambda m: amount.get(m.group(1), ""), r[col])   # $2oa = amount of the second goal
        if k in choice:
            by = {I(o["ID"]): o for o in goals}
            assert set(choice[k]) <= set(by), (k, sorted(by))
            dropped.extend("quest %d %s: goal %s %d left out (zones/goals)" % (
                k, q["LogTitle"], LC.OBJ.get(I(o["Type"])), I(o["ObjectID"])) for o in goals if I(o["ID"]) not in choice[k])
            goals = [dict(by[i], Flags=I(by[i]["Flags"]) & ~OBJ_OPTIONAL) for i in choice[k]]
        for o in goals:
            t = I(o["Type"])
            kinds[(t, LC.OBJ.get(t, "?"))] += 1
            if I(o["Flags"]) & OBJ_OPTIONAL:
                dropped.append("quest %d %s: optional goal %s %d x%d left out" % (
                    k, q["LogTitle"], LC.OBJ.get(t), I(o["ObjectID"]), I(o["Amount"])))
                continue
            obj_index[(k, I(o["ID"]))] = n
            orows.append({"questId": k, "id": I(o["ID"]), "index": n, "type": t, "objectId": I(o["ObjectID"]),
                          "amount": I(o["Amount"]), "flags": I(o["Flags"]),
                          "description": (o["Description"] or "").strip() or said.get(I(o["ID"]), "")})
            n += 1
    say("quests", T.put("quest_template", qrows), "without a title:", [r["Id"] for r in qrows if not r["Title"].strip()])
    say("goals", T.put("quest_objective", orows), "by type", {"%d %s" % k: v for k, v in sorted(kinds.items())},
        "optional ones left out", len(dropped))
    poi, pts, lost = [], [], Counter()
    seen_poi = set()
    for r in ref.in_("SELECT * FROM quest_poi WHERE QuestID IN (%s) ORDER BY QuestID, Idx1", ids):
        k, idx, oid = r["QuestID"], I(r["ObjectiveIndex"]), I(r["QuestObjectiveID"])
        if idx != -1:
            if (k, oid) not in obj_index:
                lost["goal %s" % ("32 (no goal)" if idx >= 32 else "not kept")] += 1
                continue
            idx = obj_index[(k, oid)]
        seen_poi.add((k, I(r["Idx1"])))
        poi.append({"questId": k, "id": I(r["Idx1"]), "objIndex": idx, "mapid": I(r["MapID"]),
                    "WorldMapAreaId": I(r["WorldMapAreaId"]), "FloorId": I(r["Floor"]), "unk3": I(r["Priority"]),
                    "unk4": I(r["Flags"])})
    for r in ref.in_("SELECT * FROM quest_poi_points WHERE QuestID IN (%s)", ids):
        if (r["QuestID"], I(r["Idx1"])) in seen_poi:
            pts.append({"questId": r["QuestID"], "id": I(r["Idx1"]), "idx": I(r["Idx2"]), "x": I(r["X"]), "y": I(r["Y"])})
    say("quest map points", T.put("quest_poi", poi), T.put("quest_poi_points", pts), "left out", dict(lost))

    # ---- spawns ---------------------------------------------------------------------------------------------------
    spawned = {k: {r[0] for r in bfa.q("SELECT DISTINCT id FROM %s WHERE map = ?" % k, (LC.MAP,))} for k in gm}
    rel = {}
    for t in ("creature_queststarter", "creature_questender", "gameobject_queststarter", "gameobject_questender"):
        kind = t.split("_")[0]
        rows = {(r["id"], r["quest"]) for r in bfa.in_("SELECT id, quest FROM %s WHERE quest IN (%%s)" % t, ids)}
        rel[t] = {"rows": rows, "good": {q for e, q in rows if e in spawned[kind]}, "kind": kind}
    need = {"creature": {}, "gameobject": {}}
    for end in ("starter", "ender"):
        good = rel["creature_quest" + end]["good"] | rel["gameobject_quest" + end]["good"]
        for kind in ("creature", "gameobject"):
            d = rel["%s_quest%s" % (kind, end)]
            for name, db in (("reforged", ref), ("argus", arg)):
                there = {r[0] for r in db.q("SELECT DISTINCT id FROM %s WHERE map = ?" % kind, (LC.MAP,))}
                for r in db.in_("SELECT id, quest FROM %s_quest%s WHERE quest IN (%%s)" % (kind, end), ids):
                    if r["quest"] in good or r["id"] not in there | spawned[kind]:
                        continue
                    if (r["id"], r["quest"]) not in d["rows"]:
                        d["rows"].add((r["id"], r["quest"]))
                        say("relation from %s: %s %d %s quest %d %s" % (name, kind, r["id"], "starts" if end == "starter"
                                                                         else "ends", r["quest"], story[r["quest"]]["title"]))
                    if r["id"] not in spawned[kind]:
                        need[kind].setdefault(r["id"], "quest %d %s" % (r["quest"], end))
    for t, d in rel.items():
        T.put(t, [{"id": e, "quest": q} for e, q in sorted(d["rows"])])
    for o in orows:
        kind = {0: "creature", 3: "creature", 2: "gameobject"}.get(o["type"])
        if kind and o["objectId"] not in spawned[kind]:
            need[kind].setdefault(o["objectId"], "goal of quest %d" % o["questId"])

    # who drops a goal item: when none of the owners stands on the isles, take the ones another source spawns
    items = {o["objectId"]: o["questId"] for o in orows if o["type"] == 1}
    owner = defaultdict(set)
    for name, db in src.items():
        for r in db.in_("SELECT DISTINCT Entry, Item FROM creature_loot_template WHERE Item IN (%s)", sorted(items)):
            owner[r["Item"]].add(("creature", r["Entry"]))
        lid = defaultdict(set)
        for r in db.in_("SELECT DISTINCT Entry, Item FROM gameobject_loot_template WHERE Item IN (%s)", sorted(items)):
            lid[r["Entry"]].add(r["Item"])
        for r in bfa.in_("SELECT entry, Data1 FROM gameobject_template WHERE type = 3 AND Data1 IN (%s)", sorted(lid)):
            for i in lid[r["Data1"]]:
                owner[i].add(("gameobject", r["entry"]))
    for i, who in sorted(owner.items()):
        if not any(e in spawned[kind] or e in need[kind] for kind, e in who):
            for kind, e in who:
                need[kind].setdefault(e, "item %d, goal of quest %d" % (i, items[i]))

    def spawn_rows(name, kind, only=None):
        db, rows = src[name], []
        for r in db.q("SELECT * FROM %s WHERE map = ? ORDER BY guid" % kind, (LC.MAP,)):
            if only is not None and r["id"] not in only:
                continue
            r = dict(r)
            ph = {I(x) for x in str(r["PhaseId"] or "0").split()}
            mask = 1 if ph <= PHASE_ALWAYS and not I(r.get("PhaseGroup")) else 2
            row = {"guid": gm[kind][name][r["guid"]], "id": r["id"], "map": LC.MAP, "zoneId": I(r["zoneId"]),
                   "areaId": I(r["areaId"]), "spawnMask": 1, "phaseMask": mask, "orientation": r["orientation"],
                   "spawntimesecs": I(r["spawntimesecs"])}
            for c in ("position_x", "position_y", "position_z"):
                row[c] = r[c]
            if kind == "creature":
                row.update(modelid=I(r.get("modelid")), equipment_id=I(r["equipment_id"]),
                           wander_distance=r.get("spawndist", r.get("wander_distance")) or 0,
                           movement_type=I(r["MovementType"]), npcflag=I(r["npcflag"]), unit_flags=I(r["unit_flags"]),
                           ScriptName=r.get("ScriptName") or "")
            else:
                row.update({c: r[c] for c in ("rotation0", "rotation1", "rotation2", "rotation3")},
                           animprogress=I(r["animprogress"]), state=I(r["state"]), phaseId=max(ph),
                           ScriptName=r.get("ScriptName") or "")
            rows.append(row)
        return rows
    allrows = {}
    for kind in gm:
        rows = spawn_rows("bfa", kind)
        n0, left = len(rows), dict(need[kind])
        for name in ("reforged", "argus"):
            part = spawn_rows(name, kind, set(left))
            free = {r["id"] for r in part if r["phaseMask"] == 1}
            part = [r for r in part if r["phaseMask"] == 1 or r["id"] not in free]
            for e, n in sorted(Counter(r["id"] for r in part).items()):
                say("spawns from %s: %s %d x%d for %s%s" % (name, kind, e, n, left[e], "" if e in free else
                                                            " (ONLY IN A PHASE)"))
                del left[e]
            rows += part
        n = legion_merge.stand_always(rows)
        say(kind, "spawns that exist in a phase only, now always there:", n[0], "second copies left out:", n[1])
        legion_phases.place(kind, rows, spawn_rows("reforged", kind), gm[kind]["reforged"], ref, bfa, set(story), T, say)
        allrows[kind] = rows
        say(kind, "spawns", len(rows), "of them picks", len(rows) - n0, "still without a spawn:",
            sorted("%d (%s)" % (e, w) for e, w in left.items() if story.get(I(w.split()[-1])) or "goal" not in w)[:400])

    legion_merge.more_nodes(ref, allrows["gameobject"], gm["gameobject"]["reforged"], say)
    M = legion_merge.Merge(T, shape, src, hot, gm, allrows, say)
    M.movement(allrows["creature"])
    for kind, rows in allrows.items():
        T.put(kind, rows)

    # ---- creature templates and what hangs on them ----------------------------------------------------------------
    scale, best = {}, {}
    for r in bfa.q("SELECT * FROM creature_template_scaling ORDER BY DifficultyID DESC"):
        scale[r["Entry"]] = (I(r["LevelScalingMin"]), I(r["LevelScalingMax"]))
    models = defaultdict(list)
    for r in bfa.q("SELECT * FROM creature_template_model ORDER BY CreatureID, Idx"):
        if I(r["CreatureDisplayID"]):
            models[r["CreatureID"]].append((I(r["CreatureDisplayID"]), r["DisplayScale"] or 1, r["Probability"] or 0))
    T.con.execute("CREATE TABLE model_weight (entry INTEGER, display INTEGER, scale REAL, probability REAL)")
    qitem = defaultdict(list)
    for r in bfa.q("SELECT * FROM creature_questitem ORDER BY CreatureEntry, Idx"):
        qitem[r["CreatureEntry"]].append(I(r["ItemId"]))
    cols = {c[0] for c in shape["creature_template"]}
    rows, weights, have, renamed = [], [], set(), Counter()
    names = {n: {r[0]: (r[1], r[2]) for r in db.q(s)} for n, db, s in (
        ("reforged", ref, "SELECT Entry, Name1, Title FROM creature_template_wdb"),
        ("argus", arg, "SELECT entry, name, subname FROM creature_template"))}
    for r in bfa.q("SELECT * FROM creature_template"):
        r = dict(r)
        e = r["entry"]
        have.add(e)
        t = {c: r[c] for c in r if c in cols and r[c] is not None}
        for k, c in enumerate(("name", "subname")):
            s = english(r[c], *(names[n].get(e, ("", ""))[k] for n in ("reforged", "argus")))
            if s != (r[c] or ""):
                t[c] = s
                renamed[c] += 1
        lo, hi = scale.get(e, (0, 0))
        if lo and I(r["maxlevel"]) < 80 or lo and hi:
            t["minlevel"], t["maxlevel"] = lo, max(lo, min(hi, 110))
        if e >= LEGION_ENTRY and I(t["minlevel"]) < 80 and I(r["type"]) != 8:
            t["minlevel"], t["maxlevel"] = 98, 110      # "1-100" or a bare 1 scales with the player: a creature of the zone
        ms = sorted(models.get(e, []), key=lambda m: -m[2])[:4] if len(models.get(e, [])) > 4 else models.get(e, [])
        for n, (d, sc, p) in enumerate(ms, 1):
            t["modelid%d" % n] = d
            weights.append((e, d, sc, p))
        for n, it in enumerate(qitem.get(e, [])[:6], 1):
            t["questItem%d" % n] = it
        t.update(exp=2, Health_mod=r["HealthModifier"], Mana_mod=r["ManaModifier"], Armor_mod=r["ArmorModifier"],
                 dmg_multiplier=r["DamageModifier"], baseattacktime=I(r["BaseAttackTime"]),
                 rangeattacktime=I(r["RangeAttackTime"]), npcflag=I(r["npcflag"]) & 0xFFFFFFFF, npcflag2=0,
                 unit_flags2=I(r["unit_flags2"]), scale=r["scale"] or 1, flags_extra=I(r["flags_extra"]),
                 unit_flags=I(r["unit_flags"]) & ~0x4000000)        # "can be skinned", taken from a corpse: the core sets it at death
        rows.append(t)
    miss = {r["id"] for r in allrows["creature"]} - have
    say("creature templates", T.put("creature_template", rows), "spawned without one in bfa_world:", sorted(miss),
        "names and titles from the other databases:", dict(renamed))
    T.con.executemany("INSERT INTO model_weight VALUES (?, ?, ?, ?)", weights)
    keep = {}
    for r in bfa.q("SELECT a.* FROM creature_addon a JOIN creature s ON s.guid = a.guid WHERE s.map = %d" % LC.MAP):
        keep[r["guid"]] = r

    def addon_row(key, k, r):
        return {key: k, "path_id": I(r["path_id"]), "mount": I(r["mount"]), "bytes1": I(r["bytes1"]),
                "bytes2": I(r["bytes2"]), "emote": I(r["emote"]), "ai_anim_kit": I(r["aiAnimKit"]),
                "movement_anim_kit": I(r["movementAnimKit"]), "melee_anim_kit": I(r["meleeAnimKit"]),
                "auras": r["auras"] or ""}
    adds = {cg[g]: addon_row("guid", cg[g], r) for g, r in keep.items()}
    for g, r in M.addons.items():            # a walker of Reforged: its path; its looks only where bfa_world has none
        if g in adds:
            adds[g]["path_id"] = r["path_id"]
        else:
            adds[g] = r
    say("creature addons", T.put("creature_addon", adds.values()),
        T.put("creature_template_addon", [addon_row("entry", r["entry"], r) for r in bfa.q(
            "SELECT * FROM creature_template_addon")]))
    T.put("creature_equip_template", [{"entry": r["CreatureID"], "id": I(r["ID"]), "itemEntry1": I(r["ItemID1"]),
                                       "itemEntry2": I(r["ItemID2"]), "itemEntry3": I(r["ItemID3"])}
                                      for r in bfa.q("SELECT * FROM creature_equip_template")])
    T.put("creature_model_info", [{"modelid": I(r["DisplayID"]), "bounding_radius": r["BoundingRadius"],
                                   "combat_reach": r["CombatReach"], "gender": 2,
                                   "modelid_other_gender": I(r["DisplayID_Other_Gender"])}
                                  for r in bfa.q("SELECT * FROM creature_model_info")])
    form = []
    for r in bfa.q("SELECT * FROM creature_formations"):
        if r["leaderGUID"] in cg and r["memberGUID"] in cg:
            form.append({"leaderGUID": cg[r["leaderGUID"]], "memberGUID": cg[r["memberGUID"]], "dist": r["dist"],
                         "angle": r["angle"], "groupAI": I(r["groupAI"]), "point_1": I(r["point_1"]),
                         "point_2": I(r["point_2"])})
    say("formations", T.put("creature_formations", form))
    paths = {I(r["path_id"]) for r in keep.values()} | {I(r[0]) for r in bfa.q(
        "SELECT DISTINCT path_id FROM creature_template_addon")}
    T.put("waypoint_data", [{"id": I(r["id"]), "point": I(r["point"]), "position_x": r["position_x"],
                             "position_y": r["position_y"], "position_z": r["position_z"],
                             "orientation": r["orientation"] or 0, "delay": I(r["delay"]), "move_flag": I(r["move_type"]),
                             "action": I(r["action"]), "action_chance": I(r["action_chance"])}
                            for r in bfa.in_("SELECT * FROM waypoint_data WHERE id IN (%s)", paths - {0})] + M.points)

    # ---- gameobject templates -------------------------------------------------------------------------------------
    gq = defaultdict(list)
    for r in bfa.q("SELECT * FROM gameobject_questitem ORDER BY GameObjectEntry, Idx"):
        gq[r["GameObjectEntry"]].append(I(r["ItemId"]))
    loot_ids = {r[0] for r in bfa.q("SELECT DISTINCT Entry FROM gameobject_loot_template")}
    rows, personal, have, renamed = [], 0, set(), Counter()
    names = {n: {r[0]: (r[1], r[2]) for r in db.q("SELECT entry, name, castBarCaption FROM gameobject_template")}
             for n, db in (("reforged", ref), ("argus", arg))}
    for r in bfa.q("SELECT * FROM gameobject_template"):
        r = dict(r)
        e = r["entry"]
        have.add(e)
        t = {c: r[c] or "" for c in ("name", "IconName", "castBarCaption", "unk1", "AIName", "ScriptName")}
        for k, c in enumerate(("name", "castBarCaption")):
            s = english(r[c], *(names[n].get(e, ("", ""))[k] for n in ("reforged", "argus")))
            renamed[c] += s != t[c]
            t[c] = s
        t.update(entry=e, type=I(r["type"]), displayId=I(r["displayId"]), size=r["size"] or 1)
        for n in range(32):
            t["data%d" % n] = I(r["Data%d" % n])
        if t["type"] == 3 and not t["data1"]:        # a treasure whose loot is only "personal": data 29 / 30
            for x in (t["data30"], t["data29"], e):
                if x in loot_ids:
                    t["data1"], personal = x, personal + 1
                    break
        for n, it in enumerate(gq.get(e, [])[:6], 1):
            t["questItem%d" % n] = it
        rows.append(t)
    miss = {r["id"] for r in allrows["gameobject"]} - have
    say("gameobject templates", T.put("gameobject_template", rows), "chests given their personal loot id:", personal,
        "spawned without one in bfa_world:", sorted(miss), "names and captions from the other databases:", dict(renamed))
    T.put("gameobject_template_addon", [{"entry": r["entry"], "faction": I(r["faction"]), "flags": I(r["flags"]),
                                         "mingold": I(r["mingold"]), "maxgold": I(r["maxgold"])}
                                        for r in bfa.q("SELECT * FROM gameobject_template_addon")])

    # ---- tables that only change column names ---------------------------------------------------------------------
    for t in ("npc_spellclick_spells", "vehicle_template_accessory", "creature_summon_groups",
              "spell_linked_spell", "event_scripts", "skill_fishing_base_level"):
        cols = [c[0] for c in shape[t]]
        sc = {x[1] for x in bfa.con.execute("PRAGMA table_info(%s)" % t)}
        n = T.put(t, [{c: r[c] for c in cols if c in sc and r[c] is not None} for r in bfa.q("SELECT * FROM %s" % t)])
        say(t, n, "columns the source lacks:", [c for c in cols if c not in sc] or "none")
    acc = {(r[0], r[1]) for r in T.con.execute("SELECT entry, seat_id FROM vehicle_template_accessory")}
    extra = [r for r in ref.q("SELECT * FROM vehicle_template_accessory") if I(r["EntryOrAura"]) > 0 and
             I(r["EntryOrAura"]) in spawned["creature"] and (I(r["EntryOrAura"]), I(r["seat_id"])) not in acc]
    say("vehicle riders from reforged", T.put("vehicle_template_accessory", [
        {"entry": I(r["EntryOrAura"]), "accessory_entry": I(r["accessory_entry"]), "seat_id": I(r["seat_id"]),
         "minion": I(r["minion"]), "description": r["description"] or "", "summontype": I(r["summontype"]) or 6,
         "summontimer": I(r["summontimer"]) or 30000} for r in extra]))
    T.put("vehicle_accessory", [{"guid": cg[r["guid"]], "accessory_entry": I(r["accessory_entry"]), "seat_id": I(r["seat_id"]),
                                 "minion": I(r["minion"]), "description": r["description"], "summontype": I(r["summontype"]),
                                 "summontimer": I(r["summontimer"])} for r in bfa.q("SELECT * FROM vehicle_accessory")
                                if r["guid"] in cg])
    for t, m in (("game_event_creature", cg), ("game_event_gameobject", gg), ("pool_creature", cg), ("pool_gameobject", gg)):
        cols = [c[0] for c in shape[t]]
        n = T.put(t, [{c: (m[r["guid"]] if c == "guid" else r[c]) for c in cols if r[c] is not None}
                      for r in bfa.q("SELECT * FROM %s" % t) if r["guid"] in m])
        say(t, n)
    T.put("pool_template", [{"entry": r["entry"], "max_limit": I(r["max_limit"]), "description": r["description"] or ""}
                            for r in bfa.q("SELECT * FROM pool_template")])
    T.put("spell_area", [{c: I(r[c]) for c in ("spell", "area", "quest_start", "quest_end", "aura_spell", "gender",
                                               "quest_start_status", "quest_end_status")} |
                         {"racemask": race_side(r["racemask"]), "autocast": I(r["flags"]) & 1}
                         for r in bfa.q("SELECT * FROM spell_area")])
    T.put("npc_vendor", [{c: I(r[c]) for c in ("entry", "slot", "item", "maxcount", "incrtime", "ExtendedCost", "type")}
                         for r in bfa.q("SELECT * FROM npc_vendor WHERE item NOT IN (139741, 139744, 140539, 140540, 140542, 140544, 140548, 140549)")])      # class hall gear: no values here

    # ---- points of interest ----------------------------------------------------------------------------------------
    T.put("points_of_interest", [{"entry": r["ID"], "x": r["PositionX"], "y": r["PositionY"], "icon": I(r["Icon"]),
                                  "flags": I(r["Flags"]), "data": I(r["Importance"]), "icon_name": r["Name"] or ""}
                                 for r in bfa.q("SELECT * FROM points_of_interest")])

    # ---- conditions -------------------------------------------------------------------------------------------------
    rows, note = [], Counter()
    obj_all = {r["ID"]: r for r in bfa.q("SELECT ID, QuestID, Amount FROM quest_objectives")}
    for r in bfa.q("SELECT * FROM conditions"):
        r = {c: r[c] for c in r.keys()}
        ct = I(r["ConditionTypeOrReference"])
        if ct == 51:                                    # OBJECT_ENTRY_GUID with the newer type ids
            t = TYPEID.get(I(r["ConditionValue1"]))
            if t is None:
                note["51 with type id %d left out" % I(r["ConditionValue1"])] += 1
                continue
            r["ConditionTypeOrReference"], r["ConditionValue1"] = 31, t
            if I(r["ConditionValue3"]):
                m = {3: cg, 5: gg}.get(t, {})
                if r["ConditionValue3"] not in m:
                    note["51 on a spawn outside the map left out"] += 1
                    continue
                r["ConditionValue3"] = m[r["ConditionValue3"]]
        elif ct == 52:
            m = sum(1 << new for old, new in TYPEID.items() if I(r["ConditionValue1"]) >> old & 1 and old != 7)
            r["ConditionTypeOrReference"], r["ConditionValue1"] = 32, m
        elif ct == 48:                                  # objective id, -, amount: only "all of it" has a counterpart
            o = obj_all.get(I(r["ConditionValue1"]))
            if o is None or I(r["ConditionValue3"]) not in (0, I(o["Amount"])):
                note["48 on part of a goal: kept as the whole goal"] += 1
        elif ct == 16:
            r["ConditionValue1"] = race_side(r["ConditionValue1"])
        elif ct > 48:
            note["type %d left out" % ct] += 1
            continue
        r["ErrorType"], r["ErrorTextId"] = I(r["ErrorType"]), I(r["ErrorTextId"])
        r["ScriptName"], r["Comment"] = r["ScriptName"] or "", r["Comment"] or ""
        rows.append(r)
    say("conditions of bfa_world", len(rows), dict(note))

    # ---- scripts, texts, gossip, conditions: two sources (legion_merge.py) ------------------------------------------
    M.run(rows, obj_index, race_side)

    # ---- loot -------------------------------------------------------------------------------------------------------
    T.con.execute("ATTACH DATABASE ? AS b", ("file:%s/db/bfa.sqlite?mode=ro" % LC.WORK,) if False else
                  (LC.WORK + "/db/bfa.sqlite",))
    for t in ("creature", "gameobject", "item", "skinning", "pickpocketing", "reference", "spell", "mail", "fishing"):
        t += "_loot_template"
        T.con.execute("""INSERT INTO main."%s" (entry, item, ChanceOrQuestChance, lootmode, groupid, mincountOrRef, maxcount)
            SELECT Entry, Item, CASE WHEN QuestRequired THEN -Chance ELSE Chance END, '', GroupId,
                   CASE WHEN Reference THEN -Reference ELSE MinCount END, MaxCount FROM b."%s" """ % (t, t))
        say(t, T.con.execute('SELECT COUNT(*) FROM main."%s"' % t).fetchone()[0])
    refs = {r[0] for r in T.con.execute('SELECT DISTINCT entry FROM reference_loot_template')}
    for t in ("creature", "gameobject", "item"):                         # tables bfa_world lacks as a whole
        t += "_loot_template"
        have = {r[0] for r in T.con.execute('SELECT DISTINCT entry FROM main."%s"' % t)}
        for name, db in (("reforged", ref), ("argus", arg)):
            rows = []
            for r in db.q("SELECT * FROM %s" % t):
                r, via = dict(r), I(r["Reference"]) if "Reference" in r.keys() else 0
                if I(r["Entry"]) in have or I(r.get("ItemType")) or (not I(r["Item"]) and via not in refs):
                    continue                                             # a currency, or a reference only that source has
                rows.append({"entry": I(r["Entry"]), "item": I(r["Item"]) or via, "lootmode": "", "groupid": I(r["GroupId"]),
                             "ChanceOrQuestChance": -r["Chance"] if I(r["QuestRequired"]) else r["Chance"],
                             "mincountOrRef": -via if via else max(1, I(r["MinCount"])), "maxcount": max(1, I(r["MaxCount"]))})
            have |= {r["entry"] for r in rows}
            say(t, "of", name, "added: tables", len({r["entry"] for r in rows}), "rows", T.put(t, {
                (r["entry"], r["item"], r["groupid"]): r for r in rows}.values()))
    # a chest with no loot id takes the table of its own number (what Legion's cores do); one without any table gives
    # the quest items it is listed with
    own = "type IN (3, 25, 50) AND data1 = 0"
    n = T.con.execute("UPDATE gameobject_template SET data1 = entry WHERE %s AND entry IN (SELECT entry FROM "
                      "gameobject_loot_template)" % own).rowcount
    rows = []
    for r in T.con.execute("SELECT entry, %s FROM gameobject_template WHERE %s AND entry IN (SELECT id FROM gameobject WHERE "
                           "map = %d)" % (", ".join("questItem%d" % i for i in range(1, 7)), own, LC.MAP)).fetchall():
        rows += [{"entry": r[0], "item": it, "lootmode": "", "groupid": 0, "ChanceOrQuestChance": -100, "mincountOrRef": 1,
                  "maxcount": 1} for it in sorted({I(x) for x in r[1:]} - {0})]
    T.put("gameobject_loot_template", rows)
    T.con.executemany("UPDATE gameobject_template SET data1 = entry WHERE entry = ?", [(e,) for e in sorted({r["entry"] for r in rows})])
    say("chests that take the table of their own number", n, "that give their quest items", len({r["entry"] for r in rows}))
    T.con.commit()
    T.con.execute("DETACH DATABASE b")

    # ---- where a spell puts people ------------------------------------------------------------------------------------
    pos = {}
    for r in ref.q("SELECT * FROM spell_target_position"):
        pos[(I(r["id"]), 0)] = (I(r["target_map"]), r["target_position_x"], r["target_position_y"], r["target_position_z"],
                                r["target_orientation"] or 0)
    for db in (arg, bfa):
        for r in db.q("SELECT * FROM spell_target_position"):
            r = dict(r)
            k = (I(r["ID"]), I(r["EffectIndex"]))
            o = r.get("Orientation")
            pos[k] = (I(r["MapID"]), r["PositionX"], r["PositionY"], r["PositionZ"],
                      o if o is not None else pos.get(k, (0, 0, 0, 0, 0))[4])
    gone = {k[0] for k, v in pos.items() if v[0] >= 1000 and v[0] not in PORTED_MAPS}
    pos = {k: v for k, v in pos.items() if k[0] not in gone}
    T.con.executemany("DELETE FROM smart_scripts WHERE action_type IN (11, 85, 86) AND action_param1 = ?", [(x,) for x in sorted(gone)])
    say("teleports to maps the port does not bring, taken out with their script rows:", len(gone))
    say("spell target positions", T.put("spell_target_position", [
        dict(zip(("id", "effIndex", "target_map", "target_position_x", "target_position_y", "target_position_z",
                  "target_orientation"), k + v)) for k, v in sorted(pos.items())]))

    # ---- items ------------------------------------------------------------------------------------------------------
    item_templates(T, shape)
    only_english(T, shape)
    n = {t: T.con.execute("DELETE FROM %s_loot_template WHERE mincountOrRef > 0 AND item IN (SELECT entry FROM item_template WHERE "
                          "Quality >= 5 AND class IN (2, 4) AND entry >= %d)" % (t, LEGION_ENTRY)).rowcount
         for t in ("creature", "gameobject", "item", "reference")}
    say("rows of Legion's class legendaries taken out of the loot (their effects do not exist here):", n)

    for t, *cs in (("creature", "guid"), ("creature", "id"), ("creature", "zoneId"), ("gameobject", "guid"), ("gameobject", "id"),
                   ("gameobject", "zoneId"), ("creature_addon", "guid"),
                   ("creature_template_addon", "entry"), ("creature_equip_template", "entry"), ("creature_text", "entry"),
                   ("creature_model_info", "modelid"), ("gameobject_template_addon", "entry"),
                   ("gossip_menu", "entry"), ("gossip_menu_option", "menu_id"), ("npc_text", "ID"), ("npc_vendor", "entry"),
                   ("smart_scripts", "entryorguid"), ("conditions", "SourceEntry"), ("conditions", "SourceGroup"),
                   ("quest_template", "Id"), ("quest_template", "ZoneOrSort"), ("quest_objective", "questId"),
                   ("item_template", "entry"), ("model_weight", "entry"), ("waypoint_data", "id"), ("waypoints", "entry"),
                   ("creature_loot_template", "entry"), ("creature_loot_template", "item"), ("gameobject_loot_template", "entry"),
                   ("item_loot_template", "entry"), ("reference_loot_template", "entry"), ("skinning_loot_template", "entry"),
                   ("pickpocketing_loot_template", "entry")):
        T.index(t, *cs)
    load_rules(T)
    for e, why in sorted(NO_CLICK.items()):
        say("spell clicks of %d removed" % e, T.con.execute("DELETE FROM npc_spellclick_spells WHERE npc_entry = ?", (e,)).rowcount, why)
    riders(T)
    if LC.MAP == 1220:                       # an instance does it itself: d_build.py, fill()
        reach_and_weapons(T)
    T.con.commit()
    out_lines.extend(dropped)
    with open(REPORT, "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(out_lines) + "\n")


def reach_and_weapons(T):
    """bfa_world has 0 as the reach of most looks of 7.2 and 7.3 (our core makes 1.5 yards of it: a giant neither hits nor is hit from its
    feet) and no weapon for many people. ArgusCore and Reforged know both; filled in only where there is nothing."""
    empty, reach = {r[0] for r in T.con.execute("SELECT modelid FROM creature_model_info WHERE combat_reach < 0.1")}, {}
    for name in ("reforged", "argus"):
        for d, b, c in LC.Db(name).q("SELECT DisplayID, BoundingRadius, CombatReach FROM creature_model_info WHERE CombatReach > 0.1"):
            if d in empty:
                reach[d] = (b, c, d)
    T.con.executemany("UPDATE creature_model_info SET bounding_radius = ?, combat_reach = ? WHERE modelid = ?", reach.values())
    held = {r[0] for r in T.con.execute("SELECT DISTINCT entry FROM creature_equip_template")}
    mine = {r[0] for r in T.con.execute("SELECT entry FROM creature_template")} - held
    no_model = {150764, 118289, 124529}          # items without a model in Legion
    arms = [tuple(r) for r in LC.Db("reforged").q("SELECT CreatureID, ItemID1, ItemID3, ItemID5 FROM creature_equip_template WHERE ID = 1")
            if r[0] in mine and any(r[1:]) and not no_model & set(r[1:])]             # Reforged: item and its look in turn
    T.con.executemany("INSERT INTO creature_equip_template (entry, id, itemEntry1, itemEntry2, itemEntry3) VALUES (?, 1, ?, ?, ?)", arms)
    n = sum(T.con.execute("UPDATE creature SET equipment_id = 1 WHERE map = ? AND id = ?", (LC.MAP, r[0])).rowcount for r in arms)
    say("looks without a reach:", len(empty), "- filled in:", len(reach))
    say("creatures given the weapon Reforged knows:", len(arms), "- spawns of them on the map:", n)


def load_rules(T):
    """What the worldserver would refuse or report at load, put right here for all zones (load_check.py finds such rows)."""
    for what, sql in (
            ("fishing rows without a chance and a group, which the server skips", "DELETE FROM fishing_loot_template WHERE "
             "ChanceOrQuestChance = 0 AND groupid = 0 AND mincountOrRef > 0"),
            ("quest map markers without a point", "DELETE FROM quest_poi WHERE NOT EXISTS (SELECT 1 FROM quest_poi_points p "
             "WHERE p.questId = quest_poi.questId AND p.id = quest_poi.id)"),
            ("quest givers that lacked the quest giver flag", "UPDATE creature_template SET npcflag = npcflag | 2 WHERE "
             "npcflag & 2 = 0 AND entry IN (SELECT id FROM creature_questender UNION SELECT id FROM creature_queststarter)"),
            ("rares that came back after five minutes, now after an hour (not those that a quest wants dead)", "UPDATE creature SET "
             "spawntimesecs = 3600 WHERE map = %d AND spawntimesecs = 300 AND id IN (SELECT entry FROM creature_template WHERE rank IN "
             "(2, 4)) AND id NOT IN (SELECT objectId FROM quest_objective WHERE type = 0)" % LC.MAP)):
        say(what + ":", T.con.execute(sql).rowcount)
    one_time_chests(T)
    later_codes(T)
    floor_fixes(T, say)
    for sql, why in SOURCE_SLIPS:
        say("source slip, rows", T.con.execute(sql).rowcount, "-", why)


def riders(T):
    """The importer writes riders by spawn (vehicle_accessory) only, the sources name them by creature (vehicle_template_accessory).
    Left out: a creature that players click, a rider that stands beside it by itself, stock helpers without a real rider."""
    n = T.con.execute(
        "INSERT INTO vehicle_accessory (guid, accessory_entry, seat_id, minion, description, summontype, summontimer) "
        "SELECT c.guid, a.accessory_entry, a.seat_id, a.minion, a.description, a.summontype, a.summontimer FROM creature c JOIN "
        "vehicle_template_accessory a ON a.entry = c.id JOIN creature_template t ON t.entry = c.id JOIN creature_template r ON "
        "r.entry = a.accessory_entry WHERE c.map = %d AND t.VehicleId > 0 AND t.npcflag & 16777216 = 0 AND r.name NOT LIKE "
        "'General Purpose%%' AND c.id <> 55370 AND NOT EXISTS (SELECT 1 FROM vehicle_accessory v WHERE v.guid = c.guid) AND NOT EXISTS "
        "(SELECT 1 FROM creature x WHERE x.map = c.map AND x.id = a.accessory_entry AND abs(x.position_x - c.position_x) < 6 AND "
        "abs(x.position_y - c.position_y) < 6)" % LC.MAP).rowcount
    say("riders given to the spawns of their mounts and vehicles:", n)


def one_time_chests(T):
    """Legion: every player opens the chest once (Data2 = 1, Data3 = 0). Our core would fill it again after one second, for ever.
    Here it is gone when it is empty and comes back: quest objects after a minute, treasure after the time of its spawn."""
    kind = "type = 3 AND data2 = 1 AND data3 = 0"
    chests = [r[0] for r in T.con.execute("SELECT entry FROM gameobject_template WHERE " + kind)]
    T.con.execute("CREATE TEMP TABLE one_time (entry INTEGER PRIMARY KEY)")
    T.con.executemany("INSERT INTO one_time VALUES (?)", [(e,) for e in chests])
    loot = "SELECT 1 FROM gameobject_loot_template l %s WHERE l.entry = t.data1 AND "
    n = T.con.execute(
        "UPDATE gameobject SET spawntimesecs = 60 WHERE spawntimesecs > 60 AND id IN (SELECT t.entry FROM gameobject_template t JOIN "
        "one_time USING (entry) WHERE (%s OR EXISTS (%s l.ChanceOrQuestChance < 0)) AND NOT EXISTS (%s l.ChanceOrQuestChance >= 0 AND "
        "i.class IN (2, 4)))" % (" OR ".join("t.questItem%d > 0" % i for i in range(1, 7)), loot % "",
                                 loot % "JOIN item_template i ON i.entry = l.item")).rowcount
    T.con.execute("UPDATE gameobject_template SET data2 = 0, data3 = 1 WHERE " + kind)
    T.con.execute("DROP TABLE one_time")
    say("chests that each player opens once: now gone when empty", len(chests), "- spawns of quest objects set to a minute:", n)


def later_codes(T):
    """$p, $pc, $pr, $ct (name, class, race, title of the class) are codes of later clients; 3.3.5 shows them as they stand."""
    code = re.compile(r"\$(pc|pr|ct|p)\b", re.I)
    ours = {"p": "n", "pc": "c", "pr": "r", "ct": "c"}

    def put(m):
        c = ours[m.group(1).lower()]
        return "$" + (c.upper() if m.group(1)[0].isupper() else c)
    T.con.create_function("old_code", 1, lambda v: code.sub(put, v) if isinstance(v, str) else v, deterministic=True)
    n = Counter()
    for t in ("creature_text", "npc_text", "gossip_menu_option", "page_text", "quest_template", "quest_objective"):
        for c in [x[1] for x in T.con.execute('PRAGMA table_info("%s")' % t)]:
            n[t] += T.con.execute('UPDATE "%s" SET "%s" = old_code("%s") WHERE ("%s" LIKE \'%%$p%%\' OR "%s" LIKE \'%%$ct%%\') AND '
                                  'old_code("%s") <> "%s"' % ((t,) + (c,) * 6)).rowcount
    say("texts with codes of later clients put right:", dict(n))


def only_english(T, shape):
    """No Russian text may leave the converter: comments are emptied, anything a player could read is reported."""
    T.con.create_function("russian", 1, lambda v: isinstance(v, str) and not v.isascii() and legion_merge.russian(v),
                          deterministic=True)
    for t in ("creature_template", "gameobject_template", "quest_template", "quest_objective", "gossip_menu_option", "npc_text",
              "creature_text", "page_text", "smart_scripts", "conditions", "item_template"):
        for c in [x[0] for x in shape.get(t, ()) if re.search("text|char|blob", str(x[1]), re.I)]:
            n = T.con.execute('SELECT COUNT(*) FROM "%s" WHERE russian("%s")' % (t, c)).fetchone()[0]
            if n and c.lower() == "comment":
                T.con.execute("UPDATE \"%s\" SET \"%s\" = '' WHERE russian(\"%s\")" % (t, c, c))
            if n:
                say("Russian in %s.%s:" % (t, c), n, "emptied" if c.lower() == "comment" else "TO DO")


def item_templates(T, shape):
    """item_template from the 7.3.5 client tables. Stats, armour and damage stay 0: gear is written by our own band
    generator, everything else has none. `item_icon`: the item's icon file, for the display step."""
    icon = {}
    if os.path.exists(LISTFILE):
        with open(LISTFILE, encoding="utf-8", errors="replace") as fh:
            for line in fh:
                fid, _s, p = line.rstrip("\n").partition(";")
                if p.lower().startswith("interface/icons/"):
                    icon[I(fid)] = os.path.splitext(os.path.basename(p))[0].lower()
    base = {I(r["ID"]): r for r in LC.wago("Item")}
    look = {I(r["ID"]): I(r["ItemDisplayInfoID"]) for r in LC.wago("ItemAppearance")}
    mod = {}
    for r in LC.wago("ItemModifiedAppearance"):
        if I(r["ItemID"]) not in mod or not I(r["ItemAppearanceModifierID"]):
            mod[I(r["ItemID"])] = look.get(I(r["ItemAppearanceID"]), 0)
    eff = defaultdict(list)
    for r in LC.wago("ItemEffect"):
        eff[I(r["ParentItemID"])].append(r)
    cols = {c[0] for c in shape["item_template"]}
    rows, icons, more = [], [], []
    for s in LC.wago("ItemSparse"):
        e = I(s["ID"])
        b = base.get(e)
        if b is None:
            more.append(e)
            continue
        r = {"entry": e, "class": I(b["ClassID"]), "subclass": I(b["SubclassID"]),
             "SoundOverrideSubclass": I(b["Sound_override_subclassID"]), "name": s["Display_lang"],
             # no worn look: only an icon in Legion; 3.3.5 wants a display row, here 8,000,000 + icon file as on this server
             "displayid": mod.get(e, 0) or (8000000 + I(b["IconFileDataID"]) if I(b["IconFileDataID"]) else 0),
             "Quality": min(I(s["OverallQualityID"]), 7), "Flags": I(s["Flags_0"]) & 0xFFFFFFFF,
             "FlagsExtra": I(s["Flags_1"]) & 0xFFFFFFFF, "BuyCount": max(1, I(s["VendorStackCount"])),
             "BuyPrice": I(s["BuyPrice"]), "SellPrice": I(s["SellPrice"]), "InventoryType": I(s["InventoryType"]),
             "AllowableClass": I(s["AllowableClass"]), "AllowableRace": race_side(s["AllowableRace"]) or -1,
             "ItemLevel": I(s["ItemLevel"]), "RequiredLevel": I(s["RequiredLevel"]), "RequiredSkill": I(s["RequiredSkill"]),
             "RequiredSkillRank": I(s["RequiredSkillRank"]), "requiredspell": I(s["RequiredAbility"]),
             "RequiredReputationFaction": I(s["MinFactionID"]), "RequiredReputationRank": I(s["MinReputation"]),
             "maxcount": I(s["MaxCount"]), "stackable": I(s["Stackable"]), "ContainerSlots": I(s["ContainerSlots"]),
             "DamageType": I(s["Damage_damageType"]), "delay": I(s["ItemDelay"]), "RangedModRange": s["ItemRange"],
             "bonding": I(s["Bonding"]), "description": s["Description_lang"], "PageText": I(s["PageID"]),
             "LanguageID": I(s["LanguageID"]), "PageMaterial": I(s["PageMaterialID"]), "startquest": I(s["StartQuestID"]),
             "lockid": I(s["LockID"]), "Material": I(s["Material"]), "sheath": I(s["SheatheType"]),
             "itemset": I(s["ItemSet"]), "area": I(s["ZoneBound"]), "Map": I(s["InstanceBound"]),
             "BagFamily": I(s["BagFamily"]), "TotemCategory": I(s["TotemCategoryID"]),
             "duration": I(s["DurationInInventory"]), "ItemLimitCategory": I(s["LimitCategory"]),
             "HolidayId": I(s["RequiredHoliday"])}
        fx = sorted(eff.get(e, []), key=lambda x: (I(x["LegacySlotIndex"]), I(x["ID"])))
        fx = [x for x in fx if not I(x["ChrSpecializationID"])][:5]
        for n, x in enumerate(fx, 1):
            r.update({"spellid_%d" % n: I(x["SpellID"]), "spelltrigger_%d" % n: I(x["TriggerType"]),
                      "spellcharges_%d" % n: I(x["Charges"]), "spellcooldown_%d" % n: I(x["CoolDownMSec"]),
                      "spellcategory_%d" % n: I(x["SpellCategoryID"]),
                      "spellcategorycooldown_%d" % n: I(x["CategoryCoolDownMSec"])})
        bad = set(r) - cols
        assert not bad, bad
        rows.append(r)
        icons.append((e, I(b["IconFileDataID"]), icon.get(I(b["IconFileDataID"]), "")))
    T.con.execute("CREATE TABLE item_icon (entry INTEGER PRIMARY KEY, fdid INTEGER, icon TEXT)")
    say("items", T.put("item_template", rows), "without an Item row", len(more), "icon names", len(icon))
    T.con.executemany("INSERT INTO item_icon VALUES (?, ?, ?)", icons)


if __name__ == "__main__":
    main()
