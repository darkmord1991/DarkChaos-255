#!/usr/bin/env python3
"""Broken Isles: the client table rows of all parts as ONE staged set, checked against today's shared tables. Staged only.

    python legion_client_rows.py [--compile]      -> K:/tmp/legion_step1/client_rows/<Table>.csv (header + new rows) + report.md

Every part writes its own folder (PARTS). Some hold whole tables, some only new rows; taken is every row whose id
Custom/CSV DBC does not have now. An error is
  * one id with two different rows from two parts,
  * an id that Custom/CSV DBC has with other values (another session took it, or a part changed an existing row),
  * a reference (REFS) that neither the shared tables nor this set can answer,
  * a staged item_template row without its Item row: the server drops such an item.
Rows of our zones that legion_client_release.py or p1_client_rows.py has already put into Custom/CSV DBC stay in the set (the joint stage only):
a server release needs them all the same. Where the stage has other values than the shared table now, the stage's row counts (but for looks of creatures
and items, CLIENT_WINS: there the mended row of the client counts), and the
ids are listed in client_rows/released_changed.csv: the test client and the shared table still have the old row.
--compile builds shared + new rows of every table but Spell into client_rows/dbc and reads the row count back.
Run it again right before the gate: the shared tables grow every day.
"""
import csv
import glob
import json
import os
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor

from legion_common import STAGE

HERE = os.path.dirname(os.path.abspath(__file__))
CSV_DIR = os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", "CSV DBC"))
OUT = STAGE + "/client_rows"
RELEASED = defaultdict(set)                  # table -> ids of the five zones and Dalaran that are in the shared tables from us
if STAGE.replace("\\", "/").rstrip("/") == "K:/tmp/legion_step1":
    with open(os.path.join(HERE, "client_released.json"), encoding="utf-8") as _fh:
        for _z, _tables in json.load(_fh).items():
            if _z in ("7334", "7558", "7503", "7541", "7637", "7502"):
                for _t, _ids in _tables.items():
                    RELEASED[_t].update(map(str, _ids))
CLIENT_WINS = ("CreatureDisplayInfo", "ItemDisplayInfo")     # released rows of these were mended by hand (FILL in legion_client_release.py): the shared row counts
_staged = STAGE + "/out/staged_ids.json"                     # the spells the stage calls its own; spells/stage/csv holds older copies of other sessions' rows, too
OWN_SPELLS = None
if os.path.exists(_staged):
    with open(_staged, encoding="utf-8") as _fh:
        OWN_SPELLS = set(map(str, json.load(_fh).get("spells", ()))) or None
CSV2WDBC = "K:/Dark-Chaos/wow.export-main/tools/csv2wdbc.py"
PARTS = [("closure", STAGE + "/dbc_closure/stage/csv/*.csv"), ("spells", STAGE + "/spells/stage/csv/*.csv"),
         ("visuals", STAGE + "/visuals/dbc_rows/*.csv"), ("looks", STAGE + "/looks/dbc_rows/*.csv"),
         ("sounds", STAGE + "/sounds/dbc_rows/*.csv"), ("map", STAGE + "/map_rows/*.csv"),
         ("ladder", STAGE + "/out/ladder/ladder_item_csv_rows.csv"), ("variants", STAGE + "/out/variant_item_csv_rows_*.csv")]
