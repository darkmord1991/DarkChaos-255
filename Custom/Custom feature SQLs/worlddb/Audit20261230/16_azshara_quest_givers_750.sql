-- Map 750, Azshara (Horde): quests that could not be started because their givers or their pieces were missing.
-- Found by the check of 2026-12-30. Level, money and Emberwood Sap like the other quests of the zone.
-- Run once on acore_world, then restart the server. Undo: 16_azshara_quest_givers_750_revert.sql
--
-- Return of the Highborne? (2), Refleshification, Survey the Lakeshore, Gunk in the Trunk, Dozercism, Memories of the Dead,
--   Mystery of the Sarcen Stone, The Pinnacle of Learning, Xylem's Asylum, Wasn't It Obvious?, Easy is Boring,
--   Turning the Tables, Farewell, Minnow, The Blackmaw Doublecross, My Favorite Subject, Nine's Plan,
--   Raptor Raptor Rocket, Grounded!, Rigged to Blow, Push the Button!, Operation Fishgut, Halo Drops,
--   First Come, First Served, Field Promotion, Still Beating Heart, Shore Leave.
-- Simpler than in Cataclysm: miners, soldiers, raptors and survey poles are clicked, no escort, no disguise spell;
--   real portals to Xylem's tower and to Anara; Watch Your Step (energy pads) is left out.

-- ---------------------------------------------------------------------------
-- Orgrimmar rear gate, Mountainfoot Strip Mine
-- ---------------------------------------------------------------------------
-- 14127 Return of the Highborne?
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 57380, `RewardItem1` = 400000, `RewardAmount1` = 2 WHERE `ID` = 14127;
-- 14128 Return of the Highborne?
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 57380, `RewardItem1` = 400000, `RewardAmount1` = 2 WHERE `ID` = 14128;
-- 14194 Refleshification
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 76500, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardItem1` = 400000, `RewardAmount1` = 2, `RequiredNpcOrGo1` = 3635257, `LogDescription` = 'Click eight petrified Mountainfoot Miners in the Mountainfoot Strip Mine to use The Refleshifier on them. Then return to Horzak Zignibble.' WHERE `ID` = 14194;
UPDATE `creature_template` SET `npcflag` = 16777216, `AIName` = 'SmartAI' WHERE `entry` = 3635257;
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` = 3635257 AND `map` = 750;

-- ---------------------------------------------------------------------------
-- Lake Mennar
-- ---------------------------------------------------------------------------
-- 14202 Survey the Lakeshore
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 76500, `RewardItem1` = 400000, `RewardAmount1` = 2, `StartItem` = 0, `RequiredItemId4` = 0, `RequiredItemCount4` = 0, `RequiredNpcOrGo1` = -3735488, `RequiredNpcOrGo2` = -3735487, `RequiredNpcOrGo3` = -3735489, `LogDescription` = 'Take readings from the three Surveyor''s Poles that surround Lake Mennar, then return to Custer Clubnik.' WHERE `ID` = 14202;
-- the poles can be clicked now, one entry for each side of the lake
UPDATE `gameobject` SET `id` = 3735488 WHERE `guid` = 16330169;
UPDATE `gameobject` SET `id` = 3735487 WHERE `guid` = 16329988;
UPDATE `gameobject` SET `id` = 3735489 WHERE `guid` = 16330110;
-- 14209 Gunk in the Trunk
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 57380, `RewardItem1` = 400000, `RewardAmount1` = 2 WHERE `ID` = 14209;
-- 14423 Dozercism
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 76500, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0, `RewardItem1` = 400000, `RewardAmount1` = 2, `LogDescription` = 'Fire the Blessed Flaregun at Clubnik''s Dozer to ''Exorcise'' the bulldozer.' WHERE `ID` = 14423;
-- 14215 Memories of the Dead
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 76500, `RewardItem1` = 400000, `RewardAmount1` = 2, `RequiredNpcOrGo1` = 3635567, `LogDescription` = 'Take Kalytha''s Ring to the shores of Lake Mennar. Touch the Spirit of Kalytha to relive her memories and learn the secret of Lake Mennar.' WHERE `ID` = 14215;
-- 14216 Mystery of the Sarcen Stone
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 76500, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardItem1` = 400000, `RewardAmount1` = 2 WHERE `ID` = 14216;
UPDATE `creature_template` SET `npcflag` = 1, `faction` = 35, `gossip_menu_id` = 3635526, `AIName` = 'SmartAI' WHERE `entry` = 3635526;

-- ---------------------------------------------------------------------------
-- Archmage Xylem and Azuregos
-- ---------------------------------------------------------------------------
-- 14413 The Pinnacle of Learning
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 57380, `RewardItem1` = 400000, `RewardAmount1` = 2, `RewardNextQuest` = 0 WHERE `ID` = 14413;
-- 14299 Xylem's Asylum
UPDATE `quest_template` SET `AllowableRaces` = 1237320626, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardItem1` = 400000, `RewardAmount1` = 2 WHERE `ID` = 14299;
UPDATE `quest_template_addon` SET `PrevQuestID` = 14413 WHERE `ID` = 14299;
-- 14389 Wasn't It Obvious?
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 57380, `RewardItem1` = 400000, `RewardAmount1` = 2 WHERE `ID` = 14389;
-- 14390 Easy is Boring
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 57380, `RewardItem1` = 400000, `RewardAmount1` = 2 WHERE `ID` = 14390;
UPDATE `quest_template_addon` SET `SpecialFlags` = 2 WHERE `ID` = 14390;
-- 14391 Turning the Tables
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 76500, `RewardItem1` = 400000, `RewardAmount1` = 2, `LogDescription` = 'Speak to Anara to return to the world of the living. She brings you to the Northern Rocketway Terminus, where Kalec waits.' WHERE `ID` = 14391;
-- 14392 Farewell, Minnow
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 95620 WHERE `ID` = 14392;
UPDATE `quest_template_addon` SET `PrevQuestID` = 14391 WHERE `ID` = 14392;

-- ---------------------------------------------------------------------------
-- Haggrum and the Blackmaw
-- ---------------------------------------------------------------------------
-- 14435 The Blackmaw Doublecross
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 95620, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0, `RewardItem1` = 400000, `RewardAmount1` = 2, `RequiredNpcOrGo1` = 3636618, `LogDescription` = 'Wear the Ambassador Disguise and speak with Ungarl in Blackmaw Hold to wreck the negotiations. Then kill 4 Blackmaw Warriors and 4 Blackmaw Shaman on your way out.' WHERE `ID` = 14435;

