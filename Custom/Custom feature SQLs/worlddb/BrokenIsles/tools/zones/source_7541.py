"""Stormheim: rows of the sources that are wrong or lead into scenes 3.3.5 has no counterpart for (build_legion548.py).
The repairs that need our own numbers stand in fixes_7541.py; here the converted source itself is put right."""
_A, _H = 18875469, 33555378              # Legion's masks of the two sides, as quest_template has them

# objects of the quests that want several of a kind: first aid kits, soulthorn, bones, crates
_GATHER = "241275, 241866, 241870, 241871, 241872, 241873, 241874, 251007"

# creature -> why its spell click goes
NO_CLICK = {91767: "Vethir at the summit: Legion's click is the ride of 38624; here his gossip takes the player to Hrydshal",
            92302: "Vethir below Hrydshal: his gossip takes the player to Huginn; there is no ride"}


def _s(text):
    return "'" + text.replace("'", "''") + "'"


def _text(quest, why, **cols):
    return ("UPDATE quest_template SET %s WHERE Id = %d" % (", ".join("%s = %s" % (k, _s(v)) for k, v in cols.items()), quest), why)


def _goal(goal, text, amount=None):
    return ("UPDATE quest_objective SET description = %s%s WHERE id = %d" % (
        _s(text), "" if amount is None else ", amount = %d" % amount, goal), "goal %d: '%s'" % (goal, text))


def _drop(owners, st, why):
    return ("DELETE FROM smart_scripts WHERE source_type = %d AND entryorguid IN (%s)" % (st, ", ".join(map(str, owners))), why)


def _script(owner, st, rows, why):
    """The whole script of an owner. A row: (event, event params, action, action params, target, target params, xyzo, phase)"""
    out = [_drop((owner,), st, why)]
    for n, (ev, ep, act, ap, tgt, tp, at, phase) in enumerate(rows):
        v = [owner, st, n, 0, ev, phase, 100, 0] + list((tuple(ep) + (0,) * 4)[:4]) + [act] + list((tuple(ap) + (0,) * 6)[:6]) \
            + [tgt] + list((tuple(tp) + (0,) * 3)[:3]) + list(at or (0, 0, 0, 0))
        out.append(("INSERT INTO smart_scripts VALUES (%s, %s)" % (", ".join(map(str, v)), _s(why)), why))
    return tuple(out)


def _say(entry, group, kind, text, why):
    return ("INSERT INTO creature_text (entry, text_group, id, text, text_female, text_range, type, language, probability, emote, "
            "duration, sound, comment) VALUES (%d, %d, 0, %s, '', 0, %d, 0, 100, 0, 0, 0, %s)" % (entry, group, _s(text), kind, _s(why)), why)