# table, column pattern -> table it points at
REFS = [("CreatureDisplayInfo", "ModelID", "CreatureModelData"), ("CreatureDisplayInfo", "SoundID", "CreatureSoundData"),
        ("CreatureDisplayInfo", "ExtendedDisplayInfoID", "CreatureDisplayInfoExtra"),
        ("CreatureDisplayInfo", "NPCSoundID", "NPCSounds"), ("CreatureModelData", "SoundID", "CreatureSoundData"),
        ("CreatureDisplayInfoExtra", r"NPCItemDisplay_\d+", "ItemDisplayInfo"), ("Item", "DisplayInfoID", "ItemDisplayInfo"),
        ("Vehicle", r"SeatID_?\d+", "VehicleSeat"), ("FactionTemplate", "Faction", "Faction"),
        ("Spell", r"SpellVisualID_\d", "SpellVisual"), ("Spell", "SpellIconID", "SpellIcon"),
        ("Spell", "CastingTimeIndex", "SpellCastTimes"), ("SpellVisual", r".*Kit$", "SpellVisualKit"),
        ("SpellVisual", "MissileModel", "SpellVisualEffectName"), ("SpellVisual", "MissileMotion", "SpellMissileMotion"),
        ("SpellVisualKitModelAttach", "ParentSpellVisualKitID", "SpellVisualKit"),
        ("SpellVisualKitModelAttach", "SpellVisualEffectNameID", "SpellVisualEffectName")]


def table(path):
    with open(path, encoding="utf-8-sig", newline="") as fh:
        rd = csv.reader(fh)
        head = next(rd)
        return head, {r[0]: r for r in rd if r}


def same(a, b):
    def v(x):
        try:
            return float(x)
        except ValueError:
            return x
    return len(a) == len(b) and all(x == y or v(x) == v(y) for x, y in zip(a, b))


def main():
    os.makedirs(OUT, exist_ok=True)
    files = defaultdict(list)
    for part, pat in PARTS:
        for p in sorted(glob.glob(pat)):
            if part not in ("ladder", "variants") and not os.path.exists("%s/%s" % (CSV_DIR, os.path.basename(p))):
                print("no table of that name, left out:", p)
                continue
            files["Item" if part in ("ladder", "variants") else os.path.basename(p)[:-4]].append((part, p))
    refs = {t for a, _c, b in REFS for t in (a, b)}
    with ThreadPoolExecutor(8) as ex:
        names = sorted(set(files) | refs)
        shared = dict(zip(names, ex.map(lambda t: table("%s/%s.csv" % (CSV_DIR, t)), names)))
    new, errors, other, md = {}, [], [], ["# Broken Isles: staged client rows", "", "| Table | New rows | By part |", "|---|---|---|"]
    for t in sorted(files):
        head, have = shared[t]
        got, by = {}, Counter()
        for part, p in files[t]:
            with open(p, encoding="utf-8-sig", newline="") as fh:
                rows = [r for r in csv.reader(fh) if r]
            if not rows[0][0].lstrip("-").isdigit():
                if [c.lower() for c in rows[0]] != [c.lower() for c in head]:
                    errors.append("%s of %s: other columns than Custom/CSV DBC" % (t, part))
                    continue
                rows = rows[1:]
            changed = []
            for r in rows:
                if len(r) != len(head):
                    errors.append("%s %s of %s: %d columns, not %d" % (t, r[0], part, len(r), len(head)))
                elif r[0] in have and r[0] not in RELEASED[t]:
                    if part == "map" and same(r, have[r[0]]):
                        got[r[0]] = r            # the map's rows went into the shared tables with the terrain
                        by["map, released"] += 1
                    elif t == "Spell" and OWN_SPELLS and r[0] not in OWN_SPELLS:
                        by["left alone, another session's"] += not same(r, have[r[0]])
                    elif not same(r, have[r[0]]):
                        changed.append(r[0])
                elif r[0] not in got:
                    if r[0] in have and t in CLIENT_WINS:
                        r = have[r[0]]
                    got[r[0]] = r
                    by[part] += 1
                    if r[0] in have and not same(r, have[r[0]]):
                        other.append((t, r[0], part))
                elif not same(r, got[r[0]]) and not (r[0] in have and t in CLIENT_WINS):
                    errors.append("%s %s: %s has another row than an earlier part" % (t, r[0], part))
            if changed:
                errors.append("%s of %s: %d ids are in Custom/CSV DBC with other values: %s" % (
                    t, part, len(changed), changed[:12]))
        for i in RELEASED[t] & set(have) - set(got):
            got[i] = have[i]
            by["released, taken as it is"] += 1
        new[t] = got
        with open("%s/%s.csv" % (OUT, t), "w", encoding="utf-8", newline="\n") as fh:
            wr = csv.writer(fh, quoting=csv.QUOTE_ALL, lineterminator="\n")
            wr.writerow(head)
            wr.writerows(got[k] for k in sorted(got, key=int))
        md.append("| %s | %d | %s |" % (t, len(got), ", ".join("%s %d" % x for x in by.items()) or "-"))
    checked = 0
    for t, pat, to in REFS:
        head = shared[t][0]
        cols = [i for i, c in enumerate(head) if re.fullmatch(pat, c)]
        if not cols:
            errors.append("REFS: %s has no column %s" % (t, pat))
        lost = Counter()
        for r in new.get(t, {}).values():
            for i in cols:
                v = r[i]
                if v in ("", "0", "4294967295") or v.startswith("-"):      # below 0: "none" or a weapon slot
                    continue
                checked += 1
                if v not in shared[to][1] and v not in new.get(to, {}):
                    lost[v] += 1
        if lost:
            errors.append("%s.%s -> %s: %d ids without a row: %s" % (t, pat, to, len(lost), sorted(lost, key=int)[:15]))
    items = set()
    for p in glob.glob(STAGE + "/sql/**/*.sql", recursive=True):
        if os.path.basename(p).startswith("undo") or p.endswith("_revert.sql"):
            continue
        with open(p, encoding="utf-8") as fh:
            for block in re.findall(r"INSERT INTO `item_template` [^\n]*VALUES\n(.*?);\n", fh.read(), re.S):
                items.update(re.findall(r"^\((\d+),", block, re.M))
    lack = sorted((i for i in items if i not in shared["Item"][1] and i not in new.get("Item", {})), key=int)
    if lack:
        errors.append("item_template rows without an Item row: %d: %s" % (len(lack), lack[:12]))
    with open(OUT + "/released_changed.csv", "w", encoding="utf-8", newline="\n") as fh:
        fh.writelines("%s,%s,%s\n" % x for x in [("table", "id", "part")] + other)
    md += ["", "Released rows with other values now (released_changed.csv): %d %s" % (len(other), dict(Counter(x[0] for x in other)))]
    md += ["", "References checked: %d. Staged items checked: %d." % (checked, len(items)), "", "Errors: %d" % len(errors)]
    md += ["- " + e for e in errors]
    if "--compile" in sys.argv:
        md += ["", "Compiled (shared + new rows), rows read back:"] + compile_all(shared, new)
    text = "\n".join(md) + "\n"
    with open(OUT + "/report.md", "w", encoding="utf-8", newline="\n") as fh:
        fh.write(text)
    print(text)
    return 1 if errors else 0


