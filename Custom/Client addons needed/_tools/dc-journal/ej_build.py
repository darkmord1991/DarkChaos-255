#!/usr/bin/env python3
"""Writes DarkChaos_Instances.lua: the journal pages of every instance that the base data does not have.

    python -I ej_fetch.py </dev/null        (the live database: bosses, models, loot, entry levels)
    python -I ej_build.py </dev/null

Texts, abilities and art names come from the 8.3.7 client: the first one with all of these dungeons, and the last one
before Grim Batol, the Vortex Pinnacle and the Seat of the Triumvirate were reworked. What is there and what drops
comes from this server.
"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ej_common as C
import ej_loot as L
import ej_text as T

BASE = 1000000                                  # our ids: retail's + this; the base data ends below, hand-made pages use 900xxx
OUT = "DarkChaos_Instances.lua"
CLASSIC_HEROIC = {1136}                         # 5.4 heroic became Mythic later: its rules are our Heroic
LEGION = 1400                                   # from this map id on, five-man dungeons have a Mythic mode of their own
GONE = {1872}                                   # a second copy of Elisande without a difficulty
RAID_ORDER = [534, 564, 580, 669, 671, 754, 1008, 1009, 996, 1098, 1136, 1520, 1648, 1530, 1676, 1712]
WORLD_MAP = {322: 870, 822: 1220}
WORLD_NAME = {"Salyis's Warband": "Galleon", "Ordos, Fire-God of the Yaungol": "Ordos", "Chi-Ji, The Red Crane": "Chi-Ji",
              "Yu'lon, The Jade Serpent": "Yu'lon", "Niuzao, The Black Ox": "Niuzao", "Xuen, The White Tiger": "Xuen",
              "The Soultakers": "Captain Hring"}
SCARLET_WINGS = {190: 189, 191: 189, 192: 189}  # the base data gives the wings of map 189 ids of their own


def quote(s):
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n") + '"'


class Build:
    def __init__(self):
        self.W = L.World()
        self.inst = {}
        for r in C.rows("JournalInstance"):
            if (int(r["MapID"]) in C.MAPS and not int(r["Flags"]) & 2) or int(r["ID"]) in C.WORLD_BOSSES:
                self.inst[r["ID"]] = r
        self.enc = collections.defaultdict(list)
        for e in C.rows("JournalEncounter"):
            if e["JournalInstanceID"] in self.inst and int(e["ID"]) not in GONE:
                self.enc[e["JournalInstanceID"]].append(e)
        for v in self.enc.values():
            v.sort(key=lambda e: int(e["OrderIndex"]))
        known = {e["ID"] for v in self.enc.values() for e in v}
        self.creature = collections.defaultdict(list)
        for r in C.rows("JournalEncounterCreature"):
            if r["JournalEncounterID"] in known:
                self.creature[r["JournalEncounterID"]].append(r)
        self.section = {r["ID"]: r for r in C.rows("JournalEncounterSection") if r["JournalEncounterID"] in known}
        self.sec_diff, self.enc_diff = collections.defaultdict(set), collections.defaultdict(set)
        for r in C.rows("JournalSectionXDifficulty"):
            self.sec_diff[r["JournalEncounterSectionID"]].add(int(r["DifficultyID"]))
        for r in C.rows("JournalEncounterXDifficulty"):
            self.enc_diff[r["JournalEncounterID"]].add(int(r["DifficultyID"]))
        retail = collections.defaultdict(set)
        for r in C.rows("JournalEncounterItem"):
            retail[r["JournalEncounterID"]].add(int(r["ItemID"]))
        plan = [(int(i["MapID"]), int(i["MapID"]) in C.RAIDS, e) for k, i in self.inst.items() if int(k) not in C.WORLD_BOSSES
                for e in self.enc[k]]
        self.found = L.resolve(self.W, plan, self.creature, retail)

        named = {s["SpellID"] for s in self.section.values()}
        named |= {x for s in self.section.values() for x in re.findall(r"\d{4,}", s["BodyText_lang"])}
        self.S = T.Spells(named)
        self.X = T.Texts(self.S)
        self.scripted = self.script_numbers()
        self.path = {}
        with open(C.LISTFILE, encoding="utf-8") as fh:
            for line in fh:
                if ";interface/encounterjournal/" in line or ";interface/lfgframe/" in line:
                    i, p = line.rstrip("\n").split(";", 1)
                    self.path[i] = p
        self.have = {}
        for folder in ("EncounterJournal", "LFGFRAME"):
            for f in os.listdir(C.ART + folder):
                self.have[(folder + "/" + f).lower()] = "Interface\\%s\\%s" % (folder, os.path.splitext(f)[0])
        self.display = {int(r["ID"]): r for r in C.dbc("CreatureDisplayInfo")}
        hidden = {r["ID"] for r in C.dbc("CreatureModelData") if "invisible" in r["ModelName"].lower()}
        self.hidden = {i for i, r in self.display.items() if r["ModelID"] in hidden}
        self.portrait = {int(m.group(1)) for f in os.listdir(C.ART + "PORTRAITS") for m in [re.match(r"Portrait_model_(\d+)\.", f, re.I)] if m}
        self.area = {int(r["MapID"]): int(r["ID"]) for r in C.dbc("WorldMapArea") if r["AreaID"] is not None and int(r["MapID"]) in C.MAPS}
        self.need, self.cache, self.stats = {}, {}, collections.Counter()

    @staticmethod
    def script_numbers():
        out = set()
        for root, _, files in os.walk(C.REPO + "src/server/scripts/DC/BrokenIsles"):
            for f in files:
                if f.endswith((".cpp", ".h")):
                    out |= set(re.findall(r"\b\d{5,6}\b", open(os.path.join(root, f), encoding="utf-8", errors="replace").read()))
        return out

    # ----- difficulties -----
    def modes(self, m, raid, spell="0", in_text=False):
        """Retail difficulty number -> the bits of our own modes."""
        if raid:
            table = {1: 1, 3: 1, 2: 2, 4: 2, 5: 4, 6: 8, 14: 3, 15: 12}
            if m in CLASSIC_HEROIC:
                table.update({14: 0 if in_text else 3, 15: 3, 16: 12})
        elif m >= LEGION:
            table = {1: 1, 2: 2}
            if in_text or spell in self.scripted:
                table.update({8: 4, 23: 4})
        else:
            table = {1: 1, 3: 1, 2: 6, 4: 6}
        return lambda x: table.get(x, 0)

    def section_modes(self, s, m, raid, full):
        given = self.sec_diff.get(s["ID"])
        if not given:
            overview = s["Type"] == "3" and s["ParentSectionID"] == "0"     # Elerethe Renferal's has no difficulty at all
            return full if s["DifficultyMask"] == "-1" or overview else 0
        out, to = 0, self.modes(m, raid, s["SpellID"])
        for x in given:
            out |= to(x)
        return out & full

    # ----- art -----
    def art(self, file_id, folder="EncounterJournal"):
        p = self.path.get(file_id)
        if not p:
            return ""
        key = p.split("/", 1)[1].lower()
        if key not in self.have:
            if folder == "LFGFRAME":            # the journal has the small icon in its tables but draws it nowhere
                return ""
            self.need[file_id] = p
            return "Interface\\%s\\%s" % (folder, os.path.splitext(p.rsplit("/", 1)[1])[0])
        return self.have[key]

    # ----- who and what it looks like -----
    def look(self, name, near, m, retail_display):
        """(creature, display) of someone named in the journal: ours first, retail's picture if we have it."""
        key = (name, near, m, retail_display)
        if key not in self.cache:
            e = self.W.nearest(name, near, m) if name else 0
            d = self.W.model.get(e, 0)
            if not d or d in self.hidden or d not in self.display:
                d = retail_display if retail_display in self.display and retail_display not in self.hidden else 0
            self.cache[key] = (e, d)
        return self.cache[key]

    def icon_spell(self, s, title):
        """A spell of our own client that carries the icon of this ability."""
        S, sid = self.S, s["SpellID"]
        if sid in S.ours:
            return int(sid)
        refs = [x for x in re.findall(r"\$(\d{4,})", s["BodyText_lang"]) if x in S.ours]
        for x in refs:
            if S.ours[x].lower() == title.lower():
                return int(x)
        same = S.ours_by_name.get(title.lower())
        if same:
            near = int(refs[0]) if refs else int(sid) or 90000
            return min(same, key=lambda i: abs(i - near))
        return int(refs[0]) if refs else 0

    # ----- the ability tree -----
    def tree(self, e, m, raid, full, boss):
        out, X, S = [], self.X, self.S

        def children(first):
            seen, s = set(), self.section.get(first)
            while s and s["ID"] not in seen:
                seen.add(s["ID"])
                yield s
                s = self.section.get(s["NextSiblingSectionID"])

        def walk(first, parent, allowed):
            made = []
            for s in children(first):
                own = self.section_modes(s, m, raid, full) & allowed
                if not own:
                    self.stats["left out (Mythic, Raid Finder)"] += 1
                    continue
                title, body, sid = s["Title_lang"].replace("[Placeholder]", "").strip(), s["BodyText_lang"].strip(), s["SpellID"]
                auto = not title or re.fullmatch(r"Section \d+", title)
                if auto:
                    title = S.name.get(sid, "")
                raw = ""
                if sid != "0" and (auto or not body):
                    raw = X.spell_text(sid)
                if body:
                    body = re.sub(r"\$\[!(?=\s)|^\[\$ .*$", "", body).replace("$bullet,", "$bullet;")
                    body = X.tokens(X.macros(body, own, self.modes(m, raid, in_text=True)), sid)
                    raw = raw + "\n" + body if raw else body
                text = X.finish(X.clean(raw), s["Type"] == "3")
                if m in CLASSIC_HEROIC:
                    text = re.sub(r"\b([Nn])on-Mythic", r"\1on-Heroic", text).replace("Mythic", "Heroic")
                entry, display = 0, 0
                if int(s["IconCreatureDisplayInfoID"]):
                    entry, display = self.look(title, boss, m, int(s["IconCreatureDisplayInfoID"]))
                    self.stats["portraits" if display in self.portrait else "portraits not baked"] += 1
                row = {"id": s["ID"], "title": title, "text": text, "display": display, "entry": entry,
                       "spell": self.icon_spell(s, title) if s["Type"] in ("0", "2") and not display else 0,
                       "flags": int(s["Flags"]) & 3, "icons": int(s["IconFlags"]) & 8191, "type": s["Type"],
                       "mask": -1 if own == full else own, "parent": parent, "sub": "0", "next": "0"}
                at = len(out)
                out.append(row)
                below = walk(s["FirstChildSectionID"], s["ID"], own)
                if below:
                    row["sub"] = below[0]["id"]
                elif not text and (s["FirstChildSectionID"] != "0" or not title or s["Type"] == "0"):
                    del out[at:]
                    continue
                if not title:
                    del out[at:]
                    continue
                if made:
                    made[-1]["next"] = s["ID"]
                made.append(row)
            return made
        first = walk(e["FirstSectionID"], "0", full)
        return first[0]["id"] if first else "0", out

    # ----- one instance -----
    def instance(self, key, lines):
        i, W = self.inst[key], self.W
        world = int(key) in C.WORLD_BOSSES
        m = WORLD_MAP[int(key)] if world else int(i["MapID"])
        raid = m in C.RAIDS
        full = 1 if world else 15 if raid else 7
        new = BASE + int(key)
        lines.append("-- %s (map %d)" % (i["Name_lang"], m))
        lines.append("I(%d, %s, %s, %s, %s, %s, %s, %s, %d, %s, %d, %s, %d)" % (
            new, "nil" if world else C.MAPS[m], quote(i["Name_lang"]), quote(plain(i["Description_lang"])),
            quote(self.art(i["ButtonFileDataID"])), quote(self.art(i["ButtonSmallFileDataID"], "LFGFRAME")),
            quote(self.art(i["BackgroundFileDataID"])), quote(self.art(i["LoreFileDataID"])), 0 if world else m, i["AreaID"],
            RAID_ORDER.index(m) + 1 if raid else 0, "true" if raid else "false", 0 if world else self.area.get(m, 0)))
        order = 0
        for e in self.enc[key]:
            if world:
                boss = W.nearest(WORLD_NAME.get(e["Name_lang"], e["Name_lang"]), 0, m)
                if not boss or boss not in WORLD_BOSS_OK:
                    continue
                loot = {x: -1 for x in W.creature_loot(boss)}
            else:
                got = self.found[e["ID"]]
                boss, loot = got["who"][0] if got["who"] else 0, got["loot"]
            order += 1
            only = -1
            if self.enc_diff.get(e["ID"]):
                only = 0
                for x in self.enc_diff[e["ID"]]:
                    only |= self.modes(m, raid)(x)
                only = -1 if only & full == full or world else only & full
            first, rows = self.tree(e, m, raid, full if only == -1 else only, boss)
            eid = BASE + int(e["ID"])
            lines.append("E(%d, %d, %s, %s, %s, %d, %d, %d)" % (
                eid, new, quote(e["Name_lang"]), quote(plain(e["Description_lang"])), ours(first), only, int(e["Flags"]) & 12, order))
            self.stats["bosses"] += 1
            for n, c in enumerate(sorted(self.creature[e["ID"]], key=lambda c: int(c["OrderIndex"]))):
                name = c["Name_lang"] or e["Name_lang"]
                entry, display = self.look(WORLD_NAME.get(name, name), boss, m, int(c["CreatureDisplayInfoID"]))
                if not entry and n == 0:
                    entry = boss
                    display = display or W.model.get(boss, 0)
                if not display:
                    self.stats["companions without a model"] += 1
                    print("no model:", i["Name_lang"], "/", name, c["CreatureDisplayInfoID"])
                    if entry != boss:           # an empty picture helps nobody
                        continue
                lines.append("M(%d, %s, %s, %d, %s, %d, %s, %d)" % (
                    eid, quote(name), quote(plain(c["Description_lang"])), display,
                    quote(self.art(c["FileDataID"])), n, c["ID"], entry))
            for r in rows:
                self.stats["sections"] += 1
                lines.append("S(%s, %s, %s, %d, %d, %d, %s, %s, %s, %d, %d, %d, %s, %d, %d)" % (
                    ours(r["id"]), quote(r["title"]), quote(r["text"]), r["display"], r["spell"], eid, ours(r["next"]), ours(r["sub"]),
                    ours(r["parent"]), r["flags"], r["icons"], rows.index(r) + 1, r["type"], r["mask"], r["entry"]))
            by = collections.defaultdict(list)
            for x, mask in loot.items():
                by[mask].append(x)
            for mask in sorted(by):
                self.stats["drops"] += len(by[mask])
                lines.append("L(%d, %d, {%s})" % (eid, mask, ",".join(map(str, sorted(by[mask])))))
            if not loot:
                self.stats["bosses without loot"] += 1
                print("no loot:", i["Name_lang"], "/", e["Name_lang"])
        if not raid and not world:
            lines.append("D(%d)" % new)
        lines.append("")