SOURCE_SLIPS = (
    # ---- sides -------------------------------------------------------------------------------------------------------
    ("UPDATE quest_template SET RequiredRaces = %d WHERE Id IN (38036, 38052, 38053, 38057, 38058, 38059, 38060, 38558, 38210, "
     "39800)" % _A, "the camp at the Skyfire and Muninn beside it are Alliance only"),
    # ---- the way in: Legion plays it as a scenario on two ships ------------------------------------------------------
    ("UPDATE creature_questender SET id = 95891 WHERE quest = 38035", "Rogers brings the player to Genn at the wreck"),
    ("UPDATE creature_questender SET id = 91473 WHERE quest = 38307", "Nathanos brings the player to Cullen at the cove"),
    ("DELETE FROM creature_queststarter WHERE quest IN (38206, 39698)", "the walk around the flagship: there is no ship"),
    ("UPDATE quest_template SET NextQuestId = 0, NextQuestIdChain = 0 WHERE Id IN (38206, 39698)", "the walk around the flagship is not here"),
    ("UPDATE quest_template SET NextQuestId = 0, NextQuestIdChain = 39800 WHERE Id = 38035", "Genn goes on with the battle at the camp"),
    ("UPDATE quest_template SET NextQuestId = 0, NextQuestIdChain = 39801 WHERE Id = 38307", "Cullen goes on with the battle at the cove"),
    ("UPDATE quest_template SET NextQuestIdChain = 0 WHERE Id = 40005", "40072 waits for the Halls of Valor"),
    ("UPDATE creature_queststarter SET id = 95891 WHERE quest = 39800", "Genn at the camp gives the battle that replaces the scenario"),
    ("UPDATE creature_queststarter SET id = 91473 WHERE quest = 39801", "Cullen gives the battle that replaces the scenario"),
    _drop((96644, 96663, 96683, 96686), 0, "actors of the ship scenes; fixes_7541 writes the crossing of Rogers and Nathanos"),
    _drop((9666300,), 9, "actors of the ship scenes"),
    _text(44701, "machine-translated text", OfferRewardText="<Nathanos looks you over. It is a while before he speaks.>$B$BYes?"),
    _text(38035, "no way through Stormwind: Rogers takes the player straight to Stormheim, where the Skyfire has been shot down",
          Objectives="Use the Royal Summons, then set sail for Stormheim with Sky Admiral Rogers.",
          Details="Well met, $n. I have come on behalf of King Anduin Wrynn.$B$BMy crew is preparing for a special mission, and the king "
                  "would like you to join us. Please review this official summons and, if you are satisfied, tell me when you are ready to "
                  "set sail for Stormheim.$B$B<Rogers hands you a sealed envelope.>",
          OfferRewardText="You are alive, $n! The Forsaken lay in wait for us off this coast. The Skyfire is down, and what is left of her "
                          "crew gathers in this camp."),
    _text(38307, "no way through Durotar: Nathanos takes the player straight to Stormheim; machine-translated text",
          Objectives="Read the Royal Summons, then set sail for Stormheim with Nathanos Blightcaller.",
          RequestItemsText="", OfferRewardText="Hey, you're alive! An Alliance gunship tore into us before we saw the coast. The Dark "
                                               "Lady's fleet is scattered, and whoever got ashore gathers here."),
    _text(39800, "the battle at the camp replaces the scenario on the Skyfire",
          Objectives="Help Genn Greymane throw back the Forsaken boarders at the wreck of the Skyfire, then report to Sky Admiral Rogers.",
          Details="The Forsaken brought down the Skyfire, and now they come to finish the work. Deathweaver Cassandra and their captains "
                  "are on the way to this camp.$B$BI am not so badly hurt that I cannot hold a line, $c, but I want my best fighter in "
                  "front of it.$B$BLet them come. Then report to Rogers.",
          OfferRewardText="You were spared the brunt of the explosion, and now the boarders as well. If only Greymane were so "
                          "lucky...$B$BWe had better get a move on before more Forsaken are on top of us!"),
    _text(39801, "the battle at the cove replaces the scenario on the ship",
          Objectives="Hold the Cove of Nashal against the Alliance landing party.",
          Details="The gunship tore our fleet apart, and the Alliance is not done. Their captains are coming down to the beach to finish "
                  "off whoever is left.$B$BThe Dark Lady wants this cove held. Stand with me, $c!",
          OfferRewardText="They will think twice before they come back. Now, let's find out who else made it ashore."),
    _goal(286405, "Forsaken boarders thrown back"), _goal(286401, "Alliance landing party beaten"),
    # ---- Skyfire Triage Camp -----------------------------------------------------------------------------------------
    ("INSERT INTO creature_questender (id, quest) VALUES (90866, 38058)", "Overspark builds the transponder; Legion ends the quest by itself"),
    ("INSERT INTO creature_questender (id, quest) VALUES (92414, 38059)", "Rhodes gives it and is still there; Legion ends the quest by itself"),
    _text(38058, "the lightning is that of the drakes", Objectives="Charge the Transponder: fight 5 storm drakes in the Weeping Bluffs or "
          "Stormscale Cavern."),
    _goal(277453, "Storm drakes' charge absorbed", 5),
    ("UPDATE quest_template SET OfferRewardText = replace(OfferRewardText, 'solider', 'soldier') WHERE Id = 38057", "spelling"),
    ("UPDATE creature_text SET type = 41 WHERE entry = 92475 AND text_group = 3", "a whisper needs one listener; the fight has several"),
) + _script(92475, 0, (
    (37, (), 22, (1,), 1, (), None, 0),
    (38, (1, 1), 80, (9247500, 2), 1, (), None, 1)), "Signal Boost: the propeller starts one fight at a time") + _script(9247500, 9, (
        (0, (), 22, (2,), 1, (), None, 0),
        (0, (), 1, (3,), 1, (), None, 0),
        (0, (1000, 1000), 12, (114717, 4, 60000), 8, (), (3266.7, 3198.0, 527.2, 3.9), 0),
        (0, (), 12, (114717, 4, 60000), 8, (), (3230.0, 3170.0, 527.0, 5.0), 0),
        (0, (18000, 18000), 12, (114717, 4, 60000), 8, (), (3241.0, 3137.0, 526.7, 2.3), 0),
        (0, (), 12, (114717, 4, 60000), 8, (), (3262.0, 3192.0, 527.2, 3.9), 0),
        (0, (18000, 18000), 12, (90907, 4, 180000), 8, (), (3263.3, 3223.4, 530.3, 4.4), 0),
        (0, (60000, 60000), 22, (1,), 1, (), None, 0)),
    "Signal Boost: two riders, two riders, Vethir; a new start is possible after 100 s") + _script(10758800, 9, (
        (0, (), 81, (0,), 1, (), None, 0),
        (0, (1500, 1500), 1, (0,), 7, (), None, 0),
        (0, (5000, 5000), 1, (1,), 7, (), None, 0),
        (0, (), 2, (16,), 1, (), None, 0),
        (0, (), 19, (256,), 1, (), None, 0),
        (0, (500, 500), 49, (), 7, (), None, 0)),
    "Blood-Thane Lucard: laughs at the stake, then fights who used it") + (
    # ---- Cove of Nashal, Forsaken Foothold ---------------------------------------------------------------------------
    _text(38358, "Legion fills a power bar; here every barrel is pumped",
          Objectives="Pump the Volatile Waste out of 6 Volatile Barrels in the Cove of Nashal."),
    _goal(277817, "Volatile Waste pumped", 6),
    ("UPDATE quest_template SET SourceItemId = 0 WHERE Id = 38358", "the Containment Unit is an aura; item 122702 does not exist"),
    ("UPDATE gameobject_template SET data1 = 38358, data10 = 0 WHERE entry IN (240600, 249829)",
     "a Volatile Barrel is for 38358; Legion's click spell fills the power bar"),
    _drop((240600, 249829), 1, "Volatile Barrel: the script of fixes_7541 counts the pumping"),
    _text(38332, "machine-translated text", OfferRewardText="<Nathanos squints at the wreck of Sylvanas's ship.>$B$BShe is out there "
          "somewhere... She must be close by."),
    _text(38361, "machine-translated text", RequestItemsText="You have nothing to show me? If you lack the spirit to take revenge on our "
          "enemies, then get out of my sight!"),
    _text(38308, "machine-translated texts", RequestItemsText="Did you find anyone up there?",
          OfferRewardText="<You look through the report. Knockwhistle kept a detailed account of the Forsaken positions.>$B$B<It also shows "
                          "that he is not the only spy of SI:7 at work in this area.>"),
    ("INSERT INTO creature_questender (id, quest) VALUES (97250, 38308)", "the rider at the overlook takes the report; Legion ends it by itself"),
    ("INSERT INTO creature_queststarter (id, quest) VALUES (97250, 38317)", "and gives the hunt for the other two; Legion offers it by itself"),
    ("DELETE FROM creature WHERE (id = 97250 OR id = 91885 AND abs(position_x - 4041) < 0.5) AND guid NOT IN (SELECT min(guid) FROM "
     "creature WHERE id IN (97250, 91885) GROUP BY id, CAST(position_x AS INT))", "the same creature twice on one spot"),
    ("UPDATE quest_template SET OfferRewardText = replace(OfferRewardText, 'Agrammar', 'Aggramar'), Details = replace(Details, "
     "'Agrammar', 'Aggramar') WHERE Id IN (38331, 38362)", "spelling"),
    ("DELETE FROM gossip_menu_option WHERE menu_id = 18374", "Captain Tomas: 'Hear what?' starts an event that is not here"),
    # ---- grapple -----------------------------------------------------------------------------------------------------
    ("UPDATE item_template SET spellid_1 = 87937, spelltrigger_1 = 0, spellcooldown_1 = 2000, spellcategorycooldown_1 = 0, description = "
     "'Use on a grapple point up to 80 yards away: the rope pulls you there.' WHERE entry = 138111",
     "Legion's extra button becomes the item's own use, Hook Shot"),
    _text(39775, "Legion shows it on pick-up, without a text",
          Objectives="Take the Stormforged Grapple Launcher.",
          Details="<A grapple launcher of the local vrykul lies here, still loaded.>$B$B<Aim it at a grapple point up to 80 yards away and "
                  "pull the trigger, or click a grapple point beside you. The rope does the rest.>"),
    ("UPDATE quest_template SET SpecialFlags = 0 WHERE Id = 39775", "nothing to do but to take it"),
    _drop((9197500,), 9, "the rope's beam and jump are spells 3.3.5 does not have"),
    # ---- Hrydshal, Thorim's Peak -------------------------------------------------------------------------------------
    ("UPDATE quest_template SET Objectives = replace(Objectives, 'Hrydhsal', 'Hrydshal') WHERE Id IN (38337, 38616)", "spelling"),
    _text(38405, "machine-translated text", RequestItemsText="Did you find everything?"),
    ("UPDATE quest_template SET OfferRewardText = replace(OfferRewardText, '’', '''') WHERE Id = 38612", "plain apostrophe"),
    _text(38624, "Legion's ride on Vethir kills 150 from the air",
          Objectives="Let Vethir carry you to Hrydshal, kill 20 of the God-King's allies there, then leave with him."),
    _goal(278236, "God-King's Minions", 20),
    ("DELETE FROM smart_scripts WHERE entryorguid = 92218 AND source_type = 0 AND event_type = 19 AND event_param1 IN (38624, 43560)",
     "Thrymjaris: Vethir beside her brings the player to Hrydshal; 43560 is a shaman's artifact quest"),
    ("UPDATE gossip_menu_option SET option_text = replace(option_text, 'Throrim', 'Thorim') WHERE menu_id = 19855", "spelling"),
    ("UPDATE smart_scripts SET action_param1 = 0 WHERE entryorguid = 9189200 AND source_type = 9 AND action_type = 1 AND "
     "action_param1 = 1", "Thane Irglov has no text group 1"),
    # ---- the trials --------------------------------------------------------------------------------------------------
    ("UPDATE gameobject_template SET data10 = 0 WHERE entry IN (252074, 252076, 252080)", "Havi's ingredients: Legion throws them from a vehicle"),
    _drop((252074, 252076, 252080), 1, "Havi's ingredients: fixes_7541 counts them"),
    _drop((96257,), 0, "Yotnar's blessing is given by his other self 96258, who gives and ends 39597"),
    _drop((9625700,), 9, "Yotnar's blessing is given by his other self 96258, who gives and ends 39597"),
    ("UPDATE quest_template SET Details = replace(Details, 'upon your artifact', 'upon your weapon') WHERE Id = 39597", "no artifacts here"),
    _drop((96122, 96139, 96176), 0, "the consoles' voices speak when summoned; here they stand all the time"),
    _drop((9612200, 9613900, 9617600), 9, "the consoles' voices speak when summoned; here they stand all the time"),
    # ---- Runewood, Haustvald -----------------------------------------------------------------------------------------
    _text(38808, "machine-translated text", RequestItemsText="How is your hunt, stranger?"),
    ("DELETE FROM creature_template_addon WHERE entry = 97828", "Silvertail Mountain Goat: alive, an enemy that drops the hair of 39793"),
    ("DELETE FROM creature_addon WHERE guid IN (SELECT guid FROM creature WHERE id = 97828)", "Silvertail Mountain Goat: alive"),
    ("UPDATE creature_questender SET id = 93234 WHERE quest = 38818", "Ashildir in Helheim (map 1463) is not here; the one who gives it is"),
    _text(38818, "Faljar can be beaten here; Legion lets him banish the player into Helheim",
          OfferRewardText="Faljar is beaten, and my spirit is my own again.$B$BYou asked for my judgment, outsider. You have it: you are "
                          "worthy.$B$BReturn to Havi in Valdisdall and tell him that the last trial is done."),
    _goal(278476, "Runeseer Faljar defeated"),
    _drop((9309300,), 9, "Faljar's way into Helheim (map 1463)"),
    ("UPDATE quest_template SET Details = replace(Details, 'Being dead works up', 'A trial like that works up') WHERE Id = 40078",
     "the journey through Helheim is not part of the story here"),
    ("UPDATE quest_template SET OfferRewardText = replace(OfferRewardText, 'with her in Helheim', 'with her in Haustvald') WHERE Id = 39405",
     "the journey through Helheim is not part of the story here"),
    ("INSERT INTO creature_questender (id, quest) VALUES (95804, 39405)", "Sylvanas takes it from the Horde only; Genn beside her from the Alliance"),
    # ---- Helmouth Shallows, Tideskorn Harbor -------------------------------------------------------------------------
    _text(40044, "machine-translated text", OfferRewardText="If Helya wants these souls, she will have to come out of Helheim and fetch "
          "them herself."),
    ("UPDATE gameobject SET position_x = 3438.79, position_y = 1560.27, position_z = 7.01 WHERE id = 244719", "Kjell's Requisition lay in a rock"),
    # ---- Gates of Valor ----------------------------------------------------------------------------------------------
    _drop((97979,), 0, "Vethir at the prison: he flies off for everybody when one player takes 40004"),
    ("DELETE FROM conditions WHERE SourceTypeOrReferenceId = 15 AND SourceGroup = 18852", "Vethir on the gate must bring everybody down again"),
    _text(40004, "machine-translated text", RequestItemsText="Are their warlords dead?"),
    # ---- Skold-Ashil, the two landings -------------------------------------------------------------------------------
    _text(39092, "the statue is Legion's scene", Objectives="Seek the blessings at the four shrines in the temple at Skold-Ashil."),
    _text(39155, "the statue is Legion's scene; machine-translated text",
          Objectives="Seek the blessings at the four shrines in the temple at Skold-Ashil.",
          OfferRewardText="The hero returns, and the barrier no longer blocks our way. A worthy reward waits for you.$B$BBut first we must "
                          "enter the crypt!"),
    _text(39385, "set off by hand, from the rowboat",
          Objectives="Plant 3 Gilnean Heavy Explosives on the hull of Greymane's ship, then go back to the rowboat and set them off."),
    ("UPDATE gameobject_template SET type = 10, displayId = 8586, data0 = 0, data1 = 39385, data3 = 0, data5 = 1 WHERE entry = 243455",
     "the three places on the hull: Legion's object has no look and no use"),
    ("UPDATE gameobject SET spawntimesecs = 20, state = 1 WHERE id = 243455", "the next player finds the place free after 20 s"),
    _say(95412, 0, 42, "The explosives tear the hull of Greymane's ship open!", "A Gift for Greymane: the detonation"),
    # ---- chests ------------------------------------------------------------------------------------------------------
    ("UPDATE gameobject_template SET data2 = 0, data3 = 1 WHERE entry IN (%s)" % _GATHER, "a quest wants several: not eight from one place"),
    ("UPDATE gameobject SET spawntimesecs = 60 WHERE id IN (%s)" % _GATHER, "quest objects come back after a minute"),
    ("UPDATE gameobject SET state = 1 WHERE id = 250089", "the lift of the cove: 3.3.5 has no state 24"),
    ("DELETE FROM gameobject WHERE id = 2910 AND map = 1220", "Well Stone: an object of Mulgore, up to 79 yd in the air here"),
    # ---- other -------------------------------------------------------------------------------------------------------
    ("UPDATE smart_scripts SET action_param1 = 3 WHERE entryorguid = 10749800 AND source_type = 9 AND action_type = 1 AND "
     "action_param1 = 2", "Cukkaw has no text group 2; group 3 is the third of his calls"),
    ("UPDATE quest_template SET OfferRewardText = replace(OfferRewardText, 'chieftan', 'chieftain') WHERE Id IN (42444, 42445, 42446)", "spelling"),
    ("UPDATE smart_scripts SET event_param2 = 0 WHERE entryorguid = 104865 AND event_type = 62 AND event_param1 = 19522",
     "Galius Miremoore has one option, number 0"),
    ("UPDATE gameobject_template SET data10 = 0 WHERE entry = 244457", "Spitefeather's Rock: spell 192045 does not exist; its script calls the bird"),
    ("DELETE FROM gossip_menu_option WHERE menu_id IN (20107, 20108)", "Thrymjaris: the talk about 43560, a shaman's artifact quest"),
    ("INSERT INTO gossip_menu (entry, text_id) SELECT 93977, text_id FROM gossip_menu WHERE entry = 18531", "Leyweaver Tellumi has no "
     "goods; the option of menu 18531 belongs to the leyweavers who sell"),
    ("UPDATE creature_template SET gossip_menu_id = 93977 WHERE entry = 93977", "as above"),
    # ---- the Legion Assault has its own release (tools/a_stormheim.py) ------------------------------------------------
    ("DELETE FROM quest_template WHERE Id = 45839", "Assault on Stormheim: the frame of the assault at 255"),
    ("DELETE FROM creature_questender WHERE quest = 45839", "its ender"),
)
