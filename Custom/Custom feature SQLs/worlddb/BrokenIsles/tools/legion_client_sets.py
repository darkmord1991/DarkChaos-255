#!/usr/bin/env python3
"""Broken Isles: the client side of the finished instances and of the world bosses' spells, one set per folder, in release order.
Builds only; the client is read, never written. Built on legion_client_release.py (make_set, tables, plan ...).

    python legion_client_sets.py build [folder ...]     the sets (without a name: all), each -> looks/rel_<folder>/set
    python legion_client_sets.py needs                  what the SQL of the sets, the zones and the world quests names and neither the
                                                        client nor a set has
    python legion_client_sets.py union part1            Suramar's set, ZonesRest and WorldBossSpells as one -> looks/rel_part1/set (number 122004)
    python legion_client_sets.py union                  the sets that are not in the client yet as one -> looks/rel_instances/set (number 122001)
    then, with the main session's go:  python legion_client_release.py <number> dry | write | verify | back

A set holds rows and files that neither the client nor an earlier set has: Suramar's (rel_7637), ZonesRest, WorldBossSpells, then ORDER.
Of a stage come: looks, sounds, visuals, spells, and its closure (items with the bosses' and chests' variants and their pictures,
factions, locks, vehicles and their seats). ZonesRest is all the five zones' stage has beyond the client and Suramar's
set: that closure, and what a later run of the zones brought (weapons, spells, sounds). NOT in here:
map rows, terrain, class ranks.
The stages are only read (junctions and hard links); a set is built anew when its stage was.

Two stages that want other content for one number: a fault, but for spell visuals the later one gets a number of its own (OWN; main session,
12-24), as only client rows point there; everything of its stage that names the old number follows. A SpellVisual number would also be in
the server's spells: that stays a fault. Where one side only lacks a sound or a world effect, both get the fuller row (FULLER).
Every such case is in set.md ("own numbers") and in looks/sets/own_numbers.json.
An instance's stage counts what the zones and earlier instances bring as there, also those that are not finished. Rows and files of
these are taken from their stage into the first set that needs them, and named in set.md ("taken from").
Models that the instance's own map package or the island's terrain brings are listed in set/needs_map.txt: not a fault, but the set
must not go out before them.
"""
import csv
import glob
import json
import os
import re
import shutil
import sys
import time
import _winapi
from collections import Counter, defaultdict

import legion_client_release as L

STEP3 = "K:/tmp/legion_step3/"
ZONES_STAGE = "K:/tmp/legion_step1"
REST, BOSSES, ASSAULTS = "ZonesRest", "WorldBossSpells", "LegionAssaults"
ORDER = ["EyeOfAzshara", "VaultOfTheWardens", "DarkheartThicket", "BlackRookHold", "VioletHoldLegion", "NeltharionsLair", "HallsOfValor", "MawOfSouls",
         "CourtOfStars", "TheArcway", "ReturnToKarazhan", "CathedralOfEternalNight", "SeatOfTheTriumvirate", "EmeraldNightmare", "TrialOfValor",
         "TheNighthold", "TombOfSargeras", "Antorus"]        # d_setup.ORDER
LATER = []                                                  # instances still in work: no set, but what they bring counts as there for the later ones
SETS = [REST, BOSSES] + ORDER + [ASSAULTS]
# the bosses' stage with its 23 missing sounds and the visuals run once more (looks helper, 12-24)
SOURCE = {REST: ZONES_STAGE, BOSSES: STEP3 + "looks/wb_stage", ASSAULTS: STEP3 + "looks/rel_assaults", **{d: STEP3 + "dungeons/" + d for d in ORDER}}
# stages without a set, only their SQL is held against the client and all sets
CHECKED = {"WorldQuests": STEP3 + "worldquests/stage", "Assaults": STEP3 + "assaults/stage", "TheZones": ZONES_STAGE}
UNION, PART1 = 122001, 122004
NUMBERS = STEP3 + "looks/sets/own_numbers.json"
OWN = {"SpellVisualEffectName": 119600, "SpellVisualKit": 119600, "SpellVisualKitModelAttach": 119600}     # d_setup.py and o_setup.py end below
PARTS = [("looks", "looks/dbc_rows/*.csv", "looks/dbc_rows"), ("sounds", "sounds/dbc_rows/*.csv", "sounds/dbc_rows"),
         ("visuals", "visuals/dbc_rows/*.csv", "visuals/dbc_rows"), ("spells", "spells/stage/csv/*.csv", "spells/stage/csv"),
         ("items", "dbc_closure/stage/csv/*.csv", "items/dbc_rows"), ("items", "out/ladder/ladder_item_csv_rows.csv", "items/dbc_rows"),
         ("items", "out/variant_item_csv_rows_*.csv", "items/dbc_rows"), ("looks", "map_rows/GameObjectDisplayInfo.csv", "looks/dbc_rows")]
CLOSURE = {"Item", "ItemDisplayInfo", "Faction", "FactionTemplate", "Lock", "SpellFocusObject", "Vehicle", "VehicleSeat"}
# packages that bring models: the zones' terrain, then every instance's map
ZONES_TREE = STEP3 + "terrain/client_release/zones5_test/tree"
# number -> the set whose row is the fuller one of the two
FULLER = {("SpellVisualKit", "73571"): "EmeraldNightmare", ("SpellVisualKit", "82425"): "TombOfSargeras"}
EXTRA = STEP3 + "looks/sets/extra"                      # files no stage has, out of the local retail client
MADE = STEP3 + "looks/sets/made"                        # rows no stage has any more, laid out as a stage
ROOTS = ("looks/models/baked", "looks/bakes/stage", "sounds/client", "visuals/client", "spells/stage/client", "looks/custom/stage")
KIND = {"CreatureDisplayInfo": "looks", "CreatureDisplayInfoExtra": "looks", "CreatureModelData": "looks", "GameObjectDisplayInfo": "looks",
        "ParticleColor": "looks", "ItemDisplayInfo": "items", "Item": "items", "SoundEntries": "sounds", "CreatureSoundData": "sounds",
        "NPCSounds": "sounds", "FootstepTerrainLookup": "sounds", "SpellVisual": "visuals", "SpellVisualKit": "visuals",
        "SpellVisualKitModelAttach": "visuals", "SpellVisualEffectName": "visuals", "SpellMissileMotion": "visuals", "SpellIcon": "spells",
        "SpellCastTimes": "spells", "SpellDuration": "spells", "SummonProperties": "spells", "Spell": "spells",
        **{t: "items" for t in ("Faction", "FactionTemplate", "Lock", "SpellFocusObject", "Vehicle", "VehicleSeat")}}
