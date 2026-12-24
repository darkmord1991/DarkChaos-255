"""Val'sharah: rows of the sources that are wrong (build_legion548.py)."""
NO_CLICK = {
    91223: "Koda Steelclaw: the click only widens her talking range in Legion; here it would take the place of her quests",
    108887: "Keeper Remulos: as Koda Steelclaw",
    91465: "Malfurion of 40122: the script seats the player",
    92748: "Ysera of 38595: the script seats the player",
    110572: "the lost wisp of 39354 is talked to; the flight on it needs Legion's vehicle spells",
    111359: "the tethered Nightwing of 43702 is talked to; its script brings the one to ride"}


def _reward(quest, text, why):
    return ("UPDATE quest_template SET OfferRewardText = '%s' WHERE Id = %d" % (text.replace("'", "''"), quest), why)


_ENGLISH = "%d: LegionCore-Reforged has the English line in its table of translations"
# rows of the sources that name the wrong thing: (statement, why)
SOURCE_SLIPS = (
    # ---- quests that count less here, and texts ----------------------------------------------------------------------------
    ("UPDATE quest_objective SET amount = 20 WHERE id IN (278261, 285636)", "50 kills in a row are Legion's pace (area blasts, a "
     "bat that kills by the dozen): 20 corrupted plants for 38582, 20 creatures for 43702"),
    ("UPDATE quest_template SET Objectives = 'Kill 20 Corrupted Creatures in Moonrest.' WHERE Id = 38582", "the same in the text"),
    ("UPDATE quest_template SET Objectives = 'Slay 20 Nightmare Creatures in Shala''nir. The Subdued Nightwing can carry you.' "
     "WHERE Id = 43702", "the same in the text; kills on foot count too"),
    ("UPDATE quest_template SET Objectives = 'Take the bear cub with you.' WHERE Id = 38889", "the quest log line is empty"),
    ("UPDATE quest_template SET SourceItemId = 0, RequiredSourceItemId1 = 0, RequiredSourceItemCount1 = 0 WHERE Id = 42786",
     "the remains 138441 have no item row in the 7.3.5 client; Leirana gives the quest as the other cores have it"),
    _reward(42751, "I am free again, and that is your doing, $n. May your path be blessed.", "the source text is torn"),
    _reward(38323, "Thaon will be dearly missed. We may not have always seen eye to eye, but he was a great druid and a true "
                   "protector of the vale.$B$BXavius will pay for his death...", _ENGLISH % 38323),
    _reward(38656, "I am impressed that you were able to defeat such a powerful demon. We are fortunate that you have lent us "
                   "your aid.", _ENGLISH % 38656),
    _reward(38675, "No one is safe from this corruption.", _ENGLISH % 38675),
    _reward(41054, "Pray my husband makes it through this alive, $R.", _ENGLISH % 41054),
    _reward(41890, "He is still alive, but the rest remains to be seen. For your sake, let us pray that he is unharmed.",
            _ENGLISH % 41890),
    _reward(41749, "My sight fades, but I am glad that he rests.", _ENGLISH % 41749),
    _reward(41763, "This cannot be!", _ENGLISH % 41763),
    _reward(42747, "I wish it did not have to come to this, truly.", _ENGLISH % 42747),
    _reward(42748, "The owlbeasts are... melting the dryads down and using their bones to create minions?! How... how could this "
                   "even be?", _ENGLISH % 42748),
    _reward(42865, "I don't know if grell have mothers, but I hope that one never kissed his mother with his mouth.",
            _ENGLISH % 42865),
    _reward(42883, "Thank you, $n. You are welcome in our village anytime.", _ENGLISH % 42883),
    _reward(42884, "The grell trapped our young within the huts. They are no longer at risk, thanks to your generous efforts.",
            _ENGLISH % 42884),
    # ---- quest relations of another zone or time ---------------------------------------------------------------------------
    ("DELETE FROM creature_questender WHERE (id = 92850 AND quest IN (38692, 38695)) OR (id = 93027 AND quest = 38720) OR "
     "(id = 94194 AND quest = 38694) OR (id = 92619 AND quest = 38649)",
     "old numbers: 38692, 38694, 38720 are quests of Suramar's insurrection (Reforged: Silgryn 115018, Victoire 114948); 38649 "
     "and 38695 do not exist"),
    ("DELETE FROM creature_queststarter WHERE quest IN (38649, 38695)", "quests no source has"),
    ("DELETE FROM creature_questender WHERE id = 98002 AND quest = 44057", "a class hall quest: Skylord Omnuron stands here only "
     "as a visitor"),
    ("DELETE FROM creature_queststarter WHERE id = 98002 AND quest = 44058", "as 44057"),
    ("DELETE FROM quest_template WHERE Id = 45812", "Assault on Val'sharah, the Legion invasion of 7.2: no giver, no invasion here"),
    ("DELETE FROM creature_questender WHERE id = 118183", "Jarod Shadowsong of that invasion; 38717 ends with 92850"),
    # ---- spells that do not work here --------------------------------------------------------------------------------------
    ("UPDATE smart_scripts SET action_param1 = 79864 WHERE action_type = 11 AND action_param1 = 80576", "Shadowstep: 80576 is a jump "
     "behind the target by an effect 3.3.5 does not have (252); 79864 is the same jump with the old effect, 40 yards too"),
    ("UPDATE smart_scripts SET action_param1 = 223291, event_param3 = 26000, event_param4 = 30000 WHERE entryorguid = 92802 AND source_type = 0 AND action_type = 11 AND "
     "action_param1 = 219367", "Gravax: 219367 is what the burning ground puts on whoever stands in it, without an end; 223291 is a "
     "Rain of Fire on the ground for 25 s, one can walk out of it; one at a time"),
    # ---- riding and flying (Reforged's vehicle numbers) --------------------------------------------------------------------
    ("UPDATE creature_template SET VehicleId = 4120 WHERE entry = 91465", "Malfurion as a stag carries the player (40122)"),
    ("UPDATE creature_template SET VehicleId = 4194, InhabitType = 4 WHERE entry = 92748", "Ysera carries the player (38595)"),
    ("UPDATE creature_template SET VehicleId = 4872, InhabitType = 4, spell1 = 218594 WHERE entry = 109827",
     "the Subdued Nightwing of 43702 is flown by the player; Terrorfiend Discharge is its attack"),
    ("UPDATE creature_template SET VehicleId = 0 WHERE entry = 110572", "the wisp of 39354 follows, nobody rides it"),
    ("UPDATE waypoints SET position_z = 283.5 WHERE entry = 103022 AND pointid = 3", "the point lies 18 yards below the ground"),
    # ---- a chest that is a clue --------------------------------------------------------------------------------------------
    ("UPDATE gameobject_template SET type = 10, data1 = 0, data2 = 0, data3 = 3000, data14 = 0, data28 = 0, data30 = 0, data31 = 0 "
     "WHERE entry = 241639", "Warden's Glaive: its item counts for nothing, the glaive itself is the clue of 38714"),
    ("DELETE FROM gameobject_loot_template WHERE entry = 241639", "as above"),
    # ---- scripts -----------------------------------------------------------------------------------------------------------
    ("UPDATE conditions SET ConditionValue1 = 42748 WHERE SourceTypeOrReferenceId = 18 AND SourceGroup = 108600",
     "Sister of the Moon: the click names world quest 43324; the story quest frees her the same way"),
    ("UPDATE smart_scripts SET action_param2 = 20 WHERE source_type = 0 AND action_type = 41 AND entryorguid IN (91043, 93602, "
     "93640, 93644, 108600, 92734)", "freed for one player, back after 20 s for the next"),
    ("UPDATE smart_scripts SET action_param2 = 20 WHERE source_type = 9 AND action_type = 41 AND entryorguid = 9348900", "as above"),
    ("UPDATE smart_scripts SET entryorguid = 9539500 WHERE source_type = 9 AND entryorguid = 95395",
     "Thaon Moonclaw's list has the number of a creature"),
    ("UPDATE smart_scripts SET action_param1 = 9539500 WHERE source_type = 0 AND entryorguid = 95395 AND action_type = 80", "as above"),
    ("UPDATE smart_scripts SET entryorguid = 9504101 WHERE source_type = 9 AND entryorguid = 9599141",
     "Maiev 95041's list has the number of another creature"),
    ("UPDATE smart_scripts SET action_param1 = 9504101 WHERE source_type = 0 AND entryorguid = 95041 AND action_param1 = 9599141",
     "as above"),
    ("UPDATE smart_scripts SET entryorguid = 9504201 WHERE source_type = 9 AND entryorguid = 9599242",
     "95042's list has the number of another creature"),
    ("UPDATE smart_scripts SET action_param1 = 9504201 WHERE source_type = 0 AND entryorguid = 95042 AND action_param1 = 9599242",
     "as above"),
    ("UPDATE smart_scripts SET action_param2 = 30 WHERE source_type = 0 AND action_type = 41 AND entryorguid IN (95041, 95042)",
     "Maiev and Jarod of the prison leave after the fight; back after 30 s, not after an hour"),
    ("DELETE FROM smart_scripts WHERE (source_type = 0 AND entryorguid = 108492) OR (source_type = 9 AND entryorguid IN (10849200, "
     "10957692))", "Lyana Stardust: the fight of world quest 42658, which nobody can start"),
    ("DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid = 107457", "Danise Stargazer's flight of a world quest"),
    ("UPDATE gossip_menu SET text_id = 68 WHERE entry IN (19717, 20356)",
     "Danise Stargazer and Amurra Thistledew greeted players with 'Welcome to Stonemaul Hold'"),
    ("INSERT INTO gossip_menu (entry, text_id) VALUES (105760, 68)", "a gossip menu of the zone without any text: a plain greeting"),
    ("DELETE FROM gossip_menu_option WHERE (menu_id IN (18355, 18406, 18407, 18509, 18587, 20003, 19950, 20177) AND id = 0) OR "
     "(menu_id IN (18759, 18834) AND id = 1)", "options that lead nowhere: Legion's scenes, artifact research, trait refund, class "
     "hall jobs, a trainer without a list"),
    ("INSERT INTO gossip_menu (entry, text_id) SELECT 93974, text_id FROM gossip_menu WHERE entry = 18531", "Leyweaver Erenyi sells "
     "goods; she shares menu 18531 with two leyweavers who do not, so she gets one of her own"),
    ("INSERT INTO gossip_menu_option (menu_id, id, option_icon, option_text, option_id, npc_option_npcflag) VALUES (93974, 0, 1, "
     "'I would like to buy from you.', 3, 128)", "as above"),
    ("UPDATE creature_template SET gossip_menu_id = 93974 WHERE entry = 93974", "as above"),
    ("UPDATE creature_template SET npcflag = npcflag & ~128 WHERE entry = 111737", "Celadine the Fatekeeper sells nothing but "
     "artifact research"),
    # ---- waiting times and drops -------------------------------------------------------------------------------------------
    ("UPDATE creature SET spawntimesecs = 300 WHERE map = 1220 AND zoneId = 7558 AND spawntimesecs = 3600 AND id NOT IN (SELECT entry "
     "FROM creature_template WHERE rank IN (2, 4))", "an hour is the sources' value for whatever stands there once; only rares keep it"),
    ("UPDATE creature SET spawntimesecs = 60 WHERE map = 1220 AND id IN (91045, 91130, 92335, 92419, 92802, 92963, 92966, 92971, 92989, "
     "93031, 94383, 94974, 94975, 95319, 95320, 95399, 108641)", "the only target of a quest: ten players at once"),
    ("UPDATE creature SET spawntimesecs = 90 WHERE map = 1220 AND id IN (109926, 109927, 109928, 109929, 109930, 109931, 109932, 109959, "
     "109960)", "43702 needs twenty of them"),
    ("UPDATE gameobject_template SET data2 = 0, data3 = 1 WHERE type = 3 AND data2 = 1 AND data3 = 0 AND entry IN (SELECT id FROM "
     "gameobject WHERE map = 1220 AND zoneId = 7558)", "a chest that fills up again every second: in Legion each player opens it once. "
     "Here it is gone when it is empty, and comes back"),
    ("UPDATE gameobject SET spawntimesecs = 60 WHERE map = 1220 AND zoneId = 7558 AND id IN (242449, 243952, 243953, 243954, 244000, "
     "244001, 245198, 245843, 248416, 248931)", "objects with a quest item; the treasure chests keep their two hours"),
    ("UPDATE gameobject SET spawntimesecs = 300 WHERE map = 1220 AND zoneId = 7558 AND spawntimesecs = 7200 AND id IN (SELECT entry FROM "
     "gameobject_template WHERE type = 10)", "racks and kegs that are used up"),
    ("UPDATE creature_loot_template SET ChanceOrQuestChance = -35 WHERE item = 123980", "38862: 5 eggs at 10 to 12 % are 45 kills"),
    ("UPDATE creature_loot_template SET ChanceOrQuestChance = -80 WHERE item = 136391 AND entry IN (93155, 97337)", "38684: 14 enemies "
     "have the 5 petals"),
    ("UPDATE creature_loot_template SET ChanceOrQuestChance = -40 WHERE item = 136391 AND entry = 97338", "as above"),
    ("UPDATE creature_loot_template SET ChanceOrQuestChance = -100 WHERE item = 127411", "39117: the head of the only Rotbeak"),
    # ---- rares -----------------------------------------------------------------------------------------------------------
    ("UPDATE creature SET spawntimesecs = 3600 WHERE map = 1220 AND spawntimesecs < 3600 AND id IN (93654, 93679, 97504, 103785, "
     "104523, 109125, 109281, 109648, 109692, 109990, 110342, 110346, 110361, 110367)",
     "rares come back after an hour, as the other rares of the zone; the source's 5 minutes are the world quests'"),
    ("DELETE FROM smart_scripts WHERE source_type = 9 AND entryorguid IN (9531900, 9394500, 9394501) AND action_type = 1",
     "Xandris 95319 and Rhys Carrington 93945 have no such line in any source"),
    ("UPDATE smart_scripts SET action_param2 = 4, action_param3 = 60000 WHERE source_type = 9 AND entryorguid = 10922500 AND "
     "action_type = 12", "Elandris Bladesong: the grell of his scene would stay for ever"),
    ("DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid IN (92621, 92686, 104145, 106395, 109375)",
     "their paths are in no source: they would stand and log errors"),
    ("DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid IN (98029, 98045) AND (action_type = 53 OR event_type = 40)",
     "as above; the bow, the stealth stay"),
    ("DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid IN (103560, 107372, 112323, 113869)",
     "scripts that every second make all players near cast a dummy spell on the creature, for a scene"),
    ("DELETE FROM smart_scripts WHERE source_type = 9 AND entryorguid IN (9110900, 9146500, 9237965, 9274200, 9329430, 10472800, "
     "10473900, 10473902, 10488500, 10578639, 10864200, 11057201, 11187600)",
     "lists of scripts that fixes_7558.py writes anew; nobody calls them any more"),
    ("DELETE FROM smart_scripts WHERE source_type = 9 AND entryorguid = 9539500 AND action_type = 44",
     "Thaon Moonclaw would go to phase 4, where nobody sees him"),
    # ---- texts: codes that only later clients know -------------------------------------------------------------------------
    ("UPDATE creature_text SET text = replace(replace(replace(replace(text, '$pc', '$c'), '$pr', '$r'), '$ct', '$c'), '$p', '$n') "
     "WHERE text LIKE '%$%' AND (entry IN (94408, 96726) OR entry IN (SELECT id FROM creature WHERE zoneId = 7558))", "$p, $pc, $pr, $ct are $n, $c, $r, $c on 3.3.5"),
    # ---- templates ---------------------------------------------------------------------------------------------------------
    ("UPDATE creature_template SET VehicleId = 0 WHERE entry = 97052", "Elothir: vehicle 5879 is in no table we have; nobody rides him"),
    ("UPDATE creature_template SET unit_flags = unit_flags & ~256 WHERE entry IN (93318, 95221)",
     "Ashmaw Mauler, Mad Henryk (a rare): only the BFA dump makes them immune to players"),
)
