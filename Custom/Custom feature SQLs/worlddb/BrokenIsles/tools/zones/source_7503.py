"""Highmountain: rows of the sources that are wrong (build_legion548.py)."""
# enemies nobody rides, and quest creatures whose click seats the player on them: a talk click takes its place (fixes_7503)
NO_CLICK = {e: why for es, why in (
    ((97013, 99216, 99217, 97928, 102107, 102274, 103851, 110797, 110839), "an enemy; the click seats a rider on it"),
    ((97648,), "the rock hand of 39025 holds its prisoner; the click seats the player in it"),
    ((96286,), "a click spell that only widens the talk distance"),
    ((97095,), "39773: the click sends an event only Legion's script knows"),
    ((107415,), "42425: the rope needs Legion's rappel script"),
    ((107680,), "42596: the ride needs Legion's vehicle"),
    ((107988, 108084), "42630: the launcher is a vehicle with its own buttons in Legion"),
    ((95253, 95718), "the click seats the player in the place of the rider"),
    ((98777,), "Aviash: Legion's flight for 39387 needs its script; a talk option takes its place"),
    ((99406,), "39316: the click does nothing; the barricade is the goal")) for e in es}

# ---- the order of the quests ----
# quest: (needs, leads to, group). A quest's needs and every quest that "leads to" it are alternatives for the core; a negative
# group means that all quests of the group are needed. "leads to" therefore stands only where it is the story's way.
ORDER = {
    # arrival, the Rivermane
    38907: (0, 38911, 0), 38911: (38907, 39491, 0), 39491: (38911, 39496, 0), 39272: (38911, 0, 0), 39490: (38911, 0, 0),
    39496: (39491, 39277, 0), 39277: (39496, 39661, 0), 39316: (39496, 0, 0), 39614: (39496, 0, 0), 39661: (39277, 39488, 0),
    39488: (39661, 39487, -39488), 39489: (39661, 39487, -39488), 39487: (39488, 39498, 0), 39498: (39487, 42104, 0),
    42104: (39498, 39025, 0), 39025: (42104, 39043, -39025), 39026: (42104, 39043, -39025), 39043: (39025, 39027, 0),
    39027: (39043, 38909, 0), 38909: (39027, 38912, 0),
    # the Bloodtotem and the Stonedark
    38912: (38909, 39372, 0), 39372: (38912, 39374, -39372), 39373: (38912, 39374, -39372), 39873: (38912, 0, 0),
    39374: (39372, 39455, 0), 39455: (39374, 39860, 0), 39860: (39455, 39381, 0), 39381: (39860, 39391, 0),
    39391: (39381, 39426, -39391), 39425: (39381, 39426, -39391), 39588: (39381, 39426, -39391), 39426: (39391, 40229, 0),
    40229: (39426, 39456, 0), 39456: (40229, 38915, -39387),
    # the Skyhorn
    38913: (38909, 39318, 0), 39318: (38913, 38910, 0), 38910: (39318, 39321, 0), 39321: (38910, 39322, -39321),
    39429: (38910, 39322, -39321), 39322: (39321, 39387, 0), 39387: (39322, 38915, -39387),
    # Ebonhorn
    38916: (38909, 39575, 0), 39575: (38916, 40219, 0), 40219: (39575, 39578, 0), 39578: (40219, 39577, 0),
    39577: (39578, 39579, 0), 39579: (39577, 39580, 0), 39580: (39579, 38915, -39387),
    # the battle: all three stories
    38915: (39580, 39776, 0), 39776: (38915, 42088, 0), 39777: (38915, 0, 0), 39862: (38915, 0, 0), 42088: (39776, 42512, 0),
    42512: (42088, 40594, 0), 40594: (42512, 39780, 0), 39780: (40594, 39781, 0), 39781: (39780, 0, 0),
    # Huln's War
    40515: (38909, 40167, 0), 40167: (40515, 40520, 0), 40520: (40167, 0, 0), 39983: (40520, 40112, 0),
    # Nesingwary, Razik
    40170: (0, 40216, -40170), 39859: (0, 40216, -40170), 40216: (40170, 40228, 0), 40228: (40216, 0, 0), 39386: (40216, 0, 0),
    39670: (0, 39656, 0), 39656: (39670, 0, 0), 39417: (39656, 0, 0), 40217: (0, 0, 0),
    # Sepulcher of the Sky
    39765: (0, 39769, 0), 39768: (0, 0, 0), 39769: (39765, 40339, 0), 40339: (39769, 40345, 0), 40345: (40339, 39772, 0),
    39772: (40345, 0, 0),
    # side stories
    39764: (0, 0, 0), 39773: (0, 39774, 0), 39774: (39773, 0, 0), 40070: (0, 39305, 0), 39305: (40070, 0, 0),
    40069: (0, 42425, 0), 42425: (40069, 0, 0), 39440: (0, 39439, 0), 39439: (39440, 0, 0), 39437: (0, 0, 0), 39438: (0, 0, 0),
    40045: (0, 40102, -40045), 40047: (0, 40102, -40045), 40049: (0, 40102, -40045), 40102: (40045, 40230, 0),
    40230: (40102, 0, 0), 39323: (0, 39572, 0), 39572: (39323, 42590, 0), 42590: (39572, 0, 0),
}