HARD = [("Vehicle", r"SeatID_\d", "VehicleSeat"), ("FactionTemplate", "Faction", "Faction")]           # besides L.REFS
LINKS = HARD + [(t, pat, to) for t, pat, to, _h in L.REFS] + [
    ("CreatureSoundData", r"(Sound(?!Footstep).*|CustomAttack_\d|LoopSound|BirthSound|SpellCastDirectedSound|SubmergeS.*|SubmergedS.*)", "SoundEntries"),
    ("CreatureSoundData", "NPCSoundID", "NPCSounds"), ("CreatureSoundData", "CreatureSoundDataIDPet", "CreatureSoundData"),
    ("SpellVisual", "MissileSound|AnimEventSoundID", "SoundEntries"), ("FootstepTerrainLookup", "SoundID|SoundIDSplash", "SoundEntries")]
WRITTEN = defaultdict(set)                  # {table: the rows our client writes brought}
for _tables in L.released().values():
    for _t, _ids in _tables.items():
        WRITTEN[_t].update(_ids)
TABLES, BY, STAGED, _stage, _read, _chain = {}, {}, {}, L.zone_stage, L.read, L.chain


def number(x):
    try:
        return float(x)
    except ValueError:
        return x


def same(a, b):
    return a == b or len(a) == len(b) and all(p == q or number(p) == number(q) for p, q in zip(a, b))


def rows_of(path, head):
    """rows of a stage's CSV, with or without a head line"""
    with open(path, encoding="utf-8-sig", newline="") as fh:
        out = [r for r in csv.reader(fh) if r]
    if out and not out[0][0].lstrip("-").isdigit():
        assert [c.lower() for c in out[0]] == [c.lower() for c in head], ("other columns", path)
        out = out[1:]
    return out


# ------------------------------------------------------------------ the client and the earlier sets as one
class Over:
    """the client's archives with the sets built so far on top; what make_set asks of a Chain"""

    def __init__(self):
        self.chain = _chain()
        self.names = {L.norm(n) for label, _p, _h in self.chain.archives for n in self.chain.listfile(label)}
        self.archives, self.files, self.layers, self.owner = [("all", None, None)], {}, [], {}

    def add(self, name):
        root = L.zone_stage(name) + "/set/tree"
        for d, _s, fs in os.walk(root):
            for f in fs:
                p = os.path.join(d, f)
                n = L.norm(os.path.relpath(p, root))
                self.files[n], self.owner[n] = p, name
        with open(L.zone_stage(name) + "/set/layers.tsv", encoding="utf-8") as fh:
            self.layers += fh.read().splitlines()

    def listfile(self, _label):
        return self.names | set(self.files)

    def read(self, name):
        n = L.norm(name)
        if n in self.files:
            with open(self.files[n], "rb") as fh:
                return fh.read()
        b = self.chain.read(name)
        if n == L.LAYERS and self.layers:
            b += (b"" if b.endswith(b"\n") else b"\n") + "".join(x + "\n" for x in self.layers).encode()
        return b

    def exists(self, name):
        return L.norm(name) in self.files or self.chain.exists(name)

    def locate(self, name):
        n = L.norm(name)
        return ("set " + str(self.owner[n]), None) if n in self.files else self.chain.locate(name)

    def close(self):
        pass


def table(t):
    """(columns, {id: row}) of the shared CSV with the rows of the sets built so far"""
    if t not in TABLES:
        TABLES[t] = _read("%s/%s.csv" % (L.CSVS, t))
        for x, k in L.FILL:                 # what a repair of a zone's row says that waits for the same write (143986 in rel_7541)
            if x == t and k in TABLES[t][1]:
                TABLES[t][1][k] = L.filled(t, TABLES[t][0], TABLES[t][1][k])
        BY[t] = dict.fromkeys(TABLES[t][1], "client")
    return TABLES[t]


def add_rows(name):
    for p in glob.glob(L.zone_stage(name) + "/set/rows/*.csv"):
        t = os.path.basename(p)[:-4]
        for k, r in _read(p)[1].items():
            if k not in table(t)[1]:
                TABLES[t][1][k], BY[t][k] = r, str(name)


def read(path):
    d, f = os.path.split(path)
    return table(f[:-4]) if os.path.normcase(d) == os.path.normcase(L.CSVS) else _read(path)


# ------------------------------------------------------------------ one stage -> the folder make_set reads
def clear(s):
    """our folder without what an earlier build put there; the links go, never what they show"""
    for d, subs, _f in os.walk(s, topdown=True):
        for x in list(subs):
            p = os.path.join(d, x)
            if os.path.isjunction(p):
                os.rmdir(p)
                subs.remove(x)
    for x in ("looks", "sounds", "visuals", "spells", "items", "dbc_closure", "sql", "set", "work"):
        shutil.rmtree(s + "/" + x, ignore_errors=True)


def link(a, b):
    os.makedirs(os.path.dirname(b), exist_ok=True)
    if os.path.isdir(a):
        _winapi.CreateJunction(os.path.abspath(a), os.path.abspath(b))
    else:
        os.makedirs(b)


