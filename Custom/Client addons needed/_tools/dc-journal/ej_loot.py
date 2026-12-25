"""Who stands for a journal boss on this server, and what drops: creature, model, loot per difficulty."""
import ast
import collections
import os
import re

import ej_common as C

QUALITY_MIN = 3
CLASSES = {"2", "4", "9", "15"}                 # weapons, armour, recipes, mounts / pets / set tokens
WORLD_DROP_MAPS = 3                             # an item on bosses of so many instances is no drop of this boss
WORLD_POOL, WORLD_CHANCE = 60, 10               # a list of so many items behind a chance this small is a world drop list
SHARED_RECIPE = 4                               # a recipe on so many bosses of one instance belongs to the instance

# Chests that the scripts bring for a boss: (map, journal boss) -> {chest: difficulties}
CHESTS = {
    (650, "Grand Champions"): {195709: 1, 195710: 6}, (650, "Eadric the Pure"): {195374: 1, 195375: 6},
    (650, "Argent Confessor Paletress"): {195323: 1, 195324: 6},
    (754, "Al'Akir"): {207891: 1, 207892: 2, 207893: 4, 207894: 8},
    (959, "Master Snowdrift"): {214519: 7}, (959, "Taran Zhu"): {213888: 7},
    (994, "Trial of the King"): {214520: 7}, (994, "Gekkan"): {214794: 7}, (1007, "Lilian Voss"): {211277: 7},
    (1008, "Elegon"): {214383: 1, 614383: 2, 214384: 4, 814384: 8},
    (1098, "Ra-den"): {218997: 4, 818997: 8},
    (1136, "Immerseus"): {232092: 0, 632092: 0, 233028: 0, 633028: 0},          # 0: as spawned
    (1136, "Sha of Pride"): {232164: 0, 632164: 0, 233029: 0, 633029: 0},
    (1136, "Spoils of Pandaria"): {232166: 0, 632166: 0, 233030: 0, 633030: 0},
}
# Creatures that hold a boss's loot but stand for him only in the last phase
ALSO = {(650, "The Black Knight"): [35451], (1220, "The Soultakers"): [106981], (870, "Salyis's Warband"): [62346]}


def norm(s):
    return re.sub(r"[^a-z0-9]", "", re.sub(r"^the ", "", s.lower()))


class World:
    def __init__(self):
        T = C.answers("raw1.txt", "raw2.txt", "raw3.txt", "raw4.txt", "raw5.txt", "raw6.txt")
        self.tmpl = {}
        for t in ("tmpl2", "tmpl", "named"):
            for r in T[t]:
                self.tmpl[int(r["entry"])] = r
        self.model = {}
        for r in sorted(T["model"], key=lambda r: -int(r["Idx"])):
            self.model[int(r["CreatureID"])] = int(r["CreatureDisplayID"])
        self.item = {int(r["entry"]): r for r in T["item"]}
        self.loot = {k: collections.defaultdict(list) for k in ("cl", "gl", "rl")}
        for k, d in self.loot.items():
            for r in T[k]:
                d[int(r["Entry"])].append(r)
        self.go = {int(r["entry"]): r for r in T["go"]}
        self.on_map = collections.defaultdict(lambda: collections.defaultdict(set))
        for r in T["spawn"]:
            self.on_map[int(r["map"])][norm(r["name"])].add(int(r["id"]))
        self.by_name = collections.defaultdict(set)
        for e, r in self.tmpl.items():
            self.by_name[norm(r["name"])].add(e)
        self.chest = collections.defaultdict(lambda: collections.defaultdict(int))
        for r in T["chest"]:
            self.chest[int(r["map"])][int(r["id"])] |= int(r["spawnMask"])
        self.place = T["place"]
        self.level = collections.defaultdict(dict)
        for r in T["access"]:
            self.level[int(r["map_id"])][int(r["difficulty"])] = int(r["min_level"])
        credit = {r["entry"]: int(r["creditEntry"]) for r in T["ie"] if r["creditType"] == "0"}
        self.credit = collections.defaultdict(lambda: collections.defaultdict(list))
        for d in C.dbc("DungeonEncounter"):
            if d["ID"] in credit:
                got = self.credit[int(d["MapID"])][norm(d["Name_Lang_enUS"])]
                if credit[d["ID"]] not in got:
                    got.append(credit[d["ID"]])

    def items(self, kind, entry, seen=()):
        out = set()
        for r in self.loot[kind].get(entry, ()):
            ref = int(r["Reference"])
            if ref:
                if ref not in seen:
                    got = self.items("rl", ref, seen + (ref,))
                    if len(got) < WORLD_POOL or not 0 < float(r["Chance"]) < WORLD_CHANCE:
                        out |= got
            else:
                out.add(int(r["Item"]))
        return out

    def worth(self, i):
        r = self.item.get(i)
        return bool(r) and int(r["Quality"]) >= QUALITY_MIN and r["class"] in CLASSES

    def creature_loot(self, entry):
        r = self.tmpl.get(entry)
        return {i for i in self.items("cl", int(r["lootid"])) if self.worth(i)} if r and int(r["lootid"]) else set()

    def chest_loot(self, entry):
        return {i for i in self.items("gl", int(self.go[entry]["data1"])) if self.worth(i)} if entry in self.go else set()

    def in_mode(self, entry, mode, raid):
        """The template the core uses in this difficulty (Creature::InitEntry)."""
        while mode > 0:
            d = int(self.tmpl.get(entry, {}).get("d%d" % mode, 0) or 0)
            if d:
                return d
            mode = mode - 2 if raid and mode >= 2 else mode - 1
        return entry

    def nearest(self, name, near, map_id=None):
        """The creature of that name: on the map first, else the one whose id is closest to the boss's."""
        key = norm(name)
        got = self.on_map[map_id].get(key) if map_id else None
        got = {e for e in (got or self.by_name.get(key, ())) if self.model.get(e)}
        return min(got, key=lambda e: abs(e - near)) if got else 0


