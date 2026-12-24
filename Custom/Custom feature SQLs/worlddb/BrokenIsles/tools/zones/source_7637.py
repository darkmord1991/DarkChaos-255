"""Suramar: what the first source has wrong or 3.3.5 cannot hold (build_legion548.py). LegionCore-Reforged is the source for
Suramar's story: its chain of quests is whole, the one of bfa_world is mostly empty. So the three chain columns come from there
first; the changes by hand stand behind it. The repairs with numbers and scripts of our own stand in fixes_7637.py."""
import legion_common as _LC

_CRYSTAL = 139786                       # Ancient Mana Crystal: the item that stands for Legion's currency 1155 (50 mana each)


def _s(text):
    return "'" + str(text).replace("'", "''") + "'"


def _chain():
    import json
    with open(_LC.OUT + "/p0_quests.json", encoding="utf-8") as fh:
        ids = [q["id"] for q in json.load(fh) if q["zone"] == "Suramar"]
    out = []
    for r in _LC.Db("reforged").in_("SELECT ID, PrevQuestID p, NextQuestID n, ExclusiveGroup g FROM quest_template_addon "
                                    "WHERE ID IN (%s)", ids):
        out.append(("UPDATE quest_template SET PrevQuestId = %d, NextQuestId = %d, ExclusiveGroup = %d WHERE Id = %d" % (
            _LC.I(r["p"]), _LC.I(r["n"]), _LC.I(r["g"]), r["ID"]), "the story's order"))
    return tuple(out)


def _after(quest, why, prev=None, nxt=None, group=None):
    """prev: the quest that must be handed in; nxt: a quest this one opens as well; group: as in quest_template_addon"""
    cols = [(c, v) for c, v in (("PrevQuestId", prev), ("NextQuestId", nxt), ("ExclusiveGroup", group)) if v is not None]
    return ("UPDATE quest_template SET %s WHERE Id = %d" % (", ".join("%s = %d" % x for x in cols), quest), why)


def _gone(why, *quests):
    q = ", ".join(map(str, quests))
    return [("DELETE FROM %s WHERE %s IN (%s)" % (t, c, q), why) for t, c in (
        ("quest_template", "Id"), ("creature_queststarter", "quest"), ("creature_questender", "quest"),
        ("gameobject_queststarter", "quest"), ("gameobject_questender", "quest"))]


def _ender(quest, old, new, why):
    """old 0: the sources have none"""
    if old:
        return ("UPDATE creature_questender SET id = %d WHERE quest = %d AND id = %d" % (new, quest, old), why)
    return ("INSERT INTO creature_questender (id, quest) VALUES (%d, %d)" % (new, quest), why)


def _giver(quest, new, why):
    return ("INSERT INTO creature_queststarter (id, quest) VALUES (%d, %d)" % (new, quest), why)


def _text(quest, why, **cols):
    if "Objectives" in cols:
        cols.setdefault("EndText", "")                      # an old end text beside a new goal says two things
    return ("UPDATE quest_template SET %s WHERE Id = %d" % (", ".join("%s = %s" % (k, _s(v)) for k, v in cols.items()), quest), why)


def _goal(goal, why, **cols):
    return ("UPDATE quest_objective SET %s WHERE id = %d" % (", ".join(
        '"%s" = %s' % (k, v if isinstance(v, int) else _s(v)) for k, v in cols.items()), goal), why)


def _option(menu, option, text, why):
    if text is None:
        return ("DELETE FROM gossip_menu_option WHERE menu_id = %d AND id = %d" % (menu, option), why)
    return ("UPDATE gossip_menu_option SET option_text = %s WHERE menu_id = %d AND id = %d" % (_s(text), menu, option), why)


def _rows(owner, st, ids, why):
    return ("DELETE FROM smart_scripts WHERE entryorguid = %d AND source_type = %d AND id IN (%s)" % (
        owner, st, ", ".join(map(str, ids))), why)


# ---- items ---------------------------------------------------------------------------------------------------------------
# quest items no copy of Legion's item table has any more; their loot rows are in the dump. item -> (name, icon file, stack, text)
_ITEMS = {
    132371: ("Driftwood", 135437, 20, ""),
    133675: ("Moon Guard Sigil", 134419, 20, ""),
    133898: ("Anthology of the Guard", 133740, 1, ""),
    133899: ("Magical Manifest of the Moon", 133742, 1, ""),
    133900: ("Aftermath of the Well", 133741, 1, ""),
    133924: ("Astromancer's Keystone", 839911, 1, ""),
    133956: ("Volatile Spell Focus", 348536, 1, ""),
    135534: ("Heavy Torch", 135432, 1, ""),
    136605: ("Solendra's Compassion", 236153, 1, ""),
    136680: ("Ritual Bundle", 133669, 1, ""),
    137295: ("Bottle of Arcwine", 463546, 20, ""),
    138391: ("Arcane Amplifier", 1033908, 1, ""),
}


def _items():
    out = [("CREATE TABLE sur_item AS SELECT * FROM item_template WHERE entry = 134055", "a plain quest item as the pattern")]
    for e, (name, icon, stack, text) in sorted(_ITEMS.items()):
        why = "quest item %d %s, missing in the item table" % (e, name)
        out += [("UPDATE sur_item SET entry = %d, name = %s, displayid = %d, stackable = %d, description = %s" % (
                    e, _s(name), 8000000 + icon, stack, _s(text)), why),
                ("DELETE FROM item_template WHERE entry = %d" % e, why),
                ("INSERT INTO item_template SELECT * FROM sur_item", why),
                ("INSERT OR REPLACE INTO item_icon (entry, fdid, icon) VALUES (%d, %d, '')" % (e, icon), why)]
    return out + [("DROP TABLE sur_item", "done")]


