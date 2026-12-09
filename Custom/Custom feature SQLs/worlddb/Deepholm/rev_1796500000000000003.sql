-- Deepholm (map 646): quest 26583 "Wrath of the Fungalmancer" and its giver, plus the Deepholm quest-log header.
--
-- 1. Ruberick (43442), giver and ender of 26583. Neltharion spawns him in its base phase (mask 3), but the
--    first spawn import skipped him because this DB had no template for him. Template from cata_world (TC 4.3.4),
--    spawn from Neltharion (guid 211731 + 9500000, the offset rev_1796500000000000001 uses).
-- 2. Quest 26583 from cata_world. Its objectives are already scripted by rev_1796500000000000002:
--    Earthmender Norsala's gossip credits 43503 to the party and starts the fight, and Fungalmancer Glop's death
--    credits 43372 to players within 60 yards. With 26583 back, At the Stonemother's Call (26750) again needs
--    both 26583 and 26585, as on retail (exclusive group -26583).
-- 3. QuestSortID 5042 is "Camp Nooka Nooka" (map 745) in this AreaTable; Deepholm is 4922. Every quest that still
--    carries 5042 is a Deepholm quest (ids 26244-28869, givers on 646), so they move to 4922 and show under
--    Deepholm in the quest log.
--
-- Not here (each needs more than rows): the Storm's Fury chain 26248-26251/26254/26249/26427 lives on the
-- Alliance gunship transport (map 747, GO 204018), Clingy 26440 needs Pebble's spells, Underground Economy 27048
-- needs Ricket's explosive and the crystal chunks it spawns, Lingering Twilight 27052 has no giver in any source.

-- Ruberick
REPLACE INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(43442,0,0,0,0,0,'Ruberick','','',0,83,83,2,2283,2,1,1.14286,1,1,0,0,0,1,2000,2000,1,1,1,768,2048,0,0,5,0,0,0,0,0,0,0,0,'',0,1,2,1,1,1,0,0,1,0,0,'',15595);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 43442;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(43442,0,33329,1,1,15595);

DELETE FROM `creature` WHERE `id` = 43442 AND `guid` = 9711731;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(9711731,43442,646,0,0,1,1,0,1899.87,-439.658,174.787,3.63029,300,0,0,1,0,0,0,0,0,'',0,0,'Deepholm-Nel phase 1');

-- Quest 26583
REPLACE INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`, `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`, `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`, `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`, `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `Unknown0`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(26583,2,83,81,4922,0,0,0,0,0,0,0,5,86000,0,0,0,0,0,0,134217864,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,61413,1,61412,1,61414,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1171,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1791,'Wrath of the Fungalmancer','Speak to Earthmender Norsala, then kill Fungalmancer Glop.','Their leader hides within his hole ahead. He is the one that has brought the plague upon the crimson expanse.$B$BHe must be killed.$B$BOne of your Earthen Ring companions is already inside. You should speak with her.','','Return to Ruberick in the lower portion of Verlok Stand.',43503,43372,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Speak to Earthmender Norsala','','','',15595);

DELETE FROM `quest_template_addon` WHERE `ID` = 26583;
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`) VALUES
(26583,0,0,0,26584,26750,-26583,0,0,0,0,0,0,0,0,0,0,0);

DELETE FROM `quest_details` WHERE `ID` = 26583;
INSERT INTO `quest_details` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `VerifiedBuild`) VALUES
(26583,1,0,0,0,0,0,0,0,14333);

DELETE FROM `quest_offer_reward` WHERE `ID` = 26583;
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(26583,0,0,0,0,0,0,0,0,'Well done, $r.$B$BGorsik shall hear of your deed. Therazane shall hear of your deed.$B$BYou are quite vicious for one so small... and so soft.',14333);

DELETE FROM `creature_queststarter` WHERE `quest` = 26583;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(43442,26583);

DELETE FROM `creature_questender` WHERE `quest` = 26583;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(43442,26583);

DELETE FROM `quest_poi` WHERE `QuestID` = 26583;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(26583,0,0,646,640,0,0,3,0),
(26583,1,-1,646,640,0,0,1,0);

DELETE FROM `quest_poi_points` WHERE `QuestID` = 26583;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(26583,0,0,1822,-441,60192),
(26583,1,0,1900,-440,60192);

-- Deepholm quests: quest-log header Deepholm (4922) instead of Camp Nooka Nooka (5042)
UPDATE `quest_template` SET `QuestSortID` = 4922 WHERE `QuestSortID` = 5042 AND `ID` BETWEEN 26244 AND 29338;
