#!/usr/bin/env python3
"""Broken Isles five-mans and raids: the drop lists of Legion's dungeon journal (7.3.5) into the instance's sources. d_build.py calls it.

    .venv/Scripts/python.exe -B -X utf8 d_journal.py 1456 </dev/null        only shows the lists, with what they become

What a boss drops is the journal's list, without artifact relics. Everything else the dump has on a boss (gear, artifact power, items of
quests we do not have) goes; recipes stay. On all other enemies artifact power goes, and quest items without a quest of ours.
One item of the list always drops, two from the last boss (LOOT_COUNT changes that). Quality is at least blue. Levels: d_loot.py.

Names in dungeons/<map>.py, all may be missing:
  JOURNAL     {journal encounter id: who holds the loot}: creature entry, or ("gameobject", entry of the chest). Needed only where the
              journal's name is not the one in BOSSES.
  LOOT_COUNT  {entry: how many items}
  LOOT_KEEP   {item: why}: rows of the dump that stay on bosses and trash
  LOOT_OUT    {item: why}: items that drop nowhere in this instance
"""
import collections
import csv
import sqlite3
import sys

WAGO = "K:/tmp/legion_step0/wago_735/"
ARTIFACT_POWER = "240"                       # SpellEffect.Effect: gives power to an artifact weapon
NOWHERE = {141591: "Technique: Codex of the Tranquil Mind: teaches a tome for changing talents, a spell nobody has here"}
WEAPON, ARMOR, GEM, RECIPE, RELIC = 2, 4, 3, 9, 11


def rows(table):
    with open(WAGO + table + ".csv", encoding="utf-8-sig", newline="") as fh:
        yield from csv.DictReader(fh)


def lists(map_id):
    """[(encounter id, name, [item ids])] in the journal's order"""
    inst = {r["ID"] for r in rows("JournalInstance") if int(r["MapID"]) == map_id and not int(r["Flags"]) & 2}      # 2: world bosses
    enc = sorted((int(r["OrderIndex"]), int(r["ID"]), r["Name_lang"]) for r in rows("JournalEncounter")
                 if r["JournalInstanceID"] in inst and r["DifficultyMask"] != "0")       # 0: a second copy no difficulty shows (Elisande)
    drops = collections.defaultdict(list)
    for r in rows("JournalEncounterItem"):
        drops[int(r["JournalEncounterID"])].append(int(r["ItemID"]))
    return [(e, n, sorted(set(drops[e]))) for _o, e, n in enc]


def holders(S):
    """[(encounter id, name, kind, entry, items)]"""
    names = {n.lower(): e for e, n in S.data.get("BOSSES", {}).items()}
    out = []
    for e, n, items in lists(S.map):
        who = S.data.get("JOURNAL", {}).get(e, names.get(n.lower()))
        if who is None and items:
            print("CHECK FAILED: journal encounter %d %s: nobody in BOSSES has that name, say who in JOURNAL" % (e, n))
            continue
        kind, entry = who if isinstance(who, tuple) else ("creature", who)
        out.append((e, n, kind, entry, items))
    return out


def artifact_power():
    spells = {r["SpellID"] for r in rows("SpellEffect") if r["Effect"] == ARTIFACT_POWER}
    return {int(r["ParentItemID"] if "ParentItemID" in r else r["ItemID"]) for r in rows("ItemEffect") if r["SpellID"] in spells}


def write(S, path, say=print):
    """Into <stage>/db/legion548.sqlite."""
    db = sqlite3.connect(path)
    kind_of = {r[0]: (r[1], r[2]) for r in db.execute("SELECT entry, class, subclass FROM item_template")}
    power, out = artifact_power(), set(S.data.get("LOOT_OUT", {})) | set(NOWHERE)
    ours = {r[0] for r in db.execute("SELECT objectId FROM quest_objective WHERE type = 1 AND questId IN (%s)" %
                                     ",".join(map(str, S.data.get("QUESTS", {}) or {0: 0})))}
    keep = set(S.data.get("LOOT_KEEP", {})) | ours
    gone = collections.Counter()
    for t in ("creature_loot_template", "gameobject_loot_template"):
        for r in db.execute("SELECT rowid, item, ChanceOrQuestChance FROM %s WHERE mincountOrRef > 0" % t).fetchall():
            why = "artifact power" if r[1] in power else "in LOOT_OUT" if r[1] in out else "of a quest we do not have" if r[2] < 0 else None
            if why and r[1] not in keep:
                db.execute("DELETE FROM %s WHERE rowid = ?" % t, (r[0],))
                gone[why] += 1
    who = holders(S)
    last = who[-1][3] if who else 0
    for e, n, kind, entry, items in who:
        t = kind + "_loot_template"
        col = "lootid" if kind == "creature" else "data1"
        got = db.execute("SELECT %s FROM %s_template WHERE entry = ?" % (col, kind), (entry,)).fetchone()
        assert got, ("JOURNAL: no template", kind, entry)
        loot = got[0] or entry
        if got[0] != loot:
            db.execute("UPDATE %s_template SET %s = ? WHERE entry = ?" % (kind, col), (loot, entry))
        for r in db.execute("SELECT rowid, item FROM %s WHERE entry = ?" % t, (loot,)).fetchall():
            if r[1] not in keep and kind_of.get(r[1], (0,))[0] != RECIPE:
                db.execute("DELETE FROM %s WHERE rowid = ?" % t, (r[0],))
                gone["on a boss, not in the journal"] += 1
        relics = [i for i in items if kind_of.get(i) == (GEM, RELIC)]
        lack = [i for i in items if i not in kind_of]
        gear = [i for i in items if i not in relics and i not in lack]
        count = S.data.get("LOOT_COUNT", {}).get(entry, 2 if entry == last else 1)
        db.executemany("INSERT INTO %s (entry, item, ChanceOrQuestChance, lootmode, groupid, mincountOrRef, maxcount) VALUES "
                       "(?, ?, 0, '', ?, 1, 1)" % t, [(loot, i, 1 + k % count) for k, i in enumerate(gear)])
        db.execute("UPDATE item_template SET Quality = 3 WHERE Quality < 3 AND entry IN (%s)" % ",".join(map(str, gear or [0])))
        say("journal %d %s: %d items on %s %d (loot %d), %d at a time; relics left out %d%s" % (
            e, n, len(gear), kind, entry, loot, count, len(relics), "; NOT IN THE SOURCE: %s" % lack if lack else ""))
    say("loot rows taken out: %s" % (dict(gone) or "none"))
    db.commit()
    db.close()


if __name__ == "__main__":
    import d_setup as D
    for x in holders(D.activate(int(sys.argv[1]))):
        print(*x)
