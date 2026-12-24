#!/usr/bin/env python3
"""Broken Isles, step 1: scripts, texts, gossip and conditions out of two sources. Used by build_legion548.py.

Why two. HavenCore's bfa_world is the base for spawns, templates and loot, but its SmartAI is the older Legion table (the
one LegionCore-Reforged still has) with a generated layer of "Cast X" rows written over it: a generated row replaced the
original wherever both used the same row id. On map 1220 that cost 714 creatures rows of their quest logic, and its
creature_text knows 302 creatures of the map, Reforged's 1,668 (measured 2026-12-23). So:
  * script:     Reforged's when it has one, plus HavenCore's plain combat casts if Reforged's has none; else HavenCore's
  * texts:      Reforged's, else HavenCore's, else ArgusCore's (a script talks by the group numbers of its own source)
  * gossip:     per menu Reforged's, else HavenCore's; a creature takes Reforged's menu if it has one there
  * conditions: from the source the thing they gate came from; for quests, spells and loot from whichever has any
  * scripts of one spawn: Reforged's spawn is found again among ours by entry and place (5 yards)
Both databases write actions 200 and up with Reforged's numbers (HavenCore's rows are copies), so there is one dialect.

Conversations (Legion's voiced scenes, action 206) become timed chat lines where the speaker is the script's owner or an
NPC within 60 yards of it: the row triggers a timed event of the owner, which says the first line and starts the timers of
the others. conversation_data.id is a ConversationLine id, its `textId` is the start in ms, the low byte of `unk2` the
speaker's number.
"""
from collections import Counter, defaultdict

import legion_common as LC

I = LC.I
NEAR, SAME_PLACE = 60.0, 5.0
TALK_GROUP = 100                 # chat lines out of conversations take the creature's text groups from here on
TIMED_EVENT = 20600              # and their owner's timed event ids from here on
COMBAT_EVENTS = {0, 1, 2, 4, 9, 11, 13, 16}      # update, health, aggro, range, respawn, casting, missing buff
# Reforged's gossip option kind (GossipOptionNpc) -> our option type and the npc flag it needs
OPTION = {0: (1, 1), 1: (3, 128), 2: (4, 8192), 3: (5, 16), 4: (6, 16384), 5: (8, 65536), 6: (9, 131072), 7: (10, 262144),
          8: (11, 524288), 9: (12, 1048576), 10: (13, 2097152), 11: (16, 16), 12: (14, 4194304), 34: (20, 1)}
# Reforged's condition types that have ours under another number; the ones without a counterpart are left out
COND = {40: None, 41: 48, 46: 40, 48: 42, 67: 8}
COND_KEEP = set(range(0, 21)) | {22, 23, 25} | set(range(27, 39))
SAME_ACTION = {200: 24, 218: 136, 224: 142}      # boss evade, set speed, set health in percent
PATH_ID = 9000000                # + our spawn number: the ids of Reforged's walking paths in this file


def russian(text):
    """Cyrillic letters, also those of UTF-8 read as Windows-1252."""
    if any("\u0400" <= c <= "\u04ff" for c in text):
        return True
    return sum(c in "\u00d0\u00d1" for c in text) * 4 >= len(text) > 0


def _flat(r, u):
    return (r["position_x"] - u["position_x"]) ** 2 + (r["position_y"] - u["position_y"]) ** 2


def stand_always(rows):
    """Spawns that exist in a phase only (phaseMask 2) and are the only ones of their entry stand always: a quest or a
    rare needs them, and outside Suramar no phase rules are planned. Copies of the same NPC within 15 yards go."""
    free = {r["id"] for r in rows if r["phaseMask"] == 1}
    kept, n, gone = defaultdict(list), 0, []
    for r in rows:
        if r["phaseMask"] == 1 or r["id"] in free or r["zoneId"] == 7637:
            continue
        if any(_flat(r, k) < 225 for k in kept[r["id"]]):
            gone.append(r["guid"])
            continue
        kept[r["id"]].append(r)
        r["phaseMask"], n = 1, n + 1
    gone = set(gone)
    rows[:] = [r for r in rows if r["guid"] not in gone]
    return n, len(gone)


