#!/usr/bin/env python3
"""Story phases of a zone on 3.3.5: which spawn is there in which part of the story. Only a zone with a hand file
zones/phases_<zone>.py has any (Suramar, 7637); the other zones stand without phases, and nothing here changes them.

LegionCore-Reforged gives a phased spawn its phase ids, `phase_definitions` names them per zone, `conditions` of type 23 say
when a definition is on. Phases.rule() makes a rule of quest states of that, written as text:
    "40010 taken & 41138 !rew OR 40747 rew"
States: none, taken, compl, rew; "in log" = taken or compl; with "!" the opposite; "a|b" either. A goal inside a quest
("4 of 7 done") has no state of its own here and counts as "the quest was accepted".

What becomes of a spawn (place(), called by build_legion548.py):
  bit        rules with enemies or crowds: phaseMask = the bit; rows of dc_quest_phase with the list of areas the spawns stand in.
             A condition only hides an enemy, it does not stop its attacks. Quest givers never get a bit but a condition.
  condition  the others: phaseMask 1 and rows of `conditions` type 30 on the spawn
  always     the hand file says so: the spawn simply stands there
WINDOWS of the hand file: {(kind, entry): [(x, y, rule), ...]}: exactly these spawns of the entry stand in the zone, each with its rule.
install() hands both to the importer. The rows of dc_quest_phase need the worldserver that reads the column `areas`, so they
go into a file of their own, after_build_quest_phases.sql, which no dry run and no numbered apply list takes along.

    python legion_phases.py 7637        what stands where, the bits, and whether two rules may share theirs
"""
import os
import sqlite3
import sys
from collections import Counter, defaultdict
from types import SimpleNamespace

import legion_common as LC
import legion_zones as LZ

NONE, COMPLETE, INCOMPLETE, FAILED, REWARDED = 1, 2, 8, 32, 64
TAKEN = INCOMPLETE | FAILED
ANY = NONE | COMPLETE | TAKEN | REWARDED
STATUS = {8: REWARDED, 9: TAKEN, 28: COMPLETE, 14: NONE}
WORD = {"none": NONE, "taken": TAKEN, "compl": COMPLETE, "rew": REWARDED}
QUEST_BITS = range(1, 19)               # PhaseLayers.h: bits 1-18 of a map belong to the quest rules
VIEW = 250.0                            # Visibility.Distance.Continents of the live server
TWIN = 10.0                             # the same creature in both sources, this near: one spawn
FILE = "after_build_quest_phases"


# ---- rules -------------------------------------------------------------------------------------------------------------
def simple(groups):
    """[{quest: mask}] -> the shortest equal list as a sorted tuple; () = never, ((),) = always"""
    gs = [{q: m for q, m in g.items() if m != ANY} for g in groups if all(g.values())]
    again = True
    while again:
        again = False
        for a, x in enumerate(gs):
            for b, y in enumerate(gs):
                if a == b:
                    continue
                if all(q in y and not y[q] & ~m for q, m in x.items()):      # y lies inside x
                    gs.pop(b)
                    again = True
                    break
                diff = [q for q in set(x) | set(y) if x.get(q, ANY) != y.get(q, ANY)]
                if len(diff) == 1:
                    u = dict(x)
                    u[diff[0]] = x.get(diff[0], ANY) | y.get(diff[0], ANY)
                    gs = [g for k, g in enumerate(gs) if k not in (a, b)] + [{q: m for q, m in u.items() if m != ANY}]
                    again = True
                    break
            if again:
                break
    return tuple(sorted(tuple(sorted(g.items())) for g in gs))


def state(mask):
    words = [w for w, m in WORD.items() if mask & m]
    if mask == TAKEN | COMPLETE:
        return "in log"
    return "!" + next(w for w in WORD if w not in words) if len(words) == 3 else "|".join(words)


def text(groups):
    return " OR ".join(" & ".join("%d %s" % (q, state(m)) for q, m in g) or "always" for g in groups) or "never"