def compile_all(shared, new):
    os.makedirs(OUT + "/dbc", exist_ok=True)

    def one(t):
        head, have = shared[t]
        full = "%s/dbc/%s.csv" % (OUT, t)
        rows = list({**have, **new[t]}.values())
        with open(full, "w", encoding="utf-8", newline="\n") as fh:
            wr = csv.writer(fh, quoting=csv.QUOTE_ALL, lineterminator="\n")
            wr.writerow(head)
            wr.writerows(sorted(rows, key=lambda r: int(r[0])))
        r = subprocess.run([sys.executable, "-B", CSV2WDBC, "--csv", full, "--out", full[:-4] + ".dbc", "--table", t],
                           stdin=subprocess.DEVNULL, capture_output=True, text=True)
        os.remove(full)
        if r.returncode:
            return "- %s: FAILED %s" % (t, (r.stderr or r.stdout)[-300:])
        with open(full[:-4] + ".dbc", "rb") as fh:
            n = struct.unpack("<4s4I", fh.read(20))[1]
        return "- %s: %d%s" % (t, n, "" if n == len(rows) else " FAILED, expected %d" % len(rows))
    with ThreadPoolExecutor(6) as ex:
        return list(ex.map(one, sorted(t for t in new if t != "Spell")))


if __name__ == "__main__":
    sys.exit(main())