def copy(a, b, empty=""):
    os.makedirs(os.path.dirname(b), exist_ok=True)
    if os.path.exists(a):
        shutil.copyfile(a, b)
    else:
        with open(b, "w", encoding="utf-8", newline="\n") as fh:
            fh.write(empty)


OWN_IDS = {"Spell": "spells", "Item": "items", "Lock": "locks", "Faction": "factions", "FactionTemplate": "faction_templates", "Vehicle": "vehicles",
           "SpellFocusObject": "spell_focus"}


def own_ids(src, t):
    """the numbers a stage calls its own (out/staged_ids.json), None if it does not say"""
    p = src + "/out/staged_ids.json"
    if t not in OWN_IDS or not os.path.exists(p):
        return None
    with open(p, encoding="utf-8") as fh:
        x = json.load(fh).get(OWN_IDS[t])
    return None if x is None else set(map(int, x))


def pull(name, src, bad):
    """{(part, table): {id: row}} of a stage: only rows that nobody before has; clashes [(table, id, whose)]; rows left out {table: number};
    every row of the stage that is not a copy of the client's"""
    out, clash, left, seen, every, old = {}, [], {}, {}, defaultdict(dict), Counter()
    for part, pattern, _to in PARTS:
        for p in sorted(glob.glob("%s/%s" % (src, pattern))):
            t = os.path.basename(p)[:-4]
            # _new: the same rows as in the whole copy beside it; the bosses' ladder is a copy of the zones' (their gear, not the bosses')
            if t.endswith("_new") or name == BOSSES and "ladder" in pattern:
                continue
            t = "Item" if "ladder" in pattern or "variant" in pattern else t
            head, have = table(t)
            rows = rows_of(p, head)
            if part == "items" and t not in CLOSURE:
                n = sum(r[0] not in have for r in rows)
                if n:
                    left[t] = n
                continue
            own = own_ids(src, t)
            for r in rows:
                k, r = r[0], L.filled(t, head, r)
                if k in have and (BY[t][k] == "client" and same(have[k], r) or name == REST and (BY[t][k] == "7637" or int(k) in WRITTEN.get(t, ()))):
                    continue                # of the zones' own rows the client's version stays (main session, 12-24)
                if k in have and BY[t][k] == "client" and own is not None and int(k) not in own:
                    old[t] += 1             # another session's row in the stage's whole copy of the table, changed in the shared one since
                    continue
                every[t][k] = r
                if k in have:
                    if not same(have[k], r):
                        clash.append((t, k, BY[t][k]))
                elif k in seen.setdefault(t, {}):
                    if not same(seen[t][k], r):
                        bad.append("%s %s: two parts of this stage want it" % (t, k))
                else:
                    seen[t][k] = r
                    out.setdefault((part, t), {})[k] = r
    if old:
        print("rows of other sessions in this stage's whole copies, changed in the shared table since, left alone:", dict(old))
    return out, clash, left, every


def donors(name):
    """[(name, stage)] whose rows count as there for this stage and may be in no set: the zones', unfinished instances before it"""
    import d_setup as D
    order = [D.INFO[m][0] for m in D.ORDER]
    before = [] if name not in order else [d for d in order[:order.index(name)] if d in LATER]
    return [("the zones' stage", ZONES_STAGE)] + [(d, STEP3 + "dungeons/" + d) for d in before] + [("the looks helper", MADE)]


def staged(stage, t):
    """{id: row} of a table in a stage, its shared part included"""
    if (stage, t) not in STAGED:
        out = {}
        for _part, pattern, _to in PARTS:
            for p in sorted(glob.glob("%s/%s" % (stage, pattern))):
                if ("Item" if "ladder" in pattern or "variant" in pattern else os.path.basename(p)[:-4]) == t:
                    for r in rows_of(p, table(t)[0]):
                        out.setdefault(r[0], r)
        STAGED[stage, t] = out
    return STAGED[stage, t]


def fetch(new, givers, bad, took, seeds):
    """rows that the new rows and the stage's SQL (seeds) name and nobody has yet: from the stage that counted as there; what only the
    SQL names, also from any other stage"""
    mine, queue = defaultdict(dict), []
    for (_part, t), rows in new.items():
        for k, r in rows.items():
            mine[t][k] = r
            queue.append((t, k))
    cols = {t: [(i, to) for i, c in enumerate(table(t)[0]) for t2, pat, to in LINKS if t2 == t and re.fullmatch(pat, c)] for t in {x[0] for x in LINKS}}

    def want(t, k, more=()):
        k = k.split(".")[0]
        if k in ("", "0", "4294967295") or k.startswith("-") or k in mine[t] or k in table(t)[1]:
            return
        for who, stage in list(givers) + list(more):
            r = staged(stage, t).get(k)
            if r:
                mine[t][k] = r
                new.setdefault((KIND[t], t), {})[k] = r
                took[who, t].append(k)
                queue.append((t, k))
                if t == "SpellVisualKit":
                    i = table("SpellVisualKitModelAttach")[0].index("ParentSpellVisualKitID")
                    for a, x in staged(stage, "SpellVisualKitModelAttach").items():
                        if x[i] == k:
                            want("SpellVisualKitModelAttach", a)
                return
    steps = table("FootstepTerrainLookup")[0].index("CreatureFootstepID")
    for t, k in sorted(seeds):
        want(t, k, [(d, STEP3 + "dungeons/" + d) for d in ORDER + LATER])
    while queue:
        t, k = queue.pop()
        r = mine[t][k]
        for i, to in cols.get(t, ()):
            if to in KIND:
                want(to, r[i])
        if t == "CreatureSoundData":
            g = r[table(t)[0].index("SoundFootstepID")]
            if g != "0" and not any(x[steps] == g for y in (table("FootstepTerrainLookup")[1], mine["FootstepTerrainLookup"]) for x in y.values()):
                for _who, stage in givers:
                    for a, x in staged(stage, "FootstepTerrainLookup").items():
                        if x[steps] == g:
                            want("FootstepTerrainLookup", a)
    for t, pat, to in HARD:
        lost = {r[i] for r in mine[t].values() for i, c in enumerate(table(t)[0]) if re.fullmatch(pat, c)} - {"0", ""} - set(mine[to]) - set(table(to)[1])
        if lost:
            bad.append("%s.%s -> %s: no row %s" % (t, pat, to, sorted(lost)[:10]))


