"""Seat of the Triumvirate (map 1753): everything the tools d_*.py cannot know by themselves. Names are explained in
d_build.py, d_import.py and d_rules.py; the method and the state stand in BrokenIsles/SeatOfTheTriumvirate/."""
import glob
import re
import sqlite3

MAP = 1753
CPP = "K:/tmp/legion_step3/dungeons/SeatOfTheTriumvirate/cpp/BrokenIsles/SeatOfTheTriumvirate"

# ---- out of the C++ itself, so that the lists cannot part from it ----------------------------------------------------
SPELLS, SCRIPT_NAMES, SPELL_SCRIPTS, _NPC = {}, {}, {}, set()
for _p in sorted(glob.glob(CPP + "/*.h") + glob.glob(CPP + "/*.cpp")):
    with open(_p, encoding="utf-8") as _fh:
        _t = _fh.read()
    SPELLS.update({int(_id): _name for _name, _id in re.findall(r"\b(SPELL_\w+)\s*=\s*(\d{4,6})\b", _t)})
    _NPC |= {int(_id) for _id in re.findall(r"\bNPC_\w+\s*=\s*(\d{5,6})\b", _t)}
    for _name, _ids in re.findall(r"^ \*   ((?:boss|npc|spell)_\w+)((?: *(?:\(\w+\))?,?\s*\*?\s+\d{6})+)", _t.split("*/")[1], re.M):
        _ids = tuple(int(x) for x in re.findall(r"\d{6}", _ids))
        (SPELL_SCRIPTS if _name.startswith("spell_") else SCRIPT_NAMES)[_name] = _ids

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
QUESTS = {47654: "Seat of the Triumvirate: The Crest of Knowledge",
          48231: "The Seat of the Triumvirate: Armor of the Triumvirate"}
_ARTIFACT = "belongs to an artifact weapon"
_KEYSTONE = "belongs to retail's keystone run"
_CAUGHT = "a script summons it; the dump caught it in the middle of an event"
_HELPER = "an invisible helper; the script holds its place itself"
_WQ = "belongs to a world quest"
LEFT_OUT = {("creature", 120652): _KEYSTONE, ("gameobject", 246779): _KEYSTONE, ("gameobject", 212387): _KEYSTONE,
            ("gameobject", 272689): _KEYSTONE, ("gameobject", 277384): _WQ,
            ("creature", 127448): _ARTIFACT, ("creature", 127450): _ARTIFACT, ("creature", 127451): _ARTIFACT,
            ("creature", 127464): _ARTIFACT, ("creature", 127465): _ARTIFACT, ("creature", 127466): _ARTIFACT,
            ("creature", 122457): _WQ, ("creature", 126283): _WQ, ("creature", 126312): _WQ, ("creature", 128171): _WQ,
            ("creature", 122571): _CAUGHT, ("creature", 123187): _CAUGHT, ("creature", 123743): _CAUGHT,
            ("creature", 123744): _CAUGHT, ("creature", 124734): _CAUGHT, ("creature", 125099): _CAUGHT,
            ("creature", 125102): _CAUGHT, ("creature", 125340): _CAUGHT, ("creature", 125857): _CAUGHT,
            ("creature", 125860): _CAUGHT, ("creature", 125871): _CAUGHT, ("creature", 125872): _CAUGHT,
            ("creature", 122482): _CAUGHT, ("creature", 123767): _HELPER, ("creature", 124264): _HELPER,
            ("creature", 124266): _HELPER, ("creature", 124276): _HELPER, ("creature", 125104): _HELPER,
            ("creature", 125780): _HELPER, ("creature", 127008): _HELPER, ("creature", 122826): _HELPER,
            ("creature", 122832): _HELPER, ("creature", 123008): _HELPER,
            ("creature", 122319): "Saprish brings his pets himself"}