# ---- ancient mana ----------------------------------------------------------------------------------------------------------
# Legion's nodes are of a kind 3.3.5 does not know and fill a currency. Here they are chests that hold crystals.
_NODES = (252408, 252772, 252774, 260492, 260493, 260494, 260495, 260498)
_MANA = {40796: 2, 41575: 2, 43587: 3, 43588: 3, 43590: 3, 43591: 3, 43592: 3, 43593: 3, 43594: 3, 43808: 2, 43809: 2, 43811: 2, 43813: 2}
_MANA_TEXT = {
    40796: "Give Absolon 2 Ancient Mana Crystals.", 41575: "Infuse the Beacon with 2 Ancient Mana Crystals.",
    43588: "Infuse the leyline feed with 3 Ancient Mana Crystals.",
    43590: "Find the Broken Leydar Dish and repair the leyline feed. It also needs 3 Ancient Mana Crystals.",
    43591: "Collect 6 Leyline Feed Fragments and infuse the feed with 3 Ancient Mana Crystals.",
}


def _mana():
    why = "ancient mana is an item here: a node holds one or two crystals"
    nodes = ", ".join(map(str, _NODES))
    out = [("UPDATE gameobject_template SET type = 3, %s WHERE entry IN (%s)" % (
                ", ".join("data%d = %s" % (n, {0: "43", 1: "entry", 3: "1"}.get(n, "0")) for n in range(32)), nodes), why),
           ("DELETE FROM gameobject_loot_template WHERE entry IN (%s)" % nodes, why),
           ("UPDATE item_template SET spellid_1 = 0, spellcategory_1 = 0, spellcategorycooldown_1 = 0, stackable = 200, Quality = 1, "
            "bonding = 0, description = 'Gathered from the ley line nodes of Suramar. The Nightfallen live on it.' WHERE entry = %d"
            % _CRYSTAL, why),
           ("UPDATE gameobject SET spawntimesecs = 300 WHERE id IN (%s)" % nodes, why)]
    out += [("INSERT INTO gameobject_loot_template (entry, item, ChanceOrQuestChance, lootmode, groupid, mincountOrRef, maxcount) "
             "VALUES (%d, %d, 100, 1, 0, 1, 2)" % (e, _CRYSTAL), why) for e in _NODES]
    for q, n in sorted(_MANA.items()):
        out.append(("UPDATE quest_objective SET type = 1, objectId = %d, amount = %d WHERE type = 4 AND objectId = 1155 AND "
                    "questId = %d" % (_CRYSTAL, n, q), why))
        out.append(_text(q, why, Objectives=_MANA_TEXT.get(q, "Infuse the %s with %d Ancient Mana Crystals." % (
            "Telemancy Beacon" if q in (43808, 43809, 43811, 43813) else "leyline feed", n))))
    return out


# ---- objects 3.3.5 has no kind or no look for ---------------------------------------------------------------------------
def _object(entry, kind, display, why, name=None, **data):
    cols = ["type = %d" % kind] + (["displayId = %d" % display] if display else []) + (["name = %s" % _s(name)] if name else []) + \
        ["data%d = %d" % (n, data.get("d%d" % n, 0)) for n in range(32)]
    return ("UPDATE gameobject_template SET %s WHERE entry = %d" % (", ".join(cols), entry), why)




NO_CLICK = {}

# ---- quests that are not brought here ------------------------------------------------------------------------------------
_OUT = (
    ("a lead-in from outside Suramar that nobody gives here; the quest it leads to is open without it",
     44555, 44051, 45271, 45272, 45277, 45278, 45280, 45281, 45282, 45285, 45287),
    ("the same quest a second time", 44489, 44490),
    ("a class hall's, a profession's or Karazhan's story", 37666, 44057, 44058, 45160, 45238, 45239),
    ("begins with an object or item no source has", 40160, 40335, 40346, 40749, 43566, 44176),
    ("the flight on a hippogryph; its kills are done on foot in 41111", 41110),
)