def parse(rule):
    out = []
    for part in rule.split(" OR "):
        g = {}
        for t in part.split(" & "):
            q, s = t.strip().split(" ", 1)
            m = TAKEN | COMPLETE if s == "in log" else sum(WORD[w] for w in s.lstrip("!").split("|"))
            g[int(q)] = g.get(int(q), ANY) & (m ^ ANY if s.startswith("!") else m)
        out.append(g)
    return simple(out)


class Phases:
    """Reforged's phases of one zone. quests = the quests the port has; any other one was never taken."""

    def __init__(self, ref, zone, quests):
        self.quests, self.defs, self.conds = quests, defaultdict(list), defaultdict(lambda: defaultdict(list))
        for r in ref.q("SELECT * FROM phase_definitions WHERE zoneId = ?", (zone,)):
            for p in str(r["phaseId"] or "").replace(",", " ").split():
                self.defs[int(p)].append(r["entry"])
        for r in ref.q("SELECT * FROM conditions WHERE SourceTypeOrReferenceId = 23 AND SourceGroup = ?", (zone,)):
            self.conds[r["SourceEntry"]][r["ElseGroup"]].append(r)

    def term(self, r):
        """one condition row -> (quest, mask), True or False"""
        t, q, neg = r["ConditionTypeOrReference"], LC.I(r["ConditionValue1"]), LC.I(r["NegativeCondition"])
        if t == 41:                     # a goal of the quest is done
            if neg:
                return True
            m = ANY ^ NONE
        elif t in STATUS:
            m = STATUS[t] ^ (ANY if neg else 0)
        else:
            return True
        return (q, m) if q in self.quests else bool(m & NONE)

    def rule(self, phases):
        """phase ids of a spawn -> (kind, groups): free (no phase), always, never (nobody sees it), other (nothing of our
        quests decides it), story"""
        phases = {p for p in phases if p not in (0, 169)}
        if not phases:
            return "free", ((),)
        named = ours = False
        groups = []
        for p in phases:
            for e in self.defs.get(p, ()):
                named = True
                if not self.conds.get(e):
                    return "always", ((),)
                for rows in self.conds[e].values():
                    g = {}
                    for t in map(self.term, rows):
                        if t is False:
                            break
                        if t is not True:
                            ours = True
                            g[t[0]] = g.get(t[0], ANY) & t[1]
                    else:
                        groups.append(g)
        return ("story" if ours else "other") if named else "never", simple(groups)


# ---- build_legion548.py ------------------------------------------------------------------------------------------------
def hand(zone):
    return SimpleNamespace(**LZ.module("phases", zone))


def templates(bfa, ref):
    """({creature: is an enemy of players}, {creature: gives quests or talks}) by the template the import writes"""
    ft = {LC.I(r["ID"]): LC.I(r["EnemyGroup"]) for r in LC.wago("FactionTemplate")}
    foe, talk = {}, {}
    for db in (ref, bfa):
        for r in db.q("SELECT entry, faction, npcflag FROM creature_template"):
            foe[r["entry"]] = bool(ft.get(LC.I(r["faction"]), 0) & 7) or r["faction"] in (14, 16)
            talk[r["entry"]] = bool(LC.I(r["npcflag"]) & 3)
    return foe, talk


def _near(r, others, yards):
    return [o for o in others if (o["position_x"] - r["position_x"]) ** 2 + (o["position_y"] - r["position_y"]) ** 2 +
            (o["position_z"] - r["position_z"]) ** 2 < yards * yards]


