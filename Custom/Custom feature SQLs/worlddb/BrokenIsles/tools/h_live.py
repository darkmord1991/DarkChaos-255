#!/usr/bin/env python3
"""Dalaran hub (map 1220, area 7502): a local copy of the live rows the hub is made from. Reads only.

    python h_live.py            the live world database -> <stage>/db/live1413.sqlite (about 20 s)

Taken: everything that hangs on the spawns of the guild house map 1413 (Legion's Dalaran), and the hub rows of the maps
745 and 870 to compare with. The live server is only asked with SELECT, in small pieces.
"""
import os
import sqlite3
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.abspath(os.path.join(HERE, "..", "..", "Pandaria", "tools"))]
import pandaria_common as PC  # noqa: E402
from legion_common import STAGE  # noqa: E402

DB = STAGE + "/db/live1413.sqlite"
MAPS = (1413, 745, 870)
EXTRA = {28958, 29195, 29703, 3500151}                  # further templates h_dalaran.py copies from
EXTRA_GO = {190960, 191006, 191007, 191008, 191009, 191010, 191011, 191012, 191013, 191014, 193604, 193772, 191164, 4100165}


def main():
    if os.path.exists(DB):
        os.remove(DB)
    live, con = PC.connect(), sqlite3.connect(DB)
    done = {}

    def put(table, rows):
        if not rows:
            return
        cols = list(rows[0])
        if table not in done:
            con.execute("CREATE TABLE `%s` (%s)" % (table, ", ".join("`%s`" % c for c in cols)))
            done[table] = 0
        con.executemany("INSERT INTO `%s` VALUES (%s)" % (table, ",".join("?" * len(cols))),
                        [[str(v) if type(v).__name__ in ("Decimal", "datetime") else v for v in r.values()] for r in rows])
        done[table] += len(rows)

    def by(table, key, ids, name=None):
        rows = PC.in_chunks(live, "SELECT * FROM `%s` WHERE `%s` IN (%%s)" % (table, key), ids, 1500)
        put(name or table, rows)
        return rows

    cr, go = [], []
    for m in MAPS:
        for t, out in (("creature", cr), ("gameobject", go)):
            rows = PC.query(live, "SELECT * FROM `%s` WHERE `map` = %d" % (t, m))
            put(t, rows)
            out += rows if m == 1413 else [dict(r, _other=1) for r in rows]
    mine = [r for r in cr if "_other" not in r]
    gmine = [r for r in go if "_other" not in r]
    guid, gguid = [r["guid"] for r in mine], [r["guid"] for r in gmine]
    ent, gent = {r["id"] for r in cr} | EXTRA, {r["id"] for r in go} | EXTRA_GO
    addon = by("creature_addon", "guid", guid)
    by("gameobject_addon", "guid", gguid)
    ct = by("creature_template", "entry", ent)
    gt = by("gameobject_template", "entry", gent)
    m_ent, m_gent = {r["id"] for r in mine} | EXTRA, {r["id"] for r in gmine} | EXTRA_GO
    tad = by("creature_template_addon", "entry", m_ent)
    by("gameobject_template_addon", "entry", m_gent)
    model = by("creature_template_model", "CreatureID", ent)
    by("creature_model_info", "DisplayID", {r["CreatureDisplayID"] for r in model})
    by("creature_template_movement", "CreatureId", m_ent)
    by("creature_template_spell", "CreatureID", m_ent)
    by("creature_equip_template", "CreatureID", m_ent)
    by("npc_vendor", "entry", ent)
    cdt = by("creature_default_trainer", "CreatureId", ent)
    by("trainer", "Id", {r["TrainerId"] for r in cdt})
    by("creature_text", "CreatureID", m_ent)
    for t in ("creature_queststarter", "creature_questender"):
        by(t, "id", ent)
    for t in ("gameobject_queststarter", "gameobject_questender"):
        by(t, "id", m_gent)
    by("pool_creature", "guid", guid)
    by("pool_gameobject", "guid", gguid)
    by("game_event_creature", "guid", guid)
    by("game_event_gameobject", "guid", gguid)
    by("creature_formations", "memberGUID", guid)
    by("npc_spellclick_spells", "npc_entry", m_ent)
    by("waypoint_data", "id", [r["path_id"] for r in addon + tad])
    ss = PC.in_chunks(live, "SELECT * FROM smart_scripts WHERE source_type = 0 AND entryorguid IN (%s)", m_ent, 1500)
    ss += PC.in_chunks(live, "SELECT * FROM smart_scripts WHERE source_type = 1 AND entryorguid IN (%s)", m_gent, 1500)
    ss += PC.in_chunks(live, "SELECT * FROM smart_scripts WHERE source_type = 0 AND -entryorguid IN (%s)", guid, 1500)
    ss += PC.in_chunks(live, "SELECT * FROM smart_scripts WHERE source_type = 1 AND -entryorguid IN (%s)", gguid, 1500)
    ss += PC.in_chunks(live, "SELECT * FROM smart_scripts WHERE source_type = 9 AND entryorguid DIV 100 IN (%s)", m_ent, 1500)
    put("smart_scripts", ss)
    menus = {r["gossip_menu_id"] for r in ct} | {r["Data3"] for r in gt if r["type"] == 2} | {r["Data19"] for r in gt if r["type"] == 10}
    seen = set()
    while menus - seen - {0}:
        ask = menus - seen - {0}
        seen |= ask
        put("gossip_menu", PC.in_chunks(live, "SELECT * FROM gossip_menu WHERE MenuID IN (%s)", ask, 1500))
        o = PC.in_chunks(live, "SELECT * FROM gossip_menu_option WHERE MenuID IN (%s)", ask, 1500)
        put("gossip_menu_option", o)
        menus |= {r["ActionMenuID"] for r in o}
    txt = {r[0] for r in con.execute("SELECT TextID FROM gossip_menu")}
    by("npc_text", "ID", txt)
    by("points_of_interest", "ID", {r[0] for r in con.execute("SELECT ActionPoiID FROM gossip_menu_option")})
    put("conditions", PC.in_chunks(live, "SELECT * FROM conditions WHERE SourceTypeOrReferenceId IN (14, 15) AND SourceGroup IN (%s)", seen, 1500))
    put("conditions", PC.in_chunks(live, "SELECT * FROM conditions WHERE SourceTypeOrReferenceId IN (22, 23) AND (SourceEntry IN (%s))",
                                   set(m_ent) | set(m_gent), 1500))
    put("columns", PC.query(live, "SELECT TABLE_NAME t, COLUMN_NAME c, COLUMN_KEY k, ORDINAL_POSITION p FROM information_schema.COLUMNS "
                                  "WHERE TABLE_SCHEMA = 'acore_world'"))
    con.commit()
    print("\n".join("%-28s %6d" % kv for kv in done.items()))


if __name__ == "__main__":
    main()