# ---- the order of the story ----------------------------------------------------------------------------------------------
_CHAIN = (
    # Nightfall; Kel'danath and Oculeth can be sought at the same time, Masquerade wants both
    _after(39985, "the lead-in in Dalaran: whoever goes straight to Suramar does not need it", nxt=0),
    _after(39986, "the first quest", prev=0, nxt=39987),
    _after(41760, "Kel'danath's chapter does not hold back Oculeth's", nxt=41762),
    _after(40370, "a side line of Anora Hollow", nxt=0),
    # Waning Crescent
    _after(40746, "follows Lady Lunastre, not the duel of a later chapter", prev=41877),
    _after(40727, "a side line now that its last step 44051 is gone", nxt=0, group=0),
    _after(40730, "as 40727", nxt=0, group=0),
    _after(42489, "found in the estate", prev=42488, nxt=0),
    _after(40401, "the way back in", prev=42487),
    _after(43582, "the end of the Irongrove story", nxt=0),
    # Change of Seasons
    _after(43502, "the step between is in no source", prev=44156),
    _after(44562, "reputation with the Nightfallen is not counted here: one after the other", prev=44561),
    # Insurrection: the lead-ins are gone, so every part follows the one before
    _after(38649, "the lead-in is gone", prev=45260),
    _after(45261, "the lead-in is gone", prev=44955),
    _after(44726, "after the way to the Felsoul", prev=44725),
    _after(44727, "after the way to the Felsoul", prev=44725),
    _after(45262, "the lead-in is gone", prev=44814),
    _after(45316, "the lead-in is gone", prev=44756),
    _after(44842, "one of three jobs on the Promenade; 44845 wants all of them", group=-44834, nxt=44845),
    _after(44834, "for both sides (see fixes_7637.py)", prev=0),
    _after(44843, "for both sides (see fixes_7637.py)", prev=0),
    _after(44844, "for both sides (see fixes_7637.py)", prev=0),
    _after(44845, "opened by the three jobs", prev=0),
    _after(45265, "the lead-in is gone", prev=44845),
    _after(45266, "the lead-in is gone", prev=44790),
    _after(45267, "the lead-in is gone", prev=45317),
    _after(45268, "the lead-in is gone", prev=44833),
    _after(45269, "the lead-in is gone", prev=45064),
    _after(44919, "the other way round in the source, a circle", prev=44918, nxt=0),
    _after(44719, "the end of the story outside the Nighthold", nxt=0),
    _after(41916, "for both sides", prev=0),
    # the Moon Guard
    _after(40968, "a side line: the flight behind it is not here", nxt=41111, group=0),
    _after(40964, "alone opens Lothrius' three quests", nxt=0, group=0),
    _after(41111, "after the spell focus", prev=40968, nxt=0),
    # side lines without an order
    _after(40657, "Kyrtos", prev=40625), _after(40683, "Kyrtos", prev=40657), _after(40919, "Kyrtos", prev=40683),
    _after(40642, "Kyrtos", prev=40919), _after(40694, "Kyrtos", prev=40642), _after(40713, "Kyrtos", prev=40694),
    _after(42366, "Kyrtos", prev=40713), _after(40625, "Kyrtos: once Shal'Aran is found", prev=42229),
    _after(40796, "Absolon comes with the Moon Guard", prev=40972), _after(40798, "Absolon", prev=40796),
    _after(45056, "Absolon's wife, during the attack on the city", prev=44738),
    _after(41123, "Lespin", prev=42079), _after(41320, "Lespin", prev=41123), _after(41146, "Lespin", prev=41307),
    _after(41915, "Lady Anastae", prev=41146),
    _after(41107, "the kitchen of Suramar", prev=42079), _after(41256, "the kitchen of Suramar", prev=41107),
    _after(41258, "the kitchen of Suramar", prev=41107),
    _after(41149, "a side quest of Kel'danath's notes; it held back Irongrove", nxt=0, prev=40012),
    _after(41143, "it held back Survival of the Fittest", nxt=0),
    _after(41575, "the beacon of Felsoul Hold", prev=40956), _after(43808, "beacon", prev=40956),
    _after(43809, "beacon", prev=40956), _after(43811, "beacon", prev=42079), _after(43813, "beacon", prev=40956),
)

# ---- givers and enders -----------------------------------------------------------------------------------------------------
def _people(quest, givers, enders, why):
    out = [("DELETE FROM creature_quest%s WHERE quest = %d" % (t, quest), why) for t in ("starter", "ender")]
    return out + [("INSERT INTO creature_quest%s (id, quest) VALUES (%d, %d)" % (t, e, quest), why)
                  for t, es in (("starter", givers), ("ender", enders)) for e in es]


def _later_self(old, new, why):
    """the same person has a second entry for the time of the insurrection: open quests of the first go on there"""
    return [("INSERT INTO creature_quest%s (id, quest) SELECT %d, quest FROM creature_quest%s WHERE id = %d AND quest NOT IN "
             "(SELECT quest FROM creature_quest%s WHERE id = %d)" % (t, new, t, old, t, new), why) for t in ("starter", "ender")]


_PEOPLE = (
    _giver(41030, 101767, "Legion offers it when a sigil is picked up"),
    _giver(43569, 107253, "Arluin's own request"),
    *_people(38649, (97140,), (115710,), "a wrong ender in the source; Val'sharah takes its rows out"),
    *_people(38695, (115710,), (114948,), "a wrong ender in the source; Val'sharah takes its rows out"),
    *_people(38692, (114948,), (115018,), "a wrong ender in the source; Val'sharah takes its rows out"),
    *_people(38720, (114948,), (115018,), "a wrong ender in the source; Val'sharah takes its rows out"),
    *_people(38694, (115018,), (114948,), "a wrong ender in the source; Val'sharah takes its rows out"),
    _ender(40968, 0, 102740, "'then go to a hippogryph'"),
    _ender(41111, 0, 102740, "back to the hippogryph"),
    _ender(41149, 0, 109022, "the ward that gives it"),
    ("INSERT INTO creature_questender (id, quest) VALUES (114841, 43812)", "Liadrin gives it and takes it"),
    ("DELETE FROM gameobject_questender WHERE quest IN (43810, 43812)", "objects of another quest"),
    ("DELETE FROM creature_questender WHERE quest = 40632 AND id = 100301", "a smuggler of another quest"),
    ("DELETE FROM creature_queststarter WHERE quest = 43569 AND id = 107598", "Arluin gives his own request"),
    ("INSERT INTO creature_queststarter (id, quest) VALUES (114909, 39986), (114909, 39987)", "Khadgar in Meredil, besides the one in Dalaran"),
    ("INSERT INTO creature_questender (id, quest) VALUES (114909, 39986)", "Khadgar in Meredil, besides the one in Dalaran"),
    *_later_self(97140, 115736, "Thalyssra"), *_later_self(103155, 115371, "Valtrois"), *_later_self(98548, 115710, "Oculeth"),
)


# ---- goals ---------------------------------------------------------------------------------------------------------------
def _no_goal(why, *ids):
    return ("DELETE FROM quest_objective WHERE id IN (%s)" % ", ".join(map(str, ids)), why)


def _loot(why, chance, item, *owners):
    return ("UPDATE creature_loot_template SET ChanceOrQuestChance = -%d WHERE item = %d AND entry IN (%s)" % (
        chance, item, ", ".join(map(str, owners))), why)