-- ---------------------------------------------------------------------------
-- Secret Lab
-- ---------------------------------------------------------------------------
-- 14442 My Favorite Subject
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 19120 WHERE `ID` = 14442;
-- 14408 Nine's Plan
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 76500, `RewardItem1` = 400000, `RewardAmount1` = 2, `RequiredNpcOrGo1` = -3752041 WHERE `ID` = 14408;
-- 14422 Raptor Raptor Rocket
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 76500, `RewardItem1` = 400000, `RewardAmount1` = 2, `RequiredNpcOrGo1` = 3636509, `ObjectiveText1` = 'Experimental Raptor released', `LogDescription` = 'Release five Experimental Raptors from their cages in the Secret Lab. They find their own way to Subject Nine.' WHERE `ID` = 14422;
UPDATE `creature_template` SET `npcflag` = 16777216, `AIName` = 'SmartAI' WHERE `entry` = 3636509;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` = 3636509 AND `map` = 750;

-- ---------------------------------------------------------------------------
-- Talrendis Point
-- ---------------------------------------------------------------------------
-- 14475 Grounded!
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 57380, `RewardItem1` = 400000, `RewardAmount1` = 2 WHERE `ID` = 14475;
-- 14476 Rigged to Blow
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 76500, `RewardItem1` = 400000, `RewardAmount1` = 2 WHERE `ID` = 14476;
-- 14477 Push the Button!
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 57380, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0, `RewardItem1` = 400000, `RewardAmount1` = 2, `LogDescription` = 'Push the button of Bombardier Captain Smooks'' detonator, then report to Kroum in Valormok.' WHERE `ID` = 14477;
UPDATE `quest_template_addon` SET `SpecialFlags` = 2 WHERE `ID` = 14477;

-- ---------------------------------------------------------------------------
-- Bilgewater Harbor and the Shattered Strand
-- ---------------------------------------------------------------------------
-- 14478 Operation Fishgut
UPDATE `quest_template` SET `AllowableRaces` = 1237320626, `RewardItem1` = 400000, `RewardAmount1` = 2 WHERE `ID` = 14478;
-- 24436 Halo Drops
DELETE FROM `quest_template` WHERE `ID` = 24436;
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`,
  `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`,
  `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`,
  `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`,
  `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`,
  `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`,
  `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`,
  `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`,
  `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`,
  `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`,
  `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`,
  `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`,
  `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`,
  `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`,
  `RewardFactionFlags`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`,
  `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`,
  `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`,
  `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`,
  `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`,
  `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `ObjectiveText1`, `ObjectiveText2`,
  `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(24436, 2, -1, 78, 16, 0, 0, 0, 0, 0, 0, 0, 5, 76500, 0, 0, 0, 0, 0, 0, 0, 0, 400000, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1133, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1237320626, 'Halo Drops', 'Click the bodies of 8 Wounded Soldiers on the Shattered Strand to call in Airborne Priests for them.', 'We''ve got "soldiers" all over the beach trying to get out of their work by dying on us. Find the slackers and use this flaregun to call in a priest to take care of the situation.$B$BWe can''t have men thinking they can get off that easy.', '', 'Return to Sergeant Hort on the Shattered Strand.', 3636922, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Wounded Soldier rescued', '', '', '', 0);
-- the wounded soldiers: lying pose instead of the feign death aura (its dead flag blocks the click)
UPDATE `creature_template_addon` SET `bytes1` = 7, `auras` = '' WHERE `entry` = 3636922;
UPDATE `creature_template` SET `unit_flags2` = 2048 WHERE `entry` = 3636922;
UPDATE `creature_template` SET `npcflag` = 16777216, `AIName` = 'SmartAI' WHERE `entry` = 3636922;
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` = 3636922 AND `map` = 750;
-- 24437 First Come, First Served
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 76500, `RewardItem1` = 400000, `RewardAmount1` = 2, `RequiredItemId1` = 49685, `RequiredItemCount1` = 1, `LogDescription` = 'Walk up to the prime real estate locations along the Shattered Strand and claim them with Ruckus'' Territorial Claim Flag.' WHERE `ID` = 24437;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3636953;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3636952;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3636951;
-- 24448 Field Promotion
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78, `AllowableRaces` = 1237320626, `RewardMoney` = 76500, `RewardItem1` = 400000, `RewardAmount1` = 2, `RewardNextQuest` = 14487 WHERE `ID` = 24448;
-- 14487 Still Beating Heart
DELETE FROM `quest_template` WHERE `ID` = 14487;
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`,
  `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`,
  `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`,
  `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`,
  `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`,
  `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`,
  `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`,
  `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`,
  `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`,
  `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`,
  `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`,
  `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`,
  `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`,
  `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`,
  `RewardFactionFlags`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`,
  `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`,
  `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`,
  `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`,
  `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`,
  `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `ObjectiveText1`, `ObjectiveText2`,
  `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(14487, 2, -1, 78, 16, 0, 0, 0, 0, 0, 0, 24449, 5, 76500, 0, 0, 0, 0, 0, 0, 8, 0, 400000, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1133, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1237320626, 'Still Beating Heart', 'Recover the Heart of Arkkoroc from the Enslaved Sons of Arkkoroc in the Ruins of Eldarath.', 'Commander Molotov found a party at the Secret Lab willing to act as buyer for the artifact that you scouted out earlier.$B$BUndoubtedly, it''s still in the center of the ruins with the High Priestess, where you initially spotted it. Get it back here undamaged, soldier.', '', 'Return to Captain Tork in the Ruins of Eldarath.', 0, 0, 0, 0, 0, 0, 0, 0, 49642, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, '', '', '', '', 0);
-- 24449 Shore Leave
UPDATE `quest_template` SET `AllowableRaces` = 1237320626, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0, `RewardChoiceItemID4` = 0, `RewardChoiceItemQuantity4` = 0, `RewardItem1` = 400000, `RewardAmount1` = 2 WHERE `ID` = 24449;
UPDATE `quest_template_addon` SET `PrevQuestID` = 14487 WHERE `ID` = 24449;
-- the heart only for players on the quest
UPDATE `creature_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 3636868 AND `Item` = 49642;

-- ---------------------------------------------------------------------------
-- Characters
-- ---------------------------------------------------------------------------
DELETE FROM `creature_template` WHERE `entry` IN (
  3635558, 3635567, 3636156, 3636334, 3636436, 3636500, 3636618, 3636676, 3636745,
  3636785, 3636921, 3637040, 3736795);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`,
  `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
  `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`,
  `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`,
  `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`,
  `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`,
  `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`,
  `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(3635558, 0, 0, 0, 0, 0, 'Ectoplasmic Exhaust', '', '', 0, 83, 83, 2, 14, 0, 0.66667, 0.85714, 1.0, 1.0, 20.0, 0, 0, 2.98431, 2000, 2000, 1.0, 1.0, 1, 0, 2048, 0, 0, 4, 0, 3635558, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 2.0, 1.0, 1.0, 1.0, 0, 100, 1, 0, 0, '', NULL),
