-- Undo of 16_azshara_quest_givers_750.sql (state of 2026-12-30). Restart the server after it.

DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`, `Idx2`) IN (
  (14127, 0, 0), (14128, 0, 0), (14194, 0, 0),
  (14194, 0, 1), (14194, 0, 2), (14194, 0, 3),
  (14194, 0, 4), (14194, 0, 5), (14194, 0, 6),
  (14194, 0, 7), (14194, 1, 0), (14202, 0, 0),
  (14202, 1, 0), (14202, 2, 0), (14202, 3, 0),
  (14209, 0, 0), (14209, 1, 0), (14215, 0, 0),
  (14215, 1, 0), (14216, 0, 0), (14216, 1, 0),
  (14390, 0, 0), (14390, 1, 0), (14408, 0, 0),
  (14408, 1, 0), (14408, 2, 0), (14422, 0, 0),
  (14422, 0, 1), (14422, 0, 2), (14422, 0, 3),
  (14422, 0, 4), (14422, 0, 5), (14422, 1, 0),
  (14423, 0, 0), (14423, 1, 0), (14435, 0, 0),
  (14435, 1, 0), (14435, 1, 1), (14435, 1, 2),
  (14435, 1, 3), (14435, 1, 4), (14435, 1, 5),
  (14435, 1, 6), (14435, 2, 0), (14435, 2, 1),
  (14435, 2, 2), (14435, 2, 3), (14435, 2, 4),
  (14435, 2, 5), (14435, 3, 0), (14476, 0, 0),
  (14476, 1, 0), (14476, 2, 0), (14476, 3, 0),
  (14487, 0, 0), (14487, 0, 1), (14487, 0, 2),
  (14487, 0, 3), (14487, 0, 4), (14487, 0, 5),
  (14487, 1, 0), (24436, 0, 0), (24436, 0, 1),
  (24436, 0, 2), (24436, 0, 3), (24436, 0, 4),
  (24436, 0, 5), (24436, 0, 6), (24436, 1, 0),
  (24437, 0, 0), (24437, 1, 0), (24437, 2, 0),
  (24437, 3, 0));
DELETE FROM `quest_poi` WHERE (`QuestID`, `id`) IN (
  (14127, 0), (14128, 0), (14194, 0),
  (14194, 1), (14202, 0), (14202, 1),
  (14202, 2), (14202, 3), (14209, 0),
  (14209, 1), (14215, 0), (14215, 1),
  (14216, 0), (14216, 1), (14390, 0),
  (14390, 1), (14408, 0), (14408, 1),
  (14408, 2), (14422, 0), (14422, 1),
  (14423, 0), (14423, 1), (14435, 0),
  (14435, 1), (14435, 2), (14435, 3),
  (14476, 0), (14476, 1), (14476, 2),
  (14476, 3), (14487, 0), (14487, 1),
  (24436, 0), (24436, 1), (24437, 0),
  (24437, 1), (24437, 2), (24437, 3));
DELETE FROM `quest_request_items` WHERE `ID` IN (
  14127, 14128, 14194, 14202, 14209, 14216, 14390, 14408, 14423,
  14435, 14487);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (
  14127, 14128, 14194, 14202, 14209, 14215, 14216, 14389, 14390,
  14408, 14413, 14422, 14423, 14435, 14442, 14475, 14476, 14487,
  24436, 24437, 24448);
DELETE FROM `gameobject_queststarter` WHERE (`id`, `quest`) IN (
  (3795435, 14194), (3801578, 14478));
DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN (
  (3608576, 14127), (3608586, 14435), (3635087, 14128),
  (3635087, 14215), (3635087, 14216), (3635088, 14202),
  (3635088, 14209), (3635088, 14423), (3635091, 14194),
  (3636334, 14413), (3636436, 14389), (3636436, 14390),
  (3636500, 14408), (3636500, 14422), (3636500, 14442),
  (3636745, 14487), (3636745, 24448), (3636785, 14475),
  (3636785, 14476), (3636921, 24436), (3736795, 24437));
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN (
  (3608576, 14128), (3608586, 14435), (3635087, 14215),
  (3635087, 14216), (3635088, 14202), (3635088, 14209),
  (3635088, 14423), (3635187, 14413), (3636146, 14442),
  (3636334, 14299), (3636372, 14389), (3636436, 14390),
  (3636436, 14391), (3636500, 14408), (3636500, 14422),
  (3636676, 14392), (3636728, 14475), (3636745, 14487),
  (3636745, 24449), (3636785, 14476), (3636785, 14477),
  (3636920, 24448), (3636921, 24436), (3736795, 24437));
DELETE FROM `gameobject` WHERE `guid` IN (
  16480020, 16480021, 16480022, 16480023, 16480024, 16480025) AND `id` IN (3714299, 3714389, 3752041, 3801578);
DELETE FROM `creature` WHERE `guid` IN (
  16480060, 16480061, 16480062, 16480063, 16480064, 16480065, 16480066, 16480067, 16480068,
  16480069, 16480070) AND `id` IN (3635567, 3636334, 3636436, 3636500, 3636618, 3636676, 3636745, 3636785, 3636921, 3637040, 3736795);
DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`) IN (
  (3635558, 48780), (3636156, 49204));
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`) IN (
  (15, 3635526, 0, 0, 0, 9, 14209),
  (15, 3635526, 0, 0, 0, 29, 3635558),
  (15, 3635526, 1, 0, 0, 9, 14423),
  (15, 3635567, 0, 0, 0, 9, 14215),
  (15, 3636436, 0, 0, 0, 9, 14390),
  (15, 3636618, 0, 0, 0, 9, 14435),
  (15, 3636618, 1, 0, 0, 9, 14435),
  (15, 3636618, 2, 0, 0, 9, 14435),
  (15, 3636785, 0, 0, 0, 9, 14477),
  (18, 3635257, 56685, 0, 0, 9, 14194),
  (18, 3636509, 56685, 0, 0, 9, 14422),
  (18, 3636922, 56685, 0, 0, 9, 24436),
  (22, 1, 3636951, 0, 0, 9, 24437),
  (22, 1, 3636952, 0, 0, 9, 24437),
  (22, 1, 3636953, 0, 0, 9, 24437),
  (22, 1, 3752041, 1, 0, 9, 14408),
  (22, 1, 3752041, 1, 0, 29, 3636156));
DELETE FROM `smart_scripts` WHERE (`entryorguid`, `source_type`, `id`) IN (
  (3635257, 0, 0), (3635257, 0, 1), (3635257, 0, 2),
  (3635257, 0, 3), (3635257, 0, 4), (3635526, 0, 0),
  (3635526, 0, 1), (3635526, 0, 2), (3635526, 0, 3),
  (3635567, 0, 0), (3635567, 0, 1), (3635567, 0, 2),
  (3636436, 0, 0), (3636436, 0, 1), (3636509, 0, 0),
  (3636509, 0, 1), (3636509, 0, 2), (3636509, 0, 3),
  (3636618, 0, 0), (3636618, 0, 1), (3636618, 0, 2),
  (3636618, 0, 3), (3636618, 0, 4), (3636785, 0, 0),
  (3636785, 0, 1), (3636785, 0, 2), (3636922, 0, 0),
  (3636922, 0, 1), (3636922, 0, 2), (3636922, 0, 3),
  (3636922, 0, 4), (3636951, 0, 0), (3636952, 0, 0),
  (3636953, 0, 0), (3637040, 0, 0), (3637040, 0, 1),
  (3714299, 1, 0), (3714389, 1, 0), (3752041, 1, 0));
DELETE FROM `gameobject_template` WHERE `entry` IN (
  3714299, 3714389, 3735487, 3735488, 3735489, 3752041, 3801578);
DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry`, `spell_id`) IN (
  (3635257, 56685), (3636509, 56685), (3636922, 56685));
