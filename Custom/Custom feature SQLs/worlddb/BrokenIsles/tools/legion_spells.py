#!/usr/bin/env python3
"""Broken Isles port: the 7.3.5 spells the zone imports name, as 3.3.5 spell rows. Staged output only.

    .venv/Scripts/python.exe -B -X utf8 legion_spells.py [--fresh] [zone ...] </dev/null      (run_zone.py calls it)

Pandaria's gen_pandaria_spells.py does the work (its header lists every rule); this file points it at the Legion data:
  * the 7.3.5.26972 client tables (wago.tools CSVs) under the column names it reads -> K:/tmp/legion_step1/spells/t735;
  * our own stage, SQL and report folders; its queries on the 5.4.8 dump go to legion548.sqlite (legion_setup.py);
  * its hand-made Pandaria lists are emptied, --apply is refused.

Amounts. Two kinds of numbers are in the 7.3.5 data, and neither may reach our core as it is:
  * rows with SPELL_ATTR0_SCALES_WITH_CREATURE_LEVEL (0x80000), nine of ten: the amount is meant at level 20. Our core would
    multiply it by 244 for a level 230 caster (or by nothing, without a SpellLevel). The amount that keeps its share of a
    player's health is 70 times the raw one at level 230 (Pandaria, IsleOfThunder/17_spell_amounts.sql), and grows with
    pandaria_band.player_hp above that. The final amount goes into the row, the flag goes off.
  * rows without it: final Legion numbers against a level 110 player, taken as 1,500,000 health.
Damage, leech, heals, absorbs and their periodic forms get this. No single hit or tick stays above CAP of a player's health
(rares and world bosses had three times it): those are listed.
"""
import collections
import csv
import json
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import legion_setup as LS  # noqa: E402  (first: it patches pandaria_common)

csv.field_size_limit(1 << 30)
PC, PB, WAGO = LS.PC, LS.PB, LS.WAGO
ROOT = LS.STAGE + "/spells"
T735 = ROOT + "/t735"
FLAG = 0x80000
F230, P230, P110 = 70.0, 90384.0, float(getattr(LS, "D_PLAYER_HP", 1500000.0))      # PLAYER_HP_735 of a raid's data file
CAP = getattr(LS, "D_CAP", 0.45)            # a raid has its own (d_raid.py)
P110 = getattr(LS, "D_PLAYER_HP", P110)     # and its own Legion health: PLAYER_HP_735 in dungeons/<map>.py
UNCAPPED = getattr(LS, "D_UNCAPPED", {})   # damage the raid shares: {spell: why}
AMOUNT_EFFECTS = {2: "damage", 9: "leech", 10: "heal", 17: "weapon damage", 58: "weapon damage", 62: "power burn", 121: "weapon damage"}
AMOUNT_AURAS = {3: "periodic damage", 8: "periodic heal", 15: "damage shield", 43: "proc damage", 53: "periodic leech", 69: "absorb",
                84: "food", 85: "drink"}
TABLES = ("SpellAuraOptions", "SpellAuraRestrictions", "SpellCastTimes", "SpellCastingRequirements", "SpellCategories",
          "SpellClassOptions", "SpellCooldowns", "SpellDuration", "SpellEffect", "SpellEquippedItems", "SpellInterrupts",
          "SpellLevels", "SpellMisc", "SpellPower", "SpellProcsPerMinute", "SpellRadius", "SpellReagents", "SpellScaling",
          "SpellShapeshift", "SpellTargetRestrictions", "SpellTotems", "SpellVisual", "SpellVisualEvent", "SpellXSpellVisual",
          "SummonProperties")