def place(kind, rows, reforged, numbers, ref, bfa, quests, T, say):
    """rows: the spawns taken so far (changed in place). reforged: all of Reforged's as rows, numbers: its guid -> ours."""
    T.con.execute("CREATE TABLE IF NOT EXISTS phase_spawn (zone INTEGER, kind TEXT, guid INTEGER, entry INTEGER, rule TEXT, "
                  "bit INTEGER)")
    for zone, _path in LZ.files("phases", "py"):
        H, P = hand(zone), Phases(ref, zone, quests)
        foe, talk = templates(bfa, ref) if kind == "creature" else ({}, {})
        ids = {numbers[r["guid"]]: {LC.I(x) for x in str(r["PhaseId"] or "0").split()} for r in ref.q(
            "SELECT guid, PhaseId FROM %s WHERE map = ?" % kind, (LC.MAP,))}
        rows[:] = [r for r in rows if r["zoneId"] != zone or r["phaseMask"] == 1]       # picks out of a phase: back by rule
        have, at, gone, used = {r["id"] for r in rows if r["zoneId"] == zone}, defaultdict(list), set(), set()
        n, odd = Counter(), Counter()
        for r in rows:
            at[r["id"]].append(r)
        out = []
        for r in reforged:
            if r["zoneId"] != zone or r["id"] in H.LEAVE.get(kind, ()):
                continue
            what, groups = P.rule(ids[r["guid"]])
            if what in ("free", "always"):
                if r["id"] in have or not H.wanted(kind, r):
                    continue
                rule = "always"
            else:
                rule = text(groups)
                key = next((k for k in ((r["id"], rule), rule) if k in H.RULES), None)
                used.add(key)
                rule = H.RULES.get(key, rule)
                if rule in ("never", "leave"):
                    n["left out"] += 1
                    continue
            r["phaseMask"], bit = 1, 0
            if rule == "always":
                if _near(r, at[r["id"]], TWIN):
                    continue
            else:
                rule = text(parse(rule))
                calm = talk.get(r["id"]) and not foe.get(r["id"])
                bit = 0 if calm else H.BITS.get(rule, (0,))[0]
                if foe.get(r["id"]) and not bit:
                    odd["enemy %d with a condition only: %s" % (r["id"], rule)] += 1
                r["phaseMask"] = 1 << bit if bit else 1
                gone |= {o["guid"] for o in _near(r, at[r["id"]], TWIN)}
                T.con.execute("INSERT INTO phase_spawn VALUES (?,?,?,?,?,?)", (zone, kind, r["guid"], r["id"], rule, bit))
            n["bit" if bit else "always" if rule == "always" else "condition"] += 1
            out.append(r)
        rows[:] = [r for r in rows if r["guid"] not in gone and not (
            r["zoneId"] == zone and r["id"] in H.ONLY_PHASED.get(kind, ()))] + out
        for (k, e), places in sorted(getattr(H, "WINDOWS", {}).items()):
            if k != kind:
                continue
            every, chosen = [r for r in rows + reforged if r["id"] == e and r["zoneId"] == zone], []
            for x, y, rule in places:
                r = min(every, key=lambda r: (r["position_x"] - x) ** 2 + (r["position_y"] - y) ** 2)
                assert (r["position_x"] - x) ** 2 + (r["position_y"] - y) ** 2 < 25, "WINDOWS: no %s %d at %s, %s" % (kind, e, x, y)
                r["phaseMask"] = 1
                T.con.execute("DELETE FROM phase_spawn WHERE kind = ? AND guid = ?", (kind, r["guid"]))
                if rule != "always":
                    T.con.execute("INSERT INTO phase_spawn VALUES (?,?,?,?,?,0)", (zone, kind, r["guid"], e, text(parse(rule))))
                chosen.append(r)
            T.con.executemany("DELETE FROM phase_spawn WHERE kind = ? AND guid = ?", [
                (kind, r["guid"]) for r in every if all(r["guid"] != c["guid"] for c in chosen)])
            rows[:] = [r for r in rows if r["id"] != e or r["zoneId"] != zone] + chosen
        say("phases of zone %d, %s spawns:" % (zone, kind), dict(n), "always visible doubles left out:", len(gone))
        say("   rules of the hand file no %s has:" % kind, sorted(map(str, set(H.RULES) - used)))
        for k, c in sorted(odd.items()):
            say("  ", k, "x%d" % c)
        ruled, mine = {r["id"] for r in out}, {r["guid"] for r in out}
        say("   always visible besides their phased spawns:", dict(Counter(
            r["id"] for r in rows if r["zoneId"] == zone and r["id"] in ruled and r["guid"] not in mine and r["phaseMask"] == 1)))