(3635567, 0, 0, 0, 0, 0, 'Spirit of Kalytha', '', '', 3635567, 90, 90, 2, 35, 1, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.1026, 2000, 2000, 1.0, 1.0, 8, 768, 2048, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3636334, 0, 0, 0, 0, 0, 'Image of Archmage Xylem', '', '', 0, 90, 90, 2, 35, 2, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.1026, 2000, 2000, 1.0, 1.0, 8, 768, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3636436, 0, 0, 0, 0, 0, 'Spirit of Azuregos', '', '', 3636436, 90, 90, 2, 35, 3, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.1026, 2000, 2000, 1.0, 1.0, 8, 768, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3637040, 0, 0, 0, 0, 0, 'Anara', '', '', 3637040, 90, 90, 2, 35, 1, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.1026, 2000, 2000, 1.0, 1.0, 8, 768, 2048, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3636676, 0, 0, 0, 0, 0, 'Azuregos', '', '', 0, 90, 90, 2, 35, 2, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.1026, 2000, 2000, 1.0, 1.0, 8, 768, 2048, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3636618, 0, 0, 0, 0, 0, 'Ungarl', 'Blackmaw Chieftain', '', 3636618, 90, 90, 2, 35, 1, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.1026, 2000, 2000, 1.0, 1.0, 8, 768, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3636500, 0, 0, 0, 0, 0, 'Subject Nine', '', '', 0, 90, 90, 2, 2160, 2, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 2.52128, 2000, 2000, 1.0, 1.0, 1, 0, 2048, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 2.2574, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3636156, 0, 0, 0, 0, 0, 'Mutant Goblin', 'Lab Director', '', 0, 83, 83, 2, 14, 0, 0.66667, 0.85714, 1.0, 1.0, 20.0, 0, 0, 2.98431, 2000, 2000, 1.0, 1.0, 1, 0, 2048, 0, 0, 7, 0, 3636156, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 3.0, 1.0, 1.0, 1.0, 0, 100, 1, 0, 0, '', NULL),
(3636785, 0, 0, 0, 0, 0, 'Bombardier Captain Smooks', '', '', 3636785, 90, 90, 2, 2160, 3, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 2.52128, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 262144, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 2.2574, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3636921, 0, 0, 0, 0, 0, 'Hort', '', '', 0, 90, 90, 2, 2160, 2, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 2.52128, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 262144, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 2.2574, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3736795, 0, 0, 0, 0, 0, 'Ruckus', '', '', 0, 90, 90, 2, 2160, 2, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 2.52128, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 262144, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 2.2574, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3636745, 0, 0, 0, 0, 0, 'Captain Tork', 'Mergers and Acquisitions', '', 0, 90, 90, 2, 2160, 2, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 2.52128, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 262144, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 2.2574, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (
  3635558, 3635567, 3636156, 3636334, 3636436, 3636500, 3636618, 3636676, 3636745,
  3636785, 3636921, 3637040, 3736795);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(3635558, 0, 11141, 1, 1),
(3635567, 0, 29849, 1, 1),
(3636334, 0, 29670, 1, 1),
(3636436, 0, 15473, 1, 1),
(3637040, 0, 5233, 1, 1),
(3636676, 0, 11460, 1, 1),
(3636618, 0, 6822, 1, 1),
(3636500, 0, 29454, 1.3, 1),
(3636156, 0, 30420, 1, 1),
(3636785, 0, 29928, 1, 1),
(3636921, 0, 30434, 1, 1),
(3736795, 0, 30428, 1, 1),
(3636745, 0, 30431, 1, 1);
DELETE FROM `creature_text` WHERE `CreatureID` IN (
  3635257, 3635567, 3636509, 3636618, 3636785, 3636922);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Probability`, `comment`) VALUES
(3635257, 0, 0, 'Give that man a raise!', 12, 100, 'Mountainfoot Miner'),
(3635257, 0, 1, 'I can still clock in for the time I was petrified, right?', 12, 100, 'Mountainfoot Miner'),
(3635257, 0, 2, 'I quit, I QUIT!', 12, 100, 'Mountainfoot Miner'),
(3635257, 0, 3, 'I''m outta here...', 12, 100, 'Mountainfoot Miner'),
(3635257, 0, 4, 'No job is worth this!', 12, 100, 'Mountainfoot Miner'),
(3635257, 0, 5, 'That was surprisingly restful.', 12, 100, 'Mountainfoot Miner'),
(3635257, 0, 6, 'The nightmare is over!', 12, 100, 'Mountainfoot Miner'),
(3635257, 0, 7, 'I''m free!', 12, 100, 'Mountainfoot Miner'),
(3635567, 0, 0, 'You see the world through Kalytha''s eyes. The students sank the Sarcen Stone in the lake, to keep it from the demons. It still lies at the bottom.', 15, 100, 'Spirit of Kalytha'),
(3636618, 0, 0, 'Warriors - the Alliance filth have betrayed us! Slay them!', 14, 100, 'Ungarl'),
(3636509, 0, 0, '%s runs off to Subject Nine!', 16, 100, 'Experimental Raptor'),
(3636785, 0, 0, 'BOOM! Now that is what I call clear skies!', 14, 100, 'Bombardier Captain Smooks'),
(3636922, 0, 0, 'Alright, alright, I am up!', 12, 100, 'Wounded Soldier'),
(3636922, 0, 1, 'The light... oh. It is only a priest.', 12, 100, 'Wounded Soldier'),
(3636922, 0, 2, 'Back to work? Really?', 12, 100, 'Wounded Soldier');
DELETE FROM `npc_text` WHERE `ID` IN (
  3635526, 3635567, 3636436, 3636618, 3636619, 3636620, 3636785, 3637040);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(3635526, '<The engine of the bulldozer shudders and howls. Something glows between the valves.>', '<The engine of the bulldozer shudders and howls. Something glows between the valves.>', 1),
(3635567, '<The shimmering vision does not acknowledge your presence. She is lost in her own world, reacting to events that played out thousands of years ago.>', '<The shimmering vision does not acknowledge your presence. She is lost in her own world, reacting to events that played out thousands of years ago.>', 1),
(3636436, 'You seek Azuregos? Bane of the Bitter Reaches? Scourge of the Bay of Storms? Lord of all magic in Azshara?$BWell, you''ve found him.$B<Azuregos appears to be smiling.>', 'You seek Azuregos? Bane of the Bitter Reaches? Scourge of the Bay of Storms? Lord of all magic in Azshara?$BWell, you''ve found him.$B<Azuregos appears to be smiling.>', 1),
(3637040, 'Do not worry young one. I knew that our arrangement was... temporary.$B$BI will be fine. You though, do not belong here. It is not yet your time. I shall aid your journey back to the realm of the living.$B$BThis one is on me.', 'Do not worry young one. I knew that our arrangement was... temporary.$B$BI will be fine. You though, do not belong here. It is not yet your time. I shall aid your journey back to the realm of the living.$B$BThis one is on me.', 1),
(3636618, 'Welcome, ally. We have much to discuss.$B$BThe beasts you call the "Horde" ravage these woods. Their terrible stone ribbon slices through our land, frightens the animals we hunt, and fills the air with noise and ash.$B$BTell me, friend. How can we Blackmaw join this "Alliance" of yours?', 'Welcome, ally. We have much to discuss.$B$BThe beasts you call the "Horde" ravage these woods. Their terrible stone ribbon slices through our land, frightens the animals we hunt, and fills the air with noise and ash.$B$BTell me, friend. How can we Blackmaw join this "Alliance" of yours?', 1),
(3636619, 'What tactic is this that you come into my home and start barking demands of my people?', 'What tactic is this that you come into my home and start barking demands of my people?', 1),
(3636620, 'Your tone enrages me, outsider. If this is what we can expect from your so-called "Alliance," we will have no part in it!', 'Your tone enrages me, outsider. If this is what we can expect from your so-called "Alliance," we will have no part in it!', 1),
(3636785, '<The captain keeps one eye on the tower and the other on a small box with a very large red button.>', '<The captain keeps one eye on the tower and the other on a small box with a very large red button.>', 1);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (
  3635526, 3635567, 3636436, 3636618, 3636619, 3636620, 3636785, 3637040);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(3635526, 3635526),
(3635567, 3635567),
(3636436, 3636436),
(3637040, 3637040),
(3636618, 3636618),
(3636619, 3636619),
(3636620, 3636620),
(3636785, 3636785);
DELETE FROM `gossip_menu_option` WHERE (`MenuID`, `OptionID`) IN (
  (3635526, 0), (3635526, 1), (3635567, 0),
  (3636436, 0), (3636618, 0), (3636618, 1),
  (3636618, 2), (3636619, 0), (3636619, 1),
  (3636620, 0), (3636620, 1), (3636620, 2),
  (3636785, 0), (3637040, 0));
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`) VALUES
(3635526, 0, 0, '<Open the engine compartment and look inside.>', 1, 1, 0),
(3635526, 1, 0, '<Fire the Blessed Flaregun and have the bulldozer exorcised.>', 1, 1, 0),
(3635567, 0, 0, '<Touch the spirit and see the world through her eyes.>', 1, 1, 0),
(3636436, 0, 0, 'Kalecgos needs you. The black dragonflight threatens Azshara. Come back to the world of the living!', 1, 1, 0),
(3637040, 0, 0, 'Please bring me back to the world of the living. (Northern Rocketway Terminus)', 1, 1, 0),
(3636618, 0, 0, 'Not so fast, bearface. First I need a foot-rub.', 1, 1, 3636619),
(3636618, 1, 0, 'What''s that smell? Is that you? Seriously...', 1, 1, 3636619),
(3636618, 2, 0, 'The Alliance demands a delivery of fresh baby with each new moon for our infant labor camps.', 1, 1, 3636619),
(3636619, 0, 0, 'Shut it, hair-vomit! Soon you will learn to submit to your gnomish overlords!', 1, 1, 3636620),
(3636619, 1, 0, 'You''d better get used to it, jerkyloins. The Alliance primarily views you as pets. Do you do tricks?', 1, 1, 3636620),
(3636620, 0, 0, 'You will have no choice once your people are enslaved by the jackbooted Alliance death squads!', 1, 1, 0),
(3636620, 1, 0, 'You keep talking, but all I hear is "Blah blah my people bathe in our own filth."', 1, 1, 0),
(3636620, 2, 0, '<Yank out his belly piercing.>', 1, 1, 0),
(3636785, 0, 0, '<Push the button!>', 1, 1, 0);
DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry`, `spell_id`) IN (
  (3635257, 56685), (3636509, 56685), (3636922, 56685));
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(3635257, 56685, 1, 0),
(3636509, 56685, 1, 0),
(3636922, 56685, 1, 0);

-- ---------------------------------------------------------------------------
-- Objects
-- ---------------------------------------------------------------------------
DELETE FROM `gameobject_template` WHERE `entry` IN (
  3714299, 3714389, 3735487, 3735488, 3735489, 3752041, 3801578);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`,
  `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`,
  `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`) VALUES