# The dump's chances are what recordings saw, players without the quest included. And whatever only one place has comes back soon:
# ten players at once, and bots, do not wait five minutes (or the hour of a rare) for it.
_OF_ZONE = "(SELECT Id FROM quest_template WHERE ZoneOrSort = 7637)"
_WANTED = "SELECT objectId FROM quest_objective WHERE type = %d AND questId IN " + _OF_ZONE
_FEW = "SELECT id FROM creature WHERE zoneId = 7637 GROUP BY id HAVING COUNT(*) <= %d"


def _drops():
    drop = "UPDATE creature_loot_template SET ChanceOrQuestChance = -%d WHERE item IN (" + _WANTED % 1 + ") AND "
    return (
        _loot("rare drops of a quest item", 25, 133956, 101783, 101784, 111530, 111527, 102969, 102242),
        _loot("rare drops of a quest item", 50, 142244, 114926),
        _loot("one part, 1 % in the recordings", 25, 132472, 106339, 99765, 106348),
        _loot("a scrap of three demons' kinds", 100, 133780, 101900),
        _loot("four basilisks for eight spines and six pieces of flesh", 100, 133793, 101868),
        _loot("as the spines", 100, 133743, 101868),
        ("UPDATE creature_loot_template SET ChanceOrQuestChance = -60 WHERE item = 139689 AND ChanceOrQuestChance < 0", "43563: ten places"),
        *[("INSERT INTO creature_loot_template VALUES (%d, 134821, -50, '', 0, 1, 1)" % e,
           "41320: two harpies carry a necklace, the ones on the southern cliffs do as well") for e in (98306, 113573)],
        (drop % 40 + "ChanceOrQuestChance < -2 AND ChanceOrQuestChance > -40 AND item != 133956 AND entry IN "
         "(SELECT t.lootid FROM creature_template t JOIN creature c ON c.id = t.entry WHERE c.zoneId = 7637)", "quest drops of the zone: at least 40 %"),
        (drop % 100 + "ChanceOrQuestChance < -2 AND entry IN (SELECT lootid FROM creature_template WHERE entry IN (%s))" % (_FEW % 3),
         "a drop of one to three creatures: always"),
        ("UPDATE creature SET spawntimesecs = 60 WHERE zoneId = 7637 AND spawntimesecs > 60 AND id IN (%s) AND (id IN (%s) OR id IN "
         "(SELECT entry FROM creature_template WHERE KillCredit1 IN (%s) OR KillCredit2 IN (%s)) OR id IN (SELECT t.entry FROM "
         "creature_template t JOIN creature_loot_template l ON l.entry = t.lootid WHERE l.ChanceOrQuestChance < -2 AND l.item IN (%s)))" % (
             _FEW % 5, _WANTED % 0, _WANTED % 0, _WANTED % 0, _WANTED % 1),
         "quest targets with one to five places come back after a minute (Lady Rivantas 106526 of 40929 and 40642 among them)"),
        ("UPDATE creature SET spawntimesecs = 180 WHERE zoneId = 7637 AND spawntimesecs > 180 AND id IN (103527, 109180, 109670)",
         "eight to ten places for eight kills"),
        ("DELETE FROM npc_spellclick_spells WHERE npc_entry IN (98312, 103529, 106919, 107474, 108411, 115499, 116085)",
         "a click opens their gossip; with a click spell the client never asks for it"),
        ("UPDATE gameobject SET spawntimesecs = 30 WHERE zoneId = 7637 AND spawntimesecs > 30 AND id IN (%s)" % (_WANTED % 2),
         "things a quest wants used come back at once"),
    )


