#!/usr/bin/env python3
"""Broken Isles: the gear a zone gives (quest rewards, then rares, chests and vendors) on the zone's level band. Staged only.

    .venv/Scripts/python.exe -B -X utf8 legion_rewards.py 7334 </dev/null        after run_zone.py

Pandaria's p3_rewards_items.py, p3_rewards_sql.py and p4_loot_items.py do the work (their headers have the rules: green item
level 610 + 3 x (band - 190), Legion's stat proportions on the ladder's budget, six choices picked for 3.3.5's classes).
This file gives them Legion's data: stats from legion_items.py, reward packages of 7.3.5, second versions of hybrid items,
and weapons where Legion gives an artifact relic (zones/weapons_<zone>.json). Writes into the zone's staged folder:
  10_item_variants.sql       the items of our own the rewards need
  11_band_quest_rewards.sql  stats of the reward gear, the quests' reward choices
  12_band_loot_items.sql     stats of the other gear
each with a revert file, and out/variant_item_csv_rows_<zone>.csv, their Item.csv rows. The live database is only read.
"""
import csv
import json
import os
import re
import shutil
import sys
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import legion_setup as LS  # noqa: E402  (first: it patches Pandaria's modules)
import legion_items as LI  # noqa: E402
import legion_zones as LZ  # noqa: E402

PC, IC, PB, LC = LS.PC, LS.IC, LS.PB, LS.LC
sys.path.insert(0, os.path.join(LS.PANDARIA_TOOLS, "..", "..", "Uldum", "tools"))
from sqlrows_lite import table_rows  # noqa: E402

LOOT = ("creature_loot_template", "gameobject_loot_template", "reference_loot_template", "item_loot_template")
SPELL_DBC = LS.STAGE + "/spells/stage/DBFilesClient/Spell.dbc"
STAGE = LS.OUT + "/rewards"
RELIC = (3, 11)                              # item class and subclass of an artifact relic


def chunks(db, sql, ids, n=800):
    ids = sorted({int(i) for i in ids if i})
    out = []
    for k in range(0, len(ids), n):
        out += LS.q(db, sql % ",".join(map(str, ids[k:k + n])))
    return out


def plain(row):
    return {k: v.decode("utf-8", "replace") if isinstance(v, (bytes, bytearray)) else
            v if v is None or isinstance(v, (int, float, str)) else float(v) for k, v in row.items()}


def tool(name, argv, *edits):
    """Run one of Pandaria's tools with its text patched in memory."""
    path = os.path.join(LS.PANDARIA_TOOLS, name)
    with open(path, encoding="utf-8") as fh:
        text = fh.read()
    for a, b in edits:
        assert a in text, (name, a)
        text = text.replace(a, b)
    old, sys.argv = sys.argv, [path] + argv
    try:
        exec(compile(text, path, "exec"), {"__name__": "legion_" + name[:-3], "__file__": path, "LI": LI, "VARIANT": VARIANT})
    finally:
        sys.argv = old


VARIANT = {}                                 # our item id -> its item_template row