def build_notes():
    """JOURNAL of BrokenIsles/tools/dungeons/<map>.py: {journal encounter: creature or ("gameobject", chest)}"""
    out, folder = {}, C.REPO + "Custom/Custom feature SQLs/worlddb/BrokenIsles/tools/dungeons/"
    for f in os.listdir(folder):
        if re.fullmatch(r"\d+\.py", f):
            for node in ast.parse(open(folder + f, encoding="utf-8").read()).body:
                if isinstance(node, ast.Assign) and getattr(node.targets[0], "id", "") == "JOURNAL":
                    out.update(ast.literal_eval(node.value))
    return out


def resolve(W, encounters, creatures, retail_items):
    """encounters: [(map, raid, encounter row)] -> {encounter id: dict(main, loot {item: mask}, from)}"""
    notes, out = build_notes(), {}
    chest_owner = collections.defaultdict(list)
    per_map = collections.defaultdict(list)
    for m, raid, e in encounters:
        per_map[m].append(e)
    for m, encs in per_map.items():
        spawned = set(W.chest[m])
        for go in W.go:
            got = W.chest_loot(go)
            if len(got) < 3:
                continue
            best = max(encs, key=lambda e: len(got & retail_items[e["ID"]]))
            share = len(got & retail_items[best["ID"]])
            if share >= 3 and (go in spawned or share >= 0.5 * len(got)):
                chest_owner[best["ID"]].append(go)
    for m, raid, e in encounters:
        modes = range(4 if raid else 3)
        eid, name = int(e["ID"]), e["Name_lang"]
        credit = list(W.credit[m].get(norm(C.ALIAS.get(name, name)), ()))
        note = notes.get(eid)
        if isinstance(note, int):
            credit = [note] + [c for c in credit if c != note]
        who = list(ALSO.get((m, name), ())) + credit
        for n in [name] + [c["Name_lang"] for c in creatures[e["ID"]]]:
            who += [x for x in sorted(W.on_map[m].get(norm(n), ())) if x not in who]
        if not who:
            x = W.nearest(name, 0) or next((y for y in (W.nearest(c["Name_lang"], 0) for c in creatures[e["ID"]]) if y), 0)
            who = [x] if x else []
        per_mode, source = {k: set() for k in modes}, set()
        chests = dict(CHESTS.get((m, name), {}))
        if not chests:
            found = list(chest_owner[e["ID"]]) + ([note[1]] if isinstance(note, tuple) else [])
            for g in found:
                if g < 1000000 and g + 1400000 in W.go:         # the raids of the Broken Isles: one chest for each difficulty
                    chests.update({g + (1300000 + 100000 * k if k else 0): 1 << k for k in modes})
            for g in found:
                chests.setdefault(g, 0)
        split = len(chests) > 1                         # a drop list of its own for each size and mode
        for x in who:
            got = [W.creature_loot(W.in_mode(x, k, raid)) for k in modes]
            same = all(g == got[0] for g in got)
            if any(got) and not (raid and split and same):      # a copy for another phase, with the 10-player list only
                split = split or not same
                source.add(x)
                for k in modes:
                    per_mode[k] |= got[k]
        for g, mask in chests.items():
            mask = mask or W.chest[m].get(g, 0) or 15
            got = W.chest_loot(g)
            for k in modes:
                if mask >> k & 1:
                    per_mode[k] |= got
            source.add("chest %d" % g)
        out[e["ID"]] = {"who": who, "modes": per_mode, "source": source, "map": m, "raid": raid}
    seen, shared = collections.defaultdict(set), collections.Counter()
    for r in out.values():
        for i in set().union(*r["modes"].values()):
            seen[i].add(r["map"])
            shared[r["map"], i] += W.item[i]["class"] == "9"
    for r in out.values():
        full, loot = (1 << len(r["modes"])) - 1, {}
        for k, got in r["modes"].items():
            for i in got:
                if len(seen[i]) < WORLD_DROP_MAPS and shared[r["map"], i] < SHARED_RECIPE:
                    loot[i] = loot.get(i, 0) | 1 << k
        r["loot"] = {i: -1 if mask == full else mask for i, mask in loot.items()}
    return out