# Ground areas. Legion creates an AreaTrigger (effect 179) that casts a second spell on whoever stands in it. 3.3.5 has the
# persistent area aura (effect 27) for that: spell -> (radius in yards, the second spell whose auras go in). The second
# spells come from Reforged's areatrigger_actions, or are the ones of the same name one to three ids further; 0 = the mark
# is only shown (its damage is another effect of the spell, or nobody knows it). Areas that move (Wave Crush, Wash Away) and
# runes that help their caster stay out.
GROUND = {202277: (5, 202278), 221186: (45, 221188), 222570: (3, 222573), 223291: (10, 223292), 186041: (5, 186042),
          213483: (5, 213484), 213597: (3, 213598), 214058: (10, 214061), 214183: (5, 214184), 219505: (5, 219506),
          158045: (3, 158046), 185819: (8, 0), 200510: (3, 0), 212932: (5, 0), 217912: (3, 0), 218128: (2, 0), 218885: (7, 0),
          222540: (15, 0), 222895: (2, 0), 242638: (8, 0)}
GROUND.update(getattr(LS, "D_GROUND", {}))      # a five-man's own ones: GROUND in dungeons/<map>.py (d_setup.py)
GROUND_AURAS = {3: 3, 33: 33, 79: 79, 70: 3}      # periodic damage, slower, less damage done; 70 ticks like 3 (Rain of Fire)
DUMMY_AURA, DYNOBJ_ENEMY = 4, 28


# area targets: with one of these as target B, B picks the people and its own radius counts (EffectRadiusIndex[1])
AREA_B = {7, 8, 15, 16, 30, 31, 33, 34, 51, 52}
OWN_SIZE = {27, 28}                              # a patch on the ground, a summons: target A's radius is their size or spread
# a point beside the caster, the target or the place: our core takes the same radius as its distance -> the point it starts from
START = {**{t: 18 for t in (41, 42, 43, 44, 47, 48, 49, 50, 72, 73)}, **{t: 63 for t in (64, 65, 66, 67, 68, 69, 70, 71, 74, 75)},
         **{t: 87 for t in (78, 79, 80, 81, 82, 83, 84, 85, 86, 91)}}


def reach(path):
    """3.3.5 has one radius per effect, and gen_pandaria_spells.py takes EffectRadiusIndex[0], target A's (a distance: how far in front the
    blow lands). Where target B is an area with a radius of its own, that one reaches the people: it takes the place of [0]. An area more
    than twice as wide as that distance starts at the caster or target itself (Shattering Strike: 25 yards ahead, 300 wide)."""
    with open(T735 + "/SpellRadius.csv", encoding="utf-8", newline="") as fh:
        yards = {r["ID"]: (float(r["Radius"]), float(r["RadiusPerLevel"]), float(r["RadiusMax"])) for r in csv.DictReader(fh)}
    with open(path, encoding="utf-8", newline="") as fh:
        rd = csv.reader(fh)
        head = next(rd)
        rows = list(rd)
    c = {x: n for n, x in enumerate(head)}
    a, b, target, effect = c["EffectRadiusIndex[0]"], c["EffectRadiusIndex[1]"], c["ImplicitTarget[1]"], c["Effect"]
    first, done, moved = c["ImplicitTarget[0]"], 0, 0
    for r in rows:
        if r[b] != "0" and r[a] != "0" and int(r[target]) in AREA_B and int(r[effect]) not in OWN_SIZE and yards.get(r[a]) != yards[r[b]]:
            if int(r[first]) in START and yards[r[b]][0] > 2 * yards[r[a]][0]:
                r[first] = str(START[int(r[first])])
                moved += 1
            r[a] = r[b]
            done += 1
    with open(path, "w", encoding="utf-8", newline="") as fh:
        csv.writer(fh).writerows([head] + rows)
    print("effects that take target B's radius: %d, of them with their centre at the start: %d" % (done, moved))


