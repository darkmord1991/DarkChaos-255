-- Undo of 15_ashenvale_quest_givers_750.sql (state of 2026-12-30). Restart the server after it.

DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`, `Idx2`) IN (
  (13698, 0, 0), (13698, 0, 1), (13698, 0, 2),
  (13698, 0, 3), (13698, 0, 4), (13698, 0, 5),
  (13698, 1, 0), (13806, 0, 0), (13806, 0, 1),
  (13806, 0, 2), (13806, 0, 3), (13806, 0, 4),
  (13806, 0, 5), (13806, 0, 6), (13806, 0, 7),
  (13806, 0, 8), (13806, 1, 0), (13808, 0, 0),
  (13815, 0, 0), (13815, 0, 1), (13815, 0, 2),
  (13815, 0, 3), (13815, 0, 4), (13815, 1, 0),
  (13865, 0, 0), (13865, 1, 0), (13865, 2, 0),
  (13865, 3, 0), (13865, 3, 1), (13865, 3, 2),
  (13865, 3, 3), (13865, 3, 4), (13865, 3, 5),
  (13865, 3, 6), (13865, 3, 7), (13865, 3, 8),
  (13865, 3, 9), (13865, 4, 0), (13868, 0, 0),
  (13870, 0, 0), (13871, 0, 0), (13871, 1, 0),
  (13919, 0, 0), (13919, 1, 0), (13924, 0, 0),
  (13967, 0, 0), (13967, 0, 1), (13967, 0, 2),
  (13967, 0, 3), (13967, 0, 4), (13967, 0, 5),
  (13967, 0, 6), (13967, 0, 7), (13967, 0, 8),
  (13967, 0, 9), (13967, 1, 0), (13982, 0, 0),
  (13982, 1, 0), (13989, 0, 0), (13989, 1, 0),
  (26481, 0, 0), (26481, 1, 0), (26482, 0, 0),
  (26482, 1, 0), (200025, 0, 0), (200025, 0, 1),
  (200025, 0, 2), (200025, 0, 3), (200025, 0, 4),
  (200025, 0, 5), (200025, 0, 6), (200025, 0, 7),
  (200025, 1, 0), (200025, 2, 0));
DELETE FROM `quest_poi` WHERE (`QuestID`, `id`) IN (
  (13698, 0), (13698, 1), (13806, 0),
  (13806, 1), (13808, 0), (13815, 0),
  (13815, 1), (13865, 0), (13865, 1),
  (13865, 2), (13865, 3), (13865, 4),
  (13868, 0), (13870, 0), (13871, 0),
  (13871, 1), (13919, 0), (13919, 1),
  (13924, 0), (13967, 0), (13967, 1),
  (13982, 0), (13982, 1), (13989, 0),
  (13989, 1), (26481, 0), (26481, 1),
  (26482, 0), (26482, 1), (200025, 0),
  (200025, 1), (200025, 2));
DELETE FROM `quest_request_items` WHERE `ID` IN (
  13698, 13868, 13871, 13924, 13967, 13982, 26481, 26482, 200025);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (
  13698, 13805, 13806, 13808, 13815, 13865, 13868, 13870, 13871,
  13879, 13888, 13919, 13924, 13967, 13982, 13989, 26481, 26482,
  200025);
DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN (
  (3603691, 13868), (3603691, 26482), (3603698, 13982),
  (3603894, 13919), (3603894, 13924), (3603897, 13989),
  (3603897, 26481), (3611820, 13806), (3612696, 13967),
  (3617287, 13698), (3617304, 13870), (3617304, 13871),
  (3633837, 13805), (3633889, 13808), (3633889, 13815),
  (3633889, 13865), (3634512, 13879), (3634512, 13888),
  (3634559, 200025));
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN (
  (3603691, 13872), (3603698, 13982), (3603880, 13928),
  (3603894, 13919), (3603894, 13921), (3603897, 13989),
  (3603897, 26481), (3603897, 26482), (3611820, 13806),
  (3612696, 13967), (3617287, 13698), (3617304, 13871),
  (3633760, 13805), (3633837, 13803), (3633837, 13808),
  (3633837, 13848), (3633889, 13815), (3633889, 13865),
  (3633889, 13870), (3634289, 13888), (3634335, 13924),
  (3634510, 13879), (3634559, 200025));
DELETE FROM `gameobject` WHERE `guid` IN (
  16480000, 16480001, 16480002, 16480003, 16480004, 16480005, 16480006, 16480007, 16480008,
  16480009) AND `id` IN (3606291, 3734138);
DELETE FROM `creature` WHERE `guid` IN (
  16480020, 16480021, 16480022, 16480023, 16480024, 16480025, 16480026) AND `id` IN (3613919, 3613989, 3633837, 3633889, 3634206, 3634512, 3634602);
DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`) IN (
  (3603743, 46741), (3603745, 46741), (3603750, 46741),
  (3603924, 46128), (3603925, 46128), (3603926, 46128),
  (3612918, 400000), (3634206, 46147), (3634206, 400000),
  (3634602, 46774), (3634602, 400000));
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`) IN (
  (1, 3603924, 46128, 0, 0, 6, 469),
  (1, 3603924, 46128, 0, 0, 47, 13868),
  (1, 3603925, 46128, 0, 0, 6, 469),
  (1, 3603925, 46128, 0, 0, 47, 13868),
  (1, 3603926, 46128, 0, 0, 6, 469),
  (1, 3603926, 46128, 0, 0, 47, 13868),
  (15, 10494, 0, 0, 1, 9, 13888),
  (15, 10494, 0, 0, 1, 31, 3),
  (15, 10537, 0, 0, 0, 9, 26482),
  (18, 3634426, 56685, 0, 0, 2, 46543),
  (18, 3634426, 56685, 0, 0, 9, 13928),
  (22, 1, 3613919, 0, 0, 9, 13919),
  (22, 1, 3613989, 0, 0, 9, 13989),
  (22, 1, 3613989, 0, 1, 9, 206621));
DELETE FROM `smart_scripts` WHERE (`entryorguid`, `source_type`, `id`) IN (
  (3612918, 0, 0), (3613919, 0, 0), (3613989, 0, 0),
  (3633847, 0, 0), (3634206, 0, 0), (3634426, 0, 0),
  (3634426, 0, 1), (3634602, 0, 0), (3634618, 0, 0),
  (3634618, 0, 1), (361398900, 9, 0), (361398900, 9, 1),
  (361398900, 9, 2), (361398900, 9, 3), (361398900, 9, 4),
  (361398900, 9, 5), (361398900, 9, 6));
DELETE FROM `gameobject_template` WHERE `entry` IN (
  3734138, 3746777);
DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry`, `spell_id`) IN ((3634426, 56685));
DELETE FROM `creature_text` WHERE `CreatureID` = 3612918;
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (
  3633837, 3633889);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (
  3612918, 3613919, 3613989, 3633837, 3633889, 3634206, 3634512, 3634602);