def more_nodes(ref, rows, numbers, say):
    """Ore and herb points of Reforged (bfa_world has about a seventh of them), not within 8 yards of one we have."""
    grid, new, seen = defaultdict(list), [], 0

    def cell(r):
        return int(r["position_x"] // 8), int(r["position_y"] // 8)
    for r in rows:
        if r["id"] in LC.NODES:
            grid[cell(r)].append(r)
    cols = ("position_x", "position_y", "position_z", "orientation", "rotation0", "rotation1", "rotation2", "rotation3")
    for r in ref.q("SELECT * FROM gameobject WHERE map = ? ORDER BY guid", (LC.MAP,)):
        if r["id"] not in LC.NODES or str(r["PhaseId"] or "0").strip() not in ("", "0", "169"):
            continue
        seen += 1
        x, y = cell(r)
        if any(_flat(r, k) < 64 for a in (-1, 0, 1) for b in (-1, 0, 1) for k in grid[(x + a, y + b)]):
            continue
        t = dict({c: r[c] for c in cols}, guid=numbers[r["guid"]], id=r["id"], map=LC.MAP, zoneId=I(r["zoneId"]),
                 areaId=I(r["areaId"]), spawnMask=1, phaseMask=1, spawntimesecs=I(r["spawntimesecs"]),
                 animprogress=I(r["animprogress"]), state=I(r["state"]), phaseId=0, ScriptName="")
        grid[(x, y)].append(t)
        new.append(t)
    rows.extend(new)
    say("ore and herb points of reforged:", seen, "added:", len(new))


class Merge:
    def __init__(self, T, shape, dbs, hot, gm, spawns, say):
        self.T, self.shape, self.hot, self.gm, self.say = T, shape, hot, gm, say
        self.bfa, self.ref, self.arg = dbs["bfa"], dbs["reforged"], dbs["argus"]
        self.db = dbs
        self.kept = {k: {r["guid"] for r in rows} for k, rows in spawns.items()}       # our numbers of the spawns taken
        self.place = {k: defaultdict(list) for k in spawns}
        for kind, rows in spawns.items():
            for r in rows:
                self.place[kind][r["id"]].append((r["position_x"], r["position_y"], r["position_z"], r["guid"]))
        self.refspawn = {k: self._same_place(k) for k in spawns}
        self.stats = Counter()

    # ---- spawns of Reforged among ours ------------------------------------------------------------------------------
    def _same_place(self, kind):
        """{Reforged's guid: our spawn number}: the spawn itself when it was picked, else the same entry within 5 yards."""
        pairs, out, used = [], {}, set()
        for r in self.ref.q("SELECT guid, id, position_x, position_y, position_z FROM %s WHERE map = ?" % kind, (LC.MAP,)):
            own = self.gm[kind]["reforged"].get(r["guid"])
            if own in self.kept[kind]:
                out[r["guid"]] = own
                used.add(own)
                continue
            for x, y, z, g in self.place[kind].get(r["id"], ()):
                d = (x - r["position_x"]) ** 2 + (y - r["position_y"]) ** 2 + (z - r["position_z"]) ** 2
                if d <= SAME_PLACE ** 2:
                    pairs.append((d, r["guid"], g))
        for _d, a, b in sorted(pairs):
            if a not in out and b not in used:
                out[a] = b
                used.add(b)
        return out

    # ---- movement ---------------------------------------------------------------------------------------------------
    def movement(self, rows):
        """bfa_world has 13 walking paths on the map, Reforged 1,332. A path goes to the spawn of the same entry nearest
        to it (10 yards from its start or one of its points); a spawn at the same place that wanders there, wanders here."""
        self.addons, self.points = {}, []
        ours = {r["guid"]: r for r in rows}
        walk = self.ref.q("SELECT c.guid, c.id, c.position_x, c.position_y, a.* FROM creature c JOIN creature_addon a ON "
                          "a.guid = c.guid WHERE c.map = ? AND c.MovementType = 2 AND a.path_id > 0", (LC.MAP,))
        path = defaultdict(list)
        for r in self.ref.in_("SELECT * FROM waypoint_data WHERE id IN (%s)", {I(r["path_id"]) for r in walk}):
            path[I(r["id"])].append(r)
        pairs = []
        for n, r in enumerate(walk):
            pts = [(p["position_x"], p["position_y"]) for p in path.get(I(r["path_id"]), ())]
            if len(pts) < 2:
                continue
            for x, y, _z, g in self.place["creature"].get(r["id"], ()):
                d = min((x - u) ** 2 + (y - v) ** 2 for u, v in pts + [(r["position_x"], r["position_y"])])
                if d < 100:
                    pairs.append((d, n, g))
        used, done = set(), set()
        for _d, n, g in sorted(pairs):
            if n in done or g in used:
                continue
            r = walk[n]
            done.add(n)
            used.add(g)
            ours[g]["movement_type"], ours[g]["wander_distance"] = 2, 0
            self.addons[g] = {"guid": g, "path_id": PATH_ID + g, "mount": I(r["mount"]), "bytes1": I(r["bytes1"]),
                              "bytes2": I(r["bytes2"]), "emote": I(r["emote"]), "auras": r["auras"] or ""}
            for k, p in enumerate(sorted(path[I(r["path_id"])], key=lambda p: I(p["point"])), 1):
                self.points.append({"id": PATH_ID + g, "point": k, "position_x": p["position_x"], "position_y": p["position_y"],
                                    "position_z": p["position_z"], "orientation": p["orientation"] or 0, "delay": I(p["delay"]),
                                    "move_flag": I(p["move_type"]), "action": 0, "action_chance": 100})
        wander = 0
        there = {r["guid"]: r for r in self.ref.q("SELECT guid, MovementType, spawndist FROM creature WHERE map = ?", (LC.MAP,))}
        for a, g in self.refspawn["creature"].items():
            r, mine = there[a], ours[g]
            if I(r["MovementType"]) == 1 and (r["spawndist"] or 0) > 0 and not mine["movement_type"] and not mine["npcflag"]:
                mine["movement_type"], mine["wander_distance"] = 1, r["spawndist"]
                wander += 1
        self.say("walking paths of reforged:", len(walk), "given to one of our spawns:", len(done), "points", len(self.points),
                 "standing spawns that wander there:", wander)

    def guid(self, kind, src, g):
        if src == "reforged":
            return self.refspawn[kind].get(g)
        n = self.gm[kind][src].get(g)
        return n if n in self.kept[kind] else None

    # ---- scripts ------------------------------------------------------------------------------------------------------
    def load_scripts(self, name):
        out = defaultdict(list)
        cols = [c[0] for c in self.shape["smart_scripts"]]
        for r in self.db[name].q("SELECT * FROM smart_scripts WHERE source_type IN (0, 1, 2, 3, 5, 9) "
                                 "ORDER BY source_type, entryorguid, id, link"):
            r = dict(r)
            if r.get("Difficulties"):
                self.stats["script rows of %s for some difficulties only (flag not kept)" % name] += 1
            row = {c: r[c] for c in cols if r.get(c) is not None}
            row["comment"] = row.get("comment") or ""
            out[(I(r["source_type"]), I(r["entryorguid"]))].append(self.action(row, name))
        return out

    def action(self, r, src):
        a = I(r["action_type"])
        if a in SAME_ACTION:
            r["action_type"] = SAME_ACTION[a]
        elif a == 142 or a == 63 and src == "reforged":      # the numbers mean something else there
            r["action_type"] = 1000 + a
        elif a == 220:                       # a summon only its player sees: here everybody does
            r["action_type"], at_npc = 12, I(r.get("action_param4"))
            r["action_param4"] = 0
            r["target_type"], r["target_param1"] = (1 if at_npc else 8), 0
        elif a == 223:                       # complete a quest = our "area explored or event happens" (a quest at a time)
            r["action_type"] = 15
            self.quest_events.add(I(r["action_param1"]))
        for kind, at, col in (("creature", 10, "target_param1"), ("gameobject", 14, "target_param1")):
            if I(r["target_type"]) == at:
                g, e = self.guid(kind, src, I(r[col])), I(r.get("target_param2"))
                if g:
                    r[col] = g
                elif e:                      # the spawn is not one of ours: the nearest of its kind
                    r["target_type"], r["target_param1"], r["target_param2"] = (19 if at == 10 else 20), e, 100
                    self.stats["target by spawn -> nearest of its entry"] += 1
                else:
                    self.stats["target by a spawn that is not ours, entry unknown"] += 1
        return r

    def scripts(self):
        self.quest_events = set()
        ref, bfa = self.load_scripts("reforged"), self.load_scripts("bfa")
        self.script, self.script_src, self.key_map = {}, {}, {}
        lost = []
        for (st, e), rows in ref.items():
            key = (st, e)
            if e < 0:
                kind = {0: "creature", 1: "gameobject"}.get(st)
                g = kind and self.guid(kind, "reforged", -e)
                if not g:
                    if kind and -e in self.gm[kind]["reforged"]:
                        lost.append("%s %d" % (kind, -e))
                    continue
                key = (st, -g)
                rows = [dict(r, entryorguid=-g) for r in rows]
            self.key_map[(st, e)] = key
            self.script[key], self.script_src[key] = rows, "reforged"
        self.say("scripts of one spawn: found among ours", sum(1 for k in self.script if k[1] < 0), "of", len(lost) +
                 sum(1 for k in self.script if k[1] < 0), "on the map")
        added = Counter()
        for key, rows in bfa.items():
            if key[1] < 0:
                continue                     # bfa_world has none on this map
            mine = self.script.get(key)
            if mine is None:
                self.script[key], self.script_src[key] = rows, "bfa"
                continue
            if key[0] or any(I(r["action_type"]) == 11 and I(r["event_type"]) in (0, 2, 4, 9) for r in mine):
                continue
            known = {I(r["action_param1"]) for r in mine if I(r["action_type"]) == 11}
            new = [r for r in rows if I(r["action_type"]) == 11 and I(r["event_type"]) in COMBAT_EVENTS and not I(r["link"])
                   and I(r["action_param1"]) not in known]
            if any(I(r["event_type"]) in (0, 2, 4, 9) for r in new):
                n = max(I(r["id"]) for r in mine) + 1
                mine.extend(dict(r, id=n + k) for k, r in enumerate(new))
                added["creatures"] += 1
                added["rows"] += len(new)
        self.say("scripts:", dict(Counter("%s type %d" % (s, k[0]) for k, s in self.script_src.items())),
                 "combat casts of HavenCore added:", dict(added))

    # ---- texts --------------------------------------------------------------------------------------------------------
    def english(self, own, bt):
        """The game's own English line of a broadcast text id; a source's own text only without one, never Russian.
        Reforged's texts are Russian (19,756 of 34,775 creature texts, stored as twice encoded UTF-8) or translated back."""
        b = self.hot.get(I(bt))
        text = (b["Text"] or b["Text1"] or "") if b is not None else ""
        if text.strip():
            return text
        own = own or ""
        return "" if russian(own) else own

    # chat types of a creature: 12 say, 14 yell, 15 whisper, 16 emote, 41 / 42 boss emote / whisper; the sources have 230
    # lines with a player's type (6 yell, 10 emote, the others spoken)
    TEXT_TYPE = {12: 12, 14: 14, 15: 15, 16: 16, 41: 41, 42: 42, 6: 14, 10: 16}

    def texts(self):
        self.text_src, self.text_rows, filled, lost = {}, [], 0, []
        for name in ("reforged", "bfa", "argus"):
            rows = self.db[name].q("SELECT * FROM creature_text")
            fresh = {r["CreatureID"] for r in rows} - set(self.text_src)
            self.text_src.update({e: name for e in fresh})
            used, said = set(), set()            # Reforged gives all lines of a group the id 0 (2,898 groups): numbered here
            for r in rows:
                if r["CreatureID"] not in fresh:
                    continue
                r = dict(r)
                bt = r.get("BroadcastTextId", r.get("BroadcastTextID"))
                b, text = self.hot.get(I(bt)), self.english(r["Text"], bt)
                filled += text != (r["Text"] or "")
                if not text.strip():
                    if (r["Text"] or "").strip():
                        lost.append((r["CreatureID"], I(r["GroupID"]), I(r["ID"])))
                    continue
                key, n = (r["CreatureID"], I(r["GroupID"])), I(r["ID"])
                if key + (text,) in said:
                    continue                     # two Russian lines with the same English one
                said.add(key + (text,))
                while key + (n,) in used:
                    n += 1
                used.add(key + (n,))
                self.text_rows.append({
                    "entry": r["CreatureID"], "text_group": key[1], "id": n, "text": text,
                    "text_female": (b["Text1"] or "") if b is not None else "", "type": self.TEXT_TYPE.get(I(r["Type"]), 12),
                    "language": I(r["Language"]), "probability": r["Probability"] or 0, "emote": I(r["Emote"]),
                    "duration": I(r["Duration"]), "sound": I(r["Sound"]), "text_range": I(r.get("TextRange")),
                    "comment": "" if not (r["comment"] or "").isascii() else r["comment"] or ""})
        self.say("creature texts of", dict(Counter(self.text_src.values())), "lines", len(self.text_rows),
                 "English from broadcast_text", filled, "Russian without an English line, left out", len(lost), lost[:20])

    # ---- conversations ------------------------------------------------------------------------------------------------
    def conversations(self):
        line = {I(r["ID"]): I(r["BroadcastTextID"]) for r in LC.wago("ConversationLine")}
        data, who = defaultdict(list), defaultdict(dict)
        for r in self.ref.q("SELECT * FROM conversation_data ORDER BY entry, textId, idx"):
            data[r["entry"]].append((I(r["textId"]), line.get(I(r["id"]), 0), I(r["unk2"]) & 0xFF))
        for t in ("conversation_actor", "conversation_creature"):
            for r in self.ref.q("SELECT entry, id, creatureId FROM %s" % t):
                who[r["entry"]][I(r["id"])] = I(r["creatureId"])
        callers = defaultdict(set)
        for key, rows in self.script.items():
            for r in rows:
                a, p = I(r["action_type"]), [I(r.get("action_param%d" % n)) for n in range(1, 7)]
                for lst in {80: p[:1], 87: p, 88: range(p[0], p[1] + 1) if p[1] - p[0] < 50 else ()}.get(a, ()):
                    if lst:
                        callers[lst].add(key)
        groups, last, self.conv_lost = {}, defaultdict(lambda: TALK_GROUP - 1), []
        seq = Counter()
        todo = [(key, r) for key, rows in list(self.script.items()) for r in rows if I(r["action_type"]) == 206]
        for key, r in todo:
            conv = I(r["action_param1"])
            owners = {key} if key[0] in (0, 1) else callers.get(key[1], set()) if key[0] == 9 else set()
            if len(owners) != 1:
                self.stats["conversation: no single owner"] += 1
                continue
            own = next(iter(owners))
            entry = own[1] if own[1] > 0 else self.entry_of(own)
            here = self.spots(own)
            if not here:
                continue                     # another map's, or a phase we do not have
            lines = []
            for ms, bt, idx in data.get(conv, ()):
                e, b = who[conv].get(idx, 0), self.hot.get(bt)
                text = b is not None and (b["Text"] or b["Text1"] or "")
                if not text:
                    continue
                if own[0] == 0 and e == entry:
                    tgt = (1, 0, 0)
                elif self.near(e, here):
                    tgt = (19, e, int(NEAR))
                else:
                    self.conv_lost.append((entry, conv, e, ms, text))
                    continue
                if (e, bt) not in groups:
                    last[e] += 1
                    groups[(e, bt)] = last[e]
                    self.text_rows.append({
                        "entry": e, "text_group": last[e], "id": 0, "text": text, "text_female": b["Text1"] or "",
                        "type": 12, "language": I(b["LanguageID"]), "probability": 100, "emote": I(b["EmoteID1"]),
                        "duration": 0, "sound": 0, "text_range": 0, "comment": "conversation %d" % conv})
                lines.append((ms, tgt, groups[(e, bt)]))
            if not lines:
                self.stats["conversation: nobody of it is near"] += 1
                continue
            base = TIMED_EVENT + 50 * seq[own]
            seq[own] += 1
            assert len(lines) < 50, conv
            r.update(action_type=73, target_type=1, target_param1=0, target_param2=0, target_param3=0,
                     **{"action_param%d" % n: 0 for n in range(2, 7)})
            r["action_param1"] = base
            n = max(I(x["id"]) for x in self.script[own]) + 1
            blank = {"entryorguid": own[1], "source_type": own[0], "event_chance": 100, "comment": "conversation %d" % conv}
            t0 = lines[0][0]
            rows = [dict(blank, event_type=59, event_param1=base, action_type=1, action_param1=lines[0][2],
                         target_type=lines[0][1][0], target_param1=lines[0][1][1], target_param2=lines[0][1][2])]
            for k, (ms, _t, _g) in enumerate(lines[1:], 1):          # one row starts the timer, a later one speaks
                rows.append(dict(blank, event_type=61, action_type=67, action_param1=base + k, action_param2=ms - t0,
                                 action_param3=ms - t0, action_param6=100, target_type=1))
            for k, x in enumerate(rows):
                x["id"], x["link"] = n + k, n + k + 1 if k + 1 < len(rows) else 0
            for k, (_ms, t, g) in enumerate(lines[1:], 1):
                rows.append(dict(blank, id=n + len(lines) - 1 + k, link=0, event_type=59, event_param1=base + k, action_type=1,
                                 action_param1=g, target_type=t[0], target_param1=t[1], target_param2=t[2]))
            self.script[own].extend(rows)
            self.stats["conversations turned into chat"] += 1
            self.stats["conversation lines spoken"] += len(lines)
        self.stats["conversation lines without a speaker nearby"] = len(self.conv_lost)
        self.say("conversations on the map:", {k: v for k, v in self.stats.items() if k.startswith("conv")})

    def entry_of(self, own):
        kind = "gameobject" if own[0] else "creature"
        for e, spots in self.place[kind].items():
            if any(g == -own[1] for *_xyz, g in spots):
                return e
        return 0

    def spots(self, own):
        kind = "gameobject" if own[0] else "creature"
        if own[1] > 0:
            return self.place[kind].get(own[1], [])
        return [s for s in self.place[kind].get(self.entry_of(own), []) if s[3] == -own[1]]

    def near(self, e, here):
        return any((x - u) ** 2 + (y - v) ** 2 < NEAR ** 2 for x, y, _z, _g in self.place["creature"].get(e, ())
                   for u, v, _w, _h in here[:80])

    # ---- gossip -------------------------------------------------------------------------------------------------------
    def gossip(self):
        T, say = self.T, self.say
        text, opt = {}, {}                   # menu -> source of its texts, of its options
        rows = []
        for name, m, t in (("reforged", "MenuID", "TextID"), ("bfa", "MenuId", "TextId")):
            got = self.db[name].q("SELECT * FROM gossip_menu")
            fresh = {I(r[m]) for r in got} - set(text)
            text.update({x: name for x in fresh})
            rows += [{"entry": I(r[m]), "text_id": I(r[t])} for r in got if I(r[m]) in fresh]
        T.put("gossip_menu", rows)
        act = {(r["MenuId"], r["OptionIndex"]): r for r in self.bfa.q("SELECT * FROM gossip_menu_option_action")}
        box = {(r["MenuId"], r["OptionIndex"]): r for r in self.bfa.q("SELECT * FROM gossip_menu_option_box")}
        base = {(r["MenuId"], r["OptionIndex"]): r for r in self.bfa.q("SELECT * FROM gossip_menu_option")}
        rows, back = [], 0
        said = self.english
        for r in self.ref.q("SELECT * FROM gossip_menu_option"):
            k, icon = (I(r["MenuID"]), I(r["OptionID"])), I(r["OptionNpc"])
            opt[k[0]] = "reforged"
            typ, flag = OPTION.get(icon, (1, 1))
            old = base.get(k)
            if typ == 1 and old is not None and I(old["OptionType"]) > 1 and I(old["OptionIcon"]) == icon:
                typ, flag = I(old["OptionType"]), I(old["OptionNpcFlag"])
            a, go = act.get(k), I(r["ActionMenuID"])
            if not go and a is not None and old is not None and I(old["OptionBroadcastTextId"]) == I(r["OptionBroadcastTextID"]):
                go = I(a["ActionMenuId"])        # Reforged lost the menu behind the same option
                back += bool(go)
            rows.append({"menu_id": k[0], "id": k[1], "option_icon": icon if icon <= 10 else 0,
                         "option_text": said(r["OptionText"], r["OptionBroadcastTextID"]), "option_id": typ,
                         "npc_option_npcflag": flag, "action_menu_id": go,
                         "action_poi_id": I(r["ActionPoiID"]), "box_coded": I(r["BoxCoded"]), "box_money": I(r["BoxMoney"]),
                         "box_text": said(r["BoxText"], r["BoxBroadcastTextID"])})
        for k, r in base.items():
            if opt.setdefault(k[0], "bfa") != "bfa":
                continue
            a, b = act.get(k), box.get(k)
            rows.append({"menu_id": k[0], "id": k[1], "option_icon": I(r["OptionIcon"]),
                         "option_text": said(r["OptionText"], r["OptionBroadcastTextId"]), "option_id": I(r["OptionType"]),
                         "npc_option_npcflag": I(r["OptionNpcFlag"]), "action_menu_id": I(a["ActionMenuId"]) if a else 0,
                         "action_poi_id": I(a["ActionPoiId"]) if a else 0, "box_coded": I(b["BoxCoded"]) if b else 0,
                         "box_money": I(b["BoxMoney"]) if b else 0, "box_text": (b["BoxText"] or "") if b else ""})
        self.text_menu, self.opt_menu = text, opt
        say("gossip: menus with a text", dict(Counter(text.values())), "with options", dict(Counter(opt.values())), "options",
            T.put("gossip_menu_option", rows), "without a text", sum(1 for r in rows if not r["option_text"].strip()),
            "next menu taken from bfa_world", back)
        # npc_text: bfa_world's, an id it lacks or has empty from Reforged
        rows, none = {}, set()
        for name, col in (("bfa", "BroadcastTextID%d"), ("reforged", "BroadcastTextID%d")):
            for r in self.db[name].q("SELECT * FROM npc_text"):
                if r["ID"] in rows and r["ID"] not in none:
                    continue
                t, some = {"ID": r["ID"]}, False
                for n in range(8):
                    b = self.hot.get(I(r[col % n]))
                    t["prob%d" % n] = r["Probability%d" % n] or 0
                    if b is None:
                        continue
                    some = some or bool((b["Text"] or b["Text1"] or "").strip())
                    t["text%d_0" % n], t["text%d_1" % n], t["lang%d" % n] = (b["Text"] or "", b["Text1"] or "",
                                                                             I(b["LanguageID"]))
                    for j in range(3):
                        t["em%d_%d" % (n, 2 * j)], t["em%d_%d" % (n, 2 * j + 1)] = (I(b["EmoteDelay%d" % (j + 1)]),
                                                                                      I(b["EmoteID%d" % (j + 1)]))
                if some or r["ID"] not in rows:
                    rows[r["ID"]] = t
                (none.discard if some else none.add)(r["ID"])
        say("npc texts", T.put("npc_text", rows.values()), "with no known text:", len(none))
        # who shows which menu
        other = {r["entry"]: (I(r["gossip_menu_id"]), I(r["npcflag"])) for r in self.ref.q(
            "SELECT entry, gossip_menu_id, npcflag FROM creature_template") if I(r["gossip_menu_id"])}
        change = []
        for e, menu, flag in self.T.con.execute("SELECT entry, gossip_menu_id, npcflag FROM creature_template").fetchall():
            m, f = other.get(e, (0, 0))
            if not m or m == menu:
                continue
            asked = {I(r["event_param1"]) for r in self.script.get((0, e), ()) if I(r["event_type"]) == 62}
            if menu and menu in asked and m not in asked:
                continue
            change.append((m, flag | f & 1, e))
        T.con.executemany("UPDATE creature_template SET gossip_menu_id = ?, npcflag = ? WHERE entry = ?", change)
        say("creatures that take Reforged's menu:", len(change))

    # ---- conditions ---------------------------------------------------------------------------------------------------
    def conditions(self, bfa_rows, obj_index):
        """bfa_rows: HavenCore's rows, already in our terms. A thing's rows never mix two sources."""
        rows, note = [], Counter()
        obj = {(r["QuestID"], I(r["StorageIndex"])): I(r["ID"]) for r in self.ref.q(
            "SELECT QuestID, StorageIndex, ID FROM quest_objectives")}
        ids = set(obj.values())
        by = defaultdict(list)
        for r in self.ref.q("SELECT * FROM conditions"):
            r = {c: r[c] for c in r.keys()}
            st, ct = I(r["SourceTypeOrReferenceId"]), I(r["ConditionTypeOrReference"])
            if st == 25:
                st = 23
            elif st in (23, 20) or st > 24:
                note["source %d left out" % st] += 1
                continue
            if ct == 41:                     # (quest, objective, count)
                o = I(r["ConditionValue2"])
                o = o if o in ids else obj.get((I(r["ConditionValue1"]), o), 0)
                if not o:
                    note["type 41 on an unknown goal left out"] += 1
                    continue
                ct, r["ConditionValue1"], r["ConditionValue2"], r["ConditionValue3"] = 48, o, 0, 0
            elif ct in COND and COND[ct]:
                ct = COND[ct]
            elif ct >= 0 and ct not in COND_KEEP:
                ct = 200 + ct                # no counterpart: Pandaria's converter drops it and counts the looser group
            if ct == 16:
                r["ConditionValue1"] = self.race_side(r["ConditionValue1"])
            r.update(SourceTypeOrReferenceId=st, ConditionTypeOrReference=ct, ErrorType=0, ErrorTextId=I(r["ErrorTextId"]),
                     ScriptName="", Comment=r["Comment"] or "")
            by[(st, I(r["SourceGroup"]) if st != 22 else 0, I(r["SourceEntry"]), I(r["SourceId"]))].append(r)
        have = defaultdict(list)
        for r in bfa_rows:
            st = I(r["SourceTypeOrReferenceId"])
            have[(st, I(r["SourceGroup"]) if st != 22 else 0, I(r["SourceEntry"]), I(r["SourceId"]))].append(r)
        took = Counter()
        for key in sorted(set(by) | set(have)):
            st, sg, se, sid = key
            if st == 22:
                new = self.key_map.get((sid, se))
                src = self.script_src.get(new if new else (sid, se))
                if src == "reforged" and new and new[1] != se:
                    by[key] = [dict(r, SourceEntry=new[1]) for r in by.get(key, ())]
            elif st in (14, 15):
                src = (self.text_menu if st == 14 else self.opt_menu).get(sg)
            elif st in (18, 19):             # clicks and quests: Reforged's rows are Legion's, bfa_world's mostly older
                src = "reforged" if key in by else "bfa"
            else:
                src = "bfa" if key in have else "reforged"
            part = by.get(key, []) if src == "reforged" else have.get(key, [])
            rows += part
            took["%s source %d" % (src, st)] += len(part)
        self.say("conditions", self.T.put("conditions", rows), dict(took), dict(note))

    # ---- small tables Reforged fills -----------------------------------------------------------------------------------
    def gaps(self):
        T, say = self.T, self.say
        rows, own = [], set()
        for name in ("reforged", "bfa"):     # escort paths, by the source most scripts come from
            got = self.db[name].q("SELECT * FROM waypoints")
            rows += [{"entry": I(r["entry"]), "pointid": I(r["pointid"]), "position_x": r["position_x"], "position_y": r["position_y"],
                      "position_z": r["position_z"], "point_comment": r["point_comment"] or ""} for r in got if r["entry"] not in own]
            own |= {r["entry"] for r in got}
        say("escort path points", T.put("waypoints", rows))
        own = {r[0] for r in T.con.execute("SELECT DISTINCT npc_entry FROM npc_spellclick_spells")}
        say("spell clicks from reforged", T.put("npc_spellclick_spells", [
            {"npc_entry": r["npc_entry"], "spell_id": I(r["spell_id"]), "cast_flags": I(r["cast_flags"]),
             "user_type": I(r["user_type"])} for r in self.ref.q("SELECT * FROM npc_spellclick_spells")
            if r["npc_entry"] not in own]))
        own = {r[0] for r in T.con.execute("SELECT DISTINCT entry FROM fishing_loot_template")}
        say("fishing loot from reforged", T.put("fishing_loot_template", [
            {"entry": r["Entry"], "item": I(r["Item"]), "ChanceOrQuestChance": -r["Chance"] if I(r["QuestRequired"]) else r["Chance"],
             "lootmode": "", "groupid": I(r["GroupId"]), "mincountOrRef": -I(r["Reference"]) or I(r["MinCount"]),
             "maxcount": I(r["MaxCount"])} for r in self.ref.q("SELECT * FROM fishing_loot_template")
            if r["Entry"] not in own and not I(r["Currency"])]))
        pages = {}
        for name in ("reforged", "argus", "bfa"):
            for r in self.db[name].q("SELECT * FROM page_text"):
                if (r["Text"] or "").strip() and not russian(r["Text"]):
                    pages[r["ID"]] = {"entry": r["ID"], "text": r["Text"], "next_page": I(r["NextPageID"]), "VerifiedBuild": 0}
        say("pages", T.put("page_text", pages.values()))
        # a creature with a script runs it: bfa_world's AIName does not know Reforged's
        n = T.con.executemany("UPDATE creature_template SET AIName = 'SmartAI' WHERE entry = ? AND AIName <> 'SmartAI'",
                              [(k[1],) for k in self.script if k[0] == 0 and k[1] > 0]).rowcount
        m = T.con.executemany("UPDATE gameobject_template SET AIName = 'SmartGameObjectAI' WHERE entry = ? AND "
                              "AIName <> 'SmartGameObjectAI'", [(k[1],) for k in self.script if k[0] == 1 and k[1] > 0]).rowcount
        say("AIName set for a script: creatures", n, "objects", m)

    # ---- all ----------------------------------------------------------------------------------------------------------
    def run(self, bfa_conditions, obj_index, race_side):
        self.race_side = race_side
        self.T.index("creature_template", "entry")            # the updates below go by entry
        self.T.index("gameobject_template", "entry")
        self.scripts()
        self.texts()
        self.conversations()
        cols = {c[0] for c in self.shape["smart_scripts"]}
        rows = [r for key in sorted(self.script) for r in self.script[key]]
        assert all(set(r) <= cols for r in rows)
        self.say("smart_scripts", self.T.put("smart_scripts", rows))
        self.T.put("creature_text", self.text_rows)
        self.gossip()
        self.conditions(bfa_conditions, obj_index)
        self.gaps()
        self.say("quests a script completes (need special flag 2):", sorted(self.quest_events - {0}))
        for k, n in sorted(self.stats.items()):
            if not k.startswith("conv"):
                self.say("  ", k, n)