_GOALS = (
    _no_goal("hidden steps of Legion's own counting; the visible goal is the quest",
             287241, 287478, 287479, 287488, 281573, 284334, 284335, 284336, 284337, 284646, 284267, 285849, 285850, 285460,
             285461, 285462, 286067, 286068, 287163, 287166, 287164, 287167, 287165, 287168, 287490),
    _no_goal("seven Legion achievements; the feeds are quests of their own", 285485, 285501, 285502, 285503, 285504, 285505, 285506),
    _no_goal("a Legion achievement; showing the things is enough", 284911),
    _no_goal("the Alliance's twin 40391 has no goals either; one of them counts a creature that stands nowhere", 281194, 281322),
    _no_goal("3.3.5 holds four goals; the option takes the player out", 281209),
    ("UPDATE quest_objective SET flags = 0 WHERE id = 284577", "42688: the only goal"),
    ("UPDATE quest_template SET SpecialFlags = 0 WHERE Id = 41148", "no event is left to wait for"),
    ("UPDATE quest_template SET SourceItemId = 0 WHERE Id IN (40965, 39987)", "items for Legion's own spells"),
    _goal(286754, "a node is a chest here: what it holds counts", type=1, objectId=_CRYSTAL, amount=3, description=""),
    _text(44672, "a node is a chest here", Objectives="Gather 3 Ancient Mana Crystals from the mana nodes of Suramar."),
    _goal(284531, "three drops, put together by the one who asked", objectId=138392, amount=3),
    _text(42488, "the fragments are enough", Objectives="Search Thalyssra's estate and collect 3 Amplifier Fragments."),
    _loot("three looters, three fragments", 100, 138392, 108190),
    ("UPDATE item_template SET spellid_1 = 0 WHERE entry = 138392", "putting them together is a spell of Legion"),
    # kills on foot instead of a flight, a trap rune, a vehicle
    _goal(281457, "50 kills are for the rune's explosions", amount=20),
    _text(40965, "the trap rune is a spell of Legion", Objectives="Slay 20 Nightborne in the Moon Guard Stronghold.",
          Details="They ransacked my library, $n.$B$BIf they want our knowledge, we will give it to them.$B$BMy runes and guardians hold "
                  "this room, but I cannot leave it. Go out among them and show them the true might of the Moon Guard.$B$BTeach them "
                  "well!"),
    _goal(281877, "50 kills are for the flight; the hippogryph's kills count on foot", objectId=101783, amount=15),
    _text(41111, "the flight is not here", Objectives="Slay 15 Nightborne in the Moon Guard Stronghold.",
          Details="<The hippogryph looks at the spell focus in your hand and screeches towards the stronghold.$B$BIt is too badly hurt "
                  "to carry you. But it is time for the Nightborne to regret letting you live.>"),
    _goal(285587, "50 kills are for the devilsaur; the rider's twelve count on foot", amount=12),
    _goal(282001, "seven kittens", amount=5),
    _text(41197, "five kittens stand around the retreat", Objectives='"Herd" 5 Lost Feathermane Kittens back home.'),
    _goal(284937, "the drops are found in the basin", amount=6, flags=0),
    _text(42834, "six drops", Objectives="Catch 6 drops of Nightwell Essence using an Energy Vessel."),
    _goal(286012, "Legion counts per cent; here the beacon is held up once in each place", amount=1),
    _goal(286013, "as 286012", amount=1, flags=0), _goal(286014, "as 286012", amount=1, flags=0),
    _text(43562, "the feeds are quests of their own", Objectives="Speak with Arcanist Valtrois about the leyline feed."),
    _text(43567, "Legion plays a scenario in the Arcway",
          Objectives="Speak with Chief Telemancer Oculeth. The portal takes the strike team to the Nightflow Conduit and back."),
    # world quests, missions, reputation
    _goal(287796, "world quests are not here", type=0, objectId=99762, amount=12, description="Legion Endbringer slain"),
    ("INSERT INTO quest_objective (questId, id, `index`, type, objectId, amount, flags, description) SELECT questId, 5287796, 1, 0, "
     "101783, 15, 0, 'Nightborne of the garrison slain' FROM quest_objective WHERE id = 287796", "the second half of 45316"),
    _text(45316, "world quests are not here", Objectives="Slay 12 Legion Endbringers in Felsoul Hold and 15 Nightborne in the Moon Guard "
          "Stronghold."),
    _goal(287797, "missions are not here", type=0, objectId=101878, amount=10, description="Felsoul Inquisitor slain"),
    ("INSERT INTO quest_objective (questId, id, `index`, type, objectId, amount, flags, description) SELECT questId, 5287797, 1, 0, "
     "106339, 10, 0, 'Abhorrent Artificer slain' FROM quest_objective WHERE id = 287797", "the second half of 45317"),
    _text(45317, "missions are not here", Objectives="Slay 10 Felsoul Inquisitors and 10 Abhorrent Artificers in Felsoul Hold.",
          Details="We are nearly ready to siege the gates. Your efforts here have been monumental, $n.$B$BBut let us not forget the "
                  "Legion. While we look at the palace, its captains sit in Felsoul Hold and forge new weapons.$B$BNo single person can "
                  "stand against the Legion, but you can keep it busy. Strike there once more, then come back to me."),
    *[x for q, goal, n in ((44561, 286724, 4), (44562, 286725, 8), (44563, 286726, 12)) for x in (
        _goal(goal, "reputation is not counted here: the Nightfallen need mana", type=1, objectId=_CRYSTAL, amount=n, description=""),
        _text(q, "reputation is not counted here", Objectives="Bring %d Ancient Mana Crystals to Valewalker Farodin." % n))],
    ("DELETE FROM conditions WHERE SourceTypeOrReferenceId IN (19, 20) AND ConditionTypeOrReference = 5 AND ConditionValue1 = 1859",
     "reputation is not counted here"),
    # the militia trains in Suramar: Black Rook Hold lies in a zone of level 238
    _goal(287124, "at the player's own level", objectId=101783, amount=20, description="Nightborne of the garrison slain"),
    _text(44827, "at the player's own level", Objectives="Defeat 20 of the Nightborne who hold the Moon Guard Stronghold.",
          Details="I can barely get these civilians to stand in a straight line.$B$BThey are untrained, undisciplined, and underarmed."
                  "$B$BStill, they need to be ready for the real battle.$B$BKhadgar suggested some field training at the Moon Guard "
                  "Stronghold. The garrison Elisande left there knows how to fight.$B$BGo ahead, hero, and thin out their lines. My "
                  "trainees will follow you."),
    _goal(287151, "at the player's own level", type=2, objectId=266121, amount=3, flags=0, description="Weapon Caches marked"),
    _text(44829, "at the player's own level", Objectives="Mark 3 Weapon Caches in the Moon Guard Stronghold.",
          Details="So many of the rebels want to help in the coming battle. Our people have the will, they lack only the means.$B$BThey "
                  "need weapons.$B$BFrom what Khadgar has told me, the garrison in the Moon Guard Stronghold has plenty of munitions "
                  "we could use.$B$BTravel there and mark some of their weapon caches. Once marked, I can teleport them back."),
    _text(44830, "at the player's own level", Objectives="Recover 5 Books of Tactics from the Moon Guard Stronghold.",
          Details="I heard you were traveling to the Moon Guard Stronghold.$B$BThe Moon Guard kept the writings of the legendary Lord "
                  "Ravencrest, a brilliant tactician. That knowledge may be exactly what we need to give us an edge against the "
                  "Duskwatch.$B$BWhile you are there, keep your eyes peeled for any books that might have survived the ages that "
                  "outline Ravencrest's stratagems."),
    _goal(283102, "five revelers stand at the party", amount=5),
    _text(41834, "five revelers stand at the party", Objectives="Speak with 5 Masqued Revelers while in costume, then speak with Ly'leth "
          "Lunastre."),
    ("UPDATE quest_template SET EndText = '' WHERE Id = 40919", "it names 100 scraps, the goal is 50"),
) + _drops()