_ZONE = "zoneId IN (7503, 7731)"           # 7731 Thunder Totem is a zone of its own in Legion
# quest creatures with one or few spawns, objects that hold a quest item: the sources let them wait one or two hours
_ONE = (94051, 94507, 94509, 95153, 95194, 95195, 95196, 95272, 95273, 95276, 95311, 95693, 95707, 95762, 95780, 95881, 95935,
        96800, 96853, 97013, 97056, 97181, 97183, 97184, 97266, 97418, 97454, 97544, 97546, 98809, 99216, 99217, 100445, 102283,
        102284, 102591, 103592, 103090, 94694, 95277, 112419, 97976)
_HELPERS = (94255, 95051, 94286, 97648, 94991, 95148, 100520, 96591, 98804, 107680, 107726, 98046, 99173, 95261, 106115, 106153,
            106191)
_MANY = (94688, 98037, 98038, 95866, 95916, 97064, 96690, 96691, 97957, 102274, 94846, 103067, 94261, 102297, 96146, 98808)
_CHESTS = (243639, 243971, 243972, 243973, 244841, 245357, 245620, 250413, 250903, 250904, 243368, 244419, 244564, 244625, 250916,
           250978, 250979, 251031, 243465, 245340)


def _wait(table, secs, ids, why):
    return ("UPDATE %s SET spawntimesecs = %d WHERE %s AND id IN (%s)" % (table, secs, _ZONE, ",".join(map(str, ids))), why)


def _del_option(menu, option, why):
    return ("DELETE FROM gossip_menu_option WHERE menu_id = %d AND id = %d" % (menu, option), why)


def _text(quest, column, old, new, why):
    q = lambda s: s.replace("'", "''")  # noqa: E731
    return ("UPDATE quest_template SET %s = replace(%s, '%s', '%s') WHERE Id = %d AND instr(%s, '%s') > 0" % (
        column, column, q(old), q(new), quest, column, q(old)), why)


def _set(quest, column, new, why):
    return ("UPDATE quest_template SET %s = '%s' WHERE Id = %d" % (column, new.replace("'", "''"), quest), why)


def _goal(ids, why, **cols):
    return ("UPDATE quest_objective SET %s WHERE id IN (%s)" % (", ".join(
        "%s = %s" % (k, v if isinstance(v, int) else "'%s'" % v.replace("'", "''")) for k, v in cols.items()), ids), why)