DELETE FROM `creature_template` WHERE `entry` IN (
  3612918, 3613919, 3613989, 3633837, 3633889, 3634206, 3634512, 3634602);
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16463011;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16463010;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16463009;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16463008;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16463007;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16463006;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16463005;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16463004;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16463003;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16463002;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16463001;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16463000;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16462999;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16462998;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16462997;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16462996;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 16462995;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 3634426;
UPDATE `creature_addon` SET `bytes1` = 0 WHERE `guid` = 16463009;
UPDATE `creature_addon` SET `bytes1` = 0 WHERE `guid` = 16463008;
UPDATE `creature_addon` SET `bytes1` = 0 WHERE `guid` = 16463007;
UPDATE `creature_addon` SET `bytes1` = 0 WHERE `guid` = 16463006;
UPDATE `creature_addon` SET `bytes1` = 0 WHERE `guid` = 16463005;
UPDATE `creature_addon` SET `bytes1` = 0 WHERE `guid` = 16463002;
UPDATE `creature_addon` SET `bytes1` = 0 WHERE `guid` = 16463001;
UPDATE `creature_addon` SET `bytes1` = 0 WHERE `guid` = 16463000;
UPDATE `creature_addon` SET `bytes1` = 0 WHERE `guid` = 16462996;
UPDATE `creature_template` SET `unit_flags2` = 2049 WHERE `entry` = 3634426;
UPDATE `creature_template_addon` SET `bytes1` = 0, `auras` = '29266 82781' WHERE `entry` = 3634426;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3634618;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 10537 AND `OptionID` = 0;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3633847;
UPDATE `quest_template` SET `StartItem` = 16972, `RequiredItemId1` = 16976, `RequiredItemCount1` = 1, `RequiredItemId2` = 16972, `RequiredItemCount2` = 1, `RequiredNpcOrGo1` = 0, `RequiredNpcOrGoCount1` = 0, `LogDescription` = 'Place Karang''s Banner on the Foulweald Totem Mound.  Do not let the furbolgs destroy the banner.  Defeat Chief Murgut and bring Murgut''s Totem to Karang Amakkar at Zoram''gar.' WHERE `ID` = 206621;
UPDATE `quest_template_addon` SET `SpecialFlags` = 0 WHERE `ID` = 26482;
UPDATE `quest_template` SET `QuestLevel` = 25, `MinLevel` = 19, `AllowableRaces` = 0, `RewardMoney` = 5500, `RewardChoiceItemID1` = 56694, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 56695, `RewardChoiceItemQuantity2` = 1, `RewardChoiceItemID3` = 56696, `RewardChoiceItemQuantity3` = 1, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 26482;
UPDATE `quest_template` SET `QuestLevel` = 26, `MinLevel` = 19, `AllowableRaces` = 0, `RewardMoney` = 2000, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 26481;
UPDATE `quest_template` SET `QuestLevel` = 26, `MinLevel` = 19, `AllowableRaces` = 0, `RewardMoney` = 4000, `RewardChoiceItemID1` = 56706, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 56707, `RewardChoiceItemQuantity2` = 1, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredNpcOrGo1` = 12918, `LogDescription` = 'Place the Bloodtooth Banner on the Foulweald Totem Mound. Do not let the furbolgs destroy the banner before their chief arrives. Defeat Chief Murgut.' WHERE `ID` = 13989;
UPDATE `quest_template` SET `QuestLevel` = 26, `MinLevel` = 23, `AllowableRaces` = 0, `RewardMoney` = 2000, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 13982;
UPDATE `quest_template` SET `AllowableRaces` = 0, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 13928;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 13924;
UPDATE `quest_template` SET `QuestLevel` = 23, `MinLevel` = 19, `AllowableRaces` = 0, `RewardMoney` = 3000, `RewardChoiceItemID1` = 56676, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 56677, `RewardChoiceItemQuantity2` = 1, `RewardChoiceItemID3` = 56678, `RewardChoiceItemQuantity3` = 1, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 13924;
UPDATE `quest_template` SET `QuestLevel` = 92, `MinLevel` = 19, `AllowableRaces` = 0, `RewardMoney` = 0 WHERE `ID` = 13921;
UPDATE `quest_template_addon` SET `SpecialFlags` = 0 WHERE `ID` = 13919;
UPDATE `quest_template` SET `QuestLevel` = 23, `MinLevel` = 19, `AllowableRaces` = 0, `RewardMoney` = 0, `RewardItem1` = 0, `RewardAmount1` = 0, `AreaDescription` = 'Tear of Elune Cleansed.' WHERE `ID` = 13919;
UPDATE `quest_template` SET `QuestLevel` = 92, `MinLevel` = 21, `AllowableRaces` = 0, `RewardMoney` = 0, `RewardNextQuest` = 13874 WHERE `ID` = 13872;
UPDATE `quest_template` SET `QuestLevel` = 23, `MinLevel` = 21, `AllowableRaces` = 0, `RewardMoney` = 1500, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 13868;
UPDATE `gameobject_template` SET `Data0` = 1826, `Data1` = 0, `Data3` = 1966080, `Data5` = 0 WHERE `entry` = 3794482;
UPDATE `quest_template_addon` SET `PrevQuestID` = 26457 WHERE `ID` = 13698;
UPDATE `quest_template` SET `QuestLevel` = 21, `MinLevel` = 19, `AllowableRaces` = 0, `RewardMoney` = 2500, `RewardChoiceItemID1` = 56646, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 56647, `RewardChoiceItemQuantity2` = 1, `RewardChoiceItemID3` = 56648, `RewardChoiceItemQuantity3` = 1, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredNpcOrGo2` = 33709, `RequiredNpcOrGoCount2` = 1, `ObjectiveText2` = 'Warsong Shredder returned', `LogDescription` = 'Use a Warsong Shredder to destroy 8 Kegs of Explosives.' WHERE `ID` = 13698;
DELETE FROM `quest_template` WHERE `ID` = 200025;
UPDATE `quest_template` SET `QuestLevel` = 25, `MinLevel` = 23, `AllowableRaces` = 0, `RewardMoney` = 1800, `RewardItem1` = 0, `RewardAmount1` = 0, `RewardNextQuest` = 6621 WHERE `ID` = 13967;
UPDATE `quest_template` SET `QuestLevel` = 24, `MinLevel` = 21, `AllowableRaces` = 0, `RewardMoney` = 3500, `RewardChoiceItemID1` = 56686, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 56687, `RewardChoiceItemQuantity2` = 1, `RewardChoiceItemID3` = 56688, `RewardChoiceItemQuantity3` = 1, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredNpcOrGo1` = 34333 WHERE `ID` = 13888;
UPDATE `quest_template` SET `QuestLevel` = 23, `MinLevel` = 21, `AllowableRaces` = 0, `RewardMoney` = 150 WHERE `ID` = 13879;
UPDATE `gameobject_template` SET `Data1` = 13683 WHERE `entry` = 3794464;
UPDATE `quest_template` SET `QuestLevel` = 22, `MinLevel` = 19, `AllowableRaces` = 0, `RewardMoney` = 1400, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredNpcOrGo1` = -194612 WHERE `ID` = 13806;
UPDATE `quest_template` SET `AllowableRaces` = 2147483647, `RewardMoneyDifficulty` = 4, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredItemId1` = 0, `RequiredItemCount1` = 0 WHERE `ID` = 13848;
UPDATE `creature_template` SET `npcflag` = 0 WHERE `entry` = 3617304;
UPDATE `quest_template` SET `QuestLevel` = 22, `MinLevel` = 19, `AllowableRaces` = 0, `RewardMoney` = 1400, `RewardChoiceItemID1` = 56718, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 56719, `RewardChoiceItemQuantity2` = 1, `RewardChoiceItemID3` = 56720, `RewardChoiceItemQuantity3` = 1, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 13871;
UPDATE `quest_template` SET `QuestLevel` = 22, `MinLevel` = 19, `AllowableRaces` = 0, `RewardMoney` = 350, `RewardNextQuest` = 0 WHERE `ID` = 13870;
DELETE FROM `quest_template_addon` WHERE `ID` = 13865;
DELETE FROM `quest_template` WHERE `ID` = 13865;
DELETE FROM `quest_template_addon` WHERE `ID` = 13815;
DELETE FROM `quest_template` WHERE `ID` = 13815;
DELETE FROM `quest_template_addon` WHERE `ID` = 13808;
DELETE FROM `quest_template` WHERE `ID` = 13808;
UPDATE `quest_template` SET `QuestLevel` = 22, `MinLevel` = 19, `AllowableRaces` = 0, `RewardMoney` = 1400, `RewardChoiceItemID1` = 56727, `RewardChoiceItemQuantity1` = 1, `RewardChoiceItemID2` = 56728, `RewardChoiceItemQuantity2` = 1, `RewardChoiceItemID3` = 56729, `RewardChoiceItemQuantity3` = 1, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 13805;
UPDATE `quest_template_addon` SET `PrevQuestID` = 13712 WHERE `ID` = 13803;
UPDATE `quest_template` SET `QuestLevel` = 91, `MinLevel` = 19, `AllowableRaces` = 0, `RewardMoney` = 700, `RewardItem1` = 0, `RewardAmount1` = 0, `RequiredItemId1` = 0, `RequiredItemCount1` = 0 WHERE `ID` = 13803;