DELETE FROM `gossip_menu_option` WHERE (`MenuID`, `OptionID`) IN (
  (3635526, 0), (3635526, 1), (3635567, 0),
  (3636436, 0), (3636618, 0), (3636618, 1),
  (3636618, 2), (3636619, 0), (3636619, 1),
  (3636620, 0), (3636620, 1), (3636620, 2),
  (3636785, 0), (3637040, 0));
DELETE FROM `gossip_menu` WHERE `MenuID` IN (
  3635526, 3635567, 3636436, 3636618, 3636619, 3636620, 3636785, 3637040);
DELETE FROM `npc_text` WHERE `ID` IN (
  3635526, 3635567, 3636436, 3636618, 3636619, 3636620, 3636785, 3637040);
DELETE FROM `creature_text` WHERE `CreatureID` IN (
  3635257, 3635567, 3636509, 3636618, 3636785, 3636922);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (
  3635558, 3635567, 3636156, 3636334, 3636436, 3636500, 3636618, 3636676, 3636745,
  3636785, 3636921, 3637040, 3736795);
DELETE FROM `creature_template` WHERE `entry` IN (
  3635558, 3635567, 3636156, 3636334, 3636436, 3636500, 3636618, 3636676, 3636745,
  3636785, 3636921, 3637040, 3736795);