# ---- the importer (zones/fixes_<zone>.py calls install) ----------------------------------------------------------------
def spawns(zone):
    """[(kind, number, entry, rule, bit, area, x, y, npc flag)] of the built database"""
    con = sqlite3.connect("file:%s/db/legion548.sqlite?mode=ro" % LC.STAGE, uri=True)
    if not con.execute("SELECT 1 FROM sqlite_master WHERE name = 'phase_spawn'").fetchone():
        return []
    out = []
    for kind in ("creature", "gameobject"):
        out += [(kind, *r) for r in con.execute(
            "SELECT p.guid, p.entry, p.rule, p.bit, s.areaId, s.position_x, s.position_y FROM phase_spawn p JOIN %s s ON "
            "s.guid = p.guid WHERE p.zone = ? AND p.kind = ? ORDER BY p.guid" % kind, (zone, kind))]
    con.close()
    return out


def conditions(kind, entry, guid, name, rule):
    return [[30, 0 if kind == "creature" else 1, entry, guid, n, 47, 0, q, m, 0, 0, 0, 0, "",
             "%s - visible while %s (DC)" % (name, rule if len(rule) < 150 else rule[:147] + "...")]
            for n, g in enumerate(parse(rule)) for q, m in g]


def quest_rows(zone, H, sp):
    """dc_quest_phase: [map, bit, quest, mask, quest2, mask2, team, areas, comment]; the areas are the ones the spawns stand in"""
    areas = defaultdict(set)
    for _k, _g, _e, rule, bit, area, *_ in sp:
        if bit:
            areas[rule].add(area)
    out = []
    for rule, ar in sorted(areas.items(), key=lambda kv: H.BITS[kv[0]][0]):
        bit, why = H.BITS[rule][:2]
        ids = " ".join(map(str, sorted(ar - {zone}) or [zone]))
        for g in parse(rule):
            assert 1 <= len(g) <= 2, "a rule of dc_quest_phase holds two quests at most: " + rule
            a, b = (list(g) + [(0, 0)])[:2]
            out.append([LC.MAP, 1 << bit, a[0], a[1], b[0], b[1], 0, ids, "%s: %s" % (LZ.FOLDER[zone], why)])
    keys = [tuple(r[:7]) for r in out]
    assert len(keys) == len(set(keys)), "two rules with one key"
    return out


def install(zone, G, PC, IC):
    H, sp = hand(zone), spawns(zone)
    by_bit, rules = defaultdict(list), {(k, g + PC.GUID_OFF): r for k, g, _e, r, b, *_ in sp if not b}
    for s in sp:
        if s[4]:
            by_bit[s[4]].append(s)
    G.PHASE_RULES[zone] = [dict(
        bit=1 << b, areas=tuple(sorted({s[5] for s in ss})), quest=min(q for s in ss for g in parse(s[3]) for q, _m in g),
        source="phases in LegionCore-Reforged", why="; ".join(sorted({"%s (%s)" % (H.BITS[s[3]][1], s[3]) for s in ss})))
        for b, ss in sorted(by_bit.items())]
    PC.PHASE_BITS.clear()                       # the bits there are map 870's
    PC.PHASE_BITS.update({x["bit"]: (zone, x["why"]) for x in G.PHASE_RULES[zone]})
    mine, old, w04 = G.COND_EXTRA.setdefault(zone, []), G.Import.conditions, G.Import._w04

    def with_spawns(self):
        if self.zone == zone:
            for kind, rows, tpl in (("creature", self.cre_rows, self.ct_by), ("gameobject", self.go_rows, self.gtpl_src)):
                for r in rows:
                    rule = rules.get((kind, r[0]))
                    if rule:
                        name = (tpl.get(r[1]) or {}).get("name") or "%s %d" % (kind, r[1])
                        mine.extend(conditions(kind, r[1], r[0], name, rule))
        return old(self)

    def spawn_file(self, gen, Z):
        if self.zone == zone:
            write_rows(zone, H, sp, self.out_dir, IC)
        return w04(self, gen, Z)
    G.Import.conditions, G.Import._w04 = with_spawns, spawn_file


