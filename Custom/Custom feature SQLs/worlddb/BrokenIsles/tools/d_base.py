#!/usr/bin/env python3
"""Broken Isles five-mans: the client an instance is added to = the test client of today + the zones + the instances before it.

    import d_base; d_base.build(S)       writes <stage>/looks/base/ and <stage>/looks/client_inv.csv
    import d_base; d_base.install(S)     from then on this process reads the tables of Custom/CSV DBC with those rows in them

The zones' stage (K:/tmp/legion_step1) and the stages of earlier instances are not in the client yet when an instance is made, but they
go in before it. So their rows count as rows of ours and their files as files of the client. Then an instance brings only what is new, and
one look, model or sound has the same number everywhere.

  base/csv/<Table>.csv        our table + the rows staged earlier (ours first). Reading Custom/CSV DBC/<Table>.csv gives this file
  base/client_released.json   the ids of those rows, in the form legion_client_release.py writes: rows that are taken as they are
  client_inv.csv              the client's file list + the staged files; "archive" is the folder of a staged file
Nothing outside the stage is written. An earlier instance counts once its looks are made (looks/dbc_rows/CreatureDisplayInfo.csv).
Tools that cannot be used as they are get a few replaced lines (SWAP), each of which must be found exactly once.
"""
import builtins
import csv
import glob
import json
import os
import re
import subprocess
import sys

import d_setup as D

CSV_DIR = os.path.abspath(os.path.join(D.HERE, "..", "..", "..", "..", "CSV DBC"))
PARTS = ("dbc_closure/stage/csv", "spells/stage/csv", "visuals/dbc_rows", "looks/dbc_rows", "sounds/dbc_rows", "map_rows")
ITEMS = ("out/ladder/ladder_item_csv_rows.csv", "out/variant_item_csv_rows_*.csv")
TREES = ("looks/models/baked", "looks/bakes/stage", "looks/custom/stage", "sounds/client", "visuals/client", "terrain/client")
SKIP = {"Spell", "sounds_later"}        # Spell.csv is big and no looks tool asks it for other spells


def swaps(S):
    """{tool: [(text, new text)]} for d_run.py --base"""
    first = S.num["look"]
    gen = '''("""        b, src = archives.read(*skin_in[sk]), skin_in[sk][0].lower()""", """        if "/" in skin_in[sk][0]:
            with open(skin_in[sk][0] + "/" + sk, "rb") as fh:
                b, src = fh.read(), "baked"
        else:
            b, src = archives.read(*skin_in[sk]), skin_in[sk][0].lower()"""),
           '''
    return {
        "legion_sounds.py": [("KIT_FRESH, STEP_FRESH = 440001, 22001", "KIT_FRESH, STEP_FRESH = %d, %d" % (
            441001 + 500 * S.index, 22301 + 100 * S.index))],
        "run_looks.py": [
            ('MODEL_IDS = os.path.join(HERE, "client_model_ids.json")', 'MODEL_IDS = LOOKS + "/model_ids.json"'),
            ("max([FRESH - 1] + list(LEGION_MODEL_IDS.values()) + [k for k in used_cmd if k < 900000]) + 1",
             "max([%d] + [k for k in list(LEGION_MODEL_IDS.values()) + list(used_cmd) if %d <= k < %d]) + 1" % (first - 1, first, first + 300)),
            ("GEN_FIX = [(", "GEN_FIX = [" + gen + "("),
        ],
        "load_check.py": [
            ('entry", "npcflag"), "entry", other) if f & 2}\n', 'entry", "npcflag"), "entry", other) if f & 2} | DB.quest_givers()\n'),
            ('+ [SS.STAGE + "/out/ladder/ladder_item_csv_rows.csv"]', '+ glob.glob(SS.STAGE + "/out/ladder/*.csv")'),
            ("            miss -= L.have(t, c, miss)\n        elif kind == \"spell\":",
             "            miss -= L.have(t, c, miss) | DB.before_ids(t, c)\n        elif kind == \"spell\":"),
            ('"CreatureID", miss) if i == 1}\n', '"CreatureID", miss) if i == 1} | DB.before_ids("creature_equip_template", "CreatureID")\n'),
            ('            miss -= L.have("spell_dbc", "ID", miss)\n',
             '            miss -= L.have("spell_dbc", "ID", miss) | DB.before_ids("spell_dbc", "ID")\n'),
            ('(r["ScriptName"], "ScriptName set: " + str(r["ScriptName"]))',
             '(r["ScriptName"] and not DB.has_script(r["ScriptName"]), "no such script in the C++ of the stage: " + str(r["ScriptName"]))'),
            ('"SmartGameObjectAI") or r["ScriptName"]:', '"SmartGameObjectAI") or (r["ScriptName"] and not DB.has_script(r["ScriptName"])):'),
            ("            if n not in src:\n", "            if n not in src and not DB.has_script(n):\n"),
            ("import pandaria_common as PC  # noqa: E402\n", "import pandaria_common as PC  # noqa: E402\nimport d_base as DB  # noqa: E402\n"),
        ],
    }