def ground_areas(path):
    """Effect 179 of the spells in GROUND -> effect 27 with the second spell's auras, in the converted SpellEffect.csv."""
    with open(path, encoding="utf-8", newline="") as fh:
        rd = csv.reader(fh)
        head = next(rd)
        rows = list(rd)
    c = {x: n for n, x in enumerate(head)}
    twins = {t for _r, t in GROUND.values()}
    auras, last, flags, radii = collections.defaultdict(list), collections.Counter(), {}, []
    if getattr(LS, "D_RAID", None):          # Heroic's rows of these spells: Normal's ground area stands for both
        rows = [r for r in rows if int(r[c["SpellID"]]) not in GROUND or r[c["DifficultyID"]] == "0"]
    for r in rows:
        s = int(r[c["SpellID"]])
        if s in twins and r[c["Effect"]] == "6" and int(r[c["EffectAura"]]) in GROUND_AURAS and r[c["DifficultyID"]] == "0":
            r[c["EffectAura"]] = str(GROUND_AURAS[int(r[c["EffectAura"]])])
            auras[s].append(r)
        if s in GROUND:
            last[s] = max(last[s], int(r[c["EffectIndex"]]))
    with open(T735 + "/SpellMisc.csv", encoding="utf-8", newline="") as fh:
        for r in csv.DictReader(fh):
            if int(r["SpellID"]) in twins | set(GROUND):
                flags[int(r["SpellID"])] = bool(int(r["Attributes[0]"]) & FLAG)
    with open(T735 + "/SpellRadius.csv", encoding="utf-8", newline="") as fh:
        radii = [(float(r["Radius"]), int(r["ID"])) for r in csv.DictReader(fh) if not float(r["RadiusPerLevel"])]
    done, more = set(), []
    for r in rows:
        s = int(r[c["SpellID"]])
        if s not in GROUND or r[c["Effect"]] != "179" or s in done:
            continue
        done.add(s)
        yards, twin = GROUND[s]
        size = min(radii, key=lambda x: (abs(x[0] - yards), x[1]))[1]
        for n, a in enumerate(auras[twin] or [None]):
            if n and last[s] >= 2:
                break                    # 3.3.5 has three effects
            q = r if not n else list(r)
            if n:
                last[s] += 1
                q[c["EffectIndex"]], q[c["ID"]] = str(last[s]), "0"
                more.append(q)
            q[c["Effect"]], q[c["EffectAura"]] = "27", a[c["EffectAura"]] if a else str(DUMMY_AURA)
            q[c["ImplicitTarget[1]"]], q[c["EffectRadiusIndex[0]"]], q[c["EffectRadiusIndex[1]"]] = str(DYNOBJ_ENEMY), str(size), "0"
            for k in ("EffectAuraPeriod", "EffectMechanic", "EffectMiscValue[0]", "EffectMiscValue[1]", "EffectBasePoints",
                      "EffectBasePointsF"):
                q[c[k]] = a[c[k]] if a else "0"
            if a and a[c["EffectAura"]] == "3" and flags[s] != flags[twin]:      # damage_pass goes by the first spell's flag
                f = F230 * P110 / P230
                for k in ("EffectBasePoints", "EffectBasePointsF"):
                    q[c[k]] = "%d" % round(float(a[c[k]]) * (f if flags[twin] else 1 / f))
    assert done == set(GROUND), ("no effect 179", sorted(set(GROUND) - done))
    with open(path, "w", encoding="utf-8", newline="") as fh:
        csv.writer(fh).writerows([head] + rows + more)
    print("ground areas: %d spells, %d with the effect of their second spell" % (
        len(done), sum(1 for x in done if auras[GROUND[x][1]])))