WORLD_BOSS_OK = {2360491, 62346, 71952, 71953, 71954, 71955, 72057, 107023, 106981, 108678, 108829, 108879, 109331, 110321, 110378,
                 109943, 99929, 102075}


def plain(s):
    return re.sub(r"\n{3,}", "\n\n", s.replace("\r", "")).strip()


def ours(retail_id):
    return str(int(retail_id) + BASE) if int(retail_id) else "0"


HEAD = """-- =====================================================================
--  DarkChaos_Instances.lua -- GENERATED, do not edit by hand.
--
--  Journal pages of the instances that the base data does not have. Made by
--  _tools/dc-journal/ej_build.py; hand-made pages are in DarkChaos_Content.lua,
--  the levelling brackets in DarkChaos_Brackets.lua.
--
--  Texts are retail's own, without its damage and healing amounts (they do
--  not hold on this server). Bosses, models, loot and entry levels are those
--  of the live world database.
-- =====================================================================

"""
HELPERS = """
local INSTANCES, TIERS, BOSSES = JOURNALINSTANCE, JOURNALTIERXINSTANCE, JOURNALENCOUNTER
local MODELS, SECTIONS, ITEMS = JOURNALENCOUNTERCREATURE, JOURNALENCOUNTERSECTION, JOURNALENCOUNTERITEM

local function I(id, tier, name, lore, button, small, background, loreBackground, map, area, order, raid, worldMapArea)
    INSTANCES[id] = { name, lore, button, small, background, loreBackground, map, area, order, raid and 16 or 0, id, worldMapArea }
    BOSSES[id] = {}
    if tier then
        TIERS[id] = tier
        DCJournal.RegisterInstanceWorldMapArea(worldMapArea, id)
    else
        table.insert(DCJournal.openWorldInstances, id)
    end
end

local function E(id, instance, name, lore, section, mask, flags, order)
    local list = BOSSES[instance]
    list[#list + 1] = { id, name, lore, 0, 0, 0, 0, section, instance, mask, flags, order }
end

local function M(boss, name, subname, display, icon, order, id, creature)
    local list = MODELS[boss]
    if not list then
        list = {}
        MODELS[boss] = list
    end
    list[#list + 1] = { name, subname, display, icon, boss, order, id, creature }
    if CreaturesCache and creature > 0 and display > 0 and not CreaturesCache[creature] then
        CreaturesCache[creature] = { display, name, subname }
    end
end

local function S(id, name, text, display, spell, boss, after, below, above, flags, icons, order, kind, mask, creature)
    SECTIONS[id] = { id, name, text, display, 0, spell, boss, after, below, above, flags, icons, order, kind, mask, creature }
    if CreaturesCache and creature > 0 and display > 0 and not CreaturesCache[creature] then
        CreaturesCache[creature] = { display, name, "" }
    end
end

local function L(boss, mask, items)
    local list = ITEMS[boss]
    if not list then
        list = {}
        ITEMS[boss] = list
    end
    for i = 1, #items do
        list[#list + 1] = { items[i], boss, mask, -1, 0, 0, -1 }
    end
end

local function D(instance)
    DCJournal.SetDifficulties(instance, 5, { "Normal", "Heroic", "Mythic" })
end

"""