(3735488, 10, 5454, 'Surveyor''s Pole', 1, 93, 14202, 0, 3000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, ''),
(3735487, 10, 5454, 'Surveyor''s Pole', 1, 93, 14202, 0, 3000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, ''),
(3735489, 10, 5454, 'Surveyor''s Pole', 1, 93, 14202, 0, 3000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, ''),
(3714299, 22, 4396, 'Portal to Xylem''s Tower', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartGameObjectAI'),
(3714389, 22, 4396, 'Portal to Anara', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartGameObjectAI'),
(3752041, 10, 339, 'Door Buzzer', 1, 93, 14408, 0, 3000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartGameObjectAI'),
(3801578, 2, 4371, 'Wrenchmen Recruitment Poster', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '');

-- ---------------------------------------------------------------------------
-- What they do
-- ---------------------------------------------------------------------------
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
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
  `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`,
  `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`,
  `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`,
  `target_z`, `target_o`, `comment`) VALUES
(3635257, 0, 0, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3635257, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Mountainfoot Miner - On Click - Quest Credit'),
(3635257, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 16777216, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mountainfoot Miner - Linked - Not Clickable Again'),
(3635257, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 67024, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mountainfoot Miner - Linked - Get Up'),
(3635257, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mountainfoot Miner - Linked - Say Line 0'),
(3635257, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 5000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mountainfoot Miner - Linked - Despawn'),
(3635526, 0, 0, 1, 62, 0, 100, 0, 3635526, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Clubnik''s Dozer - On Gossip Option 0 - Close Gossip'),
(3635526, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 3635558, 4, 60000, 1, 0, 0, 8, 0, 0, 0, 0, 2904.4, -5030.5, 127.3, 5.5, 'Clubnik''s Dozer - Linked - Summon Ectoplasmic Exhaust'),
(3635526, 0, 2, 3, 62, 0, 100, 0, 3635526, 1, 0, 0, 0, 0, 33, 3635526, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Clubnik''s Dozer - On Gossip Option 1 - Quest Credit'),
(3635526, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Clubnik''s Dozer - Linked - Close Gossip'),
(3635567, 0, 0, 1, 62, 0, 100, 0, 3635567, 0, 0, 0, 0, 0, 33, 3635567, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Spirit of Kalytha - On Gossip Option 0 - Quest Credit'),
(3635567, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Spirit of Kalytha - Linked - Close Gossip'),
(3635567, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Spirit of Kalytha - Linked - Whisper Line 0'),
(3636436, 0, 0, 1, 62, 0, 100, 0, 3636436, 0, 0, 0, 0, 0, 15, 14390, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Spirit of Azuregos - On Gossip Option 0 - Quest Credit'),
(3636436, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Spirit of Azuregos - Linked - Close Gossip'),
(3637040, 0, 0, 1, 62, 0, 100, 0, 3637040, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Anara - On Gossip Option 0 - Close Gossip'),
(3637040, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 62, 750, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 3465.8, -6430.1, 12.2, 4.3, 'Anara - Linked - Teleport To The Northern Rocketway Terminus'),
(3714299, 1, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 62, 750, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 3984, -4780.4, 270.6, 4.9, 'Portal to Xylem''s Tower - On Use - Teleport'),
(3714389, 1, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 62, 750, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 3918.4, -4903.8, 150.4, 4.0, 'Portal to Anara - On Use - Teleport'),
(3636618, 0, 0, 3, 62, 0, 100, 0, 3636620, 0, 0, 0, 0, 0, 33, 3636618, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ungarl - On Gossip Option 0 - Quest Credit'),
(3636618, 0, 1, 3, 62, 0, 100, 0, 3636620, 1, 0, 0, 0, 0, 33, 3636618, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ungarl - On Gossip Option 1 - Quest Credit'),
(3636618, 0, 2, 3, 62, 0, 100, 0, 3636620, 2, 0, 0, 0, 0, 33, 3636618, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ungarl - On Gossip Option 2 - Quest Credit'),
(3636618, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ungarl - Linked - Close Gossip'),
(3636618, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ungarl - Linked - Say Line 0'),
(3752041, 1, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 12, 3636156, 4, 90000, 1, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Door Buzzer - On Use - Summon Mutant Goblin'),
(3636509, 0, 0, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3636509, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Experimental Raptor - On Click - Quest Credit'),
(3636509, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 16777216, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Experimental Raptor - Linked - Not Clickable Again'),
(3636509, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Experimental Raptor - Linked - Say Line 0'),
(3636509, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 2500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Experimental Raptor - Linked - Despawn'),
(3636785, 0, 0, 1, 62, 0, 100, 0, 3636785, 0, 0, 0, 0, 0, 15, 14477, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Bombardier Captain Smooks - On Gossip Option 0 - Quest Credit'),
(3636785, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Bombardier Captain Smooks - Linked - Close Gossip'),
(3636785, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Bombardier Captain Smooks - Linked - Say Line 0'),
(3636922, 0, 0, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3636922, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Wounded Soldier - On Click - Quest Credit'),
(3636922, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 16777216, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wounded Soldier - Linked - Not Clickable Again'),
(3636922, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 91, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wounded Soldier - Linked - Stand Up'),
(3636922, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wounded Soldier - Linked - Say Line 0'),
(3636922, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 5000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Wounded Soldier - Linked - Despawn'),
(3636953, 0, 0, 0, 10, 0, 100, 0, 1, 15, 3000, 3000, 1, 0, 33, 3636953, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Real Estate Bunny (Pagoda) - Player With The Flag - Quest Credit'),
(3636952, 0, 0, 0, 10, 0, 100, 0, 1, 15, 3000, 3000, 1, 0, 33, 3636952, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Real Estate Bunny (Tower) - Player With The Flag - Quest Credit'),
(3636951, 0, 0, 0, 10, 0, 100, 0, 1, 15, 3000, 3000, 1, 0, 33, 3636951, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Real Estate Bunny (Vista) - Player With The Flag - Quest Credit');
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
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`,
  `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(18, 3635257, 56685, 0, 0, 9, 0, 14194, 0, 0, 0, 'Mountainfoot Miner: Refleshification'),
(15, 3635526, 0, 0, 0, 9, 0, 14209, 0, 0, 0, 'Clubnik''s Dozer: Gunk in the Trunk'),
(15, 3635526, 0, 0, 0, 29, 0, 3635558, 60, 0, 1, 'Clubnik''s Dozer: not while an Ectoplasmic Exhaust is there'),
(15, 3635526, 1, 0, 0, 9, 0, 14423, 0, 0, 0, 'Clubnik''s Dozer: Dozercism'),
(15, 3635567, 0, 0, 0, 9, 0, 14215, 0, 0, 0, 'Spirit of Kalytha: Memories of the Dead'),
(15, 3636436, 0, 0, 0, 9, 0, 14390, 0, 0, 0, 'Spirit of Azuregos: Easy is Boring'),
(15, 3636618, 0, 0, 0, 9, 0, 14435, 0, 0, 0, 'Ungarl: The Blackmaw Doublecross'),
(15, 3636618, 1, 0, 0, 9, 0, 14435, 0, 0, 0, 'Ungarl: The Blackmaw Doublecross'),
(15, 3636618, 2, 0, 0, 9, 0, 14435, 0, 0, 0, 'Ungarl: The Blackmaw Doublecross'),
(22, 1, 3752041, 1, 0, 9, 0, 14408, 0, 0, 0, 'Door Buzzer: Nine''s Plan'),
(22, 1, 3752041, 1, 0, 29, 0, 3636156, 60, 0, 1, 'Door Buzzer: not while a Mutant Goblin is there'),
(18, 3636509, 56685, 0, 0, 9, 0, 14422, 0, 0, 0, 'Experimental Raptor: Raptor Raptor Rocket'),
(15, 3636785, 0, 0, 0, 9, 0, 14477, 0, 0, 0, 'Bombardier Captain Smooks: Push the Button!'),
(18, 3636922, 56685, 0, 0, 9, 0, 24436, 0, 0, 0, 'Wounded Soldier: Halo Drops'),
(22, 1, 3636953, 0, 0, 9, 0, 24437, 0, 0, 0, 'Real Estate: First Come, First Served'),
(22, 1, 3636952, 0, 0, 9, 0, 24437, 0, 0, 0, 'Real Estate: First Come, First Served'),
(22, 1, 3636951, 0, 0, 9, 0, 24437, 0, 0, 0, 'Real Estate: First Come, First Served');

-- ---------------------------------------------------------------------------
-- Loot
-- ---------------------------------------------------------------------------
DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`) IN (
  (3635558, 48780), (3636156, 49204));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
  `Comment`) VALUES
(3635558, 48780, 0, 100, 1, 1, 0, 1, 1, 'Ectosplatter Sample'),
(3636156, 49204, 0, 100, 1, 1, 0, 1, 1, 'Secret Rocket Plans');

-- ---------------------------------------------------------------------------
-- Places
-- ---------------------------------------------------------------------------
DELETE FROM `creature` WHERE `guid` IN (
  16480060, 16480061, 16480062, 16480063, 16480064, 16480065, 16480066, 16480067, 16480068,
  16480069, 16480070) AND `id` IN (3635567, 3636334, 3636436, 3636500, 3636618, 3636676, 3636745, 3636785, 3636921, 3637040, 3736795);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(16480060, 3635567, 750, 4930, 4930, 1, 1, 0, 2712.4, -5395.2, 107.1, 3.76, 300, 0, 0, 'Spirit of Kalytha'),
(16480061, 3636334, 750, 4930, 4930, 1, 1, 0, 4838.3, -6445, 19.85, 4.96, 300, 0, 0, 'Image of Archmage Xylem'),
(16480062, 3636436, 750, 4930, 4930, 1, 1, 0, 3911.5, -4912.3, 149.5, 1.12, 300, 0, 0, 'Spirit of Azuregos'),
(16480063, 3637040, 750, 4930, 4930, 1, 1, 0, 3925.4, -4895.4, 150.85, 3.28, 300, 0, 0, 'Anara'),
(16480064, 3636676, 750, 4930, 4930, 1, 1, 0, 4630.5, -7068.7, 112.7, 0.22, 300, 0, 0, 'Azuregos'),
(16480065, 3636618, 750, 4930, 4930, 1, 1, 0, 4278.4, -5081.1, 133.1, 5.25, 300, 0, 0, 'Ungarl'),
(16480066, 3636500, 750, 4930, 4930, 1, 1, 0, 2583.3, -5701.7, 110.5, 1.4, 300, 0, 0, 'Subject Nine'),
(16480067, 3636785, 750, 4930, 4930, 1, 1, 0, 2602.4, -4170.1, 158.8, 2.11, 300, 0, 0, 'Bombardier Captain Smooks'),
(16480068, 3636921, 750, 4930, 4930, 1, 1, 0, 3398, -5655.1, 7.3, 0.94, 300, 0, 0, 'Hort'),
(16480069, 3736795, 750, 4930, 4930, 1, 1, 0, 3477.7, -5531.4, 18.1, 0.19, 300, 0, 0, 'Ruckus'),
(16480070, 3636745, 750, 4930, 4930, 1, 1, 0, 3730.1, -5265.1, 84.3, 4.22, 300, 0, 0, 'Captain Tork');
DELETE FROM `gameobject` WHERE `guid` IN (
  16480020, 16480021, 16480022, 16480023, 16480024, 16480025) AND `id` IN (3714299, 3714389, 3752041, 3801578);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
  `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`,
  `Comment`) VALUES
(16480020, 3714299, 750, 4930, 4930, 1, 1, 4841.8, -6443.2, 19.8, 4.9, 0, 0, 0.63777, -0.77023, 120, 255, 1, 'Portal to Xylem''s Tower'),
(16480021, 3714389, 750, 4930, 4930, 1, 1, 3985.06, -4791.48, 270.4, 1.55, 0, 0, 0.69972, 0.71442, 120, 255, 1, 'Portal to Anara'),
(16480022, 3752041, 750, 4930, 4930, 1, 1, 2583.4, -5905.8, 96.3, 1.57, 0, 0, 0.70683, 0.70739, 120, 255, 1, 'Door Buzzer, Nine''s Plan'),
(16480023, 3801578, 750, 4930, 4930, 1, 1, 3606.95, -6463.52, 21.98, 3.92, 0, 0, 0.92521, -0.37945, 120, 255, 1, 'Wrenchmen Recruitment Poster'),
(16480024, 3801578, 750, 4930, 4930, 1, 1, 3470.76, -6413.2, 13.95, 5.46, 0, 0, 0.40007, -0.91648, 120, 255, 1, 'Wrenchmen Recruitment Poster'),
(16480025, 3801578, 750, 4930, 4930, 1, 1, 3539.4, -6515.19, 45.65, 3.12, 0, 0, 0.99994, 0.0108, 120, 255, 1, 'Wrenchmen Recruitment Poster');

-- ---------------------------------------------------------------------------
-- Who gives and who takes
-- ---------------------------------------------------------------------------
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN (
  (3608576, 14128), (3608586, 14435), (3635087, 14215),
  (3635087, 14216), (3635088, 14202), (3635088, 14209),
  (3635088, 14423), (3635187, 14413), (3636146, 14442),
  (3636334, 14299), (3636372, 14389), (3636436, 14390),
  (3636436, 14391), (3636500, 14408), (3636500, 14422),
  (3636676, 14392), (3636728, 14475), (3636745, 14487),
  (3636745, 24449), (3636785, 14476), (3636785, 14477),
  (3636920, 24448), (3636921, 24436), (3736795, 24437));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(3608576, 14128),
(3635088, 14202),
(3635088, 14209),
(3635088, 14423),
(3635087, 14215),
(3635087, 14216),
(3635187, 14413),
(3636334, 14299),
(3636372, 14389),
(3636436, 14390),
(3636436, 14391),
(3636676, 14392),
(3608586, 14435),
(3636146, 14442),
(3636500, 14408),
(3636500, 14422),
(3636728, 14475),
(3636785, 14476),
(3636785, 14477),
(3636921, 24436),
(3736795, 24437),
(3636920, 24448),
(3636745, 14487),
(3636745, 24449);
DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN (
  (3608576, 14127), (3608586, 14435), (3635087, 14128),
  (3635087, 14215), (3635087, 14216), (3635088, 14202),
  (3635088, 14209), (3635088, 14423), (3635091, 14194),
  (3636334, 14413), (3636436, 14389), (3636436, 14390),
  (3636500, 14408), (3636500, 14422), (3636500, 14442),
  (3636745, 14487), (3636745, 24448), (3636785, 14475),
  (3636785, 14476), (3636921, 24436), (3736795, 24437));
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(3608576, 14127),
(3635087, 14128),
(3635091, 14194),
(3635088, 14202),
(3635088, 14209),
(3635088, 14423),
(3635087, 14215),
(3635087, 14216),
(3636334, 14413),
(3636436, 14389),
(3636436, 14390),
(3608586, 14435),
(3636500, 14442),
(3636500, 14408),
(3636500, 14422),
(3636785, 14475),
(3636785, 14476),
(3636921, 24436),
(3736795, 24437),
(3636745, 24448),
(3636745, 14487);
DELETE FROM `gameobject_queststarter` WHERE (`id`, `quest`) IN (
  (3795435, 14194), (3801578, 14478));
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(3795435, 14194),
(3801578, 14478);

-- ---------------------------------------------------------------------------
-- Texts and marks on the map
-- ---------------------------------------------------------------------------
DELETE FROM `quest_offer_reward` WHERE `ID` IN (
  14127, 14128, 14194, 14202, 14209, 14215, 14216, 14389, 14390,
  14408, 14413, 14422, 14423, 14435, 14442, 14475, 14476, 14487,
  24436, 24437, 24448);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`) VALUES
(14127, '<Ag''tor squints at the parchment, turning it in the light.>$B$BNo, I can''t make sense of it either, but I don''t like what I see. Are these arcane runes?$B$BI''ll need you to deliver this to an expert.'),
(14128, 'What? Give that here, this instant! Ag''tor is correct, these are arcane runes. They''re scouting out magical sites? Experimenting with the arcane arts? This is a marked departure from thousands of years of night elven history.$B$BHmph! The idea that they will achieve any competence in this field - even those who once counted themselves among the highborne - is absurd.$B$B<Malynea puts aside the scroll dismissively, but her face is furrowed with concern.>'),
(14194, 'Ah, good. Now we can get these slackers back to work. You''ve earned a cut of the profits though - minus the usual company fees. Take your pick!'),
(14202, 'Beautiful work! Now that we know the area better, we can tear this lake a new one.'),
(14209, 'Busted ball bearings! Look at this stuff - ugh, SMELL this stuff - my poor, poor dozer!$B$B$n, I consider myself a goop expert and this here goop ain''t natural. It''s supernatural. This is ghost goop. We''re going to need more than a mechanic...'),
(14423, 'What? ...What?$B$BMargene! Oh my sweet Margene!!'),
(14215, 'You reel as the spirit''s vision fades, relieved to once again feel the earth beneath your feet and the comforting rhythm of your own quickened heart.'),
(14216, 'A Sarcen stone? That''s the stuff of legend - let me see that!$B$B$n, Sarcen stones are used to redirect the ley lines of magical energy. You realize what this means? The mages of Mennar weren''t staying behind out of misguided loyalty. They sacrificed their lives in order to create this artifact in an attempt to draw energy away from the portal through which the demons were flooding Azeroth. They were buying time for the rest of the world to fight back! History never recorded their deeds. What a discovery!'),
(14413, 'Here so soon! Lovely trip I hope. Not too nauseous or anything?$B$BThere will be much running and much jumping, so a settled stomach is of great practicality.'),
(14389, 'Azuregos! At last you''ve found him!'),
(14390, 'Azuregos has agreed to rendezvous with Kalecgos. Success!'),
(14435, 'Victory! The Blackmaw won''t know who to trust anymore.$B$BWith that delicate bit of business complete, I can orchestrate a full-on assault against those beasts without worrying about them siding with the Alliance.$B$BYou do good work, $n. Perhaps we should place you in the Horde diplomatic corps? Hah-har!'),
(14442, 'Have you come to assist me with my work? My claws are quite dexterous, but I must reluctantly confess that my arms are debilitatingly short.'),
(14408, '<The raptor snatches the paperwork in her prehensile claws and holds the schematics up to her face, clucking her pointed teeth dismissively.>$B$BThese are like the scrawling of children. Common sense precludes the routing of control hydraulics so near to the secondary stage burners! Still, this is salvageable.$B$BDo you know how to refactor fuel matrixes for pressure variations at a fixed acceleration? No? Very well, perhaps you can do something else for me while I reconfigure the rocket...'),
(14422, 'Wonderful! Exemplary work, $n! As you have no doubt surmised, my objective with regard to this rocket is to utilize it as a sort of astral cradle, an ark if you will, allowing my newly-forged race to slip the surly bonds of this ravaged planet and colonize a world to our own liking. You have been instrumental to our cause. Please accept this currency as I will be minting my own monetary units upon arrival. Farewell, $n!'),
(14475, 'Reinforcements, at last!'),
(14476, 'Sweet. Let''s torch this banana stand!'),
(24436, 'Fine job there, bud. We''ll have this beach cleaned up in no time.'),
(24437, 'Hah hah! Brilliant. Right fine job there, boy.'),
(24448, '$n! You made it in one piece, good.$B$BWe''ve got a lot of work for you to handle for us inside the ruins, but we''re sending you in with the best to take care of it. You''re working with GAMA Force now, Goblin Army: Mergers and Acquisitions. Molotov says you can handle it - that''s all I need to hear.'),
(14487, 'Hahah! It''s HUGE!$B$BWe''ll have you take it back to Uncle Bedlam as soon as everything''s cleaned up here and you''re ready to go.');
DELETE FROM `quest_request_items` WHERE `ID` IN (
  14127, 14128, 14194, 14202, 14209, 14216, 14390, 14408, 14423,
  14435, 14487);
INSERT INTO `quest_request_items` (`ID`, `CompletionText`) VALUES
(14127, 'You found something on one of the bodies, you say? Give it here!'),
(14128, 'I trust this interruption is in regards to something important?'),
(14194, 'Hey look, all your limbs are intact.'),
(14202, 'No buncha dead elves can put a stop to progress. Not on my watch!'),
(14209, 'Margene is one heck of a machine, isn''t she?'),
(14423, 'How is Margene doin''? Running like her sweet self again?'),
(14216, 'Did you discover anything at the lake? You''re soaking wet.'),
(14390, '<Azuregos glares at you.>'),
(14435, 'If our ruse pays off, $n, we will forever drive a wedge between the Alliance and the Blackmaw.'),
(14408, 'I suspect the archives are close, $N. Locate those plans!'),
(14487, 'I love it when people leave priceless artifacts just lying around.');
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
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`) VALUES
(14127, 0, -1, 750, 1260, 0, 0, 1),
(14128, 0, -1, 750, 1260, 0, 0, 1),
(14194, 0, 0, 750, 1260, 0, 0, 7),
(14194, 1, -1, 750, 1260, 0, 0, 1),
(14202, 0, 0, 750, 1260, 0, 0, 1),
(14202, 1, 1, 750, 1260, 0, 0, 1),
(14202, 2, 2, 750, 1260, 0, 0, 1),
(14202, 3, -1, 750, 1260, 0, 0, 1),
(14209, 0, 4, 750, 1260, 0, 0, 1),
(14209, 1, -1, 750, 1260, 0, 0, 1),
(14423, 0, 0, 750, 1260, 0, 0, 1),
(14423, 1, -1, 750, 1260, 0, 0, 1),
(14215, 0, 0, 750, 1260, 0, 0, 1),
(14215, 1, -1, 750, 1260, 0, 0, 1),
(14216, 0, 4, 750, 1260, 0, 0, 1),
(14216, 1, -1, 750, 1260, 0, 0, 1),
(14390, 0, 16, 750, 1260, 0, 0, 1),
(14390, 1, -1, 750, 1260, 0, 0, 1),
(14435, 0, 0, 750, 1260, 0, 0, 1),
(14435, 1, 1, 750, 1260, 0, 0, 7),
(14435, 2, 2, 750, 1260, 0, 0, 7),
(14435, 3, -1, 750, 1260, 0, 0, 1),
(14408, 0, 0, 750, 1260, 0, 0, 1),
(14408, 1, 5, 750, 1260, 0, 0, 1),
(14408, 2, -1, 750, 1260, 0, 0, 1),
(14422, 0, 0, 750, 1260, 0, 0, 7),
(14422, 1, -1, 750, 1260, 0, 0, 1),
(14476, 0, 0, 750, 1260, 0, 0, 1),
(14476, 1, 1, 750, 1260, 0, 0, 1),
(14476, 2, 2, 750, 1260, 0, 0, 1),
(14476, 3, -1, 750, 1260, 0, 0, 1),
(24436, 0, 0, 750, 1260, 0, 0, 7),
(24436, 1, -1, 750, 1260, 0, 0, 1),
(24437, 0, 0, 750, 1260, 0, 0, 1),
(24437, 1, 1, 750, 1260, 0, 0, 1),
(24437, 2, 2, 750, 1260, 0, 0, 1),
(24437, 3, -1, 750, 1260, 0, 0, 1),
(14487, 0, 4, 750, 1260, 0, 0, 7),
(14487, 1, -1, 750, 1260, 0, 0, 1);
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
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(14127, 0, 0, 2552, -4852),
(14128, 0, 0, 2922, -5010),
(14194, 0, 0, 2693, -4709),
(14194, 0, 1, 2803, -4842),
(14194, 0, 2, 2815, -4838),
(14194, 0, 3, 2921, -4752),
(14194, 0, 4, 2927, -4675),
(14194, 0, 5, 2887, -4630),
(14194, 0, 6, 2774, -4533),
(14194, 0, 7, 2764, -4540),
(14194, 1, 0, 2946, -4980),
(14202, 0, 0, 2563, -5263),
(14202, 1, 0, 2749, -5287),
(14202, 2, 0, 2637, -5434),
(14202, 3, 0, 2915, -5012),
(14209, 0, 0, 2909, -5033),
(14209, 1, 0, 2915, -5012),
(14423, 0, 0, 2909, -5033),
(14423, 1, 0, 2915, -5012),
(14215, 0, 0, 2712, -5395),
(14215, 1, 0, 2922, -5010),
(14216, 0, 0, 2612, -5334),
(14216, 1, 0, 2922, -5010),
(14390, 0, 0, 3912, -4912),
(14390, 1, 0, 3912, -4912),
(14435, 0, 0, 4278, -5081),
(14435, 1, 0, 3889, -5032),
(14435, 1, 1, 4075, -5267),
(14435, 1, 2, 4448, -5537),
(14435, 1, 3, 4669, -5416),
(14435, 1, 4, 4663, -5373),
(14435, 1, 5, 4134, -5112),
(14435, 1, 6, 3890, -5018),
(14435, 2, 0, 3897, -5073),
(14435, 2, 1, 4132, -5426),
(14435, 2, 2, 4464, -5549),
(14435, 2, 3, 4701, -5420),
(14435, 2, 4, 4663, -5345),
(14435, 2, 5, 4072, -5037),
(14435, 3, 0, 4513, -5712),
(14408, 0, 0, 2583, -5906),
(14408, 1, 0, 2583, -5906),
(14408, 2, 0, 2583, -5702),
(14422, 0, 0, 2532, -5782),
(14422, 0, 1, 2552, -5813),
(14422, 0, 2, 2593, -5818),
(14422, 0, 3, 2617, -5815),
(14422, 0, 4, 2639, -5793),
(14422, 0, 5, 2637, -5779),
(14422, 1, 0, 2583, -5702),
(14476, 0, 0, 2650, -4202),
(14476, 1, 0, 2670, -4226),
(14476, 2, 0, 2643, -4231),
(14476, 3, 0, 2602, -4170),
(24436, 0, 0, 3092, -5747),
(24436, 0, 1, 3115, -5838),
(24436, 0, 2, 3960, -5868),
(24436, 0, 3, 3940, -5737),
(24436, 0, 4, 3846, -5589),
(24436, 0, 5, 3565, -5513),
(24436, 0, 6, 3248, -5477),
(24436, 1, 0, 3398, -5655),
(24437, 0, 0, 3178, -5792),
(24437, 1, 0, 3784, -5777),
(24437, 2, 0, 3965, -5880),
(24437, 3, 0, 3478, -5531),
(14487, 0, 0, 3175, -5472),
(14487, 0, 1, 3277, -5452),
(14487, 0, 2, 3628, -5303),
(14487, 0, 3, 3537, -5121),
(14487, 0, 4, 3207, -5149),
(14487, 0, 5, 3185, -5182),
(14487, 1, 0, 3730, -5265);