def convert():
    """wago's column names (Attributes_0) -> db2-decode's (Attributes[0]), in the column order of the MoP files; a column
    7.3.5 does not have is 0."""
    os.makedirs(T735, exist_ok=True)
    done, note, effects = 0, [], False
    for t in TABLES + ("SpellName", "SpellRange"):
        src = "%s/%s.csv" % (WAGO, "Spell" if t == "SpellName" else t)
        dst = "%s/%s.csv" % (T735, t)
        if os.path.exists(dst) and os.path.getmtime(dst) > max(os.path.getmtime(src), os.path.getmtime(__file__)):
            continue
        mop = {"SpellName": S.NAMES_CSV, "SpellRange": S.RANGE_CSV}.get(t, "%s/%s.csv" % (S.MOP_DIR, t))
        with open(mop, encoding="utf-8-sig", newline="") as fh:
            want = next(csv.reader(fh))
        with open(src, encoding="utf-8-sig", newline="") as fh, open(dst + ".tmp", "w", encoding="utf-8", newline="") as out:
            r = csv.reader(fh)
            col = {c: n for n, c in enumerate(next(r))}
            pick, gone = [], []
            for c in want:
                base = c.replace("[", "_").replace("]", "")
                n = col.get(c, col.get(base))
                if n is None and base.endswith("_0"):
                    n = col.get(base[:-2])          # an array there, a single number in 7.3.5
                if n is None and c == "EffectBasePointsF":
                    n = col["EffectBasePoints"]
                if n is None:
                    gone.append(c)
                pick.append(n)
            w = csv.writer(out)
            w.writerow(want)
            for row in r:
                w.writerow(["0" if n is None else row[n] for n in pick])
        os.replace(dst + ".tmp", dst)
        done += 1
        effects = effects or t == "SpellEffect"
        if gone:
            note.append("%s: %s" % (t, ", ".join(gone)))
    if effects:
        reach(T735 + "/SpellEffect.csv")
    if getattr(LS, "D_RAID", None):
        d_raid_spells.normalise(T735)
    if effects:
        ground_areas(T735 + "/SpellEffect.csv")
    print("tables converted:", done, "columns 7.3.5 does not have (0):", "; ".join(note) or "-")


import gen_pandaria_spells as S  # noqa: E402

if getattr(LS, "D_RAID", None):
    import d_raid_spells  # noqa: E402
convert()
for _f in getattr(LS, "D_AFTER_CONVERT", ()):           # an instance's hand-made changes (d_spell_fix.py)
    _f(T735)
