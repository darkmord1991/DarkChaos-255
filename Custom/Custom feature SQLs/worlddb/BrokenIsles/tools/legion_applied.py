#!/usr/bin/env python3
"""Broken Isles: the staged SQL of the zones that go live before this one, as if it were applied.

Pandaria's importer was written for zones that went live one after the other: a later zone finds the items, objects, quests and
loot tables of the earlier ones in acore_world, uses them and leaves them alone. Here nothing is applied yet. So the staged
files of the earlier zones run into a local SQLite file, and legion_setup.q() asks that file along with the live database.

    db = Applied(zone, columns)      columns(table) -> [column names] of the live table
    db.key                           changes when one of the files changes
    db.ask(sql) -> rows              the same SELECT on the staged rows, or [] when it names none of their tables
"""
import hashlib
import os
import re
import sqlite3

import legion_zones as LZ
from legion_common import STAGE

SQL = STAGE + "/sql"
TEXT = re.compile(r"'(?:[^'\\]|''|\\.)*'", re.S)
STATEMENT = re.compile(r"(?:[^';]|'(?:[^'\\]|''|\\.)*')+;", re.S)
ESC = {"n": "\n", "r": "\r", "t": "\t", "0": "\0", "Z": "\x1a"}


def literal(m):
    """A MySQL string literal for SQLite, which has no backslash escapes."""
    if "\\" not in m.group():
        return m.group()
    s = re.sub(r"\\(.)", lambda x: ESC.get(x.group(1), x.group(1)), m.group()[1:-1].replace("''", "'"), flags=re.S)
    return "'" + s.replace("'", "''") + "'"


def files(zone):
    """The gear ladder and the staged files of the zones before this one, in the order they will be applied."""
    out = [p for p in (SQL + "/04_band_ladder.sql",) if os.path.exists(p)]
    for z in LZ.ORDER[:LZ.ORDER.index(zone)]:
        d = "%s/%s" % (SQL, LZ.FOLDER[z])
        if os.path.isdir(d):
            out += [d + "/" + f for f in sorted(os.listdir(d)) if re.match(r"\d\d_.*(?<!_revert)\.sql$", f)]
    return out


class Applied:
    def __init__(self, zone, columns):
        self.columns, self.con, h = columns, None, hashlib.md5(b"2")
        paths = files(zone)
        for p in paths:
            with open(p, "rb") as fh:
                h.update(os.path.basename(p).encode() + fh.read())
        self.key = h.hexdigest() if paths else "none"
        self.tables = set()
        if not paths:
            return
        path = "%s/out/applied_%d.sqlite" % (STAGE, zone)
        con = sqlite3.connect(path)
        try:
            old = con.execute("SELECT v FROM _key").fetchone()
        except sqlite3.OperationalError:
            old = None
        if not old or old[0] != self.key:
            con.close()
            os.remove(path)
            con = sqlite3.connect(path)
            self.build(con, paths)
        self.con = con
        self.tables = {r[0].lower() for r in con.execute("SELECT name FROM sqlite_master WHERE type = 'table'")}
        con.row_factory = lambda cur, row: {d[0]: v for d, v in zip(cur.description, row)}

    def table(self, con, t):
        con.execute("CREATE TABLE IF NOT EXISTS `%s` (%s)" % (t, ", ".join("`%s`" % c for c in self.columns(t))))

    def build(self, con, paths):
        con.execute("PRAGMA journal_mode=OFF")
        con.execute("PRAGMA synchronous=OFF")
        made = set()
        for p in paths:
            with open(p, encoding="utf-8") as fh:
                text = re.sub(r"^--.*\n", "", fh.read(), flags=re.M)
            for m in STATEMENT.finditer(text):
                s = m.group().strip()
                if re.match(r"(?:SET @|PREPARE |EXECUTE |DEALLOCATE )", s):      # what a file counts or asks when it is applied
                    continue
                s = re.sub(r"^\(@\w+ \+ (\d+),", r"(\1,", s, flags=re.M)
                t = re.match(r"(?:DELETE FROM|INSERT INTO|REPLACE INTO|UPDATE) `(\w+)`", s)
                if not t:
                    raise SystemExit("%s: a statement legion_applied.py does not know: %s" % (p, s[:120]))
                if t.group(1) not in made:
                    self.table(con, t.group(1))
                    made.add(t.group(1))
                con.execute(TEXT.sub(literal, s) if "\\" in s else s)
        for t in sorted(made):
            key = self.columns(t)[0]
            con.execute("CREATE INDEX `ix_%s` ON `%s` (`%s`)" % (t, t, key))
        con.execute("CREATE TABLE _key (v TEXT)")
        con.execute("INSERT INTO _key VALUES (?)", (self.key,))
        con.commit()

    def ask(self, sql):
        if not self.con:
            return []
        named = set(re.findall(r"acore_world`?\.`?(\w+)", sql))
        if not {t.lower() for t in named} & self.tables:
            return []
        for t in named:                      # a table none of the files names is an empty one
            if t.lower() not in self.tables:
                self.table(self.con, t)
                self.tables.add(t.lower())
        return self.con.execute(re.sub(r"`?acore_world`?\.", "", sql)).fetchall()


def join(sql, live, mine):
    """Live rows and staged rows as one answer: counts add up, a staged row takes the place of the live one with its key."""
    if not mine:
        return live
    if re.match(r"\s*SELECT\s+(?:COUNT\(|\(SELECT COUNT\()", sql, re.I) and len(live) == 1 and len(mine) == 1 and len(mine[0]) == 1:
        k = next(iter(mine[0]))
        return [{k: int(live[0][k] or 0) + int(mine[0][k] or 0)}]
    k = next(iter(mine[0]))
    if k in ("entry", "ID", "Id") and re.match(r"\s*SELECT \* FROM", sql, re.I):
        have = {r[k] for r in mine}
        return [r for r in live if r[k] not in have] + mine
    return live + [r for r in mine if r not in live]