FROM = {("creature", 125620): "reforged"}
DOORS = {273789: (1, "the void wall Alleria breaks after Zuraal's death"), 272062: (1, "the gate behind Viceroy Nezhar"),
         273661: (0, "the hallway to L'ura: shut while she fights"), 272950: (1, "the wall of the armory: its key"),
         272954: (1, "the seal of the armory: its key")}

# ---- wrong rows of the sources ---------------------------------------------------------------------------------------
# bfa_world holds empty shells (type 0, or level 1 and faction 7) for some creatures of this dungeon. Reforged has them from the
# 7.3.5 client's own cache (creature_template_wdb) and from its creature_template.
_DB = "K:/tmp/legion_step0/db/%s.sqlite"
_CON = sqlite3.connect("file:" + _DB % "bfa" + "?mode=ro", uri=True)
_SPAWNED = {r[0] for r in _CON.execute("SELECT DISTINCT id FROM creature WHERE map = ?", (MAP,))} - {
    e for k, e in LEFT_OUT if k == "creature"} | {e for _, e in FROM}
SUMMONED = tuple(sorted(_NPC - _SPAWNED))
_LOOK = "UPDATE creature_template SET type = 7, `rank` = 0, unit_class = 1, faction = 35, minlevel = 110, maxlevel = 110 WHERE entry = 125873"


def _templates():
    ref = sqlite3.connect("file:" + _DB % "reforged" + "?mode=ro", uri=True)
    ref.row_factory = sqlite3.Row
    out = []
    empty = [r[0] for r in _CON.execute("SELECT entry FROM creature_template WHERE (type = 0 OR faction = 7) AND entry IN (%s)" % ",".join(
        map(str, sorted(_SPAWNED | set(SUMMONED)))))]
    for e in sorted(empty):
        w = ref.execute("SELECT * FROM creature_template_wdb WHERE Entry = ?", (e,)).fetchone()
        t = ref.execute("SELECT * FROM creature_template WHERE entry = ?", (e,)).fetchone()
        new = {"type": w["Type"], "rank": min(w["Classification"], 1), "Health_mod": w["HpMulti"], "Mana_mod": w["PowerMulti"],
               "type_flags": w["TypeFlags"] & 0x7FFFFFFF}
        if t:
            new.update({"faction": t["faction"], "minlevel": t["minlevel"], "maxlevel": t["maxlevel"], "unit_class": t["unit_class"],
                        "unit_flags": t["unit_flags"] & 0x7FFFFFFF, "unit_flags2": t["unit_flags2"], "flags_extra": t["flags_extra"],
                        "speed_walk": min(t["speed_walk"], 1), "speed_run": min(t["speed_run"], 1.42857),
                        "baseattacktime": t["baseattacktime"] or 2000, "rangeattacktime": t["rangeattacktime"] or 2000})
        out.append(("UPDATE creature_template SET %s WHERE entry = %d" % (
            ", ".join("`%s` = %r" % kv for kv in new.items()), e), "template %d %s from Reforged" % (e, w["Name1"])))
    return out + [(_LOOK, "125873, Alleria after she took the darkness: no source has more than her name")]


def _addons():
    """The dump caught auras a script or a passing enemy had put on: 244087 and 246913 (held by the Void, the C++ sets them), 244300
    (a two-second gift of a patch of void), 245655 (cast on aggro), the bosses' own."""
    out = []
    for table, key, where in (("creature_addon", "guid", "guid IN (SELECT guid FROM creature WHERE map = 1753 AND id IN (%s))"),
                              ("creature_template_addon", "entry", "entry IN (%s)")):
        clean = "122313,122316,122322,122401,122403,122404,122405,122407,122408,122413,122421,122560,124171"
        out += [("UPDATE %s SET auras = '' WHERE auras <> '249133' AND %s" % (table, where % clean), table + ": auras of a moment"),
                ("UPDATE %s SET auras = '245029' WHERE %s" % (table, where % "122056"), table + ": Nezhar's own look, without the stasis"),
                ("UPDATE %s SET auras = '245746' WHERE %s" % (table, where % "122478"), table + ": every Void Discharge corrupts"),
                ("UPDATE %s SET bytes1 = 0 WHERE %s" % (table, where % "122313"), table + ": boss_zuraal_the_ascended lets him hang and land")]
    return out