S.MOP_DIR, S.NAMES_CSV, S.RANGE_CSV = T735, T735 + "/SpellName.csv", T735 + "/SpellRange.csv"
S.STAGE = ROOT + "/stage"
S.STAGE_CSV, S.STAGE_DBC, S.STAGE_CLIENT = S.STAGE + "/csv", S.STAGE + "/DBFilesClient", S.STAGE + "/client"
S.WORK, S.PANDARIA = ROOT + "/work", LS.SQL_DIR
S.SQL_OUT, S.SQL_REVERT = LS.SQL_DIR + "/05_spell_dbc.sql", LS.SQL_DIR + "/05_spell_dbc_revert.sql"
S.REPORT_MD, S.APPLIED = LS.OUT + "/spells_report.md", ROOT + "/none_applied.json"
S.SPELL_SEEDS = {}
if hasattr(LS, "D_BANDS"):                   # an instance's own numbers for new icon, cast time and duration rows (d_setup.py)
    S.ICON_BAND = LS.D_BANDS
    S.INDEX_BAND = {k: v + (LS.D_BANDS - 560000) // 10 + 100 for k, v in S.INDEX_BAND.items()}
# 142 "a stored position, else a nearby creature": no source has a position for its four spells, Reforged summons at the caster
S.TARGET_MAP[142] = 18
S.MOB_VEHICLES, S.EQUIP_SPELLS = set(), set()
for d in (S.STAGE, S.STAGE_CSV, S.STAGE_DBC, S.STAGE_CLIENT, S.WORK, LS.SQL_DIR):
    os.makedirs(d, exist_ok=True)

_query = S.pc.query


def query(db, sql, args=None):
    if "`world`." in sql:                    # the 5.4.8 dump -> our file in its layout
        sql = sql.replace("`world`.", "`legion`.").replace("(entryorguid, source_type, id) IN (", "(entryorguid, source_type, id) IN (VALUES ")
        return LS.q(db, sql, args)
    assert sql.lstrip()[:6].upper() in ("SELECT", "SHOW C"), sql[:80]
    return _query(db, sql, args)


S.pc.query = query


def damage_pass(self):
    """See the head of this file; replaces the original's (one factor per MoP zone level)."""
    self.damage_factor, self.damage_scaled, self.damage_kept, self.capped = {}, [], [], []
    for z in self.zones:
        top = PB.BAND[z][1]
        self.damage_factor[z] = (F230 * PB.player_hp(top) / P230, top, PB.player_hp(top), 20, PB.player_hp(top) / P110)
    for sid in self.port:
        v = self.rows[sid]
        flagged = bool(v["Attributes"] & FLAG)
        z = self.origin[sid][0]
        f20, top, hp, _l, f110 = self.damage_factor[z]
        f = f20 if flagged else f110
        for n in (1, 2, 3):
            e, a = v["Effect_%d" % n], v["EffectAura_%d" % n]
            kind = AMOUNT_EFFECTS.get(e) or (AMOUNT_AURAS.get(a) if e in S.AURA_EFFECTS else None)
            bp, die = v["EffectBasePoints_%d" % n], v["EffectDieSides_%d" % n]
            if not kind or not (bp or die) or e == 2 and v["EffectMiscValue_%d" % n] == S.HEALTH_PCT_EFFECT:
                continue
            if die < 0 or bp < 0:
                self.damage_kept.append((sid, n - 1, kind, S.hit_range(bp, die), "negative numbers"))
                continue
            g, hi = f, S.hit_range(bp, die)
            hi = hi[1] if isinstance(hi, tuple) else bp + die
            if kind not in ("heal", "periodic heal", "absorb", "food", "drink") and hi * f > CAP * hp and sid % 300000 not in UNCAPPED:
                g = CAP * hp / hi
                self.capped.append("%d %s #%d %s: %.1f of a player's health -> %.2f" % (
                    sid, self.spell_names.get(sid), n - 1, kind, hi * f / hp, CAP))
            bp2, die2 = S.scale_points(bp, die, g)
            v["EffectBasePoints_%d" % n], v["EffectDieSides_%d" % n] = bp2, die2
            if v["EffectRealPointsPerLevel_%d" % n]:
                v["EffectRealPointsPerLevel_%d" % n] = float(v["EffectRealPointsPerLevel_%d" % n]) * g
            self.damage_scaled.append((sid, n - 1, kind, z, S.hit_range(bp, die), S.hit_range(bp2, die2)))
            self.C["amounts made final: %s, %s" % (kind, "from level 20" if flagged else "from level 110")] += 1
        if flagged:
            v["Attributes"] &= ~FLAG
            self.C["creature level scaling flag taken off"] += 1
    self.L["amounts above %.2f of a player's health, cut to it" % CAP] = self.capped


_scaled = S.Run.scaled


def scaled(self, sid, r, zone):
    """7.3.5 scales only food, drinks and enchants by a coefficient; their class numbers (30, 31) are not in MoP's level
    table, so the base points stand and the food factor of damage_pass applies."""
    if int((self.scaling.get(sid) or {"Class": 0})["Class"]) > 11:
        self.L["values by an item scaling class, base points taken"].append("%d %s" % (sid, self.spell_names.get(sid)))
        return None
    return _scaled(self, sid, r, zone)


S.Run.damage_pass, S.Run.scaled = damage_pass, scaled


_client_has = S.Run.client_has


def client_has(self, paths):
    """The original starts one extraction per icon, out of the Classic client. Here: all icons the test client lacks in one
    go, out of the local retail client; its own calls then find the files there (or skip: see NoNode)."""
    have = _client_has(self, paths)
    want = {fdid: p for fdid, p in self.new_icons.values() if p.lower() not in have and
            not os.path.exists(os.path.join(S.STAGE_CLIENT, *p.lower().split("/")))}
    ids = [str(i) for i in sorted(want)]
    for n in range(0, len(ids), 400):
        r = subprocess.run(["node", os.path.join(S.TOOLS, "casc-extract.js"), "extract", "--install", S.MOP_INSTALL, "--product",
                            "wow", "--ids", ",".join(ids[n:n + 400]), "--listfile", S.LISTFILE, "--out", ROOT + "/icons_raw"],
                           capture_output=True, text=True, encoding="utf-8", errors="replace", stdin=subprocess.DEVNULL)
        assert r.returncode == 0, (r.stdout + r.stderr)[-600:]
    for i, p in want.items():                # --ids names the files by number
        raw, dest = "%s/icons_raw/%d.blp" % (ROOT, i), os.path.join(S.STAGE_CLIENT, *p.lower().split("/"))
        if os.path.exists(raw):
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            shutil.copyfile(raw, dest)
    left = [p for p in want.values() if not os.path.exists(os.path.join(S.STAGE_CLIENT, *p.lower().split("/")))]
    print("icons: new rows", len(self.new_icons), "client has", len(have), "extracted", len(want) - len(left), "not local", left[:10])
    return have


class NoNode:
    """subprocess for the original's module: its single-icon extractions are done already."""
    DEVNULL = subprocess.DEVNULL

    @staticmethod
    def run(cmd, **kw):
        if cmd[0] == "node" and "get" in cmd:
            return None
        return subprocess.run(cmd, **kw)


S.Run.client_has, S.subprocess = client_has, NoNode

# the visual of a spell: the staged row of legion_visuals.py. The server needs the id as well as the client: it hides a
# triggered cast whose visual is 0. A spell that map does not know yet takes the spell stage's own answer.
VISUAL_MAP = LS.STAGE + "/visuals/spell_visual_map.csv"
VISUALS, _map_visual = {}, S.Run.map_visual
if os.path.exists(VISUAL_MAP):
    with open(VISUAL_MAP, encoding="utf-8", newline="") as _fh:
        VISUALS = {int(r["SpellID"]): int(r["SpellVisualID_1"]) for r in csv.DictReader(_fh)}


def map_visual(self, sid):
    if sid not in VISUALS:
        return _map_visual(self, sid)
    self.C["visuals from legion_visuals.py"] += 1
    return VISUALS[sid]


S.Run.map_visual = map_visual


_load = S.Run.load
# released ids are ours only in a run of the zones themselves; for the world bosses (122000) and the instances they are an earlier release
_args = {a for a in sys.argv[1:] if a.isdigit()}
OURS = LS.OWN["Spell"] if _args <= {"7334", "7558", "7503", "7541", "7637"} else LS.OWN_BOSSES if _args == {"122000"} else set()


def load(self):
    """Our spells that the client release has put into the repo's Spell.csv are still ours: ported anew, not "already present"."""
    _load(self)
    self.applied.update({sid: self.rec_md5(sid) for sid in OURS if sid in self.csv_idx})


S.Run.load = load


NEEDS = LS.OUT + "/spell_needs"
ORIGIN, _closure = {}, S.Run.closure         # spell -> the zone it belongs to


def closure(self):
    _closure(self)
    ORIGIN.update({sid: z for sid, (z, _why) in self.origin.items()})


S.Run.closure = closure


def collect(zones, fresh):
    """The importer lists only what is still missing, and it counts our staged spells as present. So the needs of all runs
    are added up here (list and the report's drop lines, which name the users); --fresh starts over."""
    os.makedirs(NEEDS, exist_ok=True)
    for z in zones:
        name = "missing_spells_%d.csv" % z
        users = collections.defaultdict(set)
        for path in ([] if fresh else [NEEDS + "/" + name]) + [LS.OUT + "/" + name]:
            if os.path.exists(path):
                with open(path, encoding="utf-8", newline="") as fh:
                    for r in csv.DictReader(fh):
                        users[int(r["spell"])] |= {u for u in r["used_by"].split(";") if u}
        with open(NEEDS + "/" + name, "w", encoding="utf-8", newline="\n") as fh:
            fh.write("spell,used_by\n")
            fh.writelines("%d,%s\n" % (s, ";".join(sorted(users[s]))) for s in sorted(users))
        name = "import_%d_report.txt" % z
        lines = {}
        for path in ([] if fresh else [NEEDS + "/" + name]) + [LS.OUT + "/" + name]:
            if os.path.exists(path):
                with open(path, encoding="utf-8") as fh:
                    lines.update((x, 1) for x in fh.read().splitlines() if x)
        with open(NEEDS + "/" + name, "w", encoding="utf-8", newline="\n") as fh:
            fh.write("\n".join(lines) + "\n")
    S.pc.OUT_DIR = NEEDS


def staged():
    """The ids of the staged Spell.csv that the repo's file does not have, or has from us -> staged_ids.json, for the importer."""
    ids = []
    for path in (os.path.join(S.STAGE_CSV, "Spell.csv"), os.path.join(LS.LC.CSV_DIR, "Spell.csv")):
        with open(path, encoding="utf-8-sig", errors="replace", newline="") as fh:
            r = csv.reader(fh)
            next(r)
            ids.append({int(x[0]) for x in r if x and x[0].isdigit()})
    new = sorted(ids[0] - ids[1] | OURS & set(ORIGIN))       # released ones are in both files
    LS.stage_ids("spells", new)
    print("spell ids staged for the importer:", len(new))


def summons(zone, fresh):
    """What the written spells summon and nobody has: {"c" | "g": {entry: why}} -> out/summons_<zone>.json. The importer
    writes these templates with the zone (legion_setup.py); many quest goals hang on a summoned creature's script."""
    path = "%s/summons_%s.json" % (LS.OUT, zone)
    got = {"c": {}, "g": {}}
    if not fresh and os.path.exists(path):
        with open(path, encoding="utf-8") as fh:
            got = json.load(fh)
    with open(S.REPORT_MD, encoding="utf-8") as fh:
        for kind, entry, spells in re.findall(r"^\| (creature|gameobject) \| (\d+) \| no \| no \| ([\d, ]+) \|$", fh.read(), re.M):
            if int(zone) not in {ORIGIN.get(int(s)) for s in re.findall(r"\d+", spells)}:
                continue                     # the report is about all zones of the stage
            got["c" if kind == "creature" else "g"][entry] = "summoned by spell %s" % spells.strip()
    if got["c"]:                             # wild battle pets are never written (legion_setup.py, SKIP_TYPES)
        for r in LS.q(None, "SELECT entry FROM `legion`.creature_template WHERE type = 14 AND entry IN (%s)" % ",".join(got["c"])):
            got["c"].pop(str(r["entry"]))
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(got, fh, indent=1, sort_keys=True)
    print("summons for the importer: creatures %d, objects %d" % (len(got["c"]), len(got["g"])))


def relabel():
    """Pandaria's tool names its own sources in the two SQL files' comments; say what they are here."""
    me = "Custom/Custom feature SQLs/worlddb/BrokenIsles/tools/legion_spells.py"
    for path in (S.SQL_OUT, S.SQL_REVERT):
        with open(path, encoding="utf-8") as fh:
            text = fh.read()
        head, sep, rest = text.partition("DELETE FROM")
        for a, b in (("Pandaria 190-230: server rows of the MoP spells", "Broken Isles 230-255: server rows of the Legion spells"),
                     ("Custom/Custom feature SQLs/worlddb/Pandaria/tools/gen_pandaria_spells.py", me),
                     ("MoP Classic 5.5.4 data", "Legion 7.3.5 data"), ("tools/out/spells_report.md", "legion_step1/out/spells_report.md"),
                     ("K:/tmp/pandaria_step2/spells/stage", ROOT + "/stage"), ("the 5.4.8 rows", "the source rows")):
            head = head.replace(a, b)
        with open(path, "w", encoding="utf-8", newline="\n") as fh:
            fh.write(head + sep + rest)


if getattr(LS, "D_RAID", None):              # Normal and Heroic ids
    d_raid_spells.patch(S, LS)


def main():
    args = sys.argv[1:]
    if "--apply" in args:
        raise SystemExit("no --apply here: nothing of the Broken Isles goes into the shared tables before the owner's word")
    fresh, zones = "--fresh" in args, [a for a in args if a.isdigit()] or ["7334"]
    collect([int(z) for z in zones], fresh)
    if os.path.exists(S.SQL_OUT):            # the zones it names stay in it: each needs its lists in out/spell_needs
        with open(S.SQL_OUT, encoding="utf-8") as fh:
            m = re.search(r"^-- zones: ([\d ]+)$", fh.read(), re.M)
        lost = [z for z in (m.group(1).split() if m else []) if not os.path.exists("%s/missing_spells_%s.csv" % (NEEDS, z))]
        assert not lost, "05_spell_dbc.sql names zones without spell needs in this stage: %s" % lost
    S.main(zones)
    relabel()
    staged()
    for z in zones:
        summons(z, fresh)


if __name__ == "__main__":
    main()