def gather(db, zone, d):
    """The input of p3_rewards_items.py (its own gatherer reads Pandaria's tables)."""
    with open("%s/band_%d.json" % (LS.OUT, zone), encoding="utf-8") as fh:
        band = json.load(fh)
    read = {n: open(os.path.join(d, n), encoding="utf-8").read() for n in ("03_items.sql", "05_quests.sql")}
    items03 = {r["entry"]: r for r in table_rows(read["03_items.sql"], "item_template")}
    quests05 = {r["ID"]: r for r in table_rows(read["05_quests.sql"], "quest_template")}
    package = defaultdict(list)
    for r in LC.wago("QuestPackageItem"):
        package[int(r["PackageID"])].append([int(r["ID"]), int(r["ItemID"]), int(r["ItemQuantity"]), int(r["DisplayType"])])
    used = {v["package"] for v in band["quests"].values() if v["package"]}
    weapons = {int(k): v["items"] for k, v in LZ.join("weapons").items()}
    base = {x[1] for p in used for x in package[p]} | set(items03) | {i for v in band["quests"].values() for i in v["items"]}
    base |= {w["look"] for k in weapons if str(k) in band["quests"] for w in weapons[k]}
    W = {r["entry"]: plain(r) for r in chunks(db, "SELECT * FROM `legion`.item_template WHERE entry IN (%s)", base)}
    W = {i: LI.with_stats(r, LI.stats(i, (LI.choices(i) or (None,))[0])) for i, r in W.items()}
    A = {r["entry"]: plain(r) for r in chunks(db, "SELECT * FROM acore_world.item_template WHERE entry IN (%s)", base)}
    own = LI.Variants(zone)
    # a version an earlier zone already gives keeps that zone's row and level
    theirs = {r["entry"]: plain(r) for r in chunks(db, "SELECT * FROM acore_world.item_template WHERE entry IN (%s)", own.others.values())}
    look = {}                                # our id -> the item whose looks it has

    def add(key, src, name, st, **more):
        i = own.get(key)
        W[i] = dict(LI.with_stats(W[src], st), entry=i, name=name, **more)
        if i in theirs:
            A[i] = theirs[i]
            return i
        A[i] = dict(A[src], entry=i, name=name) if src in A else dict(items03[src], entry=i, name=name)
        look[i] = src
        return i

    lost = []
    for p in sorted(used):
        rows = []
        for x in package[p]:
            rows.append(x)
            for n, stat in enumerate(LI.choices(x[1])[1:], 1):
                if x[1] in A or x[1] in items03:
                    i = add("%d:%d" % (x[1], stat), x[1], "%s %s" % (W[x[1]]["name"], LI.SUFFIX[stat]), LI.stats(x[1], stat))
                    rows.append([x[0], i, x[2], x[3]])
        package[p] = rows
    fake = 900000                            # a package of our own for each quest that gives a relic
    for k, v in sorted(band["quests"].items(), key=lambda x: int(x[0])):
        rows = package.get(v["package"] or 0, [])
        if not rows or any((W[x[1]]["class"], W[x[1]]["subclass"]) != RELIC for x in rows if x[1] in W):
            continue
        ql = max(W[x[1]]["Quality"] for x in rows if x[1] in W)
        if int(k) not in weapons:
            lost.append("%s: a relic as reward and no weapons in zones/weapons_%d.json" % (k, zone))
            continue
        fake += 1
        package[fake] = []
        for n, w in enumerate(weapons[int(k)]):
            st = [(w["stat"], LI.WEIGHT["primary"]), (LI.STA, LI.WEIGHT["stamina"])] + list(zip(w["second"], LI.WEIGHT["second"]))
            i = add("quest%s:%d" % (k, n), w["look"], w["name"], st, Quality=ql, spellid_1=0)
            package[fake].append([n, i, 1, 1])
        v["package"] = fake
        used.add(fake)
    own.save()
    given = defaultdict(list)
    for col in ["RewardItem%d" % n for n in range(1, 5)] + ["RewardChoiceItemID%d" % n for n in range(1, 7)]:
        for r in chunks(db, "SELECT ID, `%s` v FROM acore_world.quest_template WHERE `%s` IN (%%s)" % (col, col), W):
            given[r["v"]].append("quest %d" % r["ID"])
    for t in LOOT:
        for r in chunks(db, "SELECT Entry, Item FROM acore_world.`%s` WHERE Item IN (%%s)" % t, W):
            given[r["Item"]].append("%s %d" % (t, r["Entry"]))
    for r in chunks(db, "SELECT entry, item FROM acore_world.npc_vendor WHERE item IN (%s)", W):
        given[r["item"]].append("npc_vendor %d" % r["entry"])
    with open(os.path.join(PC.CSV_DIR, "Item.csv"), encoding="utf-8-sig", newline="") as fh:
        rd = csv.reader(fh)
        hdr = next(rd)
        want = {str(look.get(i, i)) for i in W}
        have = {int(r[0]): r for r in rd if r and r[0] in want}
    for i, src in look.items():
        if src in have:
            have[i] = [str(i)] + have[src][1:]
    wq = {r["Id"]: plain(r) for r in chunks(db, "SELECT Id, Title FROM `legion`.quest_template WHERE Id IN (%s)", band["quests"])}
    out = {"zones": {zone: {"dir": os.path.basename(d), "band": band["band"], "tier_base": band["tier_base"], "quests": band["quests"],
                            "imported_items": band["imported_items"], "items03": items03, "quests05": quests05}},
           "packages": {p: sorted(package[p]) for p in sorted(used)}, "world_items": W, "acore_items": A, "world_quests": wq,
           "acore_given": given, "item_csv_header": hdr, "item_csv": {i: have[i] for i in W if i in have}}
    with open(STAGE + "/gather.json", "w", encoding="utf-8") as fh:
        json.dump(out, fh, default=str)
    return look, A, hdr, have, lost


