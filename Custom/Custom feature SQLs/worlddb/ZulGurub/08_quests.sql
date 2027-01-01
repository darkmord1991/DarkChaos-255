-- Zul'Gurub (map 859): the quests of the people at the way in
--
--   29172 The Beasts Within, 29173 Secondary Targets, 29175 Break Their Spirits    Bloodslayer T'ara: the strong single ones off the way
--   29241 Break the Godbreaker                                                     Bloodslayer Zala: Jin'do
--   29242 Putting a Price on Priceless                                             Briney Boltcutter: a thing from the Cache of Madness
--   29154 / 29252 Booty Bay's Interests (Alliance / Horde)                         Overseer Blingbang: a thing from Jin'do
-- They stand together at the way in and need nothing of Stranglethorn. As in the Throne: level of the player, from level 166 on, no quest
-- before or behind, so nothing can hide them; the quest master of the server (700100) has them too. Reward: experience and money, Cataclysm gives
-- no items for them. Texts: cata_world and nelt_world; "on Heroic difficulty" and the roads in Stranglethorn are taken out of the texts.
-- They are "Dungeon" quests here, not "Heroic" ones, and can be done in every mode.
-- Left out: 29153 / 29251 (the same quest, given in Booty Bay), 29155 / 29253 (a chest at Janeiro's Point).
-- Two new quest items: 69647 Mysterious Gurubashi Bijou, 69774 Zul'Gurub Stone.
-- Written by tools/zg_world_make_sql.py: change the tools, not this file.

-- Quest items: new rows in Item.dbc too
DELETE FROM `item_template` WHERE `entry` IN (69647, 69774);
INSERT INTO `item_template` (`entry`, `class`, `name`, `displayid`, `Quality`, `Flags`, `maxcount`, `bonding`, `description`, `Material`) VALUES
(69647, 12, 'Mysterious Gurubashi Bijou', 32553, 1, 2048, 1, 4, 'You sense something vaguely otherworldly about this item.', -1),
(69774, 12, 'Zul''Gurub Stone', 32745, 1, 2048, 0, 4, 'Maybe it''ll keep the Zandalar away...', -1);

DELETE FROM `item_dbc` WHERE `ID` IN (69647, 69774);
INSERT INTO `item_dbc` (`ID`, `ClassID`, `Sound_Override_Subclassid`, `Material`, `DisplayInfoID`) VALUES
(69647, 12, -1, -1, 32553), (69774, 12, -1, -1, 32745);

-- AllowableRaces: all races of one side, the added ones too; 0 = everybody
DELETE FROM `quest_template` WHERE `ID` IN (29154, 29172, 29173, 29175, 29241, 29242, 29252);
INSERT INTO `quest_template` (`ID`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RewardXPDifficulty`, `RewardMoney`, `Flags`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredItemId1`, `RequiredItemCount1`, `VerifiedBuild`) VALUES
(29154, -1, 166, 17213, 81, 5, 5, 94000, 128, 908069965, 'Booty Bay''s Interests', 'Recover an artifact that might keep the Zul''Gurub trolls out of Booty Bay.', 'I''ve been sent here by Baron Revilgaz of Booty Bay to make sure this troll menace is halted.  Or that it is at least halted at the gates of Booty Bay.$B$BI want action and I want results.$B$BI want you to get in there and kill.$B$BI want you to get in there and find me something that will help keep these trolls out of Booty Bay.$B$BYou do that and we''ll make sure you get paid.', 'Return to Overseer Blingbang inside Zul''Gurub.', 0, 0, 0, 0, 0, 0, 69774, 1, 15595),
(29172, -1, 166, 17213, 81, 5, 8, 376000, 8, 0, 'The Beasts Within', 'Kill the Florawing Hive Queen, Tor-Tun the Slumberer, and a Lost Offspring of Ghaz''Ranka inside of Zul''Gurub.', '<Bloodslayer T''ara eyes you for a moment.>$B$BAfter de fall of Hakkar, de city of de Gurubashi fell into disrepair, and de jungle claimed most of Zul''Gurub for its own. Some powerful beasts now be livin'' in da cracks an'' hollows of de ancient city. $B$BWe seen de powers dem Gurubashi priests wield - dey turn de very plantlife against us wit'' venomous concoctions. You tink you be strong? Dispose of dese beasts, before dey become mindless agents of Jin''do.', 'Speak to Bloodslayer T''ara inside Zul''Gurub.', 52418, 52442, 52414, 1, 1, 1, 0, 0, 15595),
(29173, -1, 166, 17213, 81, 5, 8, 376000, 8, 0, 'Secondary Targets', 'Kill Kaulema the Mover, Mor''Lek the Dismantler, and Mortaxx, the Tolling Bell inside of Zul''Gurub.', 'Da Gurubashi trolls gathered dere most powerful allies ta rebuild Zul''Gurub an'' re-take Stranglethorn Vale.$B$BChief among dem be two monstrous trolls: Kaulema da Mover an'' Mor''Lek da Dismantler, an'' a powerful soul-stealer called Mortaxx.$B$BDey don''t be leaders of da Gurubashi, but killing dem powerful minions gonna help us prevent da rise of da Gurubashi.', 'Speak to Bloodslayer T''ara inside Zul''Gurub.', 52405, 52422, 52438, 1, 1, 1, 0, 0, 15595),
(29175, -1, 166, 17213, 81, 5, 8, 376000, 8, 0, 'Break Their Spirits', 'Kill Gub and the Gurubashi Master Chef inside of Zul''Gurub.', 'A city like Zul''Gurub be similar ta one of de many towering trees you see nearby.$B$BDe trunk may be thick, and de canopy vast and leafy, but without nutrients from de roots far below, de tree gonna wither and fall.$B$BJin''do''s army be fed largely by de actions of a couple a'' minor Gurubashi trolls.  Sever dem roots, and de city gonna fall.', 'Speak to Bloodslayer T''ara inside Zul''Gurub.', 52440, 52392, 0, 1, 1, 0, 0, 0, 15595),
(29241, -1, 166, 17213, 81, 5, 8, 376000, 8, 0, 'Break the Godbreaker', 'Kill Jin''do the Godbreaker inside of Zul''Gurub.', '<Bloodslayer Zala points at the temple in the distance.>$B$BWhen Jin''do was last ripped from dis world, he survived as a shade, weak and broken, in da spirit world.$B$BBut Jin''do always had power over da spirits.  One by one, he broke dem to his will, and wit'' each soul devoured, Jin''do got closer ta'' rippin'' a hole through to dis world.$B$BTa be here now...$B$BDa spirits be wit'' us, we must end Jin''do.', 'Speak to Bloodslayer Zala inside Zul''Gurub.', 52148, 0, 0, 1, 0, 0, 0, 0, 15595),
(29242, -1, 166, 17213, 81, 5, 8, 376000, 8, 0, 'Putting a Price on Priceless', 'Investigate the Cache of Madness and find the Mysterious Gurubashi Bijou.', 'Listen, friend.  I don''t know you, and you don''t know me.  But as long as we''re both here, there''s something Revilgaz wanted me to mention.$B$BMaybe you''re taking a stroll through this troll-infested jungle-ocalypse.  Maybe you happen to find a priceless troll artifact or two.  Maybe you bring it back to me and I accidentally leave behind a little present for ya''.$B$BIf you must know, it''s for a project.  And no, you can''t ask what the project is.', 'Speak to Briney Boltcutter inside Zul''Gurub.', 0, 0, 0, 0, 0, 0, 69647, 1, 15595),
(29252, -1, 166, 17213, 81, 5, 5, 94000, 128, 1237320626, 'Booty Bay''s Interests', 'Recover an artifact that might keep the Zul''Gurub trolls out of Booty Bay.', 'I''ve been sent here by Baron Revilgaz of Booty Bay to make sure this troll menace is halted.  Or that it is at least halted at the gates of Booty Bay.$B$BI want action and I want results.$B$BI want you to get in there and kill.$B$BI want you to get in there and find me something that will help keep these trolls out of Booty Bay.$B$BYou do that and we''ll make sure you get paid.', 'Return to Overseer Blingbang inside Zul''Gurub.', 0, 0, 0, 0, 0, 0, 69774, 1, 15595);

DELETE FROM `quest_details` WHERE `ID` IN (29154, 29172, 29173, 29175, 29241, 29242, 29252);
INSERT INTO `quest_details` (`ID`, `Emote1`, `VerifiedBuild`) VALUES
(29154, 1, 0), (29172, 1, 0), (29173, 1, 0), (29175, 1, 0),
(29241, 1, 0), (29242, 1, 0), (29252, 1, 0);

-- Without words the window of an unfinished quest is empty: Cataclysm's where it has some, else ours.
DELETE FROM `quest_request_items` WHERE `ID` IN (29154, 29172, 29173, 29175, 29241, 29242, 29252);
INSERT INTO `quest_request_items` (`ID`, `CompletionText`, `VerifiedBuild`) VALUES
(29154, 'Did you find something, $n?', 0),
(29172, 'De beasts still be out dere, $n. Dey must not end as weapons of Jin''do.', 0),
(29173, 'Jin''do still has his powerful friends, $n.', 0),
(29175, 'You must disrupt their supply lines!', 0),
(29241, 'One way or another, we must end Jin''do.', 0),
(29242, 'So, did you find a thing?  Because my pants are getting pretty heavy from all of this treasure of yours I''m holding onto.', 0),
(29252, 'Did you find something, $n?', 0);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (29154, 29172, 29173, 29175, 29241, 29242, 29252);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `RewardText`, `VerifiedBuild`) VALUES
(29154, 1, 'You killed them all?  I wish that would ease my mind, but these guys seem to have a habit of coming back from the dead.$B$BAh, but what''s that you have?$B$BYou say it might keep them out of Booty Bay?$B$BNow we are talking!$B$BOh right, I said I had a reward for you?  Sure... Just give me a minute to find it.', 15595),
(29172, 1, '<T''ara''s tusks shift slightly.  Is she smiling?>$B$BYou done well.$B$BWe gonna rest easy tonight knowin'' Jin''do an'' Zanzil ain''t gonna bind dem powerful beasts against us.', 15595),
(29173, 1, 'Jin''do''s empire crumbles around him like da ruins of dis forsaken city.', 15595),
(29175, 1, 'Da great Gurubashi empire begin ta wither already.$B$BIt be only a matter of time, now.', 15595),
(29241, 1, '<Bloodslayer Zala clutches her hand to her chest.>$B$BIt be done, then.  Spilling da blood of our brothers be a grim task.  Da city of da Gurubashi has seen only death an'' hatred for years.$B$BMaybe it be time for da jungle ta retake Zul''Gurub, an'' wash da scent of death from dis place.$B$BBlood and honor, champion, to da Siame-Quashi you will always be known as "Bloodslayer".', 15595),
(29242, 1, 'What have you got there?$B$BA crazy-looking snake idol?  What am I supposed to do with this?  Hit someone over the head with it and steal something that''s actually valuable?$B$BThis thing is worthless!$B$B<Briney tosses the Bijou into the water.>$B$BThanks for the "help," I guess.  Here''s your "reward."$B$BIdiot.', 15595),
(29252, 1, 'You killed them all?  I wish that would ease my mind, but these guys seem to have a habit of coming back from the dead.$B$BAh, but what''s that you have?$B$BYou say it might keep them out of Booty Bay?$B$BNow we are talking!$B$BOh right, I said I had a reward for you?  Sure... Just give me a minute to find it.', 15595);

DELETE FROM `creature_queststarter` WHERE `quest` IN (29154, 29172, 29173, 29175, 29241, 29242, 29252);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(53023, 29172), (53023, 29173), (53023, 29175), (53024, 29241), (53043, 29242), (53151, 29154), (53151, 29252), (700100, 29154),
(700100, 29172), (700100, 29173), (700100, 29175), (700100, 29241), (700100, 29242), (700100, 29252);

DELETE FROM `creature_questender` WHERE `quest` IN (29154, 29172, 29173, 29175, 29241, 29242, 29252);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(53023, 29172), (53023, 29173), (53023, 29175), (53024, 29241), (53043, 29242), (53151, 29154), (53151, 29252), (700100, 29154),
(700100, 29172), (700100, 29173), (700100, 29175), (700100, 29241), (700100, 29242), (700100, 29252);

DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 859;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`) VALUES
(29154, 859), (29172, 859), (29173, 859), (29175, 859),
(29241, 859), (29242, 859), (29252, 859);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