def _sai():
    """Fights of the guards no source has (bfa_world: none; Reforged and LegionCore: scripts without a file). Their spells are Legion's
    own of this dungeon, given to whom the spell's text fits; times by hand, slow enough for five."""
    ooc, combat, aggro, death, reset, me, victim, anyone = 1, 0, 4, 6, 25, 1, 2, 5
    rows = {
        122401: ((aggro, 0, 0, 0, 0, 245655, 2, me, "Arcing Void"), (combat, 6000, 9000, 10000, 14000, 245647, 0, victim, "Void Rage")),
        122403: ((combat, 8000, 12000, 15000, 20000, 245706, 0, victim, "Ruinous Strike"),
                 (combat, 4000, 6000, 10000, 14000, 245722, 0, victim, "Dark Wound")),
        122404: ((combat, 3000, 6000, 5000, 8000, 245522, 0, anyone, "Entropic Mist"),),
        122405: ((combat, 0, 1000, 3000, 3500, 245601, 0, victim, "Umbral Bolt"),
                 (combat, 10000, 14000, 18000, 22000, 245584, 0, me, "Void Diffusion")),
        122407: ((combat, 4000, 6000, 8000, 10000, 246312, 0, victim, "Grim Wound"),),
        122408: ((combat, 4000, 6000, 9000, 12000, 245736, 0, victim, "Void Rend"),),
        122560: ((combat, 4000, 6000, 9000, 12000, 245736, 0, victim, "Void Rend"),),
        122413: ((combat, 6000, 9000, 10000, 14000, 245647, 0, victim, "Void Rage"),),
        122478: ((death, 0, 0, 0, 0, 246900, 2, me, "Dark Outbreak"),),
        124947: ((combat, 1500, 1500, 8000, 8000, 248184, 0, victim, "Dark Flay"),),
        124967: ((combat, 3000, 3000, 10000, 10000, 248249, 0, anyone, "Dark Splice")),
    }
    out = [("DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid IN (%s)" % ",".join(map(str, rows)), "guards: fresh rows")]
    line = ("INSERT INTO smart_scripts (entryorguid, source_type, id, link, event_type, event_phase_mask, event_chance, event_flags, event_param1, "
            "event_param2, event_param3, event_param4, action_type, action_param1, action_param2, action_param3, action_param4, action_param5, "
            "action_param6, target_type, target_param1, target_param2, target_param3, target_x, target_y, target_z, target_o, comment) VALUES "
            "(%d, 0, %d, 0, %d, 0, 100, 0, %d, %d, %d, %d, %d, %d, %d, 0, 0, 0, 0, %d, 0, 0, 0, 0, 0, 0, 0, '%s')")
    for e, list_ in rows.items():
        for n, (ev, a, b, c, d, spell, flags, target, name) in enumerate(list_ if isinstance(list_[0], tuple) else (list_,)):
            out.append((line % (e, n, ev, a, b, c, d, 11, spell, flags, target, name), "guards: %d %s" % (e, name)))
    out.append((line % (124947, 1, reset, 0, 0, 0, 0, 103, 1, 0, me, "stands still"), "guards: a Void Flayer does not walk"))
    # Dark Advance: Legion's effect jumps at somebody by itself, ours is a charge and needs a target
    out.append(("UPDATE smart_scripts SET target_type = 5 WHERE source_type = 0 AND entryorguid = 122398 AND action_param1 = 248055",
                "122398: Dark Advance goes to a player"))
    return out


_MARK = "|TInterface\\ICONS\\SPELL_WARLOCK_DEMONICPORTAL_PURPLE:20|t"
_TEAR = "A void tear has appeared at the %s!"