def main():
    B = Build()
    lines = []
    levels = {m: v for m, v in B.W.level.items()}
    for fake, real in SCARLET_WINGS.items():
        levels[fake] = levels[real]
    lines.append("-- Level needed to enter, by map and difficulty (dungeon_access_template of the live server)")
    lines.append("DCJournal.entryLevels = {")
    for m in sorted(levels):
        v = levels[m]
        lines.append("    [%d] = { %s }," % (m, ", ".join("[%d] = %d" % (d + 1, v[d]) for d in sorted(v))))
    lines.append("}")
    order = sorted(B.inst, key=lambda k: (int(k) in C.WORLD_BOSSES, C.MAPS.get(int(B.inst[k]["MapID"]), 0), int(B.inst[k]["MapID"]) in C.RAIDS,
                                          B.W.level.get(int(B.inst[k]["MapID"]), {}).get(0, 0), B.inst[k]["Name_lang"]))
    body = []
    for key in order:
        B.instance(key, body)
    text = HEAD + "\n".join(lines) + "\n" + HELPERS + "\n".join(body).rstrip("\n") + "\n"
    with open(C.ADDON + OUT, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(text)
    with open(C.WORK + "need_art.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.writelines("%s;%s\n" % kv for kv in sorted(B.need.items(), key=lambda kv: kv[1]))
    print(OUT, len(text) // 1024, "KB,", len(order), "instances,", ", ".join("%s %d" % kv for kv in B.stats.items()))
    print("art to extract:", len(B.need), "| tokens left:", dict(B.S.open), "| texts with an unknown value:", len(T.UNKNOWN))
    if "--unknown" in sys.argv:
        for t in list(T.UNKNOWN):
            for m in re.finditer(T.NONE, t):
                print("   ", repr(t[max(0, m.start() - 50):m.end() + 30]), "->", repr(T.Texts.clean(t[max(0, m.start() - 50):m.end() + 30])))


if __name__ == "__main__":
    main()
