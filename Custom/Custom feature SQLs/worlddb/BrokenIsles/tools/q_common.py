#!/usr/bin/env python3
"""World quests of the Broken Isles, shared part: paths, the zones' staged SQL as a local database, live SELECTs, ground heights.

    python q_common.py snapshot [Azsuna ...]    copy the zones' newest staged SQL into <root>/check/sql and load it
    python q_common.py cover <quest id> ...     which targets of a quest the staged zones have (template, spawns, script)

Nothing of a zone is written: its files are copied, and the copies run into <root>/work/zones.sqlite.
"""
import hashlib
import json
import os
import re
import shutil
import sqlite3
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.environ.get("WQ_ROOT", "K:/tmp/legion_step3/worldquests").replace("\\", "/")
STAGE, CHECK, WORK = ROOT + "/stage", ROOT + "/check", ROOT + "/work"
os.environ.setdefault("LEGION_STAGE", CHECK)
sys.path.insert(0, HERE)
import legion_applied as LA  # noqa: E402

FOLDER = "WorldQuests"
LOOKS = "K:/tmp/legion_step3/looks/rel_worldquests"          # the looks converted for us: client rows, sizes for the server
MAP, PHASE = 1220, 1 << 18                                # bit 18: "has one of today's world quests"
STEP3 = "K:/tmp/legion_step3"
SOURCE = dict.fromkeys(("Azsuna", "Valsharah", "Highmountain", "Stormheim", "Suramar"), "K:/tmp/legion_step1/sql")      # joint stage, since 12-24
AREA = {"Azsuna": 7334, "Valsharah": 7558, "Highmountain": 7503, "Stormheim": 7541, "Suramar": 7637}
HOST = ["ssh", "-C", "-o", "BatchMode=yes", "wowcore@192.168.178.175", "nice mysql -N -B acore_world"]