# the books of tactics (44830): six kinds, ten places in the library, floors read from the server's own map
_BOOKS_AT = ((2651.5, 4734.5, 259.4), (2708.5, 4770.0, 271.5), (2673.0, 4654.5, 259.3), (2617.0, 4732.5, 261.4), (2648.0, 4793.5, 271.5),
             (2753.5, 4706.5, 271.9), (2783.0, 4675.0, 271.6), (2692.5, 4745.5, 271.8), (2763.0, 4803.0, 271.8), (2675.5, 4701.5, 259.4))
_PLACED = tuple(("INSERT INTO gameobject VALUES (%d, %d, 1220, 7637, 8222, 1, 1, 0, %r, %r, %r, 0, 0, 0, 0, 1, 60, 255, 1, '')" % (
    47500 + n, (266117, 266118, 266119, 266120, 266122, 266123)[n % 6], x, y, z), "44830: a book of tactics")
    for n, (x, y, z) in enumerate(_BOOKS_AT)) + (
    ("DELETE FROM conditions WHERE SourceTypeOrReferenceId = 22 AND SourceEntry = 103511", "the kittens have a script of their own"),)

# ---- the disguise of the city ------------------------------------------------------------------------------------------------
# Masquerade 202477 makes the Duskwatch and the Legion neutral. It is on in the city once 42079 is done, and off outside. Guards that
# see through it have the script for that already (Dispel Illusions 203750 one second after somebody comes within 10 yards); they get
# a pause, or every step near them would start it again. Look and fights: cpp/BrokenIsles/suramar_disguise_dc.cpp.
_CITY = (7963, 7970, 8021, 8148, 8149, 8150, 8345, 8351, 8352, 8353, 8355, 8378, 8379, 8380, 8381, 8382, 8383, 8384, 8385, 8386, 8395,
         8397, 8398, 8431, 8434, 8436, 8441, 8461, 8471, 8472, 8487)
_DISGUISE = tuple(("INSERT INTO spell_area VALUES (202477, %d, 42079, 0, 0, 0, 2, 1, 66, 0)" % a, "the disguise in the city") for a in _CITY) + (
    ("UPDATE smart_scripts SET event_param3 = 5000, event_param4 = 5000 WHERE source_type = 0 AND event_type = 10 AND event_param3 = 0 AND "
     "action_type IN (1, 11, 12, 28, 80) AND entryorguid IN (SELECT id FROM creature WHERE zoneId = 7637)",
     "a pause between two looks at whoever stands near"),)

# ---- texts -----------------------------------------------------------------------------------------------------------------
_TEXTS = (
    _text(39986, "Khadgar stands in Meredil", Objectives="Examine the Arcane Anomaly beside Khadgar in Meredil."),
    _text(40324, "mana is not a currency here", Objectives="Feed Theryn with ancient mana."),
    _text(41760, "a beaten withered is a soothed one", Objectives="Soothe 5 of the withered around Meredil. The spellstone works once "
          "they are beaten."),
    _text(40971, "the crystal is a spell of Legion", Objectives="Overcome 3 Imperial Conjurers. The Inert Crystal overcharges a "
          "conjurer who is beaten."),
    _text(44723, "the sigil is a spell of Legion", Objectives="Find 5 deserters among the Duskwatch Subjugators in Astravar Harbor: "
          "show them your sigil, or fight."),
    _option(18748, 0, None, "Thalyssra's hunger is Legion's currency"),
    _option(18748, 2, None, "the training of the withered is a scenario of Legion"),
    _option(18748, 3, None, "a buff for Legion's currency"),
    _option(18748, 10, None, "the divining stone has no use here"),
    _option(19301, 3, None, "a buff for Legion's currency"),
    _option(20651, 8, None, "a buff for Legion's currency"),
    _option(19960, 1, None, "a buff for Legion's currency"),
    _option(20417, 0, None, "a buff for Legion's currency"),
    _option(20644, 1, None, "the training of the withered is a scenario of Legion"),
    _option(20644, 2, None, "a buff for Legion's currency"),
    _option(19687, 0, "<Feed Theryn with ancient mana.>", "Legion's currency"),
    ("DELETE FROM smart_scripts WHERE entryorguid = 10461800 AND source_type = 9 AND action_type = 57", "Legion's currency"),
    ("UPDATE smart_scripts SET target_type = 1, target_param1 = 0, target_param2 = 0 WHERE target_type = 15 AND target_param1 = 251330 AND entryorguid IN (116733, 116734, 11790336)",
     "an effect object that stands nowhere"),
    _rows(10149900, 9, (1, 2, 3, 4), "Oculeth's trap roots the player until the token is used; whoever leaves stays rooted"),
    _rows(10149901, 9, (5, 6, 8), "Oculeth's trap"),
    ("UPDATE smart_scripts SET action_param3 = 120000 WHERE entryorguid = 114357 AND source_type = 0 AND id = 4", "20 seconds are short"),
    ("UPDATE smart_scripts SET action_param2 = 4, action_param3 = 120000 WHERE entryorguid = 10731800 AND source_type = 9 AND id = 5",
     "a guard nobody fights must go again"),
    _rows(114909, 0, (3,), "Khadgar's option takes the player to the harbour itself"),
    ("UPDATE smart_scripts SET link = 0 WHERE entryorguid = 114909 AND source_type = 0 AND id = 2", "as above"),
    *[("UPDATE quest_template SET %s = replace(%s, '$p', '$n') WHERE Id IN (43567, 44562, 44563, 44858)" % (c, c), "a later code for the name")
      for c in ("Details", "Objectives", "OfferRewardText", "RequestItemsText")],
)