class Files:
    """files of other stages by their name in the client"""

    def __init__(self):
        self.have = {}

    def index(self, root):
        if root not in self.have:
            self.have[root] = {L.norm(os.path.relpath(os.path.join(d, f), root)): os.path.join(d, f) for d, _s, fs in os.walk(root) for f in fs}
        return self.have[root]

    def find(self, name, givers, src):
        """[(name, file, folder in the stage, whose)]: the file, and with a model its skins and animations"""
        stem = re.escape(name[:-3]) if name.endswith(".m2") else None
        places = [(who, s, r) for who, s in givers for r in ROOTS] + [("the stage's bake", src, "visuals/bake/baked")]
        places += [(who + ", its bake", s, "visuals/bake/baked") for who, s in givers]
        for who, s, r in places:
            x = self.index("%s/%s" % (s, r))
            if name in x:
                to = "visuals/client" if r == "visuals/bake/baked" else r
                return [(n, x[n], to, who) for n in x if n == name or stem and re.fullmatch(stem + r"(\d\d\.skin|\d{4}-\d\d\.anim)", n)]
        x = self.index(EXTRA)
        return [(name, x[name], "looks/models/baked", "the local retail client")] if name in x else []


FILES = Files()


def terrain(name, model):
    """which map package brings a model the client lacks, whole with skin and pictures: the zones' terrain, this or another instance's map"""
    zones = FILES.index(ZONES_TREE)
    for who, root in [("the zones' terrain", ZONES_TREE)] + [("the map of " + d, STEP3 + "dungeons/%s/terrain/client" % d) for d in sorted(ORDER, key=lambda d: d != name)]:
        x = FILES.index(root)
        if model in x and all(n in x or n in zones or n in OVER.names or n in OVER.files for n in [model[:-3] + "00.skin"] + L.m2_textures(x[model])):
            return who
    return None


def building(name, wmo):
    """which map package brings a WMO file with all its groups"""
    for who, root in [("the zones' terrain", ZONES_TREE)] + [("the map of " + d, STEP3 + "dungeons/%s/terrain/client" % d) for d in sorted(ORDER, key=lambda d: d != name)]:
        x = FILES.index(root)
        if wmo in x:
            with open(x[wmo], "rb") as fh:
                b = fh.read()
            rooms = int.from_bytes(b[b.index(b"DHOM") + 12:][:4], "little")          # MOHD: materials, groups
            if all("%s_%03d.wmo" % (wmo[:-4], i) in x for i in range(rooms)):
                return who
    return None


OVER = None