def live(sql):
    """Rows of a SELECT on the live world database, as lists of text."""
    assert re.match(r"\s*(SELECT|SHOW)\b", sql, re.I) and not re.search(r"\b(INSERT|UPDATE|DELETE|DROP|ALTER|CREATE|REPLACE INTO)\b", sql), sql
    r = subprocess.run(HOST, input=sql.encode("utf-8"), stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    if r.returncode:
        raise SystemExit("live database: " + r.stderr.decode("utf-8", "replace"))
    return [line.split("\t") for line in r.stdout.decode("utf-8").splitlines()]


def columns():
    """{table: [columns]} of the live tables; asked once and kept."""
    path = WORK + "/columns.json"
    if not os.path.exists(path):
        out = {}
        for t, c in live("SELECT table_name, column_name FROM information_schema.columns WHERE table_schema = 'acore_world' "
                         "ORDER BY table_name, ordinal_position"):
            out.setdefault(t, []).append(c)
        json.dump(out, open(path, "w", encoding="utf-8"))
    return json.load(open(path, encoding="utf-8"))


def snapshot(zones=None):
    """Whole copies only: a file whose size or time changes while it is copied is an error."""
    for z in zones or SOURCE:
        src, dst = "%s/%s" % (SOURCE[z], z), "%s/sql/%s" % (CHECK, z)
        names = sorted(f for f in os.listdir(src) if re.match(r"\d\d_.*\.sql$", f))
        before = {f: os.stat("%s/%s" % (src, f))[6:9] for f in names}
        shutil.rmtree(dst, ignore_errors=True)
        os.makedirs(dst)
        for f in names:
            shutil.copy2("%s/%s" % (src, f), "%s/%s" % (dst, f))
        after = {f: os.stat("%s/%s" % (src, f))[6:9] for f in sorted(os.listdir(src)) if re.match(r"\d\d_.*\.sql$", f)}
        if {k: v[:1] + v[2:] for k, v in before.items()} != {k: v[:1] + v[2:] for k, v in after.items()}:
            raise SystemExit("%s: its files are being written, try again" % z)
    for f in ("03_creature_model_info.sql", "04_band_ladder.sql", "05_spell_dbc.sql"):
        src = SOURCE["Suramar" if f[:2] == "05" else "Azsuna"]
        shutil.copy2("%s/%s" % (src, f), "%s/sql/%s" % (CHECK, f))


def staged_paths():
    out = [CHECK + "/sql/04_band_ladder.sql", CHECK + "/sql/03_creature_model_info.sql"]
    for z in SOURCE:
        d = "%s/sql/%s" % (CHECK, z)
        if os.path.isdir(d):
            out += [d + "/" + f for f in sorted(os.listdir(d)) if re.match(r"\d\d_.*(?<!_revert)\.sql$", f)]
    return out


class Zones:
    """The staged rows of all five zones: .q(sql) -> list of dicts."""

    def __init__(self):
        cols, paths, h = columns(), staged_paths(), hashlib.md5(b"q1")
        for p in paths:
            h.update(p.encode() + open(p, "rb").read())
        db = WORK + "/zones.sqlite"
        if os.path.exists(db):
            con = sqlite3.connect(db)
            try:
                same = con.execute("SELECT v FROM _key").fetchone()[0] == h.hexdigest()
            except sqlite3.OperationalError:
                same = False
            con.close()
            if not same:
                os.remove(db)
        fresh = not os.path.exists(db)
        self.con = sqlite3.connect(db)
        if fresh:
            a = LA.Applied.__new__(LA.Applied)
            a.columns, a.key = (lambda t: cols[t]), h.hexdigest()
            a.build(self.con, paths)
        self.con.row_factory = lambda cur, row: {d[0]: v for d, v in zip(cur.description, row)}
        self.tables = {r["name"] for r in self.con.execute("SELECT name FROM sqlite_master WHERE type = 'table'")}

    def q(self, sql, *args):
        return self.con.execute(sql, args).fetchall()

    def one(self, table, key, value):
        r = self.q("SELECT * FROM `%s` WHERE `%s` = ?" % (table, key), value)
        return r[0] if r else None


def survey():
    return {int(k): dict(q, id=int(k)) for k, q in json.load(open(STAGE + "/out/wq_survey.json", encoding="utf-8")).items()}


def cover(ids):
    z, s = Zones(), survey()
    for i in ids:
        q = s[i]
        print("# %d %s [%s] %s%s" % (i, q["title"], q["zone"], q["kind"], "" if q["timed"] else " NOT TIMED"))
        for g in q["goals"]:
            print("   goal %s" % {k: v for k, v in g.items() if k in ("type", "id", "n", "flags", "weight", "text", "name")})
            tab = "gameobject" if g["type"] == 2 else "creature"
            ents = {(tab, g["id"])} if g["type"] in (0, 2, 3) else set()
            for e in g.get("by") or {}:                      # "c<loot id>" / "g<loot id>": who drops the item
                if e[0] in "cg":
                    t = {"c": "creature", "g": "gameobject"}[e[0]]
                    ents |= {(t, r["entry"]) for r in z.q("SELECT entry FROM `%s_template` WHERE `%s` = ?" % (
                        t, "lootid" if e[0] == "c" else "Data1"), int(e[1:]))} or {(t, int(e[1:]))}
                else:
                    ents.add((tab, int(e)))
            for tab, e in sorted(ents):
                t = z.one(tab + "_template", "entry", e)
                n = z.q("SELECT COUNT(*) n, GROUP_CONCAT(DISTINCT phaseMask) p FROM `%s` WHERE id = ?" % tab, e)[0]
                src = (g.get("by") or {}).get(str(e)) or {}
                sai = z.q("SELECT COUNT(*) n FROM smart_scripts WHERE entryorguid = ? AND source_type = ?", e, 0 if tab == "creature" else 1)[0]["n"]
                print("      %-9s %d %-38s staged %d (phase %s) source %s%s sai %d" % (
                    tab, e, (t or {}).get("name") or "-- no template", n["n"], n["p"], src,
                    " L%s-%s r%s f%s" % (t["minlevel"], t["maxlevel"], t["rank"], t["faction"]) if t and tab == "creature" else
                    " type %s" % t["type"] if t else "", sai))


# ---- the language of the quest files (q_<zone>.py) --------------------------------------------------------------------
PAST = {"Slay": "slain", "Destroy": "destroyed", "Break": "broken", "Take": "taken", "Open": "opened", "Collapse": "collapsed",
        "Close": "closed", "Revive": "revived", "Collect": "collected", "Smash": "smashed", "Wake": "woken", "Free": "freed",
        "Burn": "burned", "Crush": "crushed", "Restore": "restored", "Defeat": "defeated", "Pluck": "plucked", "Shatter": "shattered",
        "Cut": "cut", "Topple": "toppled", "Recover": "recovered", "Erase": "erased", "Light": "lit", "Gather": "gathered"}


def kill(n, verb, what, entries, **o):
    """n of these enemies in any mix. big: elites; minus: things with little health; at: other places; new: a template of ours."""
    return dict(o, kind="kill", n=n, verb=verb, what=what, entries=entries)


def one(entry, **o):
    """one enemy with a name; the=True: "kill the ..." """
    return dict(o, kind="one", n=1, entries=[entry])


def use(n, verb, what, look, **o):
    """n objects to click: look = the entry of a staged object, or (name, display, size) with at = where"""
    return dict(o, kind="use", n=n, verb=verb, what=what, look=look)


def talk(n, verb, what, entries=(), **o):
    """n friendly ones to speak to; say = what the player reads then"""
    return dict(o, kind="talk", n=n, verb=verb, what=what, entries=list(entries))


def field(i, title, place, offer, reward, *goals):
    return dict(id=i, title=title, place=place, offer=offer, reward=reward, goals=list(goals), kind="field")


def bounty(i, title, place, entry, offer, reward, **o):
    return dict(id=i, title=title, place=place, offer=offer, reward=reward, goals=[one(entry, tier="wanted", **o)], kind="wanted")


def danger(i, title, place, entry, offer, reward, **o):
    return dict(id=i, title=title, place=place, offer=offer, reward=reward, goals=[one(entry, tier="danger", **o)], kind="danger")


if __name__ == "__main__":
    for d in (WORK, STAGE + "/sql/" + FOLDER, CHECK + "/sql", CHECK + "/sim"):
        os.makedirs(d, exist_ok=True)
    if sys.argv[1:2] == ["snapshot"]:
        snapshot(sys.argv[2:] or None)
        z = Zones()
        print({t: z.q("SELECT COUNT(*) n FROM `%s`" % t)[0]["n"] for t in ("creature_template", "gameobject_template", "creature", "gameobject", "quest_template", "smart_scripts")})
    elif sys.argv[1:2] == ["cover"]:
        cover([int(x) for x in sys.argv[2:]])
    else:
        print(__doc__)
