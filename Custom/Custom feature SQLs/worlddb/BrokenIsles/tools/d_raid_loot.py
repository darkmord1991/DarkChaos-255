#!/usr/bin/env python3
"""Broken Isles raids: the gear of a raid and who drops it. After d_zone.py and before d_raid.py; reads the live database, writes files.

    .venv/Scripts/python.exe -B -X utf8 d_raid_loot.py 1520 </dev/null            about 15 s

Writes into <stage>/sql/<Folder>/, each with a _revert, and out/raid_loot.md, out/variant_item_csv_rows_<zone>.csv (rows for Item.csv):
  23_raid_items.sql   levels and stats: Legion's own item for normal, an item of our own for heroic (shows "Heroic"), required level 255
  24_raid_loot.sql    2 items per boss for 10 players, 6 for 25; chests per difficulty; trash drops the raid's trash epics

RULES  * Lists: the dungeon journal (d_journal.py), without relics. Item levels: d_raid.GEAR. Stats: band_item_stats.stat_block (3.3.5's
         stats, budget 0.00207 x item level ^ 2.13), armour and weapon damage from its curves. A use or a proc whose spell we lack goes.
       * Armour that changes its primary stat with the player in Legion comes once per stat; the second and third are items of our own.
       * Legion has no weapons in raids (artifacts), so the relics' share goes to WEAPONS: Legion looks with names and stats of ours.
       * Class gear keeps its class (no demon hunter, no monk), without the set: 3.3.5 has none of these bonuses.
       * Ids of our own: the raid's block (d_raid.GEAR), kept in dungeons/raid_items_<map>.json, so that they never move.
         References of loot: 470,000 + 100 x raid: +k normal, +50+k heroic, +49 the trash epics.
DATA   dungeons/<map>.py:
  WEAPONS      {boss (as in JOURNAL's values): [(look = item id, primary stat 3/4/5, (two of 31 32 36 37), name)]}; stamina comes by itself
  RAID_COUNT   {boss: (items for 10, for 25)}      default (2, 6)
  LOOT_KEEP    {item: why}: what else of the dump's rows a boss keeps (pets, mounts), at the dump's chance
  TRASH_CHANCE percent per elite for one of the trash epics (1.0)
  CHESTS       {object entry: name}: chests of JOURNAL (kind gameobject) get a copy per difficulty, entry + 1,400,000 / 1,500,000 / 1,600,000;
               the script summons the one of the running difficulty (d_raid.MODES). They come by themselves, the name is only for the comment.
"""
import csv
import json
import os
import sys

import d_setup as D

S = D.activate(int(sys.argv[1]))
assert S.map in D.RAIDS, "not a raid"
import d_journal as DJ  # noqa: E402
import d_raid as DR  # noqa: E402

LS = S.LS
sys.path[:0] = [LS.PANDARIA_TOOLS, os.path.join(LS.PANDARIA_TOOLS, "..", "..", "Uldum", "tools")]
import band_item_stats as BI  # noqa: E402
import legion_items as LI  # noqa: E402
from sqlrows_lite import table_rows  # noqa: E402

UNIQUE, HEROIC = 0x80000, 0x8               # ITEM_FLAG_UNIQUE_EQUIPPABLE, ITEM_FLAG_HEROIC_TOOLTIP
WEAPON, ARMOR, EPIC, CLASSES = 2, 4, 4, 0x5FF
NORMAL_IL, HEROIC_IL, _ENTER, BLOCK = DR.GEAR[S.map]
REFS = 470000 + 100 * D.RAIDS.index(S.map)
IDS = "%s/raid_items_%d.json" % (D.DIR, S.map)
LOOT_COLS = ("Entry", "Item", "Reference", "Chance", "QuestRequired", "LootMode", "GroupId", "MinCount", "MaxCount", "Comment")


def chunks(db, sql, ids, n=400):
    ids, out = sorted(set(ids)), []
    for k in range(0, len(ids), n):
        out += LS.q(db, sql % ",".join(map(str, ids[k:k + n])))
    return [{k: v.decode("utf-8", "replace") if isinstance(v, (bytes, bytearray)) else v if v is None or isinstance(v, (int, float, str)) else float(v)
             for k, v in r.items()} for r in out]


class Ids:
    def __init__(self):
        self.have = D._load(IDS, {})

    def get(self, key):
        if key not in self.have:
            self.have[key] = max(self.have.values(), default=BLOCK - 1) + 1
            assert self.have[key] < BLOCK + 1000, "the raid's block of items is full"
        return self.have[key]

    def save(self):
        with open(IDS, "w", encoding="utf-8", newline="\n") as fh:
            json.dump(dict(sorted(self.have.items(), key=lambda x: x[1])), fh, indent=0)
            fh.write("\n")