def _texts():
    """The void tears tell where they are. Legion's speaker is 124276, one more invisible helper; ours is the tear itself, for the whole map."""
    out = [("DELETE FROM creature_text WHERE entry = 123767", "void tears: fresh rows")]
    for group, place in enumerate(("Lower Nether Gate", "Temple Foundation", "Crumbling Ruins")):
        out.append(("INSERT INTO creature_text (entry, text_group, id, text, text_female, text_range, type, language, probability, emote, "
                    "duration, sound, comment) VALUES (123767, %d, 0, '%s', '', 3, 41, 0, 100, 0, 0, 0, 'Void Tear')" % (
                        group, _MARK + _TEAR % place), "void tears: " + place))
    return out


SOURCE_SLIPS = _templates() + _addons() + _sai() + _texts() + [
    ("DELETE FROM spell_area WHERE spell = 244074", "Physical Realm is a phase in Legion; we have none here"),
    ("UPDATE creature_template SET gossip_menu_id = 0, npcflag = 0 WHERE entry = 123743", "Alleria at the void wall: nobody has to talk to her"),
    ("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1753 AND spawntimesecs < 86400",
     "Legion's hour: a finished boss would come back while the group is inside, and its first Reset takes the DONE away"),
    ("UPDATE creature_template SET InhabitType = 4 WHERE entry IN (122410, 125493, 125504, 125855, 126211)", "they fly"),
    ("UPDATE creature_loot_template SET ChanceOrQuestChance = -100, groupid = 0 WHERE entry = 124729 AND item = 151090",
     "the Crest of Knowledge for whoever has the quest; at 100 % in group 1 it kept L'ura's own things of that group from ever dropping"),
    ("DELETE FROM skinning_loot_template WHERE item IN (129864, 129866)", "things for quests of Legion's professions, which nobody has here"),
    ("DELETE FROM creature_loot_template WHERE item IN (152200, 152201, 152204)", "things for two quests of Argus (48261, 48271) that are not here"),
    ("UPDATE creature_template SET questItem1 = 0, questItem2 = 0 WHERE questItem1 IN (152200, 152201)", "the same things in the lists of quest items"),
    ("DELETE FROM waypoint_data WHERE id = 9000042 AND point IN (8, 9, 10) AND position_x < 0", "122322: three points of somebody else's way, outside the map"),
    # Legion's own goal is a line of a criteria tree (60686) that 3.3.5 does not have
    ("UPDATE quest_objective SET type = 0, objectId = 124729, description = 'L''ura slain' WHERE id = 290691", "quest 47654: L'ura herself"),
    ("UPDATE quest_template SET Level = -1, PrevQuestId = 0 WHERE Id IN (47654, 48231)",
     "both quests: as high as the player, and without the quests on Argus that led to them"),
    ("UPDATE quest_template SET OfferRewardText = replace(OfferRewardText, 'Righrash', '$n'), RequestItemsText = replace(RequestItemsText, "
     "'$C', '$c') WHERE Id = 48231", "quest 48231: a player's name of the recording"),
]
GOALS = {"47654": {"goals": [290691, 292338],
                   "why": "the last three goals are done on Mac'Aree, which is not part of the port: L'ura and the Crest are left"}}

NO_CLICK = {122056: "the tentacles on Nezhar's back are creatures on his seats; players do not ride him"}

# ---- d_rules.py ------------------------------------------------------------------------------------------------------
BOSSES = {122313: "Zuraal the Ascended", 122316: "Saprish", 122056: "Viceroy Nezhar", 124729: "L'ura"}
_LONG = "Legion's own %s would make the fight longer than 90 seconds for five"
HEALTH = {122313: (45, _LONG % 61.5), 124729: (52, _LONG % 97.7), 125620: (15, "Legion's own 81 is a boss's: she guards one chest")}
# aberrations are of no type in 3.3.5; the rules take such creatures for helpers
FIGHTS = {122407, 122478, 122482, 122571, 122716, 122827, 123050, 124745, 124947, 124964, 125857, 125860, 125981}
LEVELLED = {122832, 123008, 123054, 123767, 124427}