def settle(name, new, clash, every, bad, say, givers):
    """the later stage's spell visual rows get numbers of their own where an earlier set has other content"""
    A, K, E, V = "SpellVisualKitModelAttach", "SpellVisualKit", "SpellVisualEffectName", "SpellVisual"
    col = {t: {c: i for i, c in enumerate(table(t)[0])} for t in (A, K, E, V)}
    own = {}
    if os.path.exists(NUMBERS):
        with open(NUMBERS, encoding="utf-8") as fh:
            own = json.load(fh)
    todo, alike = {}, {}

    def kit(k, mine):
        """a kit's content without its number: values, and of every attached model its effect and place"""
        def row(t, i):
            return mine and every[t].get(i) or table(t)[1].get(i) or next((x for x in (staged(q, t).get(i) for _w, q in givers) if x), None)
        r, c = row(K, k), col[A]
        if r is None:
            return None
        links = dict(table(A)[1], **(every[A] if mine else {}))
        effect = lambda i: tuple(map(number, (row(E, i) or [i, i])[1:]))
        return ([effect(v) if re.fullmatch(r".*Effect(_\d)?$", n) and v != "0" else number(v) for n, v in zip(table(K)[0], r)][1:],
                sorted(([effect(x[c["SpellVisualEffectNameID"]])] + [number(v) for v in x[c["AttachmentID"]:]] for x in links.values()
                        if x[c["ParentSpellVisualKitID"]] == k), key=str))
    for t, k, who in clash:
        if t in OWN:
            todo[t, k] = who
        elif t == V and (d := [i for i, (x, y) in enumerate(zip(table(V)[1][k], every[V][k])) if number(x) != number(y)]) and all(
                table(V)[0][i].endswith("Kit") and kit(every[V][k][i], True) == kit(table(V)[1][k][i], False) is not None for i in d):
            alike.update({every[V][k][i]: table(V)[1][k][i] for i in d})        # one Legion kit, copied by two stages under two numbers
            say.append("%s %s of %s stays: its kits %s are the same as this stage's %s" % (
                V, k, who, " ".join(table(V)[1][k][i] for i in d), " ".join(every[V][k][i] for i in d)))
        else:
            bad.append("%s %s: %s has it with other content" % (t, k, who))
    for a in [a for a, r in every[A].items() if r[col[A]["ParentSpellVisualKitID"]] in alike]:
        todo.pop((A, a), None)
        new.get(("visuals", A), {}).pop(a, None)
    for t, k in [x for x in todo if x[0] == A]:
        r, old = every[A][k], table(A)[1][k]
        i, p = col[A]["SpellVisualEffectNameID"], col[A]["ParentSpellVisualKitID"]
        a = every[E].get(r[i]) or table(E)[1].get(r[i]) or next((x for x in (staged(q, E).get(r[i]) for _w, q in givers) if x), None)
        b = table(E)[1].get(old[i])
        if a and b and same(a[1:], b[1:]) and same(r[:i] + r[i + 1:], old[:i] + old[i + 1:]):
            say.append("%s %s: another number for the same effect (%s, %s): the earlier row stays" % (A, k, old[i], r[i]))
            del todo[A, k]
        elif r[p] in table(K)[1]:
            todo.setdefault((K, r[p]), BY[K][r[p]])
    for t, k in [x for x in todo if x[0] == K]:             # a kit of its own needs its models too
        for a, r in every[A].items():
            if r[col[A]["ParentSpellVisualKitID"]] == k:
                todo.setdefault((A, a), "")
    new_id = {(K, k): v for k, v in alike.items()}
    for k in alike:
        todo.pop((K, k), None)
        new.get(("visuals", K), {}).pop(k, None)

    def give(t, k):
        key = "%s|%s|%s" % (name, t, k)
        if key not in own:
            used = {int(v) for q, v in own.items() if q.split("|")[1] == t}
            own[key] = next(n for n in range(OWN[t], OWN[t] + 400) if n not in used and str(n) not in table(t)[1])
        return str(own[key])
    vis = {t: new.setdefault(("visuals", t), {}) for t in (E, K, A, V)}
    for t in (E, K, A):
        for t2, k in sorted(todo):
            r = every[t].get(k)
            if t2 != t or r is None:
                if t2 == t:
                    bad.append("%s %s: its row is not in this stage" % (t, k))
                continue
            twin = next((i for i, x in table(t)[1].items() if same(x[1:], r[1:])), None) if t == E else None
            new_id[t, k] = twin or give(t, k)
            vis[t].pop(k, None)
            if not twin:
                vis[t][new_id[t, k]] = [new_id[t, k]] + r[1:]
            if k in table(t)[1]:
                say.append("%s %s of %s stays, this set's is %s%s: %s" % (t, k, BY[t][k], new_id[t, k], " (a row that is there)" if twin else "", "; ".join(
                    "%s %s | %s" % (c, x, y) for c, x, y in zip(table(t)[0], table(t)[1][k], r) if number(x) != number(y)) or "a model of such a kit"))
    points = [(K, r".*Effect(_\d)?$", E), (A, "SpellVisualEffectNameID", E), (V, "MissileModel", E), (V, r".*Kit$", K),
              (A, "ParentSpellVisualKitID", K)]
    done = set()
    for t, pat, to in points:
        at = [i for c, i in col[t].items() if re.fullmatch(pat, c)]
        for k, r in list(vis[t].items()):
            r = list(r)
            for i in at:
                if (to, r[i]) in new_id:
                    done.add((to, r[i]))
                    r[i] = new_id[to, r[i]]
            vis[t][k] = r
        for k, r in every[t].items():            # rows both stages have alike keep showing the earlier one's
            if k in table(t)[1] and (t, k) not in new_id:
                say += ["%s %s, the same in %s, keeps the earlier %s %s" % (t, k, BY[t][k], to, r[i]) for i in at if (to, r[i]) in new_id]
    for t, k in list(new_id):
        if (t, k) not in done and t != A and k not in alike:
            say.append("%s %s: nothing new of this stage uses it, left out" % (t, k))
            vis[t].pop(new_id[t, k], None)
            if t == K:
                for a in [a for a, r in vis[A].items() if r[col[A]["ParentSpellVisualKitID"]] == new_id[t, k]]:
                    del vis[A][a]
    with open(NUMBERS, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(own, fh, indent=1, sort_keys=True)


def reached(new, src):
    """of the bosses' copy of all staged sounds the ones their spells, visuals and texts play"""
    want = set()
    for t, cols in (("SpellVisualKit", ("SoundID",)), ("SpellVisual", ("MissileSound", "AnimEventSoundID"))):
        h = table(t)[0]
        want |= {r[h.index(x)] for r in new.get(("visuals", t), {}).values() for x in cols}
    return want | {r.get("Sound", "0") for _t, r in sql_rows(src, {"creature_text"})}


def prepare(name, over):
    src, s, bad, say = SOURCE[name], L.zone_stage(name), [], []
    clear(s)
    new, clash, left, every = pull(name, src, bad)
    givers, took = donors(name), defaultdict(list)
    for (t, k), who in FULLER.items():
        if k in new.get(("visuals", t), {}) and who != name:
            r, full = new["visuals", t][k], staged(SOURCE[who], t)[k]
            if not same(r, full):
                say.append("%s %s: the fuller row of %s for both: %s" % (t, k, who, "; ".join(
                    "%s %s -> %s" % (c, x, y) for c, x, y in zip(table(t)[0], r, full) if x != y)))
                new["visuals", t][k] = full
                givers = givers + [(who, SOURCE[who])]
    if name == BOSSES:
        want = reached(new, src)
        new["sounds", "SoundEntries"] = {k: r for k, r in new.get(("sounds", "SoundEntries"), {}).items() if k in want}
    settle(name, new, clash, every, bad, say, givers)
    fetch(new, givers, bad, took, named(src))
    say += ["taken from %s: %s %s" % (who, t, " ".join(sorted(v, key=int))) for (who, t), v in sorted(took.items())]
    to = dict((part, d) for part, _p, d in PARTS)
    for (part, t), rows in new.items():
        if rows:
            L.write("%s/%s/%s.csv" % (s, to[part], t), table(t)[0], [rows[k] for k in sorted(rows, key=int)])
    for d in ROOTS:                         # small folders of hard links: files of other stages come beside them
        for n, p in FILES.index("%s/%s" % (src, d)).items():
            add_file(s, d, n, p)
        os.makedirs("%s/%s" % (s, d), exist_ok=True)
    for d in ("dbc_closure", "sql"):
        link(src + "/" + d, s + "/" + d)
    head = table("SoundEntries")[0]
    at, base = [i for i, c in enumerate(head) if re.fullmatch(r"File_?\d+", c)], head.index("DirectoryBase")
    for r in new.get(("sounds", "SoundEntries"), {}).values():
        for i in at:
            n = L.norm((r[base].rstrip("/\\") + "/" if r[base] else "") + r[i]) if r[i] else ""
            if n and n not in over.names and n not in over.files and not os.path.exists("%s/sounds/client/%s" % (s, n)):
                bring(s, n, givers, src, took)
    copy(src + "/looks/custom/CharSections.csv", s + "/looks/custom/CharSections.csv", ",".join(table("CharSections")[0]) + "\n")
    copy(src + "/looks/particles/wxl-particle-layers.azsuna.tsv", s + "/looks/particles/wxl-particle-layers.azsuna.tsv")
    copy(src + "/visuals/layer_rows.tsv", s + "/visuals/layer_rows.tsv")
    for d, _s, fs in os.walk(src + "/dbc_closure/stage/client"):
        for f in fs:
            n = L.norm(os.path.relpath(os.path.join(d, f), src + "/dbc_closure/stage/client"))
            if n.startswith("interface/") and n.endswith(".blp"):
                os.makedirs(os.path.dirname(s + "/items/client/" + n), exist_ok=True)
                os.link(os.path.join(d, f), s + "/items/client/" + n)
    # files and layer rows that an earlier set brings with other content
    for root in ("looks/models/baked", "looks/bakes/stage", "sounds/client", "visuals/client", "spells/stage/client", "items/client"):
        for d, _s, fs in os.walk("%s/%s" % (s, root)):
            for f in fs:
                p = os.path.join(d, f)
                n = L.norm(os.path.relpath(p, "%s/%s" % (s, root)))
                if n in over.files:
                    with open(p, "rb") as a, open(over.files[n], "rb") as b:
                        if a.read() != b.read() and not (name == REST and over.owner[n] == 7637):      # one stage, two parts: Suramar's choice stays
                            bad.append("file %s: %s brings it with other content" % (n, over.owner[n]))
    old, ours = defaultdict(set), defaultdict(set)
    for x in over.layers:
        old[x.split("\t")[0].lower()].add(x.lower())
    for p in (s + "/looks/particles/wxl-particle-layers.azsuna.tsv", s + "/visuals/layer_rows.tsv"):
        with open(p, encoding="utf-8") as fh:
            for x in fh.read().splitlines():
                ours[x.split("\t")[0].lower()].add(x.lower())
    bad += ["layer rows of %s: an earlier set brings other ones" % m for m in ours if m in old and ours[m] != old[m]]
    late = other_visuals(src, new)
    if late:
        bad.append("spells whose visual is not the one of spell_visual_map.csv: %d: %s" % (len(late), late[:10]))
    return bad, say, left, givers


def add_file(s, folder, name, path):
    to = "%s/%s/%s" % (s, folder, name)
    if not os.path.exists(to):
        os.makedirs(os.path.dirname(to), exist_ok=True)
        os.link(os.path.realpath(path), to)


def bring(s, name, givers, src, took):
    got = FILES.find(name, givers, src)
    for n, p, folder, who in got:
        add_file(s, folder, n, p)
        took[who, "files"].append(n)
    if name.endswith(".m2") and got:                  # its particle layers
        stage = next((q for w, q in givers if w == got[0][3]), src)
        for a in ("looks/particles/wxl-particle-layers.azsuna.tsv", "visuals/layer_rows.tsv"):
            if os.path.exists("%s/%s" % (stage, a)):
                with open("%s/%s" % (stage, a), encoding="utf-8") as fh:
                    rows = [x for x in fh.read().splitlines() if L.norm(x.split("\t")[0]) == name]
                with open(s + "/visuals/layer_rows.tsv", encoding="utf-8") as fh:
                    old = fh.read()
                with open(s + "/visuals/layer_rows.tsv", "a", encoding="utf-8", newline="\n") as fh:
                    fh.write("\n" * (bool(old) and not old.endswith("\n")) + "".join(x + "\n" for x in rows if x not in old))
                if rows:
                    break
    return bool(got)


def complete(name, s, givers, took):
    """make_set, and again as long as a file it misses lies in another stage -> what stays missing, what a map package brings"""
    src, tried = SOURCE[name], set()
    while True:
        L.make_set(name)
        with open(s + "/set/set.md", encoding="utf-8") as fh:
            text = fh.read()
        faults = [x[2:] for x in text.split("\nFaults: ", 1)[1].split("\n")[1:] if x.startswith("- ")]
        with open(s + "/set/model_check.txt", encoding="utf-8") as fh:
            checks = [x for x in fh.read().split("\n") if re.search(r"SKIN_MISSING|texture missing: ", x)]
        maps, stay, want = {}, [], {}
        for x in faults + checks:
            m = re.match(r"(?:model|texture|spell model|skin picture|icon|skin) nowhere: (.+?)(?: \((?!file).*)?$", x) or re.search(r"texture missing: (\S.*?)(?: \(.*)?$", x)
            n = L.norm(m.group(1)) if m else ""
            if x.startswith("skin nowhere"):
                n = "textures/bakednpctextures/" + n
            if "SKIN_MISSING" in x:
                n = x.split()[0][:-3] + x.split()[-1] + ".skin"
                if n in OVER.names or n in OVER.files:          # make_set leaves out only what is there with the same bytes, or names it
                    continue
            m = re.match(r"object \d+: (\S+\.wmo) is not in the client$", x)          # a building as an object: its map package brings it with its rooms
            n = L.norm(m.group(1)) if m else n
            where = terrain(name, n) if n.endswith(".m2") else building(name, n) if m else None
            if where:
                maps[n] = where, x
            else:
                stay.append(x)
                if n and n not in tried:
                    want[n] = x
        tried |= set(want)
        if not any([bring(s, n, givers, src, took) for n in sorted(want)]):
            return stay, maps, text


def other_visuals(src, new):
    p, out = src + "/visuals/spell_visual_map.csv", []
    if os.path.exists(p):
        with open(p, encoding="utf-8", newline="") as fh:
            shown = {r["SpellID"]: r["SpellVisualID_1"] for r in csv.DictReader(fh)}
        i = table("Spell")[0].index("SpellVisualID_1")
        out = [(k, r[i], shown[k]) for k, r in new.get(("spells", "Spell"), {}).items() if number(shown.get(k, "0")) not in (0, number(r[i]))]
    return out


# ------------------------------------------------------------------ what the SQL names
def sql_rows(src, want):
    """(table, {column: value}) of the INSERTs in the stage's own SQL"""
    value = re.compile(r"\s*('(?:[^'\\]|\\.|'')*'|[^,()']+(?:\([^()]*\))?)\s*([,)])")
    more = re.compile(r"\s*,\s*(?=\()")
    for p in sorted(glob.glob(src + "/sql/*/*.sql")):
        if "revert" in p or os.path.basename(p).startswith("undo"):
            continue
        with open(p, encoding="utf-8") as fh:
            text = fh.read()
        for m in re.finditer(r"INSERT (?:IGNORE )?INTO `(\w+)` \(([^)]*)\)\s*VALUES\s*", text):
            if m.group(1) not in want:
                continue
            cols, at = re.findall(r"`(\w+)`", m.group(2)), m.end()
            while text[at:at + 1] == "(":
                at, row = at + 1, []
                while True:
                    v = value.match(text, at)
                    assert v, (p, text[at:at + 80])
                    row.append(v.group(1).strip().strip("'"))
                    at = v.end()
                    if v.group(2) == ")":
                        break
                yield m.group(1), dict(zip(cols, row))
                n = more.match(text, at)
                if not n:
                    break
                at = n.end()


CASTS = {11, 75, 85, 86, 134}         # SmartAI actions with a spell as first parameter
# object type -> the data fields with a lock and with a spell
LOCKS = {0: (1, None), 1: (1, None), 2: (0, None), 3: (0, None), 6: (0, 3), 10: (0, 10), 13: (0, None), 18: (None, 1), 22: (None, 0), 24: (0, None), 26: (0, None)}


def named(src):
    """{(kind, number): who} the SQL of a stage names"""
    out = {}
    want = {"creature_template", "gameobject_template_addon", "creature_template_model", "gameobject_template", "creature_text", "item_template", "creature_equip_template", "creature_template_addon",
            "creature_addon", "creature_template_spell", "npc_spellclick_spells", "smart_scripts", "npc_vendor"}
    for t, r in sql_rows(src, want):
        x = []
        if t == "creature_template_model":
            x = [("CreatureDisplayInfo", r["CreatureDisplayID"], "creature " + r["CreatureID"])]
        elif t == "creature_template":
            x = [("FactionTemplate", r.get("faction", "0"), "creature " + r["entry"]), ("Vehicle", r.get("VehicleId", "0"), "creature " + r["entry"])]
        elif t == "gameobject_template_addon":
            x = [("FactionTemplate", r.get("faction", "0"), "object " + r["entry"])]
        elif t == "gameobject_template":
            kind = int(r["type"])
            x = [("GameObjectDisplayInfo", r["displayId"], "object " + r["entry"])]
            x += [(to, r.get("Data%d" % LOCKS[kind][i], "0"), "object " + r["entry"]) for i, to in enumerate(("Lock", "Spell")) if kind in LOCKS and LOCKS[kind][i] is not None]
            if kind == 8:
                x.append(("SpellFocusObject", r.get("Data0", "0"), "object " + r["entry"]))
        elif t == "creature_text":
            x = [("SoundEntries", r.get("Sound", "0"), "text of " + r["CreatureID"])]
        elif t == "item_template":
            x = [("Item", r["entry"], r["name"]), ("ItemDisplayInfo", r["displayid"], "item " + r["entry"])]
        elif t == "creature_equip_template":
            x = [("Item", r["ItemID%d" % n], "hand of " + r["CreatureID"]) for n in (1, 2, 3)]
        elif t in ("creature_template_addon", "creature_addon"):
            who = r.get("entry", r.get("guid", ""))
            x = [("CreatureDisplayInfo", r.get("mount", "0"), "mount of " + who)] + [("Spell", a, "aura of " + who) for a in r.get("auras", "").split()]
        elif t == "creature_template_spell":
            x = [("Spell", r["Spell"], "creature " + r["CreatureID"])]
        elif t == "npc_spellclick_spells":
            x = [("Spell", r["spell_id"], "click on " + r["npc_entry"])]
        elif t == "npc_vendor":
            x = [("Item", r["item"], "vendor " + r["entry"])]
        elif t == "smart_scripts" and int(r["action_type"]) in CASTS:
            x = [("Spell", r["action_param1"], "SmartAI " + r["entryorguid"])]
        for kind, k, who in x:
            if re.fullmatch(r"\d+", k) and k != "0":
                out.setdefault((kind, k), who)
    return out


def elsewhere(t, k):
    """whose stage holds this row"""
    return [n for n, s in [("the zones' stage", ZONES_STAGE)] + [(d, STEP3 + "dungeons/" + d) for d in LATER + ORDER] if k in staged(s, t)]


def needs(names):
    """after build: every number a set's SQL names has its row in the client, in Suramar's set or in one of ours that comes no later"""
    seen = {}
    start()
    for n in SETS + list(CHECKED):
        if n in SETS:
            add_rows(n)
        if n not in names:
            continue
        lost, want = defaultdict(list), named(SOURCE.get(n) or CHECKED[n])
        for (t, k), who in sorted(want.items()):
            if k not in table(t)[1]:
                lost[t, " + ".join(elsewhere(t, k)) or "nobody"].append((k, who))
        print("== %s: %d numbers named, without a row: %d" % (n, len(want), sum(map(len, lost.values()))))
        for (t, who), x in sorted(lost.items()):
            print("   %-22s %4d  in %s: %s" % (t, len(x), who, "; ".join("%s (%s)" % y for y in x[:6])))
        seen[n] = {"%s | %s" % q: x for q, x in lost.items()}
    with open(STEP3 + "looks/sets/needs.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump(seen, fh, indent=1)
    return 0


# ------------------------------------------------------------------ all of them
def start():
    """the state after Suramar's set"""
    TABLES.clear()
    BY.clear()
    add_rows(7637)


def build(names):
    global OVER
    start()
    over, faults = Over(), {}
    OVER = over
    over.add(7637)
    L.chain, L.read = lambda: over, read
    for n in SETS:
        L.ZONES[n], s = n, L.zone_stage(n)
        if n in names:
            t0 = time.time()
            print("\n======== %s" % n, flush=True)
            bad, say, left, givers = prepare(n, over)
            L.JOINT, took = s, defaultdict(list)
            stay, maps, text = complete(n, s, givers, took)
            bad = stay + bad
            say += ["taken from %s: %s" % (who, " ".join(sorted(set(v)))) for (who, _t), v in sorted(took.items())]
            text = text[:text.index("\nFaults: ")] + "\nFaults: %d\n%s" % (len(bad), "".join("- %s\n" % x for x in bad))
            text += "\nModels that come with a map package: %d\n%s" % (len(maps), "".join("- %s: %s\n" % (w, x) for w, x in sorted(maps.values())))
            text += "\nOwn numbers, fuller rows, what comes from another stage: %d\n%s" % (len(say), "".join("- %s\n" % x for x in say))
            text += "\nRows of the stage that are not in this set (nobody ordered them): %s\n" % (left or "none")
            with open(s + "/set/set.md", "w", encoding="utf-8", newline="\n") as fh:
                fh.write(text)
            with open(s + "/set/needs_map.txt", "w", encoding="utf-8", newline="\n") as fh:
                fh.writelines("%s\t%s\n" % (m, w[0]) for m, w in sorted(maps.items()))
            if os.path.exists(s + "/set/client_inv.csv"):
                os.remove(s + "/set/client_inv.csv")         # 68 MB, only for the model check
            faults[n] = len(bad)
            for x in bad:
                print("FAULT", x)
            print("RESULT %s: faults %d, models of a map package %d, not in the set: %s; %.0f s" % (n, len(bad), len(maps), left or "none", time.time() - t0), flush=True)
        if not os.path.exists(s + "/set/layers.tsv"):
            print("%s has no set yet: stopped here" % n)
            break
        over.add(n)
        add_rows(n)
    print("\nFaults per set:", faults)
    return 1 if any(faults.values()) else 0


def union():
    """everything as one set for one write"""
    part = sys.argv[2:] == ["part1"]
    out = L.zone_stage(PART1 if part else UNION) + "/set"
    shutil.rmtree(out, ignore_errors=True)
    rows, heads, layers, where, n = defaultdict(dict), {}, [], {}, Counter()
    first = [7637, REST, BOSSES]
    names = first if part else SETS[2:] if str(PART1) in L.released() else first + SETS[2:]
    for name in names:
        s = L.zone_stage(name) + "/set"
        for p in sorted(glob.glob(s + "/rows/*.csv")):
            t = os.path.basename(p)[:-4]
            heads[t], mine = _read(p)
            twice = set(mine) & set(rows[t])
            assert not twice, (name, t, sorted(twice)[:5])
            rows[t].update(mine)
            n[str(name), "rows"] += len(mine)
        for d, _s, fs in os.walk(s + "/tree"):
            for f in fs:
                p = os.path.join(d, f)
                q = L.norm(os.path.relpath(p, s + "/tree"))
                assert q not in where, (q, name, where[q])
                where[q] = name
                os.makedirs(os.path.dirname(out + "/tree/" + q), exist_ok=True)
                os.link(p, out + "/tree/" + q)
                n[str(name), "files"] += 1
                n[str(name), "bytes"] += os.path.getsize(p)
        with open(s + "/layers.tsv", encoding="utf-8") as fh:
            layers += fh.read().splitlines()
        assert not L.swaps(name), ("files to replace", name)
    for t, r in rows.items():
        L.write("%s/rows/%s.csv" % (out, t), heads[t], [r[k] for k in sorted(r, key=int)])
    with open(out + "/layers.tsv", "w", encoding="utf-8", newline="\n") as fh:
        fh.writelines(x + "\n" for x in layers)
    for name in names:
        print("%-26s %6d rows %6d files %8.1f MB" % (name, n[str(name), "rows"], n[str(name), "files"], n[str(name), "bytes"] / 1e6))
    print("together: rows %d in %d tables, files %d, layer rows %d" % (sum(map(len, rows.values())), len(rows), len(where), len(layers)))
    return 0


if __name__ == "__main__":
    STEP = sys.argv[1]
    ALL = SETS + (list(CHECKED) if STEP == "needs" else [])
    if STEP == "build" and str(PART1) in L.released():      # these two are in the client: they stay as they went in
        ALL = [x for x in ALL if x not in (REST, BOSSES)]
    WHICH = ALL if STEP == "union" else sys.argv[2:] or ALL
    assert set(WHICH) <= set(ALL), "sets: " + " ".join(ALL)
    sys.exit({"build": lambda: build(WHICH), "needs": lambda: needs(WHICH), "union": union}[STEP]())