_HELD = (39983, 40112, 39988, 39990, 40388, 39781, 41094)      # G.QUEST_HOLD in fixes_7503
_NOT_HERE = (40312, 44057, 44058, 45561, 45840)
_ODD = "machine translation in the source"
_ENGLISH = "LegionCore-Reforged has the English line in its table of translations"
SOURCE_SLIPS = (
    # ---- waiting times ----
    ("UPDATE creature SET spawntimesecs = 300 WHERE %s AND spawntimesecs = 3600 AND id NOT IN (SELECT entry FROM "
     "creature_template WHERE rank IN (2, 4))" % _ZONE, "an hour is the sources' value for anything unique; only rares keep it"),
    _wait("creature", 60, _ONE, "the only target of a quest: ten players at once"),
    _wait("creature", 30, _HELPERS, "a quest creature that its script takes away"),
    _wait("creature", 120, _MANY, "a goal of ten and more"),
    _wait("gameobject", 60, _CHESTS, "holds a quest item or is a goal; the source's two hours would lock the quest"),
    # ---- quests of other systems ----
    ("DELETE FROM quest_template WHERE Id IN (%s)" % ",".join(map(str, _NOT_HERE)),
     "40312 a step of another story, 44057 / 44058 / 45561 / 45840 steps of class halls, a hidden shop and an invasion: no "
     "giver or no way to their goals"),
    ("DELETE FROM creature_queststarter WHERE quest IN (%s)" % ",".join(map(str, _NOT_HERE)), "their givers"),
    ("DELETE FROM creature_questender WHERE quest IN (%s)" % ",".join(map(str, _NOT_HERE)), "their enders"),
    ("DELETE FROM gameobject_questender WHERE id = 243402 AND quest = 39873", "Navarrogg's cage stands nowhere; he ends it himself"),
    # ---- the quest offered at the hand-in: the zone's order, and nothing that is held back ----
    ("UPDATE quest_template SET NextQuestIdChain = CASE Id %s END WHERE Id IN (%s)" % (
        " ".join("WHEN %d THEN %d" % (q, 0 if n in _HELD else n) for q, (_a, n, _g) in sorted(ORDER.items())),
        ",".join(map(str, sorted(ORDER)))), "ORDER"),
    # ---- goals ----
    ("DELETE FROM quest_objective WHERE id = 280011", "38915: a goal with the amount 0; the way to Mayla is the quest"),
    _goal(280508, "39387 counts the same Lasan twice; the core stops at the first of two equal goals", objectId=99225,
          description="Hear the oath of the Skyhorn"),
    _goal(280843, "39456 counts the same Navarrogg twice, as 39387", objectId=99624, description="Hear the oath of the Stonedark"),
    _goal(280638, "40216: Legion hides three trainings behind Addie's own shots; here every kill is a lesson", amount=3,
          description="Small game hunted with Addie"),
    _goal(280774, "40216", amount=3, description="Pinerock Elderhorn hunted with Addie"),
    _goal(280775, "40216", amount=3, description="Pinerock cat hunted with Addie"),
    _goal(284495, "42630: 42 kills are for the launcher's area shots", amount=12, description="Coven attacker slain"),
    _set(42630, "Objectives", "Slay 12 Coven attackers. The bolas launcher beside Bolas Skyfeather calls them down to you.", "42630"),
    _set(40594, "Objectives", "Take to the air with one of Lasan's war eagles.",
         "40594: the bombing is a vehicle fight, left out"),
    _set(42512, "Objectives", "Meet Dargrul at the bridge to the Understone Breach.", "42512: Legion plays a scene there"),
    _set(39614, "Objectives", "Kick 8 Whitewater Carp back into the river.", "39614: the click is the kick"),
    ("UPDATE creature_loot_template SET ChanceOrQuestChance = -60 WHERE item = 128286 AND entry IN (96146, 97449, 99571)",
     "39392: 4 pelts at 22 % are 18 bears"),
    ("UPDATE creature_loot_template SET ChanceOrQuestChance = -40 WHERE item = 128864", "39859: one manuscript at 15 %, ten goats"),
    ("UPDATE creature_loot_template SET ChanceOrQuestChance = -80 WHERE item = 128393 AND entry = 95866", "39488: 10 crystals at half a chance"),
    ("UPDATE item_template SET maxcount = 0, stackable = 50 WHERE entry = 128380",
     "39373 asks for 50 Hag Feathers, the item of 7.3.5 allows a player 30"),
    # ---- scripts ----
    ("UPDATE smart_scripts SET action_param3 = 20000 WHERE entryorguid = 251031 AND source_type = 1 AND action_type = 12 AND "
     "action_param3 = 10000", "39577: the vision talks for 9.5 s and vanished after 10"),
    ("UPDATE smart_scripts SET action_param1 = 5395017 WHERE entryorguid IN (95013, 96124) AND source_type = 0 AND action_type = 33 "
     "AND action_param1 = 95017", "95017 is a trainer of ours; the credit has the number 5395017 here"),
    ("UPDATE smart_scripts SET target_param2 = 60 WHERE entryorguid = 95259 AND source_type = 0 AND target_type = 11 AND "
     "target_param1 = 97675", "39860: the helper that brings Marakhan stands 45 yards from the bound Navarrogg, the script looked 20 far"),
    ("UPDATE smart_scripts SET target_param1 = 60 WHERE entryorguid = 9741800 AND source_type = 9 AND target_type = 18",
     "39860: Marakhan comes 45 yards from the player and shall attack him"),
    ("UPDATE creature SET position_x = 3650.6, position_y = 4907.0, position_z = 685.8, orientation = 1.9 WHERE id = 94255 AND "
     "position_x BETWEEN 3732 AND 3733", "39025: Jale stood 75 yards from the stone hand that holds him; nobody could free him"),
    ("DELETE FROM creature WHERE id IN (94255, 94286, 95051) AND map = 1220 AND abs(position_x) < 5",
     "39025: the seat's place in the hand, written as a place in the world"),
    ("UPDATE smart_scripts SET event_param1 = 0 WHERE entryorguid = 95881 AND source_type = 0 AND id = 3 AND event_type = 2",
     "39487: a hard hit past 40% skipped Gelmogg's change"),
    ("UPDATE smart_scripts SET target_param1 = 95882, target_param2 = 80 WHERE entryorguid = 9946000 AND source_type = 9 AND "
     "action_type = 45 AND target_param1 = 95881", "39487: Gelmogg has his second number when Dargrul wakes him"),
    ("UPDATE smart_scripts SET target_param2 = 80 WHERE entryorguid = 9946000 AND source_type = 9 AND action_type = 69", "as above"),
    ("DELETE FROM smart_scripts WHERE source_type = 9 AND entryorguid IN (94610, 97827)", "39027: the scripts that called them are "
     "written anew"),
    ("DELETE FROM smart_scripts WHERE source_type = 9 AND entryorguid = 10053401 AND id IN (0, 3)", "Gharset: his lines are in no "
     "source"),
    ("DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid IN (103416, 103423, 105099, 106398, 106399, 113238) AND "
     "(action_type = 53 OR event_type = 40)", "people of the Trueshot Lodge: their walks are in no source, so they stand"),
    ("UPDATE gameobject SET state = 1 WHERE id IN (243893, 243894)", "the two lifts of Thunder Totem: 24 is a state of Legion"),
    ("DELETE FROM conditions WHERE SourceTypeOrReferenceId = 22 AND SourceEntry IN (97653, 97854, 99173)",
     "their scripts are written anew, with conditions of their own (fixes_7503)"),
    ("INSERT INTO vehicle_accessory (guid, accessory_entry, seat_id, minion, description, summontype, summontimer) SELECT c.guid, "
     "a.accessory_entry, a.seat_id, a.minion, a.description, a.summontype, a.summontimer FROM creature c JOIN "
     "vehicle_template_accessory a ON a.entry = c.id WHERE c.id IN (95718, 97928) AND c.%s" % _ZONE,
     "the riders of the war eagles and of the Tamed Coralback: the importer writes riders by spawn only"),
    ("DELETE FROM gameobject WHERE id = 279282", "the portal to Orgrimmar came after Legion"),
    # ---- texts ----
    _set(39572, "Objectives", "Bring Moozy to Sella Waterwise at the Hammer's Cradle on top of Thunder Totem.",
         "39572: she stands there"),
    _text(39426, "RequestItemsText", "Drogbar is by nature not aggressive, despite its threatening appearance. But the Bloody Totem "
          "tribe has brought us too much grief, and they will pay for it with their blood.",
          "Drogbar are not violent by nature, whatever we may look like. But the Bloodtotem have brought us too much grief, and "
          "they will pay for it in blood.", _ODD),
    _text(39781, "OfferRewardText", "on behalf of the tribes of River Griva, Heavenly Horn and Dark Stone",
          "on behalf of the Rivermane, the Skyhorn and the Stonedark", _ODD),
    _text(39781, "OfferRewardText", "the hour of your battle with the Blazing Legion comes, the tribes of Krutigorye will be with "
          "you", "the hour of your battle with the Burning Legion comes, the tribes of Highmountain will be with you", _ODD),
    _text(39781, "OfferRewardText", "all that you have done$b$b", "all that you have done.$b$b", _ODD),
    _set(40000, "RequestItemsText", "You won't bag a hawk by standing here and chatting with me.", _ODD),
    _set(40069, "RequestItemsText", "What do I need their guts for? You will find out in time, whether you like it or not.", _ODD),
    _set(39178, "RequestItemsText", "I can't wait to nail the antlers of that ancient spirit to the wall of the lodge!", _ODD),
    _set(39392, "RequestItemsText", "Bring me those bristlefur pelts, and I might believe you know how to hunt.", _ODD),
    _set(40045, "RequestItemsText", "We need the tadpoles on our side if this is going to work.", _ODD),
    _set(40047, "RequestItemsText", "Pufferfish make such a lovely explosion. Murky will put that to good use!", _ODD),
    _set(39656, "RequestItemsText", "The hand cannon is loaded and ready. Fire it near a wolf pack. Once the howlers run off, the "
         "packleaders are easier to take down.", _ODD),
    _set(40230, "RequestItemsText", "Clawdayshus is ruthless and angry. Murky must stop him.", _ODD),
    _set(39316, "RequestItemsText", "They slew many of my brothers and sisters. Some escaped, but others were taken.", _ODD),
    _set(39305, "OfferRewardText", "Thanks to you, the great eagles of Highmountain will live on.$B$BOne of the eggs I thought was too "
         "damaged to salvage appears to be hatching...", _ENGLISH),
    _set(40069, "OfferRewardText", "Those worm guts will be perfect for a special sort of rope.", _ENGLISH),
    _set(40070, "OfferRewardText", "These eggs are in poor condition, $n. Some are cracked and spoiled, while others are cold to the "
         "touch.$B$BYet there is still hope. I believe a few of the eggs you recovered can be saved.", _ENGLISH),
    _set(40071, "OfferRewardText", "Korgrul deserved his fate. Thank you, $n.", _ENGLISH),
    _set(42425, "OfferRewardText", "I can't believe it! I hoped it would work, but I couldn't be sure.$B$BYou recovered heirlooms "
         "passed down by my family for many generations.$B$BI thought them lost forever.", _ENGLISH),
    _text(44055, "Details", "The power of your artifact and skill could prove invaluable against such a creature.",
          "Your power and skill could prove invaluable against such a creature.", "3.3.5 has no artifacts"),
    ("UPDATE creature_text SET text = 'Turn away to avoid the Predator''s Gaze!' WHERE entry = 97454 AND text_group = 0",
     "Rashar: a spell link 3.3.5 cannot show"),
    ("DELETE FROM creature_text WHERE entry IN (96591, 98804) AND text LIKE '%regret%'",
     "40170: the hunter who attacks instead of leaving is left out"),
    # ---- gossip options that do nothing here ----
    _del_option(18904, 0, "Holt Thunderhorn: artifact research"),
    _del_option(18904, 1, "Holt Thunderhorn: the answer is in no source"),
    _del_option(18893, 0, "Trand Prepfoot: the answer is in no source"),
    _del_option(19281, 0, "Altar Keeper Biehn: the answer is in no source"),
    _del_option(19281, 1, "Altar Keeper Biehn: artifact traits"),
    _del_option(19340, 1, "Lessah Moonwater: the answer is in no source"),
    _del_option(19570, 0, "Warbrave Oro: his part in Neltharion's Lair"),
    _del_option(19569, 0, "Oakin Ironbull: his part in Neltharion's Lair"),
    _del_option(19004, 0, "Kindle Candlecrafter: a goal of 40345 that is left out"),
    _del_option(19998, 0, "Sampson: troops of a class hall"),
    _del_option(19998, 1, "Sampson: troops of a class hall"),
    _del_option(18623, 0, "Hemet Nesingwary: the balloon ride needs an event nothing starts"),
    _del_option(19295, 0, "Aviana: the druids' flying course"),
    _del_option(19295, 1, "Aviana: the druids' flying course"),
    ("UPDATE gossip_menu_option SET option_id = 3, npc_option_npcflag = 128, option_icon = 1 WHERE (menu_id = 18531 AND id = 0) OR "
     "(menu_id = 20307 AND id = 1)", "Leyweaver Yaphisteia and Margul sell goods; the option was a plain talk option"),
    # ---- chests: build_legion548.one_time_chests lets an opened chest vanish until its time is over ----
    ("UPDATE gameobject_template SET data3 = 0 WHERE entry IN (243971, 243972, 243973, 245357, 245620, 250413)", "the only object of "
     "a goal gives its item to one player after the other, without a wait"),
    ("UPDATE gameobject_template SET data3 = 1 WHERE entry IN (244841, 249000, 250903, 250904)", "a goal wants several: not all of them "
     "from one place"),
    _wait("gameobject", 60, (247695, 249000), "objects with a quest item"),
    # ---- rares that stand twice in one place. Bristlemaul 97449 keeps his hour: 39392 has 22 other bears with the pelt ----
    ("DELETE FROM creature WHERE id = 97449 AND %s AND position_x BETWEEN 4808 AND 4809" % _ZONE, "Bristlemaul: a second one 3 yards "
     "beside him"),
    ("DELETE FROM creature WHERE id IN (100230, 100231, 100232) AND %s AND position_x > 4718" % _ZONE, "Arnie, Dargok and Ryael: a "
     "second set 10 yards beside the first"),
    ("DELETE FROM creature WHERE id = 104517 AND %s AND position_x < 3600" % _ZONE, "Mawat'aki: a second one 23 yards beside him"),
)
