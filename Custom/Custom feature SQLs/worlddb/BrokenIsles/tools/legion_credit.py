#!/usr/bin/env python3
"""Broken Isles quest-objective credit audit (read only): can each staged quest be taken, finished and handed in?

    .venv/Scripts/python.exe -B -X utf8 legion_credit.py 7334 [zone ...] </dev/null

Runs Pandaria's p2_credit_audit.py (its header has the rules) on our staged SQL, with the staged Spell / Item / Lock /
faction rows in place of the repo's, the 7.3.5 spell effects for spells we lack, and the zone scripts of LegionCore-7.3.5,
LegionCore-Reforged and ArgusCore for the causes. Writes out/credit_audit_<zones>.md and .json.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import legion_setup as LS  # noqa: E402  (first: it patches pandaria_common)
import p2_credit_audit as A  # noqa: E402

LC, PC = LS.LC, LS.PC
SPELLS, TABLES = LS.STAGE + "/spells", LS.STAGE + "/dbc_closure/stage"
SHORT = {7334: "azsuna", 7558: "valsharah", 7503: "highmountain", 7541: "stormheim", 7637: "suramar"}
# where each core keeps its open-world scripts of the isles
SCRIPTS = {"L735": "src/server/scripts/Legion", "REF": "src/server/scripts/BrokenIsles", "ARG": "src/server/scripts/BrokenIsles"}


def scripts():
    """[(path, lines)] of the zone scripts, the most complete core first; five-mans and raids are left out."""
    inst = {v[1].lower() for v in LC.INSTANCES.values()} | {"dungeons", "raids"}
    out = []
    for core, sub in SCRIPTS.items():
        top = os.path.join(LC.CORES[core], sub)
        for root, dirs, files in os.walk(top):
            dirs[:] = sorted(d for d in dirs if d.lower() not in inst)
            for f in sorted(files):
                if f.endswith((".cpp", ".h")):
                    p = os.path.join(root, f)
                    with open(p, encoding="utf-8", errors="replace") as fh:
                        out.append((core + "/" + os.path.relpath(p, top).replace("\\", "/"), fh.read().split("\n")))
    return out


def in_chunks(db, sql_with_in, ids, chunk=800):
    ids = sorted({int(x) for x in ids if x not in (None, "", 0)})
    out = []
    for k in range(0, len(ids), chunk):
        out += LS.q(db, sql_with_in % ",".join(map(str, ids[k:k + chunk])))
    return out


class Reaction(A.Reaction):
    """The server's faction tables plus the rows staged for the isles."""

    def __init__(self, dbc_dir=PC.SERVER_DBC):
        super().__init__(dbc_dir)
        stage = TABLES + "/client/DBFilesClient"
        both = [os.path.exists("%s/%s.dbc" % (stage, n)) for n in ("FactionTemplate", "Faction")]
        if not all(both):
            return
        for r in A._dbc(stage + "/FactionTemplate.dbc")[0]:
            v = A.struct.unpack_from("<14I", r)
            self.ft.setdefault(v[0], {"faction": v[1], "flags": v[2], "our": v[3], "friend": v[4], "hostile": v[5],
                                      "enemies": v[6:10], "friends": v[10:14]})
        for r in A._dbc(stage + "/Faction.dbc")[0]:
            v = A.struct.unpack_from("<2i4I4I4i4I", r)
            self.fac.setdefault(v[0], {"rep": v[1], "race": v[2:6], "cls": v[6:10], "base": v[10:14], "rflags": v[14:18]})


_killable = A.Reach.killable


def killable(self, entry, side):
    """Pandaria's rule, and one more: the creature turns hostile in an action list of its own (Elya Azuremoon 88859)."""
    got = _killable(self, entry, side)
    if got[0] != "all" and not self.unkillable(entry) and entry in self.present_c:
        for r in self.W.smart:
            if r["source_type"] == 9 and r["entryorguid"] // 100 == entry and r["action_type"] == A.SA_SET_FACTION and \
                    r["action_param1"] in A.FT_ATTACKABLE:
                return "all", "its action list %d sets faction %d" % (r["entryorguid"], r["action_param1"])
    return got


def main():
    PC.in_chunks, PC.query = in_chunks, LS.q
    A.PANDARIA, A.ZONE_DIR, A.SHORT = LS.SQL_DIR, LS.ZONE_DIR, SHORT
    A.SPELL_CSV = SPELLS + "/stage/csv/Spell.csv"
    A.MOP_SPELL_EFFECT, A.MOP_SPELL_NAME = SPELLS + "/t735/SpellEffect.csv", SPELLS + "/t735/SpellName.csv"
    lock = TABLES + "/csv/Lock.csv"
    A.LOCK_CSV = lock if os.path.exists(lock) else A.LOCK_CSV
    A.PORTED_JSON = PC.PORTED_JSON
    A.SPELL_SCRIPT_QUESTS = {}
    A.MopSpells.load_server_side = lambda self, db: setattr(self, "server_side", set())
    A.Reaction = Reaction
    A.Reach.killable = killable
    A._LOA_TEXT = scripts()
    A.is_pandaria_loa = lambda hit: True
    ids = PC.csv_ids
    PC.csv_ids = lambda name, column="ID": ids(name, column) | (
        set(IC_staged("items")) if name == "Item.csv" else set())
    zones = [a for a in sys.argv[1:] if a.isdigit()] or ["7334"]
    db = PC.connect()
    LS.applied_before(min((int(z) for z in zones), key=PC.ZONE_IDS.index), db)
    db.close()
    A.main(zones)


def IC_staged(key):
    import json
    with open(LS.STAGED, encoding="utf-8") as fh:
        return json.load(fh).get(key, [])


if __name__ == "__main__":
    main()