def sources(S):
    """the stages that go into the client before this instance"""
    return [D.JOINT] + [D.stage_of(m) for m in D.before(S.map) if os.path.exists(D.stage_of(m) + "/looks/dbc_rows/CreatureDisplayInfo.csv")]


def rows_tool():
    sys.path.append(os.path.abspath(os.path.join(D.HERE, "..", "..", "Uldum", "tools")))
    from sqlrows_lite import table_rows
    return table_rows


def before_ids(table, column, _seen={}):
    """ids of a table in the SQL that goes in before this instance (zones, earlier instances)"""
    if (table, column) not in _seen:
        import legion_applied as LA
        table_rows = rows_tool()
        out = set()
        paths = LA.files(D.S.zone)
        if table == "spell_dbc":             # an earlier instance's spells stand beside its folder, not in it
            paths += [p for p in (D.stage_of(m) + "/sql/05_spell_dbc.sql" for m in D.before(D.S.map)) if os.path.exists(p)]
        for path in paths:
            with _open(path, encoding="utf-8") as fh:
                text = fh.read()
            if "INTO `%s`" % table in text:
                out |= {r.get(column) for r in table_rows(text, table)}
        _seen[table, column] = out
    return _seen[table, column]


def quest_givers():
    """creatures of the zones that d_instance.py gives the quest giver flag"""
    path = "%s/sql/%s/13_instance.sql" % (D.S.stage, D.S.folder)
    text = _open(path, encoding="utf-8").read() if os.path.exists(path) else ""
    return {int(i) for x in re.findall(r"SET `npcflag` = `npcflag` \| 2 WHERE `entry` IN \(([\d,]+)\)", text) for i in x.split(",")}


def has_script(name, _text=[]):
    """is the script registered in the C++ of this stage or in our source?"""
    if not _text:
        for d, _s, fs in os.walk(D.S.stage + "/cpp"):
            for f in fs:
                if f.endswith((".cpp", ".h")):
                    with _open(d + "/" + f, encoding="utf-8", errors="replace") as fh:
                        _text.append(fh.read())
        _text.append("")
    if any(re.search(r"\b%s\b" % re.escape(name), t) for t in _text):
        return True
    return subprocess.run(["git", "-C", D.HERE, "grep", "-q", "-w", name, "--", ":/src/server/scripts"], stdin=subprocess.DEVNULL).returncode == 0


def _read(path):
    with _open(path, encoding="utf-8-sig", newline="") as fh:
        rows = [r for r in csv.reader(fh) if r]
    return rows