def csv_ids(name, folder="Custom/CSV DBC"):
    out, root = set(), os.path.abspath(os.path.join(D.HERE, *[".."] * 5))
    for p in ("%s/%s/%s.csv" % (root, folder, name), "%s/spells/stage/csv/%s.csv" % (S.stage, name), "%s/spells/stage/csv/%s.csv" % (D.JOINT, name)):
        if os.path.exists(p):
            with open(p, encoding="utf-8-sig", newline="") as fh:
                out |= {int(r[0]) for r in csv.reader(fh) if r and r[0].isdigit()}
    return out


def gather():
    """bosses: [(name, kind, entry, [item])]; trash: [item]; rows of the loot file by entry; templates of the stage"""
    left = set(S.data.get("LOOT_OUT", {}))
    bosses = [(n, kind, e, [i for i in items if i not in left]) for _j, n, kind, e, items in DJ.holders(S) if items]
    ct = {r["entry"]: r for r in table_rows(DR.staged(S, "02_templates.sql"), "creature_template")}
    dump = {}
    for r in table_rows(DR.staged(S, "06_loot.sql"), "creature_loot_template"):
        dump.setdefault(r["Entry"], []).append(r)
    return bosses, ct, dump


def main():
    bosses, ct, dump = gather()
    db = LS.PC.connect()
    LS.applied_before(S.zone, db)
    weapons = S.data.get("WEAPONS", {})
    looks = {w[0] for v in weapons.values() for w in v}
    held = {i for b in bosses for i in b[3]}
    others = {r["Item"] for v in dump.values() for r in v if not r["Reference"]}
    W = {r["entry"]: r for r in chunks(db, "SELECT * FROM `legion`.item_template WHERE entry IN (%s)", held | others | looks)}
    A = {r["entry"]: r for r in chunks(db, "SELECT * FROM acore_world.item_template WHERE entry IN (%s)", held | others | looks)}
    A.update({r["entry"]: r for r in table_rows(DR.staged(S, "03_items.sql"), "item_template") if r["entry"] in held | others})
    gear = {i for i in held if W.get(i, {}).get("class") in (WEAPON, ARMOR) and (W[i]["AllowableClass"] == -1 or W[i]["AllowableClass"] & CLASSES)}
    unwanted = (others - held) & set(S.data.get("LOOT_OUT", {}))
    trash = sorted(i for i in others - held - unwanted if i in W and W[i]["class"] in (WEAPON, ARMOR) and W[i]["Quality"] >= EPIC and i in A)
    junk = {i for i in others - held if i in W and W[i]["class"] in (WEAPON, ARMOR) and (W[i]["Quality"] < EPIC or i in unwanted)}
    lack = sorted(i for i in gear if i not in A)
    ids, notes, spells = Ids(), [], csv_ids("Spell")
    items, rows, given = {}, [], {}                      # our item -> (base row, stat block, look); report; id -> who

    def version(i, r, stats, hero, key, name, look):
        """one item at one difficulty; the first normal version is Legion's own item"""
        own = ids.get(key + (":h" if hero else ":n")) if hero or key != str(i) else i
        s, bud, _ = BI.stat_block(own, LI.with_stats(r, stats), 255, EPIC, HEROIC_IL if hero else NORMAL_IL, 255, spells, notes)
        for k in ("class", "subclass", "InventoryType"):
            s.pop(k)
        s["name"] = name
        s["Flags"] = A[look]["Flags"] | r["Flags"] & UNIQUE | (HEROIC if hero else 0)
        s["MaxDurability"] = r["MaxDurability"]
        s["AllowableClass"], s["itemset"] = r["AllowableClass"] if r["AllowableClass"] == -1 else r["AllowableClass"] & CLASSES, 0
        items[own] = (A[look], s, look)
        rows.append((own, name, "heroic" if hero else "normal", s, bud, r))
        return own

    def versions(i):
        """[normal ids], [heroic ids] of one of Legion's items"""
        out = ([], [])
        for hero in (False, True):
            for n, st in enumerate(LI.choices(i) or (None,)):
                name = A[i]["name"] + (" " + LI.SUFFIX[st] if n else "")
                out[hero].append(version(i, W[i], LI.stats(i, st), hero, str(i) if not n else "%d:%d" % (i, st), name, i))
        return out

    def weapon(who, look, st, second, name):
        assert look in A, ("WEAPONS: the server has no such item", look)
        old = W.get(look, A[look])
        stats = [(st, LI.WEIGHT["primary"]), (LI.STA, LI.WEIGHT["stamina"])] + list(zip(second, LI.WEIGHT["second"]))
        like = next(W[i] for i in sorted(gear))
        r = dict(old, spellid_1=0, bonding=1, AllowableClass=-1, Flags=0, BuyPrice=like["BuyPrice"], SellPrice=like["SellPrice"],
                 MaxDurability=old["MaxDurability"] or 100)
        base = "w%s:%d" % (who, look)
        return [version(look, r, stats, hero, base, name, look) for hero in (False, True)]

    lists = []
    for name, kind, e, held_ in bosses:
        two = ([], [])
        for i in held_:
            if i in gear and i in A:
                for hero, got in enumerate(versions(i)):
                    two[hero].extend(x for x in got if x not in given)
                    given.update({x: name for x in got})
        for w in weapons.get(e, ()) or weapons.get((kind, e), ()):
            for hero, x in enumerate(weapon(e, *w)):
                two[hero].append(x)
                given[x] = name
        lists.append((name, kind, e, two))
    trash_ids = [x for i in trash for x in versions(i)[0]]
    ids.save()

    # ---- 23: the items
    cols = list(next(iter(A.values())))
    f = DR.File(S, "23_raid_items", "the raid's gear", (
        "%d items: normal %d, heroic %d (shows \"Heroic\"), required level 255. Generated ids %d-%d." % (len(items), NORMAL_IL, HEROIC_IL, BLOCK, BLOCK + 999),
        "Needs 03_items.sql and the Item.dbc rows of out/variant_item_csv_rows_%d.csv." % S.zone))
    own = sorted(i for i in items if BLOCK <= i < BLOCK + 1000)
    f.add("")
    for i in sorted(set(items) - set(own)):
        base, s, _look = items[i]
        f.add("UPDATE `item_template` SET %s WHERE `entry` = %d;" % (", ".join("`%s` = %s" % (k, DR.lit(v)) for k, v in s.items()), i))
        f.undo.append("UPDATE `item_template` SET %s WHERE `entry` = %d;" % (", ".join("`%s` = %s" % (k, DR.lit(base[k])) for k in s), i))
    for k in range(0, len(own), 150):
        part = own[k:k + 150]
        f.put("item_template", "`entry` IN " + DR.inside(part), cols, [[dict(items[i][0], **dict(items[i][1], entry=i))[c] for c in cols] for i in part])
    f.write()
    with open(os.path.join(LS.PC.CSV_DIR, "Item.csv"), encoding="utf-8-sig", newline="") as fh:
        rd = csv.reader(fh)
        hdr = next(rd)
        have = {int(r[0]): r for r in rd if r and r[0].isdigit()}
    for p in ("%s/dbc_closure/stage/csv/Item.csv" % S.stage, "%s/dbc_closure/stage/csv/Item.csv" % D.JOINT):
        if os.path.exists(p):
            with open(p, encoding="utf-8-sig", newline="") as fh:
                for r in csv.reader(fh):
                    if r and r[0].isdigit():
                        have.setdefault(int(r[0]), r)
    lost = ["%d %s: no Item.csv row" % (i, items[i][1]["name"]) for i in items if items[i][2] not in have]
    with open("%s/variant_item_csv_rows_%d.csv" % (LS.OUT, S.zone), "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(hdr)
        w.writerows([str(i)] + have[items[i][2]][1:] for i in own if items[i][2] in have)

    # ---- 24: who drops them
    f = DR.File(S, "24_raid_loot", "what bosses and trash drop", (
        "Each boss: 2 items for 10 players, 6 for 25 out of its list (references %d-%d, heroic %d-%d), every item with the same chance." % (
            REFS, REFS + len(lists) - 1, REFS + 50, REFS + 49 + len(lists)),
        "Needs 06_loot.sql and 23_raid_items.sql. Undo this file before 06_loot.sql: that one's undo removes the rest."))
    ref, creature, chest, chests = [], [], [], []
    counts = S.data.get("RAID_COUNT", {})
    for k, (name, kind, e, two) in enumerate(lists):
        for hero in (0, 1):
            ref += [(REFS + 50 * hero + k, i, 0, 0, 0, 1, 1, 1, 1, "%s%s" % (name, " (heroic)" if hero else "")) for i in sorted(two[hero])]
        for n, (mode, off) in enumerate(DR.MODES):
            r = REFS + 50 * (n > 1) + k
            c = counts.get(e, (2, 6))[n % 2]
            row = (e + off, r, r, 100, 0, 1, 0, c, c, "%s (%s)" % (name, mode))
            (creature if kind == "creature" else chest).append(row)
            if kind == "creature":
                creature += [(e + off, x["Item"], 0, x["Chance"], 0, 1, 0, x["MinCount"], x["MaxCount"], "%s (%s)" % (name, mode))
                             for x in dump.get(e, ()) if x["Item"] in S.data.get("LOOT_KEEP", {})]
        if kind == "gameobject":
            chests.append((name, e))
    if trash_ids:
        ref += [(REFS + 49, i, 0, 0, 0, 1, 1, 1, 1, "trash epics") for i in sorted(trash_ids)]
    f.put("reference_loot_template", "`Entry` IN " + DR.inside(r[0] for r in ref), LOOT_COLS, ref)
    named = set(S.data.get("BOSSES", {}))
    gone = {e + off for e in named for _m, off in DR.MODES}
    f.put("creature_loot_template", "`Entry` IN " + DR.inside(gone), LOOT_COLS, creature)
    elites = sorted(e for e, t in ct.items() if t["lootid"] and t["rank"] and e not in named and t["lootid"] == e and e in dump)
    if trash_ids:
        r, c = REFS + 49, S.data.get("TRASH_CHANCE", 1.0)
        f.put("creature_loot_template", "`Item` = %d" % r, LOOT_COLS, [(e, r, r, c, 0, 1, 0, 1, 1, "trash epics") for e in elites])
    bad = sorted((e, r["Item"]) for e, v in dump.items() for r in v if not r["Reference"] and e not in named and (r["Item"] in junk or r["Item"] in trash or r["Item"] in held))
    if bad:
        f.add("", "-- grey, white and green gear of the dump, and the epics that stand in the lists now")
        for e in sorted({b[0] for b in bad}):
            f.add("DELETE FROM `creature_loot_template` WHERE `Entry` = %d AND `Item` IN %s;" % (e, DR.inside(i for x, i in bad if x == e)))
    if chests:
        f.put("gameobject_loot_template", "`Entry` IN " + DR.inside(r[0] for r in chest), LOOT_COLS, chest)
        gt = {r["entry"]: r for r in table_rows(DR.staged(S, "02_templates.sql"), "gameobject_template")}
        ad = {r["entry"]: r for r in table_rows(DR.staged(S, "02_templates.sql"), "gameobject_template_addon")}
        rows_, addon = [], []
        for name, e in chests:
            assert e in gt, ("the chest has no staged template: put it into SUMMONED_GO", e, name)
            f.add("", "-- %s: the group loots its chest once" % name)
            f.add("UPDATE `gameobject_template` SET `Data1` = %d, `Data2` = 0, `Data3` = 1, `Data15` = 1 WHERE `entry` = %d;" % (e, e))
            for _m, off in DR.MODES[1:]:
                rows_.append(list(dict(gt[e], entry=e + off, Data1=e + off, Data2=0, Data3=1, Data15=1).values()) if "Data1" in gt[e] else
                             list(dict(gt[e], entry=e + off, data1=e + off, data2=0, data3=1, data15=1).values()))
                if e in ad:
                    addon.append(list(dict(ad[e], entry=e + off).values()))
        f.put("gameobject_template", "`entry` IN " + DR.inside(r[0] for r in rows_), list(gt[chests[0][1]]), rows_)
        if addon:
            f.put("gameobject_template_addon", "`entry` IN " + DR.inside(r[0] for r in addon), list(next(iter(ad.values()))), addon)
    f.write()

    lines = ["| Holder | item | name | version | level | budget | stats | armour | max hit | spell |", "|---|---|---|---|---|---|---|---|---|---|"]
    for i, name, mode, s, bud, r in rows:
        lines.append("| %s | %d | %s | %s | %d | %d | %s | %d | %d | %d |" % (given.get(i, "trash"), i, name, mode, s["ItemLevel"], bud, " ".join(
            "%s %d" % (BI.STAT_NAME.get(s["stat_type%d" % k], s["stat_type%d" % k]), s["stat_value%d" % k]) for k in range(1, 11) if s["stat_type%d" % k]),
            s["armor"], s["dmg_max1"], s["spellid_1"]))
    lines += ["", "Notes:"] + ["- " + n for n in sorted(set(notes))]
    with open(LS.OUT + "/raid_loot.md", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")
    print("%d items (%d of our own), %d references, %d elites drop %d trash epics; notes %d (out/raid_loot.md)" % (
        len(items), len(own), len({r[0] for r in ref}), len(elites) if trash_ids else 0, len(trash_ids), len(set(notes))))
    for name, kind, e, two in lists:
        print("  %-32s %s %d: %d normal, %d heroic, weapons %d" % (name, kind, e, len(two[0]), len(two[1]), len(weapons.get(e, ()))))
    for x in lost + ["%d: in the journal, but neither here nor staged" % i for i in lack]:
        print("CHECK FAILED:", x)
    return 1 if lost or lack else 0


if __name__ == "__main__":
    sys.exit(main())