def variant_files(zone, d, look, A, hdr, have):
    """Rows for the items of our own the quests really give."""
    path = STAGE + "/data/quest_rewards.json"
    with open(path, encoding="utf-8") as fh:
        got = json.load(fh)
    none = sorted(k for k, v in got.items() if not v["choice"])
    if none:                                 # a package without gear (a recipe): the quest stays as it is
        print("no gear in the reward package:", none)
        with open(path, "w", encoding="utf-8", newline="\n") as fh:
            json.dump({k: v for k, v in got.items() if v["choice"]}, fh, indent=1)
    ids = sorted({i for v in got.values() for i, _n in v["choice"] if i in look})
    VARIANT.clear()
    VARIANT.update({i: A[i] for i in ids})
    cols = list(next(iter(A.values())))
    head = ["-- Broken Isles: %s (map 1220, zone %d): items of our own among the quest rewards" % (LC.ZONES[zone][0], zone),
            "-- Generated by BrokenIsles/tools/legion_rewards.py; re-run it, do not hand-edit.",
            "-- Second versions of Legion's hybrid armour and weapons for Legion's relic rewards (tools/legion_items.py). The looks",
            "-- are the base items'; 11_band_quest_rewards.sql writes level and stats. Needs their Item.dbc rows.", ""]
    gone = "DELETE FROM `item_template` WHERE `entry` IN (\n%s);\n" % IC.wrap_ids(ids)
    rows = [[A[i][c] for c in cols] for i in ids]
    for name, text in (("10_item_variants.sql", "\n".join(head) + gone + IC.insert("item_template", cols, rows)),
                       ("10_item_variants_revert.sql", "\n".join(head[:2] + ["-- Undo: 10_item_variants.sql", ""]) + gone)):
        with open(os.path.join(d, name), "w", encoding="utf-8", newline="\n") as fh:
            fh.write(text if text.endswith("\n") else text + "\n")
    with open("%s/variant_item_csv_rows_%d.csv" % (LS.OUT, zone), "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(hdr)
        w.writerows(have[i] for i in ids)
    print("10_item_variants.sql: %d items of our own (%s)" % (len(ids), ", ".join("%d %s" % (i, A[i]["name"]) for i in ids[:4])))
    return [i for i in ids if i not in have]


def prune_boxes(zone, d, db):
    """A lockbox must not hold gear without stats. Legion's boxes hold the green pieces of all zones; a piece that is an empty shell
    on this server and that no staged file up to this zone gives a level leaves the box, so that the zone where it drops writes it."""
    path = os.path.join(d, "06_loot.sql")
    with open(path, encoding="utf-8", newline="") as fh:
        text = fh.read()
    rows = [r for r in table_rows(text, "item_loot_template") if not r["Reference"]] if "`item_loot_template`" in text else []
    gear = {r["entry"] for r in chunks(db, "SELECT entry, class, InventoryType, ItemLevel FROM acore_world.item_template WHERE entry IN (%s)",
                                       [r["Item"] for r in rows]) if r["class"] in (2, 4) and r["InventoryType"] and not r["ItemLevel"]}
    for name in os.listdir(d):               # this zone's own values (the earlier zones' are in the query's answer)
        if name.endswith(".sql") and "revert" not in name:
            with open(os.path.join(d, name), encoding="utf-8") as fh:
                gear -= {int(x) for x in re.findall(r"^UPDATE `item_template` SET .* WHERE `entry` = (\d+);", fh.read(), re.M)}
    gone = {(r["Entry"], r["Item"]) for r in rows if r["Item"] in gear}
    if not gone:
        return
    left = {r["Entry"] for r in rows} - {r["Entry"] for r in rows if (r["Entry"], r["Item"]) not in gone}
    assert not left, "boxes that would be empty: %s" % sorted(left)
    at = text.index("INSERT INTO `item_loot_template`")
    end = re.compile(r";[ \t]*\r?$", re.M).search(text, at).end()
    block = text[at:end]
    nl = "\r\n" if "\r\n" in block else "\n"
    keep = []
    for line in block.split(nl):
        m = re.match(r"\((\d+),\s*(\d+),", line)
        if not m or (int(m[1]), int(m[2])) not in gone:
            keep.append(line)
    assert len(block.split(nl)) - len(keep) == len(gone), (len(block.split(nl)), len(keep), len(gone))
    keep[-1] = re.sub(r"[,;]\s*$", ";", keep[-1])
    with open(path, "w", encoding="utf-8", newline="") as fh:
        fh.write(text[:at] + nl.join(keep) + text[end:])
    print("06_loot.sql: %d pieces without stats taken out of %d boxes" % (len(gone), len({b for b, _i in gone})))


def main():
    zone = int(next(a for a in sys.argv[1:] if a.isdigit()))
    d = os.path.join(LS.SQL_DIR, LS.ZONE_DIR[zone])
    shutil.rmtree(STAGE, ignore_errors=True)
    os.makedirs(STAGE)
    LS.PC.query = LS.q
    LS.PC.in_chunks = chunks
    db = PC.connect()
    LS.applied_before(zone, db)
    look, A, hdr, have, lost = gather(db, zone, d)
    tool("p3_rewards_items.py", [os.path.dirname(LS.PANDARIA_TOOLS), STAGE + "/gather.json", STAGE, d, SPELL_DBC])
    lost += ["%d: no Item.csv row" % i for i in variant_files(zone, d, look, A, hdr, have)]
    said = (("Pandaria: %s (map 870, zone %d)", "Broken Isles: %s (map 1220, zone %d)"), ("MoP's", "Legion's"))
    tool("p3_rewards_sql.py", [os.path.dirname(LS.PANDARIA_TOOLS), STAGE, str(zone), LC.ZONES[zone][0], d, "11"],
         ('"quest_template", "ID")\n', '"quest_template", "ID")\nown_i.update(VARIANT)\n'),
         ("Pandaria/tools/p3_rewards_sql.py", "BrokenIsles/tools/legion_rewards.py"), ("Rules: tools/out/band_items_report.md (band", "Rules: (band"),
         ("from MoP's reward package", "from Legion's reward package"), *said[:1], ("NEEDS 02-09", "NEEDS 02-10"), *said[1:])
    tool("p4_loot_items.py", [os.path.dirname(LS.PANDARIA_TOOLS), "%s/loot_items_%d.txt" % (LS.OUT, zone), SPELL_DBC,
                              "%d,%s,%s/band_%d.json,12" % (zone, d, LS.OUT, zone)],
         ("PA-548", "BI-735"), ('"441200 AND 444799 AND', '"441200 AND 447199 AND'), ('"SELECT * FROM `world`.item_template WHERE entry IN (%s)", ids)}',
                                '"SELECT * FROM `legion`.item_template WHERE entry IN (%s)", ids)}\nmop = LI.add_stats(mop)'),
         ("Pandaria/tools/p4_loot_items.py", "BrokenIsles/tools/legion_rewards.py"), *said)
    prune_boxes(zone, d, db)
    db.close()
    for x in lost:
        print("CHECK FAILED:", x)
    return 1 if lost else 0


if __name__ == "__main__":
    sys.exit(main())