# ---- d_import.py -----------------------------------------------------------------------------------------------------
_SEEN = "it carries a look; with flag 128 our client would not get it at all"
TEMPLATE = {e: {"flags_extra": (0, _SEEN)} for e in (122832, 123008, 123054, 123767, 124427, 124734, 125102, 125104)}
TEMPLATE[123054]["faction"] = (16, "it hurts players")
TEMPLATE[124427]["faction"] = (16, "it hurts players")
TEMPLATE[122056] = {"npcflag": (0, "Legion's players do not ride him either; the tentacles on his back are creatures on his seats")}
for _boss in (122056, 122313, 124729):
    TEMPLATE.setdefault(_boss, {})["unit_flags"] = (0x8000, "seen while he could not be attacked yet (0x100); the script says when he can")
TEMPLATE.update({e: {"npcflag": (0, "a picture of a scene, nothing to click")} for e in (123743, 123744, 125099, 125872)})
TEMPLATE[125606] = {"flags_extra": (128, "a credit without a body"), "faction": (35, "a credit without a body")}

# ---- d_zone.py, legion_spells.py: spells ------------------------------------------------------------------------------
SPELLS.update({s: "read by its script" for ids in SPELL_SCRIPTS.values() for s in ids})
SPELLS.update(dict.fromkeys((
    246136, 246688, 245656, 245648, 245649, 245650, 245651, 245748, 245780, 247157, 248130, 249058, 245396, 246326, 244588, 244732),
    "cast by another spell of this dungeon"))
SPELLS.update(dict.fromkeys((245029, 245753, 249133, 250640, 250643, 250644), "look of a creature (addon)"))
# areas on the ground: spell -> (yards, the spell that hurts whoever stands there)
GROUND = {244579: (5, 244588), 244732: (2, 244588)}
# looks of areas that move or do something special: a dummy aura on whoever carries them, the script does the rest
WORN = {245903: "the trap of Saprish", 248144: "the void tear", 249952: "Alleria's power against the wall", 244789: "the ring of void",
        254020: "the shroud over L'ura", 245241: "a Remnant of Anguish", 245187: "the mark of a Fragment of Despair"}


def _area(a, b, **more):
    return {"ImplicitTarget_0": a, "ImplicitTarget_1": b, **more}