# ---- objects ---------------------------------------------------------------------------------------------------------------
_DEVICE = "a Legion object the sources have no template for"
_BOOKS = {266117: "The Rook's Gambit", 266118: "The Raven's Prey", 266119: "Jungle Warfare: The Troll Problem",
          266120: "Zandalari - The True Enemy", 266122: "Voodoo, Geomancy, and the Magic of Peasants",
          266123: "Spellbreaking, the Art of Shieldbashing"}
_CHEST = ("INSERT INTO gameobject_loot_template (entry, item, ChanceOrQuestChance, lootmode, groupid, mincountOrRef, maxcount) VALUES "
          "(%d, %d, -100, 1, 0, 1, 1)")
_OBJECTS = (
    _object(248994, 5, 0, "a kind of Legion: a moonwell"),
    _object(266009, 10, 34597, _DEVICE, d3=1),
    _object(266207, 10, 28519, _DEVICE, d3=1),
    _object(266407, 10, 34066, _DEVICE, d3=1), _object(266703, 10, 34066, _DEVICE, d3=1), _object(266704, 10, 34066, _DEVICE, d3=1),
    _object(266405, 10, 28519, _DEVICE, d3=1), _object(266406, 10, 34726, _DEVICE, d3=1),
    *[_object(e, 3, 34726, "a book of 44830: no source has it as an object", name=n, d0=43, d1=e, d3=1) for e, n in _BOOKS.items()],
    ("DELETE FROM gameobject WHERE id IN (%s) AND zoneId <> 7637" % ", ".join(map(str, [*_BOOKS, 266121])), "the books of 44830 lie in Suramar"),
    *[(_CHEST % (e, 142258), "a book of 44830") for e in _BOOKS],
    ("DELETE FROM gameobject_template WHERE entry = 266121", "the caches of 44829"),
    ("CREATE TABLE sur_object AS SELECT * FROM gameobject_template WHERE entry = 266191", "the crates of Black Rook as the pattern"),
    ("UPDATE sur_object SET entry = 266121, type = 10, name = 'Weapon Cache', IconName = 'Interact', data3 = 1", "the caches of 44829"),
    ("INSERT INTO gameobject_template SELECT * FROM sur_object", "the caches of 44829"),
    ("DROP TABLE sur_object", "done"),
    ("UPDATE gameobject_template SET type = 3, name = 'Charged Arcshaper Staff', data0 = 43, data1 = 266433, data3 = 1, data10 = 0 "
     "WHERE entry = 266433", "44834: the staff on its stand holds the quest item"),
    (_CHEST % (266433, 142245), "44834"),
    ("DELETE FROM gameobject WHERE id IN (261533, 261535)", "lights whose model is in no client we have"),
    ("DELETE FROM gameobject WHERE id = 281316", "a later patch's portal to the Nighthold on the spot of the harbor's"),
    ("DELETE FROM creature WHERE areaId = 9502", "the embassy of a later patch in front of the Nighthold; nobody can get there"),
    ("DELETE FROM gameobject WHERE areaId = 9502", "the embassy of a later patch in front of the Nighthold; nobody can get there"),
    ("UPDATE gameobject SET spawntimesecs = 60 WHERE zoneId = 7637 AND spawntimesecs > 60 AND id IN (SELECT t.entry FROM "
     "gameobject_template t JOIN gameobject_loot_template l ON l.entry = t.data1 WHERE t.type = 3 AND l.ChanceOrQuestChance < 0)",
     "a chest with a quest item is soon there for the next player"),
    ("UPDATE gameobject_template SET data2 = 0, data3 = 1 WHERE type = 3 AND data2 = 1 AND data3 = 0 AND entry IN (SELECT id FROM "
     "gameobject WHERE zoneId = 7637) AND entry NOT IN (SELECT id FROM gameobject WHERE zoneId IN (7334, 7503, 7541, 7558))",
     "Legion's 'every player once' fills up again after a second here"),
)

# ---- clicks and dialogue ---------------------------------------------------------------------------------------------------
_DEAD = {19360: (0,), 19554: (0,), 19573: (0,), 19727: (0,), 19891: (0,), 19929: (0, 1), 20327: (0,), 20376: (1,), 20393: (0,), 20399: (0,),
         20406: (0,), 20422: (0,), 20424: (0,), 20456: (0,), 20495: (0,), 20591: (2, 6), 20643: (0,), 20695: (3,), 20728: (0,), 107302: (1, 2),
         116087: (0,)}