def write_rows(zone, H, sp, folder, IC):
    rows = quest_rows(zone, H, sp)
    bits = sorted({r[1] for r in rows})
    cols = ("map", "phase_mask", "quest", "quest_status_mask", "quest2", "quest2_status_mask", "team", "areas", "comment")
    drop = "DELETE FROM `dc_quest_phase` WHERE `map` = %d AND `phase_mask` IN (%s) AND `comment` LIKE '%s: %%';\n" % (
        LC.MAP, IC.in_list(bits), LZ.FOLDER[zone])
    head = """%s: the quest phases (dc_quest_phase with areas)

ONLY AFTER THE WORLDSERVER BUILD that reads the column `areas` (foundations of the Broken Isles, patches 04 and 05) and after
05_quest_phase_areas.sql: an older worldserver would show every rule on the whole map. Not in the numbered list for that reason.
Until this file is in, the spawns with a bit are seen by nobody; everything else of the zone works without it.
Quest bits used on map %d: %s. Read at startup.""" % (LZ.FOLDER[zone], LC.MAP, ", ".join(str(b.bit_length() - 1) for b in bits))
    body = IC.block("dc_quest_phase", drop, IC.insert("dc_quest_phase", cols, rows))
    for title, out, into in getattr(H, "AFTER_BUILD", ()):          # further rows that only the new worldserver understands
        body += IC.block(title, out, into)
        drop += out
    IC.write(folder, FILE + ".sql", head, body)
    IC.write(folder, FILE + "_revert.sql", "%s: takes the rows of %s.sql out again" % (LZ.FOLDER[zone], FILE), drop)


# ---- report ------------------------------------------------------------------------------------------------------------
def report(zone):
    H, sp = hand(zone), spawns(zone)
    name = {LC.I(r["ID"]): r["AreaName_lang"] for r in LC.wago("AreaTable")}
    groups = defaultdict(list)
    for s in sp:
        groups[s[3], s[4]].append(s)
    for (rule, bit), ss in sorted(groups.items(), key=lambda kv: (-kv[0][1], -len(kv[1]))):
        if bit:
            print("bit %d, %d spawns, %s: %s, areas %s" % (bit, len(ss), H.BITS[rule][1], rule, ", ".join(
                "%d %s x%d" % (a, name.get(a), n) for a, n in Counter(s[5] for s in ss).most_common())))
    print("with a condition: %d spawns, %d rules" % (sum(not s[4] for s in sp), sum(not b for _r, b in groups)))
    points = []
    ref = LC.Db("reforged")
    for table in ("creature", "gameobject"):
        points += [(s["x"], s["y"], s["area"] or s["zone"]) for s in ref.spawns(table, LC.MAP)]
    grid = defaultdict(list)
    for p in points:
        grid[int(p[0] // VIEW), int(p[1] // VIEW)].append(p)
    used = {}
    for (rule, bit), ss in groups.items():
        if bit:
            seen = {p[2] for s in ss for i in (-1, 0, 1) for j in (-1, 0, 1)
                    for p in grid.get((int(s[6] // VIEW) + i, int(s[7] // VIEW) + j), ())
                    if (p[0] - s[6]) ** 2 + (p[1] - s[7]) ** 2 < VIEW ** 2}
            used[rule] = (bit, {s[5] for s in ss} - {zone}, seen)
    bad = [(a, b) for a in used for b in used if a < b and used[a][0] == used[b][0] and
           (used[a][1] & used[b][2] or used[b][1] & used[a][2])]
    print("bits used: %s; free of 1-18: %s" % (sorted({v[0] for v in used.values()}),
                                               sorted(set(QUEST_BITS) - {v[0] for v in used.values()})))
    print("rules of the hand file without a spawn:", sorted(set(H.BITS) - set(used)) or "none")
    for a, b in bad:
        print("CHECK FAILED: bit %d is shared by two rules in sight of each other: %s / %s" % (used[a][0], a, b))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    sys.exit(max(report(int(z)) for z in sys.argv[1:] or [7637]))
