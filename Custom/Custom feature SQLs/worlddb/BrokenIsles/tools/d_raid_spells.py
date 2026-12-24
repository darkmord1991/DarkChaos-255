#!/usr/bin/env python3
"""Broken Isles raids: one spell id per difficulty where Legion's rows differ. Used by legion_spells.py when the instance is a raid.

Legion keeps one spell id and picks the row of the running difficulty: 14 Normal, 15 Heroic, else 0 (16 Mythic and 17 Raid Finder are
dropped). 3.3.5 has one id per difficulty and spelldifficulty_dbc. So Legion's id carries the Normal values for 10 and 25 players, and
where the Heroic rows differ, id + 300,000 carries those (400,000-599,999 are free here and in retail's tables of the time).
The core picks the id on every cast by itself (SpellMgr::GetSpellForDifficultyFromSpell), also of triggered spells. The aura on the
target then has the HEROIC id: HasAura, RemoveAurasDueToSpell and spell->Id == X need sSpellMgr->GetSpellIdForDifficulty(X, unit).

normalise()   rewrites the converted tables: DifficultyID 0 = Normal, 15 = Heroic and only where a value differs; nothing else is left
patch()       replaces gen_pandaria_spells.Run by a class that makes the heroic rows, spelldifficulty_dbc and out/spell_variants.json
"""
import collections
import csv
import json
import os

OFFSET, FREE = 300000, (400000, 599999)
NORMAL, HEROIC = "0", "15"
LISTS = ("SpellXSpellVisual",)               # several rows per spell and difficulty: Normal's stand for all


def normalise(folder):
    """The converted tables of one stage -> rows of Normal (0) and what Heroic has different (15)."""
    said = []
    for name in sorted(os.listdir(folder)):
        path = "%s/%s" % (folder, name)
        with open(path, encoding="utf-8", newline="") as fh:
            rd = csv.reader(fh)
            head = next(rd)
            if not name.endswith(".csv") or "DifficultyID" not in head or "SpellID" not in head:
                continue
            rows = list(rd)
        d, s, n = head.index("DifficultyID"), head.index("SpellID"), head.index("ID")
        x = head.index("EffectIndex") if "EffectIndex" in head else s
        if {r[d] for r in rows} <= {NORMAL, HEROIC}:
            continue                         # done before
        by = collections.OrderedDict()
        for r in rows:
            by.setdefault((r[s], r[x]), collections.defaultdict(list))[r[d]].append(r)
        out, more = [], 0
        for got in by.values():
            plain = got.get("14") or got.get(NORMAL)
            if plain:
                out += [[NORMAL if k == d else v for k, v in enumerate(r)] for r in (plain if name[:-4] in LISTS else plain[:1])]
            hard = got.get(HEROIC)
            if not hard or name[:-4] in LISTS:
                continue
            if not plain or [v for k, v in enumerate(plain[0]) if k not in (d, n)] != [v for k, v in enumerate(hard[0]) if k not in (d, n)]:
                out.append(hard[0])
                more += 1
        with open(path + ".tmp", "w", encoding="utf-8", newline="") as fh:
            csv.writer(fh).writerows([head] + out)
        os.replace(path + ".tmp", path)
        said.append("%s %d (heroic %d)" % (name[:-4], len(out), more))
    print("rows of Normal and Heroic:", ", ".join(said) or "as before")


def patch(S, LS):
    base = S.Run

    class RaidRun(base):
        mode = NORMAL

        def pick(self, rows):
            """rows: {DifficultyID: row}"""
            return (rows.get(HEROIC) if self.mode == HEROIC else None) or rows.get(NORMAL) or rows.get(HEROIC)

        def load(self):
            super().load()
            bf = self.bf
            # the numbers of difficulties are whole numbers there, texts here (found by the Trial of Valor helper)
            bf.row = lambda table, sid: self.pick({str(k): r for k, r in bf.mop[table].get(sid, {}).items()}) if sid in bf.mop["SpellMisc"] else None

        def misc_row(self, sid):
            return self.pick({r["DifficultyID"]: r for r in self.misc.get(sid, [])})

        def effect_rows(self, sid):
            by, rows = collections.defaultdict(dict), self.effects.get(sid, [])
            for r in rows:
                by[int(r["EffectIndex"])][r["DifficultyID"]] = r
            only = self.mode == NORMAL and any(r["DifficultyID"] == NORMAL for r in rows)     # an effect only Heroic has
            return {i: self.pick(v) for i, v in by.items() if not only or NORMAL in v}

        def safety_passes(self):
            self.variants, self.base_of = {}, {}
            keep = (self.C, self.L, self.notes)
            self.C, self.L, self.notes = collections.Counter(), collections.defaultdict(list), collections.defaultdict(set)
            self.mode = HEROIC
            for sid in list(self.port):
                v, hit = self.convert(sid, self.origin[sid][0]), sid + OFFSET
                if all(v[h] == self.rows[sid][h] for h in self.hdr if h != "ID"):
                    continue
                assert FREE[0] <= hit <= FREE[1] and hit not in self.csv_idx and hit not in self.dbc_ids, ("spell id taken", hit)
                assert hit not in self.db_ids or hit in self.ours_sql, ("spell id taken in the database", hit)
                v["ID"] = hit
                self.rows[hit], self.origin[hit] = v, (self.origin[sid][0], "%d on heroic" % sid)
                self.base_of[hit], self.variants[sid] = sid, [sid, sid, hit, hit]
                if hasattr(self, "cats") and sid in self.cats:
                    self.cats[hit] = self.cats[sid]
                self.port_set.add(hit)
                self.port.append(hit)
            self.mode = NORMAL
            self.C, self.L, self.notes = keep
            self.C["ids of our own for Heroic"] = len(self.variants)
            self.port.sort()
            super().safety_passes()

        def extra_tables(self):
            super().extra_tables()
            for hit, sid in sorted(self.base_of.items()):
                self.stp += [dict(r, id=hit) for r in self.stp if int(r["id"]) == sid]

        def write_sql(self):
            super().write_sql()
            ids = sorted(self.variants)
            if ids:
                gone = "DELETE FROM `spelldifficulty_dbc` WHERE `ID` IN (%s);" % ",".join(map(str, ids))
                with open(S.SQL_OUT, "a", encoding="utf-8", newline="\n") as fh:
                    fh.write("\n-- which id the core casts on 10 / 25 / 10 heroic / 25 heroic\n%s\nINSERT INTO `spelldifficulty_dbc` (`ID`, "
                             "`DifficultySpellID_1`, `DifficultySpellID_2`, `DifficultySpellID_3`, `DifficultySpellID_4`) VALUES\n%s;\n" % (
                                 gone, ",\n".join("(%s)" % ",".join(map(str, [s] + self.variants[s])) for s in ids)))
                with open(S.SQL_REVERT, "a", encoding="utf-8", newline="\n") as fh:
                    fh.write(gone + "\n")
            with open(LS.OUT + "/spell_variants.json", "w", encoding="utf-8", newline="\n") as fh:
                json.dump({str(k): v for k, v in sorted(self.variants.items())}, fh, indent=0)
            print("spells with an id of their own on heroic:", len(ids))

    S.Run = RaidRun
