#!/usr/bin/env python3
"""Reads what the journal needs from the live world database (read only, low priority, over ssh) into WORK/raw*.txt.

    python -I ej_fetch.py </dev/null
"""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ej_common as C

HOST = "wowcore@192.168.178.175"
MYSQL = "nice mysql -q -B %s acore_world -e \"%s\""
MAPS = ",".join(str(m) for m in sorted(set(C.MAPS) | {669, 819, 820, 821, 822, 823, 824, 825, 2296, 2921}))


def ask(path, parts):
    script = "\n".join(parts).encode()
    with open(C.WORK + path, "wb") as fh:
        subprocess.run(["ssh", "-o", "BatchMode=yes", HOST, "bash -s"], input=script, stdout=fh, check=True, timeout=120)


def query(name, sql):
    return "echo '@@%s'; %s" % (name, MYSQL % ("", sql.replace("`", "\\`")))


def id_lists(name, sql, ids, size=4000):
    ids = sorted(ids)
    out = ["echo '@@%s'" % name]
    for i in range(0, max(len(ids), 1), size):
        out.append(MYSQL % ("-N" if i else "", sql.replace("`", "\\`") % ",".join(map(str, ids[i:i + size]))))
    return "\n".join(out)


def sql_text(names):
    return ",".join("'" + n.replace("\\", "\\\\").replace("'", "\\'") + "'" for n in names)


def main():
    ask("raw1.txt", [
        query("ie", "SELECT entry, creditType, creditEntry, comment FROM instance_encounters"),
        query("spawn", "SELECT DISTINCT c.map, c.id, t.name, t.`rank` rk FROM creature c JOIN creature_template t ON t.entry = c.id "
                       "WHERE c.map IN (%s) AND t.name <> ''" % MAPS),
        query("place", "SELECT c.map, c.id, ROUND(c.position_x, 1) x, ROUND(c.position_y, 1) y, ROUND(c.position_z, 1) z FROM creature c "
                       "JOIN creature_template t ON t.entry = c.id WHERE c.map IN (%s) AND (t.lootid <> 0 OR t.`rank` IN (1, 3))" % MAPS),
        query("chest", "SELECT DISTINCT g.map, g.id, g.spawnMask FROM gameobject g JOIN gameobject_template t ON t.entry = g.id "
                       "WHERE t.type = 3 AND t.data1 <> 0 AND g.map IN (%s)" % MAPS),
        query("go", "SELECT entry, name, data1 FROM gameobject_template WHERE type = 3 AND data1 <> 0"),
        query("access", "SELECT map_id, difficulty, min_level FROM dungeon_access_template"),
    ])
    first = C.answers("raw1.txt")

    # every creature that bears the name of a boss, of a boss's companion or of a creature in an ability list
    inst = {r["ID"] for r in C.rows("JournalInstance") if int(r["MapID"]) in C.MAPS or int(r["ID"]) in C.WORLD_BOSSES}
    enc = {r["ID"]: r["Name_lang"] for r in C.rows("JournalEncounter") if r["JournalInstanceID"] in inst}
    names = set(enc.values()) | set(C.ALIAS.values())
    names |= {r["Name_lang"] for r in C.rows("JournalEncounterCreature") if r["JournalEncounterID"] in enc}
    names |= {r["Title_lang"] for r in C.rows("JournalEncounterSection")
              if r["JournalEncounterID"] in enc and int(r["IconCreatureDisplayInfoID"])}
    names = sorted(n for n in names if n and all(32 <= ord(c) < 127 for c in n))
    credit = {int(r["creditEntry"]) for r in first["ie"] if r["creditType"] == "0"}
    ask("raw2.txt", [
        "echo '@@named'\n" + "\n".join(
            MYSQL % ("-N" if i else "", ("SELECT entry, name, lootid, difficulty_entry_1 d1, difficulty_entry_2 d2, difficulty_entry_3 d3, "
                                         "\\`rank\\` rk FROM creature_template WHERE name IN (%s)" % sql_text(names[i:i + 400])))
            for i in range(0, len(names), 400))])
    named = C.answers("raw2.txt")["named"]
    ids = credit | {int(r["entry"]) for r in named} | {int(r["id"]) for r in first["spawn"]}
    ids |= {int(r[d]) for r in named for d in ("d1", "d2", "d3")}
    ids.discard(0)
    ask("raw3.txt", [id_lists("tmpl", "SELECT entry, name, lootid, difficulty_entry_1 d1, difficulty_entry_2 d2, difficulty_entry_3 d3, "
                                      "`rank` rk FROM creature_template WHERE entry IN (%s)", ids)])
    tmpl = C.answers("raw3.txt")["tmpl"]
    more = {int(r[d]) for r in tmpl for d in ("d1", "d2", "d3")} - ids - {0}
    loots = {int(r["lootid"]) for r in tmpl + named} - {0}
    ask("raw4.txt", [
        id_lists("tmpl2", "SELECT entry, name, lootid, 0 d1, 0 d2, 0 d3, `rank` rk FROM creature_template WHERE entry IN (%s)", more or {0}),
        id_lists("model", "SELECT CreatureID, CreatureDisplayID, Idx FROM creature_template_model WHERE CreatureID IN (%s)", ids | more)])
    loots |= {int(r["lootid"]) for r in C.answers("raw4.txt")["tmpl2"]} - {0}
    chests = {int(r["data1"]) for r in first["go"]}
    cols = "SELECT Entry, Item, Reference, Chance, QuestRequired q FROM %s_loot_template"
    ask("raw5.txt", [id_lists("cl", cols % "creature" + " WHERE Entry IN (%s)", loots),
                     id_lists("gl", cols % "gameobject" + " WHERE Entry IN (%s)", chests), query("rl", cols % "reference")])
    loot = C.answers("raw5.txt")
    items = {int(r["Item"]) for t in ("cl", "gl", "rl") for r in loot[t] if r["Reference"] == "0"}
    ask("raw6.txt", [id_lists("item", "SELECT entry, name, class, subclass, Quality, InventoryType inv, AllowableClass ac, ItemLevel il, "
                                      "RequiredLevel rl FROM item_template WHERE entry IN (%s)", items)])
    done = C.answers("raw1.txt", "raw2.txt", "raw3.txt", "raw4.txt", "raw5.txt", "raw6.txt")
    print(", ".join("%s %d" % (k, len(v)) for k, v in done.items()))


if __name__ == "__main__":
    main()