UPDATE `creature_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 3636868 AND `Item` = 49642;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 24449;
UPDATE `quest_template` SET `AllowableRaces` = 0, `RewardChoiceItemID1` = 53403, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 53428, `RewardChoiceItemQuantity2` = 1, `RewardChoiceItemID3` = 53399, `RewardChoiceItemQuantity3` = 1, `RewardChoiceItemID4` = 503109, `RewardChoiceItemQuantity4` = 1, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 24449;
DELETE FROM `quest_template` WHERE `ID` = 14487;
UPDATE `quest_template` SET `QuestLevel` = 17, `MinLevel` = 12, `AllowableRaces` = 0, `RewardMoney` = 3300, `RewardItem1` = 0, `RewardAmount1` = 0, `RewardNextQuest` = 0 WHERE `ID` = 24448;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3636951;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3636952;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3636953;
UPDATE `quest_template` SET `QuestLevel` = 16, `MinLevel` = 12, `AllowableRaces` = 0, `RewardMoney` = 2500, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredItemId1` = 0, `RequiredItemCount1` = 0, `LogDescription` = 'Plant Ruckus'' Territorial Claim Flag next to the prime real estate locations along the Shattered Strand.' WHERE `ID` = 24437;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` = 3636922 AND `map` = 750;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 3636922;
UPDATE `creature_template` SET `unit_flags2` = 2049 WHERE `entry` = 3636922;
UPDATE `creature_template_addon` SET `bytes1` = 0, `auras` = '29266' WHERE `entry` = 3636922;
DELETE FROM `quest_template` WHERE `ID` = 24436;
UPDATE `quest_template` SET `AllowableRaces` = 0, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 14478;
UPDATE `quest_template_addon` SET `SpecialFlags` = 0 WHERE `ID` = 14477;
UPDATE `quest_template` SET `QuestLevel` = 87, `MinLevel` = 18, `AllowableRaces` = 0, `RewardMoney` = 1200, `RewardChoiceItemID1` = 53444, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 53408, `RewardChoiceItemQuantity2` = 1, `RewardChoiceItemID3` = 53424, `RewardChoiceItemQuantity3` = 1, `RewardItem1` = 0, `RewardAmount1` = 0, `LogDescription` = 'Detonate the explosives!' WHERE `ID` = 14477;
UPDATE `quest_template` SET `QuestLevel` = 20, `MinLevel` = 18, `AllowableRaces` = 0, `RewardMoney` = 0, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 14476;
UPDATE `quest_template` SET `QuestLevel` = 20, `MinLevel` = 18, `AllowableRaces` = 0, `RewardMoney` = 0, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 14475;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` = 3636509 AND `map` = 750;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 3636509;
UPDATE `quest_template` SET `QuestLevel` = 14, `MinLevel` = 12, `AllowableRaces` = 0, `RewardMoney` = 1300, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredNpcOrGo1` = 36534, `ObjectiveText1` = 'Experimental Raptor Delivered', `LogDescription` = 'Release five Experimental Raptors from their cages in the Secret Lab and deliver them to the rocket beside Subject Nine.' WHERE `ID` = 14422;
UPDATE `quest_template` SET `QuestLevel` = 14, `MinLevel` = 12, `AllowableRaces` = 0, `RewardMoney` = 0, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredNpcOrGo1` = 52041 WHERE `ID` = 14408;
UPDATE `quest_template` SET `QuestLevel` = 13, `MinLevel` = 11, `AllowableRaces` = 0, `RewardMoney` = 0 WHERE `ID` = 14442;
UPDATE `quest_template` SET `QuestLevel` = 17, `MinLevel` = 15, `AllowableRaces` = 0, `RewardMoney` = 1800, `RewardChoiceItemID1` = 53450, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 53409, `RewardChoiceItemQuantity2` = 1, `RewardChoiceItemID3` = 53431, `RewardChoiceItemQuantity3` = 1, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredNpcOrGo1` = 36625, `LogDescription` = 'Wear the Ambassador Disguise and talk to Andorel Sunsworn to teleport into Blackmaw Hold. Speak with Ungarl to wreck the negotiations, then kill 4 Blackmaw Warriors and 4 Blackmaw Shaman on your way out.' WHERE `ID` = 14435;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 14392;
UPDATE `quest_template` SET `QuestLevel` = 86, `MinLevel` = 15, `AllowableRaces` = 0, `RewardMoney` = 2000 WHERE `ID` = 14392;
UPDATE `quest_template` SET `QuestLevel` = 86, `MinLevel` = 15, `AllowableRaces` = 0, `RewardMoney` = 1100, `RewardItem1` = 0, `RewardAmount1` = 0, `LogDescription` = 'Speak to Anara to return to the world of the living, then meet with Kalecgos at the Northern Rocketway Terminus.' WHERE `ID` = 14391;
UPDATE `quest_template_addon` SET `SpecialFlags` = 0 WHERE `ID` = 14390;
UPDATE `quest_template` SET `QuestLevel` = 19, `MinLevel` = 15, `AllowableRaces` = 0, `RewardMoney` = 0, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 14390;
UPDATE `quest_template` SET `QuestLevel` = 19, `MinLevel` = 15, `AllowableRaces` = 0, `RewardMoney` = 800, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 14389;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 14299;
UPDATE `quest_template` SET `AllowableRaces` = 0, `RewardChoiceItemID1` = 53420, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 53401, `RewardChoiceItemQuantity2` = 1, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 14299;
UPDATE `quest_template` SET `QuestLevel` = 18, `MinLevel` = 15, `AllowableRaces` = 0, `RewardMoney` = 700, `RewardItem1` = 0, `RewardAmount1` = 0, `RewardNextQuest` = 14296 WHERE `ID` = 14413;
UPDATE `creature_template` SET `npcflag` = 0, `faction` = 1933, `gossip_menu_id` = 0, `AIName` = '' WHERE `entry` = 3635526;
UPDATE `quest_template` SET `QuestLevel` = 12, `MinLevel` = 10, `AllowableRaces` = 0, `RewardMoney` = 500, `RewardChoiceItemID1` = 53404, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 53435, `RewardChoiceItemQuantity2` = 1, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 14216;
UPDATE `quest_template` SET `QuestLevel` = 12, `MinLevel` = 10, `AllowableRaces` = 0, `RewardMoney` = 0, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredNpcOrGo1` = 35593, `LogDescription` = 'Take Kalytha''s Ring to the shores of Lake Mennar. Touch the Spirit of Kalytha to relive her memories. Speak to the other spirits until you''ve learned the secret of Lake Mennar.' WHERE `ID` = 14215;
UPDATE `quest_template` SET `QuestLevel` = 12, `MinLevel` = 10, `AllowableRaces` = 0, `RewardMoney` = 1000, `RewardChoiceItemID1` = 53447, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 53405, `RewardChoiceItemQuantity2` = 1, `RewardChoiceItemID3` = 53427, `RewardChoiceItemQuantity3` = 1, `RewardItem1` = 0, `RewardAmount1` = 0, `LogDescription` = 'Use the Blessed Flare Gun near Clubnik''s Dozer to summon in help, then ''Exorcise'' the bulldozer.' WHERE `ID` = 14423;
UPDATE `quest_template` SET `QuestLevel` = 12, `MinLevel` = 10, `AllowableRaces` = 0, `RewardMoney` = 350, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 14209;
UPDATE `gameobject` SET `id` = 3795461 WHERE `guid` = 16330110;
UPDATE `gameobject` SET `id` = 3795461 WHERE `guid` = 16329988;
UPDATE `gameobject` SET `id` = 3795461 WHERE `guid` = 16330169;
UPDATE `quest_template` SET `QuestLevel` = 12, `MinLevel` = 10, `AllowableRaces` = 0, `RewardMoney` = 500, `RewardItem1` = 0, `RewardAmount1` = 0, `StartItem` = 48665, `RequiredItemId4` = 48665, `RequiredItemCount4` = 1, `RequiredNpcOrGo1` = 35488, `RequiredNpcOrGo2` = 35487, `RequiredNpcOrGo3` = 35489, `LogDescription` = 'Escort a Goblin Surveyor to the three pieces of Surveyor''s Equipment that surround Lake Mennar, and defend her while she takes readings. Another Surveyor can always be summoned with your Surveyor''s Beacon.' WHERE `ID` = 14202;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` = 3635257 AND `map` = 750;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 3635257;
UPDATE `quest_template` SET `QuestLevel` = 11, `MinLevel` = 9, `AllowableRaces` = 0, `RewardMoney` = 800, `RewardChoiceItemID1` = 53449, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 53434, `RewardChoiceItemQuantity2` = 1, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredNpcOrGo1` = 35375, `LogDescription` = 'Use The Refleshifier to de-stonify eight Mountainfoot Miners within the Mountainfoot Strip Mine.' WHERE `ID` = 14194;
UPDATE `quest_template` SET `QuestLevel` = 10, `MinLevel` = 8, `AllowableRaces` = 0, `RewardMoney` = 350, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 14128;
UPDATE `quest_template` SET `QuestLevel` = 10, `MinLevel` = 8, `AllowableRaces` = 0, `RewardMoney` = 0, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 14127;