_CLICKS = (
    *[_option(m, o, None, "nothing behind it: buffs, scenarios and steps of Legion for its currency") for m, os in sorted(_DEAD.items()) for o in os],
    ("UPDATE gossip_menu_option SET option_id = 3, npc_option_npcflag = 128 WHERE menu_id = 20372 AND id = 0", "Keelay's shop"),
    ("UPDATE gossip_menu_option SET option_text = '<Show Arluin your sigil.>' WHERE menu_id = 107253 AND id = 0", "spelling"),
    ("UPDATE gossip_menu_option SET option_text = '<Promise Arluin 800 ancient mana.>', box_text = '' WHERE menu_id = 107253 AND id = 1",
     "half Russian, with codes of Legion's currency"),
    ("UPDATE gossip_menu_option SET option_text = '<Promise Arluin 1200 ancient mana.>', box_text = '' WHERE menu_id = 107253 AND id = 2",
     "half Russian, with codes of Legion's currency"),
    ("UPDATE smart_scripts SET event_type = 73, event_param1 = 0, event_param2 = 0 WHERE source_type = 0 AND event_type = 8 AND EXISTS (SELECT 1 "
     "FROM npc_spellclick_spells p WHERE p.npc_entry = smart_scripts.entryorguid AND p.spell_id = smart_scripts.event_param1) AND entryorguid IN "
     "(SELECT id FROM creature WHERE zoneId = 7637)", "the click itself counts; not every click spell reaches its target in 3.3.5"),
    ("UPDATE npc_spellclick_spells SET spell_id = 233758 WHERE npc_entry = 111062", "each click left a Su'esh for ever; the script gives the credit"),
    ("DELETE FROM npc_spellclick_spells WHERE npc_entry = 109114 AND spell_id = 216980", "each click left a palanquin for ever"),
    ("DELETE FROM npc_spellclick_spells WHERE npc_entry IN (104242, 107303, 107373, 107473, 110565)",
     "each click calls a creature that never goes away, and no quest wants it"),
    ("UPDATE smart_scripts SET action_type = 12, action_param1 = 108008, action_param2 = 3, action_param3 = 600000, action_param4 = 0, "
     "action_param5 = 0, action_param6 = 3 WHERE entryorguid = 107126 AND source_type = 0 AND id = 1 AND action_param1 = 214406",
     "42228: the elf who leads the way stays ten minutes, not for ever"),
    ("UPDATE creature SET spawntimesecs = 3600 WHERE zoneId = 7637 AND spawntimesecs < 3600 AND id IN (SELECT entry FROM creature_template "
     "WHERE rank IN (2, 4)) AND id NOT IN (%s) AND id NOT IN (106526)" % (_WANTED % 0), "a rare once an hour"),
    ("UPDATE gameobject SET spawntimesecs = 7200 WHERE zoneId = 7637 AND spawntimesecs < 7200 AND id IN (SELECT entry FROM gameobject_template "
     "WHERE type = 3 AND data0 = 57)", "a treasure every two hours, like the others"),
    ("DELETE FROM gameobject WHERE zoneId = 7637 AND id IN (243048, 243049, 243050, 243052, 244853, 252437, 260248, 260249)",
     "chests with nothing in them: tailoring, a toy, a quest of a class hall"),
    ("UPDATE creature SET spawntimesecs = 300 WHERE zoneId = 7637 AND spawntimesecs > 300 AND id NOT IN (SELECT entry FROM creature_template "
     "WHERE rank IN (2, 4))", "an hour is for rares"),
)
# what the server would refuse at its start (load_check.py)
_LOAD = (
    ("UPDATE smart_scripts SET event_type = 73, event_param1 = 0, event_param2 = 0 WHERE source_type = 0 AND event_type = 8 AND "
     "entryorguid IN (100169, 114070, 114071)", "39987: the click counts; Khadgar's wand casts a spell of Legion's own"),
    _text(39987, "the echoes are clicked", Objectives="Follow the ripples in the arcane: touch three Arcane Echoes and track down First "
          "Arcanist Thalyssra."),
    ("DELETE FROM smart_scripts WHERE source_type = 9 AND action_type = 1 AND ((entryorguid = 9714002 AND id = 13) OR (entryorguid = 11205503 "
     "AND id = 0) OR (entryorguid = 11356743 AND id = 0) OR (entryorguid = 11552400 AND id = 7) OR (entryorguid = 11790336 AND id IN (2, 3)))",
     "words that no source has"),
    ("UPDATE smart_scripts SET action_type = 28 WHERE entryorguid = 9714002 AND source_type = 9 AND id = 14 AND action_type = 92",
     "takes the aura away, as its comment says"),
    ("UPDATE smart_scripts SET action_param3 = 1 WHERE entryorguid = 116736 AND source_type = 0 AND action_type = 80", "yes or no, nothing else"),
    ("DELETE FROM smart_scripts WHERE entryorguid = 102350 AND source_type = 0 AND id = 4", "asks for an item nobody has"),
    ("DELETE FROM conditions WHERE SourceTypeOrReferenceId = 22 AND SourceEntry = 102350 AND ConditionValue1 = 133755", "asks for an item nobody has"),
    ("DELETE FROM conditions WHERE SourceTypeOrReferenceId = 15 AND ((SourceGroup = 18748 AND SourceEntry = 10) OR (SourceGroup = 107302 AND "
     "SourceEntry IN (1, 2)))", "of options that are gone"),
    ("UPDATE gossip_menu_option SET action_menu_id = 0 WHERE id = 0 AND menu_id IN (18476, 94243)", "leads to a menu no source has"),
    ("INSERT INTO gossip_menu (entry, text_id) VALUES (107253, 68), (107254, 68)", "43969: Arluin's two menus had options and no text"),
    ("DELETE FROM item_loot_template WHERE entry BETWEEN 147212 AND 147221", "the Broken Shore's boxes of armour: nobody here has them"),
    ("UPDATE gameobject SET state = 1 WHERE zoneId = 7637 AND state > 2", "a gondola that stands still; the state is Legion's"),
    ("UPDATE quest_template SET SourceItemId = 0 WHERE Id IN (40971, 41148, 44723)", "no source has the item; the goals do not need it"),
    *[("UPDATE creature SET position_x = %s, position_y = %s, position_z = 1.75 WHERE zoneId = 7637 AND id = %d AND abs(position_x - 992.349) < 1 "
       "AND abs(position_y - 3410.87) < 1" % (_x, _y, _e), "stood beside the quay over the water, both on one point")
      for _e, _x, _y in ((111557, 990.9, 3410.87), (111558, 992.35, 3413.9))],
)

SOURCE_SLIPS = (_chain() + _CHAIN + _PEOPLE + tuple(x for why, *qs in _OUT for x in _gone(why, *qs)) + tuple(_items())
                + tuple(_mana()) + _GOALS + _TEXTS + _OBJECTS + _PLACED + _DISGUISE + _CLICKS + _LOAD)