def build(S):
    base = S.stage + "/looks/base"
    os.makedirs(base + "/csv", exist_ok=True)
    for f in glob.glob(base + "/csv/*.csv"):
        os.remove(f)
    files, own = {}, sources(S)
    for s in own:
        for p in PARTS:
            for f in sorted(glob.glob("%s/%s/*.csv" % (s, p))):
                files.setdefault(os.path.basename(f)[:-4], []).append(f)
        for p in ITEMS:
            files.setdefault("Item", []).extend(sorted(glob.glob("%s/%s" % (s, p))))
        if os.path.exists(s + "/looks/custom/CharSections.csv"):
            files.setdefault("CharSections", []).append(s + "/looks/custom/CharSections.csv")
    added, lines = {}, []
    for t in sorted(files):
        shared = "%s/%s.csv" % (CSV_DIR, t)
        if t in SKIP or not os.path.exists(shared):
            continue
        rows = _read(shared)
        head, have = rows[0], {r[0] for r in rows[1:]}
        new = {}
        for f in files[t]:
            got = _read(f)
            if got and not got[0][0].lstrip("-").isdigit():
                if [c.lower() for c in got[0]] != [c.lower() for c in head]:
                    lines.append("other columns, left out: " + f)
                    continue
                got = got[1:]
            for r in got:
                if r[0] not in have and r[0] not in new and len(r) == len(head):
                    new[r[0]] = r
        if new:
            with _open("%s/csv/%s.csv" % (base, t), "w", encoding="utf-8", newline="\n") as fh:
                wr = csv.writer(fh, quoting=csv.QUOTE_ALL, lineterminator="\n")
                wr.writerow(head)
                wr.writerows(rows[1:] + [new[k] for k in sorted(new, key=int)])
            added[t] = sorted(map(int, new))
    with _open(D.HERE + "/client_released.json", encoding="utf-8") as fh:
        released = json.load(fh)
    released["staged before map %d" % S.map] = added
    with _open(base + "/client_released.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump(released, fh, sort_keys=True)
    # files
    with _open(D.JOINT + "/looks/client_inv.csv", encoding="utf-8", errors="replace") as fh:
        text = fh.read()
    if not text.endswith("\n"):
        text += "\n"
    n, seen, out = 0, set(), []
    for root in ["%s/%s" % (s, t) for s in own for t in TREES] + [S.stage + "/terrain/client"]:
        for d, _s, fs in os.walk(root):
            rel = os.path.relpath(d, root).replace("/", "\\")
            for f in fs:
                p = f if rel == "." else rel + "\\" + f
                if p.lower() not in seen:
                    seen.add(p.lower())
                    out.append("%s;%s;%d\n" % (root, p, 1))
                    n += 1
    with _open(S.stage + "/looks/client_inv.csv", "w", encoding="utf-8", newline="\n") as fh:
        fh.write(text + "".join(out))
    print("base of %s: %s" % (S.name, ", ".join(s.rsplit("/", 1)[-1] for s in own)))
    print("  rows added: " + ", ".join("%s %d" % (t, len(v)) for t, v in sorted(added.items())))
    print("  files added: %d" % n)
    for x in lines:
        print("  " + x)


_open = builtins.open


def install(S):
    base, shared = S.stage + "/looks/base", os.path.normcase(CSV_DIR)
    there = {os.path.normcase(os.path.abspath(f)).rsplit(os.sep, 1)[-1] for f in glob.glob(base + "/csv/*.csv")}
    released = os.path.normcase(os.path.join(D.HERE, "client_released.json"))

    def opened(file, mode="r", *a, **kw):
        if isinstance(file, (str, os.PathLike)) and not set(mode) & set("wax+"):
            p = os.path.normcase(os.path.abspath(os.fspath(file)))
            d, f = os.path.split(p)
            if d == shared and f in there:
                file = "%s/csv/%s" % (base, f)
            elif p == released and os.path.exists(base + "/client_released.json"):
                file = base + "/client_released.json"
        return _open(file, mode, *a, **kw)

    builtins.open = opened