_ENTRY = "target type 7/8 means everybody to 3.3.5, friends too: enemies only"
SPELL_FIX = {
    244433: {"why": "no phases: boss_zuraal_the_ascended marks the player itself", "effects": {2: None, 3: None, 4: None}},
    244061: {"why": "no phase and no screen effect, the mark stays", "effects": {0: None, 1: None}},
    244653: {"why": "aura 128 would give the enemy to the player; the script keeps him on his target",
             "effects": {0: {"EffectAura": 4, **_area(6, 0)}}},
    247038: {"why": "aura 361 does not exist in 3.3.5; the script gives him Maddened Strike for his swings", "effects": {0: None}},
    244621: {"why": "Zuraal himself is hit, whoever casts it; without the mechanic, or a boss is immune to his own stun",
             "effects": {0: _area(1, 0, EffectRadiusIndex_1=0, EffectMechanic=0), 1: _area(1, 0, EffectRadiusIndex_1=0), 2: None}},
    244618: {"why": "no energy of ours; " + _ENTRY, "effects": {0: None, 1: _area(22, 15)}},
    244579: {"why": "Legion's pool lies four minutes: thirty seconds", "SpellMisc": {"DurationIndex": 9}, "all_difficulties": True},
    244731: {"why": "a pool every three seconds, not every second", "effects": {0: {"EffectAuraPeriod": 3000}}},
    244732: {"why": "Legion's pool lies five minutes: eight seconds", "SpellMisc": {"DurationIndex": 31}, "all_difficulties": True},
    246922: {"why": "a Subjugator holds one: Zuraal", "effects": {0: _area(25, 0, EffectRadiusIndex_1=0)}},
    246677: {"why": "the spell that asks whether somebody moves is server-side in Legion: the aura script asks",
             "effects": {1: {"EffectAura": 226, "EffectAuraPeriod": 500, "EffectTriggerSpell": 0}}},
    246688: {"why": _ENTRY, "effects": {0: _area(53, 16)}},
    247246: {"why": "boss_saprish runs himself; the blow alone", "effects": {0: None, 1: None, 2: _area(6, 0, EffectRadiusIndex_1=0)}},
    247145: {"why": "Legion takes the chance from its text (a chance to cause Dark Slash): every fourth blow, without end",
             "SpellAuraOptions": {"ProcCharges": 0, "ProcChance": 25}, "all_difficulties": True},
    246026: {"why": "npc_sott_void_trap picks who stepped on it",
             "effects": {0: _area(6, 0, EffectRadiusIndex_1=0), 1: _area(6, 0, EffectRadiusIndex_1=0)}},
    248130: {"why": _ENTRY, "effects": {0: _area(87, 16)}},
    250188: {"why": _ENTRY, "effects": {0: _area(87, 16)}},
    248228: {"why": _ENTRY, "effects": {0: _area(22, 15)}},
    249082: {"why": _ENTRY + "; knock back from a place is Legion's", "effects": {0: _area(18, 16), 1: None}},
    246326: {"why": "no wind in 3.3.5: a small push every second; and five of Legion's 250,000 are 80 % of a player",
             "effects": {0: _area(22, 15, Effect=98, EffectBasePoints=30, EffectMiscValue_0=50, EffectRadiusIndex_0=0, EffectRadiusIndex_1=12),
                         1: {"EffectBasePoints": 100000}}},
    248733: {"why": "an aura for a party (effect 35) on one player", "effects": {0: {"Effect": 6}}},
    244906: {"why": "no such screen effect", "effects": {1: None}},
    248460: {"why": "the gate alone is meant", "effects": {0: _area(25, 0, EffectRadiusIndex_1=0)}},
    245289: {"why": "Legion's normal row is higher than its heroic one", "effects": {0: {"EffectBasePoints": 60000}, 1: {"EffectBasePoints": 25000}}},
    245396: {"why": "Legion's normal row is higher than its heroic one", "effects": {0: {"EffectBasePoints": 40000}}},
    246697: {"why": "Legion's normal row is higher than its heroic one", "effects": {1: {"EffectBasePoints": 250000}}},
    245727: {"why": "ten times 250,000 is more than a player has", "effects": {0: {"EffectBasePoints": 100000}}},
    245735: {"why": "a guard's spell, two seconds: Legion's 250,000 beside its heroic 375,000", "effects": {0: {"EffectBasePoints": 200000}}},
    248055: {"why": "effect 254 (jump and charge) does not exist: a charge", "effects": {0: {"Effect": 96, "EffectMiscValue_0": 0, **_area(6, 0)}}},
    246900: {"why": "normal has no damage over time", "effects": {1: None}},
    249057: {"why": "boss_lura names the place itself", "effects": {0: _area(87, 0)}},
    250641: {"why": _ENTRY, "effects": {0: _area(87, 16)}},
    245164: {"why": _ENTRY, "effects": {0: _area(22, 15)}},
    249058: {"why": "boss_lura brings the new Remnant herself; " + _ENTRY, "effects": {0: None, 1: _area(87, 16), 2: _area(87, 16)}},
    245177: {"why": _ENTRY, "effects": {0: _area(87, 16)}},
    245178: {"why": _ENTRY, "effects": {0: _area(87, 16)}},
    245242: {"why": "no such screen effect", "effects": {1: None}},
}
CONES = {245706: 60, 245803: 90, 246134: 60, 248067: 90}

# ---- d_instance.py ---------------------------------------------------------------------------------------------------
INSTANCE = {"script": "instance_seat_of_the_triumvirate", "short": "SOTT", "timer": 2100,
            "quest_master": {"display": 17822, "quests": [47654, 48231]}}      # Prophet Velen's look (17468): the quest is his
