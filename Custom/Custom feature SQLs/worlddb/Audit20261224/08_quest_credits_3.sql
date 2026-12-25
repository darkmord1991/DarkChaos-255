-- 58 quests that nobody could finish (database: acore_world, 2026-12-24)
--
-- Their target was never placed, or the ride, the scene or the item that gave the credit does not exist here, so the counter
-- stayed at 0. About 17 later quests wait behind them.
--  1. Darkshore, Ashenvale and Azshara (map 750): 13885 13886 13890 13891 13892 13910 13948 14226 14310 14377 14383 14388
--     14485 24430
--  2. Mount Hyjal (map 750): 25330 25514 25519 25553 25577 25731 25764 29122 29148 29162 29165 29195 29197 29198 29200 29326,
--     and 26294 in Azshara
--  3. Deepholm, Eastern Kingdoms, Un'Goro and Tanaris, Twilight Highlands (maps 646, 751, 752, 753): 24687 24953 24974 26419
--     26532 26581 27373 27378 27448 27489 27526 27714 27789 28052 28617 28733 28744 28747 28748 28751 29361 29374 29375 209165
--  4. Found last: 26315 27154 27738. And 16 people said "Missing npc_text" to everybody: five have their old words again,
--     eleven got a new line.
--
-- Missing enemies and people stand at their old places. Rides, garden games and scenes are a talk, a click or coming near.
-- 29374, 29375 and the stink bombs are only there during Hallow's End.
-- Whoever already has 27378 (The Worldbreaker) or 209165 (Writ of Safe Passage) must drop it and take it again.
--
-- Active after a restart of the worldserver. Can be run twice. Way back: 08_quest_credits_3.revert.sql

START TRANSACTION;

-- ==========================================================================================
-- 1. Darkshore, Ashenvale and Azshara (map 750)
-- ==========================================================================================

-- 13885 In Defense of Darkshore: Orseus gives the sapling, the animals count when it is used on them (flight spells 65372 and 65373 do not exist)
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1, `ActionMenuID` = 8008200 WHERE `MenuID` = 10509 AND `OptionID` = 0;
DELETE FROM `npc_text` WHERE `ID` = 8008200;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`) VALUES
(8008200, 'The hippogryphs still tremble at every gust of wind, $n. None of them will carry a rider today.$B$BTake this Lifebringer Sapling instead. Go to the animals yourself, on foot or on your own mount, and use the sapling on each of them: eight thistle bears, eight stags and eight moonstalkers. Its magic will send them to safety.', 'The hippogryphs still tremble at every gust of wind, $n. None of them will carry a rider today.$B$BTake this Lifebringer Sapling instead. Go to the animals yourself, on foot or on your own mount, and use the sapling on each of them: eight thistle bears, eight stags and eight moonstalkers. Its magic will send them to safety.', 0, 0, 1);
DELETE FROM `gossip_menu` WHERE (`MenuID` = 8008200 AND `TextID` = 8008200);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(8008200, 8008200);
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3734392, 3734301);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3734392 AND `source_type` = 0 AND `id` IN (30)) OR (`entryorguid` = 3734301 AND `source_type` = 0 AND `id` IN (30)) OR (`entryorguid` = 3702165 AND `source_type` = 0 AND `id` IN (30)) OR (`entryorguid` = 3702237 AND `source_type` = 0 AND `id` IN (30)) OR (`entryorguid` = 3702071 AND `source_type` = 0 AND `id` IN (30)) OR (`entryorguid` = 3734318 AND `source_type` = 0 AND `id` IN (30));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3734392, 0, 30, 0, 62, 0, 100, 0, 10509, 0, 0, 0, 0, 0, 56, 46363, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Orseus - On Gossip Select - Give Lifebringer Sapling (quest 13885)'),
(3734301, 0, 30, 0, 20, 0, 100, 0, 13885, 0, 0, 0, 0, 0, 57, 46363, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Kathrena - On Quest 13885 Rewarded - Take Lifebringer Sapling'),
(3702165, 0, 30, 0, 8, 0, 100, 0, 65188, 0, 2000, 2000, 0, 0, 33, 3734323, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Grizzled Thistle Bear - On Spellhit Sapling - Credit (quest 13885)'),
(3702237, 0, 30, 0, 8, 0, 100, 0, 65188, 0, 2000, 2000, 0, 0, 33, 3734325, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonstalker Sire - On Spellhit Sapling - Credit (quest 13885)'),
(3702071, 0, 30, 0, 8, 0, 100, 0, 65188, 0, 2000, 2000, 0, 0, 33, 3734325, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonstalker Matriarch - On Spellhit Sapling - Credit (quest 13885)'),
(3734318, 0, 30, 0, 8, 0, 100, 0, 65188, 0, 2000, 2000, 0, 0, 33, 3734324, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Whitetail Stag - On Spellhit Sapling - Credit (quest 13885)');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 10509 AND `SourceEntry` = 0 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3734301 AND `SourceId` = 0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 10509, 0, 0, 0, 9, 0, 13885, 0, 0, 0, 0, 0, '', 'Orseus: sapling only with quest 13885'),
(15, 10509, 0, 0, 0, 2, 0, 46363, 1, 0, 1, 0, 0, '', 'Orseus: sapling only without one in the bags'),
(22, 31, 3734301, 0, 0, 9, 0, 13925, 0, 0, 1, 0, 0, '', 'Kathrena: the sapling stays while quest 13925 needs it');

-- 13886 Vortex: Lord Magmathar comes down to the crater floor, the Vortex carries the player there and back, his death counts
UPDATE `creature` SET `position_x` = 3170, `position_y` = -1086, `position_z` = 491.3, `orientation` = 2.356, `wander_distance` = 0, `MovementType` = 0 WHERE `id` = 3634295 AND `guid` = 16467181;
UPDATE `creature_template` SET `KillCredit1` = 3634333, `HealthModifier` = 4, `DamageModifier` = 2 WHERE `entry` = 3634295; -- one player without the powers of the Vortex can beat him
DELETE FROM `creature` WHERE `id` = 3634289 AND `guid` IN (3889110);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(3889110, 3634289, 750, 1, 1, 0, 3140, -1060, 498.9, 5.498, 120, 0, 0, 'The Vortex in the crater: way back (quest 13886)');
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1 WHERE `MenuID` = 10494 AND `OptionID` = 0;
DELETE FROM `gossip_menu_option` WHERE (`MenuID` = 10494 AND `OptionID` = 1);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(10494, 1, 0, 'Carry me back to the camp.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0);
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3634289);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3634289 AND `source_type` = 0 AND `id` IN (30, 31, 32, 33));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3634289, 0, 30, 31, 62, 0, 100, 0, 10494, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'The Vortex - On Gossip Select 0 - Close Gossip'),
(3634289, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 62, 750, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 3144, -1060, 496.8, 5.498, 'The Vortex - Linked - Teleport To Lord Magmathar (quest 13886)'),
(3634289, 0, 32, 33, 62, 0, 100, 0, 10494, 1, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'The Vortex - On Gossip Select 1 - Close Gossip'),
(3634289, 0, 33, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 62, 750, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 2495, -1311, 135.4, 4.1, 'The Vortex - Linked - Teleport Back To The Camp');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 10494 AND `SourceEntry` = 0 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 10494 AND `SourceEntry` = 1 AND `SourceId` = 0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 10494, 0, 0, 0, 9, 0, 13886, 0, 0, 0, 0, 0, '', 'The Vortex: ride only with quest 13886'),
(15, 10494, 0, 0, 0, 31, 1, 3, 3634289, 3889110, 1, 0, 0, '', 'The Vortex: ride not from the one in the crater'),
(15, 10494, 1, 0, 0, 31, 1, 3, 3634289, 3889110, 0, 0, 0, '', 'The Vortex: way back only from the one in the crater');

-- 13890 Keep the Fires Burning: Grimfang hands out the oil (no hydra drops it), the click on the fire counts
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3734122, 3634329);
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` IN (3795024, 3795683);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3734122 AND `source_type` = 0 AND `id` IN (30)) OR (`entryorguid` = 3634329 AND `source_type` = 0 AND `id` IN (30, 31));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3734122, 0, 30, 0, 19, 0, 100, 0, 13890, 0, 0, 0, 0, 0, 56, 46366, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Commander Grimfang - On Quest 13890 Accepted - Give Mystlash Hydra Oil'),
(3634329, 0, 30, 31, 10, 0, 100, 0, 2, 6, 5000, 5000, 1, 0, 33, 3734329, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Zoram''gar Lighthouse Bunny - Player At The Fire - Credit (quest 13890)'),
(3634329, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 57, 46366, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Zoram''gar Lighthouse Bunny - Linked - Take Mystlash Hydra Oil');
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3795024 AND `source_type` = 1 AND `id` IN (30, 31)) OR (`entryorguid` = 3795683 AND `source_type` = 1 AND `id` IN (30));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3795024, 1, 30, 31, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 33, 3734329, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Lighthouse Fire - On Click - Credit (quest 13890)'),
(3795024, 1, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 57, 46366, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Lighthouse Fire - Linked - Take Mystlash Hydra Oil'),
(3795683, 1, 30, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 33, 3636096, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Reactor Control Console - On Click - Credit (quest 14310)');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3634329 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3795024 AND `SourceId` = 1) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3795683 AND `SourceId` = 1);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 31, 3634329, 0, 0, 9, 0, 13890, 0, 0, 0, 0, 0, '', 'Lighthouse Bunny: only with quest 13890'),
(22, 31, 3795024, 1, 0, 9, 0, 13890, 0, 0, 0, 0, 0, '', 'Lighthouse Fire: only with quest 13890'),
(22, 31, 3795683, 1, 0, 9, 0, 14310, 0, 0, 0, 0, 0, '', 'Reactor Control Console: only with quest 14310');

-- 13891 The Devourer of Darkshore: Yoth'al stands at the lake (his summoning event has no script)
UPDATE `creature_template` SET `minlevel` = 84, `maxlevel` = 84, `exp` = 2, `HealthModifier` = 2.28168, `DamageModifier` = 2.91047, `AIName` = 'SmartAI' WHERE `entry` = 3734331;
DELETE FROM `creature` WHERE `id` = 3734331 AND `guid` IN (3889111);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(3889111, 3734331, 750, 1, 1, 0, 4809.26, 105.603, 45.5833, 5.54021, 180, 0, 0, 'Yoth''al the Devourer (quest 13891)');
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3734331 AND `source_type` = 0 AND `id` IN (30, 31, 32, 33, 34));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3734331, 0, 30, 0, 0, 0, 100, 0, 0, 0, 3400, 4700, 0, 0, 11, 9613, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Yoth''al the Devourer - In Combat - Cast Shadow Bolt'),
(3734331, 0, 31, 0, 0, 0, 100, 0, 8000, 12000, 13600, 14500, 0, 0, 11, 75073, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Yoth''al the Devourer - In Combat - Cast 75073'),
(3734331, 0, 32, 0, 0, 0, 100, 0, 8000, 9000, 24000, 27000, 0, 0, 11, 16568, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Yoth''al the Devourer - In Combat - Cast Mind Flay'),
(3734331, 0, 33, 34, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Yoth''al the Devourer - On Death - Emote'),
(3734331, 0, 34, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 20, 3895057, 30, 0, 0, 0, 0, 0, 0, 'Yoth''al the Devourer - Linked - Artifact Vanishes');
DELETE FROM `creature_text` WHERE (`CreatureID` = 3734331 AND `GroupID` = 0 AND `ID` = 0);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3734331, 0, 0, 'The artifact shatters as Yoth''al the Devourer gasps his last breath.', 16, 0, 100, 0, 0, 0, 0, 0, 'Yoth''al the Devourer - death');

-- 13892 Leave No Tracks and 13948 Stepping Up Surveillance: standing near the speakers counts, also while hidden; they say their lines
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3734406);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3734406 AND `source_type` = 0 AND `id` IN (30, 31)) OR (`entryorguid` = 3734326 AND `source_type` = 0 AND `id` IN (30, 31));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3734406, 0, 30, 0, 101, 0, 100, 0, 1, 25, 1000, 3000, 3000, 0, 33, 3734410, 0, 0, 0, 0, 0, 18, 25, 0, 0, 0, 0, 0, 0, 0, 'Foreman Balsoth - Players Within 25 Yards - Credit (quest 13892)'),
(3734406, 0, 31, 0, 101, 0, 100, 0, 1, 40, 5000, 60000, 60000, 0, 80, 373440600, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Foreman Balsoth - Players Within 40 Yards - Talk'),
(3734326, 0, 30, 0, 101, 0, 100, 0, 1, 20, 1000, 3000, 3000, 0, 33, 3734411, 0, 0, 0, 0, 0, 18, 20, 0, 0, 0, 0, 0, 0, 0, 'Doomspeaker Trevellion - Players Within 20 Yards - Credit (quest 13948)'),
(3734326, 0, 31, 0, 101, 0, 100, 0, 1, 30, 3000, 60000, 60000, 0, 80, 373432600, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Doomspeaker Trevellion - Players Within 30 Yards - Talk');
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 373440600 AND `source_type` = 9 AND `id` IN (0, 1, 2)) OR (`entryorguid` = 373432600 AND `source_type` = 9 AND `id` IN (0, 1, 2));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(373440600, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 19, 3734405, 20, 0, 0, 0, 0, 0, 0, 'Foreman Balsoth - Talk - Worker Line 1'),
(373440600, 9, 1, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Foreman Balsoth - Talk - Line 0'),
(373440600, 9, 2, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Foreman Balsoth - Talk - Line 1'),
(373432600, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Doomspeaker Trevellion - Talk - Line 0'),
(373432600, 9, 1, 0, 0, 0, 100, 0, 5500, 5500, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 3734427, 20, 0, 0, 0, 0, 0, 0, 'Doomspeaker Trevellion - Talk - Thalya Line 0'),
(373432600, 9, 2, 0, 0, 0, 100, 0, 5500, 5500, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Doomspeaker Trevellion - Talk - Line 1');
DELETE FROM `creature_text` WHERE (`CreatureID` = 3734405 AND `GroupID` = 1 AND `ID` = 0) OR (`CreatureID` = 3734406 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3734406 AND `GroupID` = 1 AND `ID` = 0) OR (`CreatureID` = 3734326 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3734326 AND `GroupID` = 1 AND `ID` = 0) OR (`CreatureID` = 3734427 AND `GroupID` = 0 AND `ID` = 0);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3734405, 1, 0, 'Why are we digging this thing up anyway, boss?', 12, 0, 100, 0, 0, 0, 0, 0, 'Twilight Worker - to Foreman Balsoth'),
(3734406, 0, 0, 'Watch your tongue, worm. You will not refer to Soggoth the Slitherer as "that thing" or you''ll find yourself eating your own heart for dinner.', 12, 0, 100, 0, 0, 0, 0, 0, 'Foreman Balsoth - to the worker'),
(3734406, 1, 0, 'Now, back to work! Your superiors are watching from the outlook above and they do not take kindly to idleness!', 12, 0, 100, 0, 0, 0, 0, 0, 'Foreman Balsoth - to the worker'),
(3734326, 0, 0, 'Our men are almost finished unearthing great Soggoth. Is the ritual ready?', 12, 0, 100, 0, 0, 0, 0, 0, 'Doomspeaker Trevellion - to Thalya'),
(3734326, 1, 0, 'Do not worry. Like I said, our men are almost done unearthing the Slithering One. They will make for a suitable -- and even voluntary -- sacrifice. Soggoth will rise!', 12, 0, 100, 0, 0, 0, 0, 0, 'Doomspeaker Trevellion - to Thalya'),
(3734427, 0, 0, 'Not quite. We shall need a great many offerings of sacrifice before the Herald of the Old Gods roams the land again.', 12, 0, 100, 0, 0, 0, 0, 0, 'Thalya the Voidcaller - to Trevellion');

-- 13910 A New Home: a hovel appears at the flag when the player gets there with the quest
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3734346);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3734346 AND `source_type` = 0 AND `id` IN (30));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3734346, 0, 30, 0, 10, 0, 100, 0, 2, 12, 60000, 60000, 1, 0, 80, 373434600, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Murloc Hovel Bunny - Player At The Flag - Build The Hovel (quest 13910)');
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 373434600 AND `source_type` = 9 AND `id` IN (0, 1));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(373434600, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 50, 186742, 60, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Murloc Hovel Bunny - Build - Summon Temporary Murloc Hut'),
(373434600, 9, 1, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 33, 3734349, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Murloc Hovel Bunny - Build - Credit (quest 13910)');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3734346 AND `SourceId` = 0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 31, 3734346, 0, 0, 9, 0, 13910, 0, 0, 0, 0, 0, '', 'Murloc Hovel Bunny: only with quest 13910');

-- 14226 Trouble Under Foot: killing a Legash demon counts like turning it into an insect
UPDATE `creature_template` SET `KillCredit1` = 3635628 WHERE `entry` IN (3606200, 3606201, 3606202);

-- 14377 Befriending Giants and 14388 Azsharite Experiment Number Two: Gormungan talks, Greely shrinks
UPDATE `creature_template` SET `npcflag` = 1, `gossip_menu_id` = 8008201 WHERE `entry` = 3636297;
DELETE FROM `gossip_menu` WHERE (`MenuID` = 8008201 AND `TextID` = 14945) OR (`MenuID` = 8008201 AND `TextID` = 14971) OR (`MenuID` = 8008202 AND `TextID` = 14946) OR (`MenuID` = 8008203 AND `TextID` = 14947) OR (`MenuID` = 8008204 AND `TextID` = 14948) OR (`MenuID` = 8008205 AND `TextID` = 14949) OR (`MenuID` = 8008206 AND `TextID` = 14950) OR (`MenuID` = 8008207 AND `TextID` = 14951) OR (`MenuID` = 8008208 AND `TextID` = 14952);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(8008201, 14945),
(8008201, 14971),
(8008202, 14946),
(8008203, 14947),
(8008204, 14948),
(8008205, 14949),
(8008206, 14950),
(8008207, 14951),
(8008208, 14952);
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1 WHERE `MenuID` = 10797 AND `OptionID` = 0;
DELETE FROM `gossip_menu_option` WHERE (`MenuID` = 8008201 AND `OptionID` = 0) OR (`MenuID` = 8008201 AND `OptionID` = 1) OR (`MenuID` = 8008202 AND `OptionID` = 0) OR (`MenuID` = 8008203 AND `OptionID` = 0) OR (`MenuID` = 8008204 AND `OptionID` = 0) OR (`MenuID` = 8008205 AND `OptionID` = 0) OR (`MenuID` = 8008206 AND `OptionID` = 0) OR (`MenuID` = 8008207 AND `OptionID` = 0);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(8008201, 0, 0, 'I brought you something to eat.', 0, 1, 1, 8008202, 0, 0, 0, '', 0, 0),
(8008201, 1, 0, 'SQUEAK!!', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(8008202, 0, 0, 'Do you know anything about azsharite?', 0, 1, 1, 8008203, 0, 0, 0, '', 0, 0),
(8008203, 0, 0, 'Those piles of blue-ish crystals we find on the ground.', 0, 1, 1, 8008204, 0, 0, 0, '', 0, 0),
(8008204, 0, 0, 'So the giants have been dropping the azsharite? But where does it come from?', 0, 1, 1, 8008205, 0, 0, 0, '', 0, 0),
(8008205, 0, 0, 'It''s ... your droppings!? And the goblins have been running around scooping it up?', 0, 1, 1, 8008206, 0, 0, 0, '', 0, 0),
(8008206, 0, 0, 'How often do you, uh, "go?"', 0, 1, 1, 8008207, 0, 0, 0, '', 0, 0),
(8008207, 0, 0, '15 to 25 years? Assistant Greely isn''t going to want to hear that!', 0, 1, 1, 8008208, 0, 0, 0, '', 0, 0);
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3636077);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3636297 AND `source_type` = 0 AND `id` IN (31, 32, 33, 34)) OR (`entryorguid` = 3636077 AND `source_type` = 0 AND `id` IN (30, 31, 32));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3636297, 0, 31, 32, 62, 0, 100, 0, 8008207, 0, 0, 0, 0, 0, 33, 3636333, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gormungan - On Last Answer - Credit (quest 14377)'),
(3636297, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 57, 49211, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gormungan - Linked - Take Mound o'' Meat'),
(3636297, 0, 33, 34, 62, 0, 100, 0, 8008201, 1, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gormungan - On Squeak - Close Gossip'),
(3636297, 0, 34, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 363629700, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gormungan - Linked - Fright (quest 14388)'),
(3636077, 0, 30, 31, 62, 0, 100, 0, 10797, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Assistant Greely - On Gossip Select - Close Gossip'),
(3636077, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Assistant Greely - Linked - Say Line 0'),
(3636077, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 85, 45675, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Assistant Greely - Linked - Shrunk On The Player (quest 14388)');
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 363629700 AND `source_type` = 9 AND `id` IN (0, 1, 2, 3));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(363629700, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gormungan - Fright - Say Line 0'),
(363629700, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3636438, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gormungan - Fright - Credit (quest 14388)'),
(363629700, 9, 2, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gormungan - Fright - Say Line 1'),
(363629700, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 45675, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gormungan - Fright - Player Grows Back');
DELETE FROM `creature_text` WHERE (`CreatureID` = 3636297 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3636297 AND `GroupID` = 1 AND `ID` = 0) OR (`CreatureID` = 3636077 AND `GroupID` = 0 AND `ID` = 0);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3636297, 0, 0, 'EeeEEEEEEKK!', 12, 0, 100, 0, 0, 0, 0, 0, 'Gormungan - squeak'),
(3636297, 1, 0, 'Oh, $n, it was just you. Please don''t scare me like that.', 12, 0, 100, 0, 0, 0, 0, 0, 'Gormungan - after the squeak'),
(3636077, 0, 0, 'Move fast! You''ll revert to regular size in no time.', 12, 0, 100, 0, 0, 0, 0, 0, 'Assistant Greely - shrunk');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 14 AND `SourceGroup` = 10797 AND `SourceEntry` = 14970 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 14 AND `SourceGroup` = 8008201 AND `SourceEntry` = 14971 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 10797 AND `SourceEntry` = 0 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008201 AND `SourceEntry` = 0 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008201 AND `SourceEntry` = 1 AND `SourceId` = 0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(14, 8008201, 14971, 0, 0, 9, 0, 14388, 0, 0, 0, 0, 0, '', 'Gormungan: puzzled text with quest 14388'),
(15, 8008201, 0, 0, 0, 9, 0, 14377, 0, 0, 0, 0, 0, '', 'Gormungan: food only with quest 14377'),
(15, 8008201, 1, 0, 0, 9, 0, 14388, 0, 0, 0, 0, 0, '', 'Gormungan: squeak only with quest 14388'),
(14, 10797, 14970, 0, 0, 9, 0, 14388, 0, 0, 0, 0, 0, '', 'Assistant Greely: shrink text with quest 14388'),
(15, 10797, 0, 0, 0, 9, 0, 14388, 0, 0, 0, 0, 0, '', 'Assistant Greely: shrink only with quest 14388');

-- 14383 The Terrible Tinkers of the Ruined Reaches: Bingham stands in the ruins, more gnomes (2 and 3 stood there, 4 and 6 are asked)
UPDATE `creature_template` SET `minlevel` = 83, `maxlevel` = 83, `exp` = 2, `HealthModifier` = 2.32722, `DamageModifier` = 2.94701 WHERE `entry` = 3636407;
DELETE FROM `creature` WHERE `id` = 3636407 AND `guid` IN (3889100);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(3889100, 3636407, 750, 1, 1, 0, 2266.56, -5569.23, 21.2302, 5.20108, 180, 0, 0, 'Bingham Gadgetspring (quest 14383)');
DELETE FROM `creature` WHERE `id` = 3636385 AND `guid` IN (3889101, 3889102, 3889103, 3889104);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(3889101, 3636385, 750, 1, 1, 1, 2269.46, -5586.44, 21.1098, 1.93641, 120, 0, 0, 'Netgun Gnome (quest 14383)'),
(3889102, 3636385, 750, 1, 1, 1, 2308.15, -5626.97, 33.1297, 0.707991, 120, 0, 0, 'Netgun Gnome (quest 14383)'),
(3889103, 3636385, 750, 1, 1, 1, 2322.28, -5734.21, 84.6031, 1.93825, 120, 0, 0, 'Netgun Gnome (quest 14383)'),
(3889104, 3636385, 750, 1, 1, 1, 2254.9, -5554.8, 21.3449, 2.56563, 120, 0, 0, 'Netgun Gnome (quest 14383)');
DELETE FROM `creature` WHERE `id` = 3636384 AND `guid` IN (3889105, 3889106, 3889107, 3889108);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(3889105, 3636384, 750, 1, 1, 1, 2280.73, -5573.44, 21.6096, 3.82227, 120, 0, 0, 'Zapper Gnome (quest 14383)'),
(3889106, 3636384, 750, 1, 1, 1, 2302.35, -5630.9, 33.0607, 5.78633, 120, 0, 0, 'Zapper Gnome (quest 14383)'),
(3889107, 3636384, 750, 1, 1, 1, 2321.4, -5735.84, 85.2568, 5.07488, 120, 0, 0, 'Zapper Gnome (quest 14383)'),
(3889108, 3636384, 750, 1, 1, 1, 2350.88, -5800.85, 106.489, 2.89579, 120, 0, 0, 'Zapper Gnome (quest 14383)');

-- 14485 Ticker Required: Ticker blows up the runestone the player stands at; every one of the ten stones now has its helper
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3636843);
DELETE FROM `creature` WHERE `id` = 3636843 AND `guid` IN (3889120, 3889121, 3889122, 3889123, 3889124, 3889125, 3889126, 3889127);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(3889120, 3636843, 750, 1, 1, 0, 3546.52, -5324.07, 134.336, 0, 300, 0, 0, 'Runestone Bunny at a stone without one (quest 14485)'),
(3889121, 3636843, 750, 1, 1, 0, 3609.67, -5265.96, 91.5898, 0, 300, 0, 0, 'Runestone Bunny at a stone without one (quest 14485)'),
(3889122, 3636843, 750, 1, 1, 0, 3483.72, -5252.43, 91.6743, 0, 300, 0, 0, 'Runestone Bunny at a stone without one (quest 14485)'),
(3889123, 3636843, 750, 1, 1, 0, 3448.75, -5365.67, 111.629, 0, 300, 0, 0, 'Runestone Bunny at a stone without one (quest 14485)'),
(3889124, 3636843, 750, 1, 1, 0, 3588.51, -5053.46, 89.9, 0, 300, 0, 0, 'Runestone Bunny at a stone without one (quest 14485)'),
(3889125, 3636843, 750, 1, 1, 0, 3452.22, -5155.18, 83.8, 0, 300, 0, 0, 'Runestone Bunny at a stone without one (quest 14485)'),
(3889126, 3636843, 750, 1, 1, 0, 3279.63, -5256.15, 85.8, 0, 300, 0, 0, 'Runestone Bunny at a stone without one (quest 14485)'),
(3889127, 3636843, 750, 1, 1, 0, 3211.77, -5352.05, 89.6, 0, 300, 0, 0, 'Runestone Bunny at a stone without one (quest 14485)');
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3636843 AND `source_type` = 0 AND `id` IN (30));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3636843, 0, 30, 0, 10, 0, 100, 0, 2, 8, 60000, 60000, 1, 0, 80, 363684300, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Runestone Bunny - Player At The Stone - Ticker (quest 14485)');
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 363684300 AND `source_type` = 9 AND `id` IN (0, 1, 2, 3, 4, 5));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(363684300, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 3636976, 3, 6000, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Runestone Bunny - Ticker - Summon Ticker'),
(363684300, 9, 1, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 5, 16, 0, 0, 0, 0, 0, 19, 3636976, 15, 0, 0, 0, 0, 0, 0, 'Runestone Bunny - Ticker - Ticker Kneels'),
(363684300, 9, 2, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 0, 0, 11, 64079, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Runestone Bunny - Ticker - Explosion'),
(363684300, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3636843, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Runestone Bunny - Ticker - Credit (quest 14485)'),
(363684300, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 20, 3799333, 12, 0, 0, 0, 0, 0, 0, 'Runestone Bunny - Ticker - Runestone Is Gone'),
(363684300, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Runestone Bunny - Ticker - Despawn');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3636843 AND `SourceId` = 0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 31, 3636843, 0, 0, 9, 0, 14485, 0, 0, 0, 0, 0, '', 'Runestone Bunny: only with quest 14485'),
(22, 31, 3636843, 0, 0, 31, 1, 3, 3636843, 16465267, 1, 0, 0, '', 'Runestone Bunny: second helper at the same stone stays quiet'),
(22, 31, 3636843, 0, 0, 31, 1, 3, 3636843, 16465268, 1, 0, 0, '', 'Runestone Bunny: second helper at the same stone stays quiet'),
(22, 31, 3636843, 0, 0, 31, 1, 3, 3636843, 16465270, 1, 0, 0, '', 'Runestone Bunny: second helper at the same stone stays quiet'),
(22, 31, 3636843, 0, 0, 31, 1, 3, 3636843, 16465394, 1, 0, 0, '', 'Runestone Bunny: second helper at the same stone stays quiet'),
(22, 31, 3636843, 0, 0, 31, 1, 3, 3636843, 16465396, 1, 0, 0, '', 'Runestone Bunny: second helper at the same stone stays quiet'),
(22, 31, 3636843, 0, 0, 31, 1, 3, 3636843, 16465398, 1, 0, 0, '', 'Runestone Bunny: second helper at the same stone stays quiet');

-- 24430 Blacken the Skies: the glaive throwers can be destroyed, the command center burns when the player gets there
UPDATE `creature_template` SET `flags_extra` = 0, `HealthModifier` = 2.4655, `DamageModifier` = 2.78528 WHERE `entry` = 3636890;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3636887);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3636887 AND `source_type` = 0 AND `id` IN (30, 31));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3636887, 0, 30, 0, 10, 0, 100, 0, 2, 45, 15000, 15000, 1, 0, 80, 363688700, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Talrendis Point Bomb Target - Player In Sight - Fire (quest 24430)'),
(3636887, 0, 31, 0, 101, 0, 100, 0, 1, 35, 3000, 3000, 3000, 0, 33, 3636906, 0, 0, 0, 0, 0, 18, 35, 0, 0, 0, 0, 0, 0, 0, 'Talrendis Point Bomb Target - Players Within 35 Yards - Credit (quest 24430)');
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 363688700 AND `source_type` = 9 AND `id` IN (0, 1, 2, 3, 4, 5, 6, 7));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(363688700, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3636906, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Talrendis Point Bomb Target - Fire - Credit (quest 24430)'),
(363688700, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 64079, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Talrendis Point Bomb Target - Fire - Explosion'),
(363688700, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 50, 191156, 14, 0, 0, 0, 0, 8, 0, 0, 0, 0, 2724.34, -3900.18, 107.994, 0, 'Talrendis Point Bomb Target - Fire - Flames 1'),
(363688700, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 50, 191156, 14, 0, 0, 0, 0, 8, 0, 0, 0, 0, 2713.06, -3899.3, 110.161, 0, 'Talrendis Point Bomb Target - Fire - Flames 2'),
(363688700, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 50, 191156, 14, 0, 0, 0, 0, 8, 0, 0, 0, 0, 2704.65, -3900.33, 122.94, 0, 'Talrendis Point Bomb Target - Fire - Flames 3'),
(363688700, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 50, 191156, 14, 0, 0, 0, 0, 8, 0, 0, 0, 0, 2710.76, -3883.28, 122.702, 0, 'Talrendis Point Bomb Target - Fire - Flames 4'),
(363688700, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 50, 191156, 14, 0, 0, 0, 0, 8, 0, 0, 0, 0, 2693.84, -3877.03, 117.805, 0, 'Talrendis Point Bomb Target - Fire - Flames 5'),
(363688700, 9, 7, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 50, 191156, 14, 0, 0, 0, 0, 8, 0, 0, 0, 0, 2707.94, -3872.11, 112.85, 0, 'Talrendis Point Bomb Target - Fire - Flames 6');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3636887 AND `SourceId` = 0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 31, 3636887, 0, 0, 9, 0, 24430, 0, 0, 0, 0, 0, '', 'Bomb Target: only with quest 24430'),
(22, 31, 3636887, 0, 0, 48, 0, 24430, 1, 0, 0, 0, 0, '', 'Bomb Target: only until the command center has counted');

-- ==========================================================================================
-- 2. Mount Hyjal (map 750), and 26294 in Azshara
-- ==========================================================================================

-- enemies at the strength of their neighbours
UPDATE `creature_template` SET `minlevel` = 113, `maxlevel` = 113, `exp` = 2, `HealthModifier` = 0.852662, `DamageModifier` = 1.25621 WHERE `entry` = 40561; -- Deep Corruptor, 25519
UPDATE `creature_template` SET `minlevel` = 119, `maxlevel` = 119, `exp` = 2, `HealthModifier` = 3.9, `DamageModifier` = 1.9, `AIName` = 'SmartAI' WHERE `entry` = 40974; -- Desperiona, 25553
UPDATE `creature_template` SET `minlevel` = 128, `maxlevel` = 128, `exp` = 2, `npcflag` = 0, `unit_flags` = 512, `HealthModifier` = 4.8, `DamageModifier` = 1.4, `AIName` = 'SmartAI' WHERE `entry` = 52383; -- Nemesis, 29122
UPDATE `creature_template` SET `minlevel` = 128, `maxlevel` = 128, `exp` = 2, `npcflag` = 0, `unit_flags` = 512, `HealthModifier` = 4.8, `DamageModifier` = 1.4, `AIName` = 'SmartAI' WHERE `entry` = 52649; -- Millagazor, 29148
UPDATE `creature_template` SET `minlevel` = 128, `maxlevel` = 128, `exp` = 2, `npcflag` = 0, `unit_flags` = 512, `HealthModifier` = 4.8, `DamageModifier` = 1.4, `AIName` = 'SmartAI' WHERE `entry` = 52749; -- Pyrachnis, 29162
UPDATE `creature_template` SET `minlevel` = 128, `maxlevel` = 128, `exp` = 2, `npcflag` = 0, `unit_flags` = 512, `HealthModifier` = 4.8, `DamageModifier` = 1.4, `AIName` = 'SmartAI' WHERE `entry` = 52766; -- Lylagar, 29165
UPDATE `creature_template` SET `minlevel` = 128, `maxlevel` = 128, `exp` = 2, `unit_flags` = 768, `AIName` = 'SmartAI' WHERE `entry` = 53014; -- Leyara, 29200: only to talk to
UPDATE `creature_template` SET `KillCredit1` = 40862 WHERE `entry` = 3640841; -- Searing Guardian, 25577
UPDATE `creature_template` SET `npcflag` = 16777216, `AIName` = 'SmartAI' WHERE `entry` = 3639453; -- Immolated Supplicant, 25330
UPDATE `creature_template` SET `KillCredit1` = 3652863 WHERE `entry` = 3652853; -- Charred Invader, 29195
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3652845; -- Malfurion, 29198
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3652903; -- Tholo, 29197
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3652906; -- Elderlimb, 29197
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3652907; -- Thisalee, 29197
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3654313; -- Thrall, 29326
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` IN (3802954, 3802955, 3803187, 3803208); -- rods, signal fires, generators

-- the shadow magic of the corruptors
DELETE FROM `creature_template_addon` WHERE `entry` = 40561;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(40561, 0, 0, 0, 0, 0, 0, '51733');

-- characters that were never brought over
DELETE FROM `creature_template` WHERE `entry` IN (3641112, 3641114, 3642671, 3642673);
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `DamageModifier`, `HealthModifier`, `AIName`) VALUES
(3641112, 'Marion Wormwing', '', 11461, 113, 113, 2, 14, 0, 1.38889, 1.14286, 1, 0, 2048, 7, 1.25621, 1.7, 'SmartAI'),
(3641114, 'Thisalee Crow', 'Druid of the Talon', 0, 128, 128, 2, 35, 0, 1, 1.14286, 2, 768, 2048, 7, 0.333, 1, 'SmartAI'),
(3642671, 'Chief Engineer', '', 0, 90, 90, 2, 35, 16777216, 1, 1.14286, 1, 512, 2048, 7, 1, 1, 'SmartAI'),
(3642673, 'Hellscream Demolisher', '', 0, 90, 90, 2, 35, 16777216, 1, 1, 1, 512, 2048, 9, 1, 1, 'SmartAI');
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3641112, 3641114, 3642671, 3642673);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(3641112, 0, 3218, 1, 1, 0),
(3641114, 0, 32254, 1, 1, 0),
(3642671, 0, 33014, 1, 1, 0),
(3642671, 1, 33015, 1, 1, 0),
(3642673, 0, 25092, 1, 1, 0);

-- spawns: 33 corruptors at the eggs, Desperiona, the four elementals, Leyara, Aggra, three engineers with their demolishers
DELETE FROM `creature` WHERE `guid` BETWEEN 3889200 AND 3889252 AND `id` IN (40561, 40974, 52383, 52649, 52749, 52766, 53014, 3654312, 3642671, 3642673);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(3889200, 40561, 750, 1, 1, 0, 4838.49, -1726.71, 1203.94, 1.36, 120, 0, 0, 'quest 25519'),
(3889201, 40561, 750, 1, 1, 0, 4836.28, -1784.74, 1189.26, 2.01, 120, 0, 0, 'quest 25519'),
(3889202, 40561, 750, 1, 1, 0, 4815.51, -1755.82, 1193.25, 0.04, 120, 0, 0, 'quest 25519'),
(3889203, 40561, 750, 1, 1, 0, 4819.59, -1802.83, 1199.19, 2.29, 120, 0, 0, 'quest 25519'),
(3889204, 40561, 750, 1, 1, 0, 4822.15, -1685.66, 1196.47, 1.78, 120, 0, 0, 'quest 25519'),
(3889205, 40561, 750, 1, 1, 0, 4795.48, -1679.84, 1189.64, 4.59, 120, 0, 0, 'quest 25519'),
(3889206, 40561, 750, 1, 1, 0, 4755.91, -1687.19, 1181.69, 4.57, 120, 0, 0, 'quest 25519'),
(3889207, 40561, 750, 1, 1, 0, 4693.69, -1725.58, 1176.62, 4.68, 120, 0, 0, 'quest 25519'),
(3889208, 40561, 750, 1, 1, 0, 4672.83, -1773.27, 1179.97, 0.62, 120, 0, 0, 'quest 25519'),
(3889209, 40561, 750, 1, 1, 0, 4651.19, -1754.11, 1182.31, 3.65, 120, 0, 0, 'quest 25519'),
(3889210, 40561, 750, 1, 1, 0, 4605.6, -1769.69, 1196.1, 1.29, 120, 0, 0, 'quest 25519'),
(3889211, 40561, 750, 1, 1, 0, 4626.45, -1789.78, 1187.98, 4.64, 120, 0, 0, 'quest 25519'),
(3889212, 40561, 750, 1, 1, 0, 4579.01, -1763.31, 1199.27, 5.4, 120, 0, 0, 'quest 25519'),
(3889213, 40561, 750, 1, 1, 0, 4565.38, -1780.69, 1200.58, 5.03, 120, 0, 0, 'quest 25519'),
(3889214, 40561, 750, 1, 1, 0, 4780.86, -1783.11, 1194.65, 3.5, 120, 0, 0, 'quest 25519'),
(3889215, 40561, 750, 1, 1, 0, 4768.67, -1729.88, 1173.39, 0.71, 120, 0, 0, 'quest 25519'),
(3889216, 40561, 750, 1, 1, 0, 4777.71, -1761.19, 1186.49, 0.18, 120, 0, 0, 'quest 25519'),
(3889217, 40561, 750, 1, 1, 0, 4728.32, -1742.98, 1168.73, 4.91, 120, 0, 0, 'quest 25519'),
(3889218, 40561, 750, 1, 1, 0, 4748.25, -1779.44, 1162.4, 5.8, 120, 0, 0, 'quest 25519'),
(3889219, 40561, 750, 1, 1, 0, 4717.72, -1712.09, 1171.41, 2.1, 120, 0, 0, 'quest 25519'),
(3889220, 40561, 750, 1, 1, 0, 4605.54, -1810.18, 1215.46, 1.42, 120, 0, 0, 'quest 25519'),
(3889221, 40561, 750, 1, 1, 0, 4583.35, -1817.67, 1229.07, 0.72, 120, 0, 0, 'quest 25519'),
(3889222, 40561, 750, 1, 1, 0, 4559.13, -2056.95, 1160.02, 5.95, 120, 0, 0, 'quest 25519'),
(3889223, 40561, 750, 1, 1, 0, 4571.85, -2032.52, 1152.85, 1.49, 120, 0, 0, 'quest 25519'),
(3889224, 40561, 750, 1, 1, 0, 4590.27, -1883.69, 1160.63, 1.76, 120, 0, 0, 'quest 25519'),
(3889225, 40561, 750, 1, 1, 0, 4570.4, -1904.14, 1163.79, 5.83, 120, 0, 0, 'quest 25519'),
(3889226, 40561, 750, 1, 1, 0, 4602.52, -1992.52, 1168.13, 3.87, 120, 0, 0, 'quest 25519'),
(3889227, 40561, 750, 1, 1, 0, 4563.35, -1957.99, 1155.88, 1.49, 120, 0, 0, 'quest 25519'),
(3889228, 40561, 750, 1, 1, 0, 4586.77, -1943.53, 1154.91, 1.87, 120, 0, 0, 'quest 25519'),
(3889229, 40561, 750, 1, 1, 0, 4550, -1975.01, 1156.93, 6.14, 120, 0, 0, 'quest 25519'),
(3889230, 40561, 750, 1, 1, 0, 4584.88, -1979.22, 1148.78, 0.42, 120, 0, 0, 'quest 25519'),
(3889231, 40561, 750, 1, 1, 0, 4618.78, -2015.74, 1156.85, 5.21, 120, 0, 0, 'quest 25519'),
(3889232, 40561, 750, 1, 1, 0, 4601.14, -2039.32, 1155.86, 0.17, 120, 0, 0, 'quest 25519'),
(3889240, 40974, 750, 1, 1, 0, 3758.62, -3231.32, 975.86, 4.67, 120, 0, 0, 'quest 25553'),
(3889241, 52383, 750, 1, 1, 0, 4634.4, -1980.45, 1193.6, 3.39, 120, 0, 0, 'quest 29122'),
(3889242, 52649, 750, 1, 1, 0, 4950, -1500, 1329.35, 2.8, 120, 0, 0, 'quest 29148'),
(3889243, 52749, 750, 1, 1, 0, 4922.66, -1487.72, 1329.06, 5.36, 120, 0, 0, 'quest 29162'),
(3889244, 52766, 750, 1, 1, 0, 4636, -2708, 1145.62, 3.3, 120, 0, 0, 'quest 29165'),
(3889245, 53014, 750, 1, 1, 0, 5236.4, -1214.72, 1376.93, 4.23, 120, 0, 0, 'quest 29200'),
(3889246, 3654312, 750, 1, 1, 0, 5343.2, -3486.2, 1569.85, 3.02, 120, 0, 0, 'quest 29326'),
(3889247, 3642671, 750, 1, 1, 0, 2452.55, -4830.99, 132.69, 1.06, 120, 0, 0, 'quest 26294'),
(3889248, 3642671, 750, 1, 1, 0, 2407.1, -4808.96, 126.95, 1.06, 120, 0, 0, 'quest 26294'),
(3889249, 3642671, 750, 1, 1, 0, 2390.7, -4790.51, 126.45, 0.31, 120, 0, 0, 'quest 26294'),
(3889250, 3642673, 750, 1, 1, 0, 2446.89, -4832.6, 131.6, 1.01, 120, 0, 0, 'quest 26294'),
(3889251, 3642673, 750, 1, 1, 0, 2402.27, -4807.13, 127.07, 0.38, 120, 0, 0, 'quest 26294'),
(3889252, 3642673, 750, 1, 1, 0, 2392.98, -4796.82, 126.88, 0.93, 120, 0, 0, 'quest 26294');

-- clicks
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (3639453, 3642671, 3642673);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(3639453, 56685, 1, 0),
(3642671, 56685, 1, 0),
(3642673, 56685, 1, 0);

-- talks: Marion Wormwing, Leyara, and Thrall's hidden option
DELETE FROM `gossip_menu` WHERE (`MenuID` = 11461 AND `TextID` = 15982) OR (`MenuID` = 11462 AND `TextID` = 15987) OR (`MenuID` = 11463 AND `TextID` = 15988) OR (`MenuID` = 11464 AND `TextID` = 15989) OR (`MenuID` = 12826 AND `TextID` = 18029) OR (`MenuID` = 12827 AND `TextID` = 18030) OR (`MenuID` = 12828 AND `TextID` = 18031);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(11461, 15982),
(11462, 15987),
(11463, 15988),
(11464, 15989),
(12826, 18029),
(12827, 18030),
(12828, 18031);
DELETE FROM `gossip_menu_option` WHERE (`MenuID` = 11461 AND `OptionID` = 1) OR (`MenuID` = 11462 AND `OptionID` = 0) OR (`MenuID` = 11463 AND `OptionID` = 0) OR (`MenuID` = 11464 AND `OptionID` = 0) OR (`MenuID` = 11464 AND `OptionID` = 1) OR (`MenuID` = 12826 AND `OptionID` = 0) OR (`MenuID` = 12827 AND `OptionID` = 0) OR (`MenuID` = 12828 AND `OptionID` = 0);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(11461, 1, 0, 'Why are you stealing eggs?', 0, 1, 1, 11462, 0, 0, 0, '', 0, 0),
(11462, 0, 0, 'Who? Who are you giving the eggs to?', 0, 1, 1, 11463, 0, 0, 0, '', 0, 0),
(11463, 0, 0, 'Brood of the Earth-Warder... you answer to a black dragon? Give me a name!', 0, 1, 1, 11464, 0, 0, 0, '', 0, 0),
(11464, 0, 0, '<Order Thisalee to kill the harpy.>', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(11464, 1, 0, '<Ask Thisalee to release the harpy.>', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(12826, 0, 0, 'Malfurion, a coward? How can you justify that?', 0, 1, 1, 12827, 0, 0, 0, '', 0, 0),
(12827, 0, 0, 'Malfurion is not here. Only me.', 0, 1, 1, 12828, 0, 0, 0, '', 0, 0),
(12828, 0, 0, 'Tauren arch druid? Do you mean Hamuul?', 0, 1, 1, 0, 0, 0, 0, '', 0, 0);
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1 WHERE `MenuID` = 12991 AND `OptionID` = 0; -- Thrall: I am ready.

-- spoken lines (Thrall's is our own, he only shows the way)
DELETE FROM `creature_text` WHERE (`CreatureID` = 3639453 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3641112 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3641114 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3641114 AND `GroupID` = 1 AND `ID` = 0) OR (`CreatureID` = 3641114 AND `GroupID` = 2 AND `ID` = 0) OR (`CreatureID` = 3641114 AND `GroupID` = 3 AND `ID` = 0) OR (`CreatureID` = 3641223 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3642671 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3642671 AND `GroupID` = 1 AND `ID` = 0) OR (`CreatureID` = 3652845 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3652903 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3652906 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3652907 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3654313 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 40974 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 52383 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 52649 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 53014 AND `GroupID` = 0 AND `ID` = 0);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3639453, 0, 0, 'I''ve been given another chance to serve? I will not fail again!', 12, 0, 100, 0, 0, 0, 0, 0, 'Immolated Supplicant, 25330'),
(3641112, 0, 0, 'Step away from there, $c!', 12, 0, 100, 0, 0, 0, 0, 0, 'Marion Wormwing, 25731'),
(3641114, 0, 0, 'Gotcha, Chickenlips! You''d best get talky, or I''ll get stabby.', 12, 0, 100, 0, 0, 0, 0, 0, 'Thisalee Crow, 25731'),
(3641114, 1, 0, 'You''re a better person than I, $n. But I suppose the harpies are just pawns here.', 12, 0, 100, 0, 0, 0, 0, 0, 'Thisalee Crow, 25731'),
(3641114, 2, 0, 'Brutal!', 12, 0, 100, 0, 0, 0, 0, 0, 'Thisalee Crow, 25731'),
(3641114, 3, 0, 'Meet me back at Aviana''s Shrine, $n!', 12, 0, 100, 0, 0, 0, 0, 0, 'Thisalee Crow, 25731'),
(3641223, 0, 0, 'Disabling the shadow cloak reveals Aviana''s Egg!', 16, 0, 100, 0, 0, 0, 0, 0, 'Shadow Cloak Control Bunny, 25764'),
(3642671, 0, 0, 'Uh oh. Um. Oops.', 12, 0, 100, 0, 0, 0, 0, 0, 'Chief Engineer, 26294'),
(3642671, 1, 0, 'Look, look, it''s okay! It''s just a tiny little glitch. See?', 12, 0, 100, 0, 0, 0, 0, 0, 'Chief Engineer, 26294'),
(3652845, 0, 0, 'Hold the line! They must not break through!', 12, 0, 100, 0, 0, 0, 0, 0, 'Malfurion Stormrage, 29198'),
(3652903, 0, 0, 'Thank you, $n. As long as we stay together, Anren and I will be fine. Go check on the others!', 12, 0, 100, 0, 0, 0, 0, 0, 'Tholo Whitehoof, 29197'),
(3652906, 0, 0, 'I can hold them off from here, $r. We will meet again at the Sanctuary of Malorne.', 12, 0, 100, 0, 0, 0, 0, 0, 'Elderlimb, 29197'),
(3652907, 0, 0, 'I can handle things from here. I''ll meet you back at the Sanctuary, $n.', 12, 0, 100, 0, 0, 0, 0, 0, 'Thisalee Crow, 29197'),
(3654313, 0, 0, 'It is time, $n. Watch closely, and when it is done, speak with Aggra. She stands close by, under the World Tree.', 12, 0, 100, 0, 0, 0, 0, 0, 'Thrall, 29326'),
(40974, 0, 0, 'What coward dares attack my young while I''m away? I will feed your entrails to my brood!', 14, 0, 100, 0, 0, 0, 0, 0, 'Desperiona, 25553'),
(52383, 0, 0, 'Little $r. You are in MY realm now!', 12, 0, 100, 0, 0, 0, 0, 0, 'Nemesis, 29122'),
(52649, 0, 0, 'Who summons Millagazor?', 14, 0, 100, 0, 0, 0, 0, 0, 'Millagazor, 29148'),
(53014, 0, 0, 'It is already determined. You have no hope... the flames shall consume all!', 12, 0, 100, 0, 0, 0, 0, 0, 'Leyara, 29200');

-- scripts
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` IN (40974, 52749, 52766) AND `id` BETWEEN 0 AND 0) OR (`source_type` = 0 AND `entryorguid` IN (52383, 52649, 3641114, 3642673) AND `id` BETWEEN 0 AND 1) OR (`source_type` = 0 AND `entryorguid` IN (-9843764, 53014, 3654313) AND `id` BETWEEN 0 AND 2) OR (`source_type` = 0 AND `entryorguid` IN (3642671) AND `id` BETWEEN 0 AND 4) OR (`source_type` = 0 AND `entryorguid` IN (3639453) AND `id` BETWEEN 0 AND 6) OR (`source_type` = 0 AND `entryorguid` IN (-9843743, -9843731, -9843687) AND `id` BETWEEN 0 AND 7) OR (`source_type` = 0 AND `entryorguid` IN (3641112) AND `id` BETWEEN 0 AND 18) OR (`source_type` = 1 AND `entryorguid` IN (3802954, 3802955, 3803187) AND `id` BETWEEN 0 AND 0) OR (`source_type` = 1 AND `entryorguid` IN (3803208) AND `id` BETWEEN 0 AND 2) OR (`source_type` = 9 AND `entryorguid` IN (8008300) AND `id` BETWEEN 0 AND 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-9843764, 0, 0, 2, 10, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 3652845, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Malfurion was reached: credit'),
(-9843764, 0, 1, 2, 26, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 3652845, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Malfurion was reached in a fight: credit'),
(-9843764, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Malfurion says the line'),
(-9843743, 0, 0, 2, 10, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 3652906, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Elderlimb was reached: credit'),
(-9843743, 0, 1, 2, 26, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 3652906, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Elderlimb was reached in a fight: credit'),
(-9843743, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652906, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Elderlimb: one more credit'),
(-9843743, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652906, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Elderlimb: one more credit'),
(-9843743, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652906, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Elderlimb: one more credit'),
(-9843743, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652906, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Elderlimb: one more credit'),
(-9843743, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652906, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Elderlimb: one more credit'),
(-9843743, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Elderlimb says the line'),
(-9843731, 0, 0, 2, 10, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 3652903, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Tholo was reached: credit'),
(-9843731, 0, 1, 2, 26, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 3652903, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Tholo was reached in a fight: credit'),
(-9843731, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652903, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Tholo: one more credit'),
(-9843731, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652903, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Tholo: one more credit'),
(-9843731, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652903, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Tholo: one more credit'),
(-9843731, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652903, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Tholo: one more credit'),
(-9843731, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652903, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Tholo: one more credit'),
(-9843731, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Tholo says the line'),
(-9843687, 0, 0, 2, 10, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 3652907, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee was reached: credit'),
(-9843687, 0, 1, 2, 26, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 3652907, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee was reached in a fight: credit'),
(-9843687, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652907, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee: one more credit'),
(-9843687, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652907, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee: one more credit'),
(-9843687, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652907, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee: one more credit'),
(-9843687, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652907, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee: one more credit'),
(-9843687, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3652907, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee: one more credit'),
(-9843687, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee says the line'),
(40974, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Desperiona yells'),
(52383, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: fights only when attacked'),
(52383, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: says the line'),
(52649, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: fights only when attacked'),
(52649, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: says the line'),
(52749, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: fights only when attacked'),
(52766, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: fights only when attacked'),
(53014, 0, 0, 1, 62, 0, 100, 0, 12828, 0, 0, 0, 0, 0, 33, 53014, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: heard out: credit'),
(53014, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(53014, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: says the line'),
(3639453, 0, 0, 1, 1, 0, 100, 1, 500, 500, 0, 0, 0, 0, 28, 73876, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: the deadly fire goes'),
(3639453, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 75, 51195, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a harmless one stays'),
(3639453, 0, 2, 3, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 16777216, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: clicked: only once'),
(3639453, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 51195, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: the fire is out'),
(3639453, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 39806, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: saved: credit'),
(3639453, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: says thanks'),
(3639453, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 5000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: gone until the respawn'),
(3641112, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 42, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: cannot be killed'),
(3641112, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: says the line'),
(3641112, 0, 2, 3, 2, 0, 100, 1, 0, 20, 0, 0, 0, 0, 33, 41169, 0, 0, 0, 0, 0, 18, 40, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: beaten: credit for being captured'),
(3641112, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 27, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: stops the fight'),
(3641112, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: friendly'),
(3641112, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: passive'),
(3641112, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: no spell runs on'),
(3641112, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 82, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: can be questioned'),
(3641112, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 3641114, 3, 120000, 0, 0, 0, 1, 0, 0, 0, 0, 1.5, 1.5, 0, 0, 'DC quest credit: Thisalee is there'),
(3641112, 0, 9, 10, 62, 0, 100, 0, 11464, 0, 0, 0, 0, 0, 33, 41170, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: questioned: credit'),
(3641112, 0, 10, 11, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(3641112, 0, 11, 12, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 19, 3641114, 20, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee answers'),
(3641112, 0, 12, 13, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 3641114, 20, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee is done'),
(3641112, 0, 13, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: dies'),
(3641112, 0, 14, 15, 62, 0, 100, 0, 11464, 1, 0, 0, 0, 0, 33, 41170, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: questioned: credit'),
(3641112, 0, 15, 16, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(3641112, 0, 16, 17, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 19, 3641114, 20, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee answers'),
(3641112, 0, 17, 18, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 3641114, 20, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee is done'),
(3641112, 0, 18, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 3000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: leaves'),
(3641114, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 21, 40, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: says the line'),
(3641114, 0, 1, 0, 38, 0, 100, 0, 1, 1, 0, 0, 0, 0, 80, 8008300, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: says goodbye'),
(3642671, 0, 0, 0, 38, 0, 100, 0, 1, 1, 5000, 5000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 21, 30, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: the demolisher was found faulty'),
(3642671, 0, 1, 2, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 16777216, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: disciplined: only once'),
(3642671, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 42675, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: disciplined: credit'),
(3642671, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: says the line'),
(3642671, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 4000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: gone until the respawn'),
(3642673, 0, 0, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 42674, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: inspected: credit'),
(3642673, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 3642671, 20, 0, 0, 0, 0, 0, 0, 'DC quest credit: the engineer notices'),
(3654313, 0, 0, 1, 62, 0, 100, 0, 12991, 0, 0, 0, 0, 0, 33, 54306, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: ceremony: credit'),
(3654313, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(3654313, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: shows the way to Aggra'),
(3802954, 1, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 33, 40544, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: rod disabled: credit'),
(3802955, 1, 0, 0, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 33, 40545, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: rod disabled: credit'),
(3803187, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 0, 12, 3641112, 4, 120000, 1, 0, 0, 7, 0, 0, 0, 0, 4, 0, 0, 0, 'DC quest credit: fire put out: Marion Wormwing comes'),
(3803208, 1, 0, 1, 64, 0, 100, 0, 1, 0, 0, 0, 0, 0, 33, 41218, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: generator disabled: credit'),
(3803208, 1, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 3641300, 3, 10000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 3.6, 0, 'DC quest credit: the egg shows for ten seconds'),
(3803208, 1, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 3641223, 20, 0, 0, 0, 0, 0, 0, 'DC quest credit: message'),
(8008300, 9, 0, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 21, 40, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee says goodbye'),
(8008300, 9, 1, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Thisalee leaves');

-- who may: only players with the quest in the log
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 18 AND `SourceGroup` IN (3639453, 3642671, 3642673) AND `SourceEntry` = 56685) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (11462, 11463, 12826, 12827, 12828, 12991) AND `SourceEntry` = 0) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11461 AND `SourceEntry` = 1) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11464 AND `SourceEntry` IN (0, 1)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` IN (1, 2) AND `SourceId` = 0 AND `SourceEntry` IN (-9843764, -9843743, -9843731, -9843687)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceId` = 1 AND `SourceEntry` IN (3802954, 3802955, 3803187, 3803208));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 3639453, 56685, 0, 0, 9, 0, 25330, 0, 0, 0, 0, 0, '', 'DC: click only with quest 25330'),
(18, 3642671, 56685, 0, 0, 9, 0, 26294, 0, 0, 0, 0, 0, '', 'DC: click only with quest 26294'),
(18, 3642673, 56685, 0, 0, 9, 0, 26294, 0, 0, 0, 0, 0, '', 'DC: click only with quest 26294'),
(15, 11461, 1, 0, 0, 9, 0, 25731, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 25731'),
(15, 11462, 0, 0, 0, 9, 0, 25731, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 25731'),
(15, 11463, 0, 0, 0, 9, 0, 25731, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 25731'),
(15, 11464, 0, 0, 0, 9, 0, 25731, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 25731'),
(15, 11464, 1, 0, 0, 9, 0, 25731, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 25731'),
(15, 12826, 0, 0, 0, 9, 0, 29200, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 29200'),
(15, 12827, 0, 0, 0, 9, 0, 29200, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 29200'),
(15, 12828, 0, 0, 0, 9, 0, 29200, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 29200'),
(15, 12991, 0, 0, 0, 9, 0, 29326, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 29326'),
(22, 1, 3802954, 1, 0, 9, 0, 25514, 0, 0, 0, 0, 0, '', 'DC: use only with quest 25514'),
(22, 1, 3802955, 1, 0, 9, 0, 25514, 0, 0, 0, 0, 0, '', 'DC: use only with quest 25514'),
(22, 1, 3803187, 1, 0, 9, 0, 25731, 0, 0, 0, 0, 0, '', 'DC: use only with quest 25731'),
(22, 1, 3803208, 1, 0, 9, 0, 25764, 0, 0, 0, 0, 0, '', 'DC: use only with quest 25764'),
(22, 1, -9843743, 0, 0, 9, 0, 29197, 0, 0, 0, 0, 0, '', 'DC: near only with quest 29197'),
(22, 1, -9843743, 0, 0, 48, 0, 29197, 0, 6, 1, 0, 0, '', 'DC: and only until Elderlimb is counted'),
(22, 2, -9843743, 0, 0, 9, 0, 29197, 0, 0, 0, 0, 0, '', 'DC: near only with quest 29197'),
(22, 2, -9843743, 0, 0, 48, 0, 29197, 0, 6, 1, 0, 0, '', 'DC: and only until Elderlimb is counted'),
(22, 1, -9843687, 0, 0, 9, 0, 29197, 0, 0, 0, 0, 0, '', 'DC: near only with quest 29197'),
(22, 1, -9843687, 0, 0, 48, 0, 29197, 1, 6, 1, 0, 0, '', 'DC: and only until Thisalee is counted'),
(22, 2, -9843687, 0, 0, 9, 0, 29197, 0, 0, 0, 0, 0, '', 'DC: near only with quest 29197'),
(22, 2, -9843687, 0, 0, 48, 0, 29197, 1, 6, 1, 0, 0, '', 'DC: and only until Thisalee is counted'),
(22, 1, -9843731, 0, 0, 9, 0, 29197, 0, 0, 0, 0, 0, '', 'DC: near only with quest 29197'),
(22, 1, -9843731, 0, 0, 48, 0, 29197, 2, 6, 1, 0, 0, '', 'DC: and only until Tholo is counted'),
(22, 2, -9843731, 0, 0, 9, 0, 29197, 0, 0, 0, 0, 0, '', 'DC: near only with quest 29197'),
(22, 2, -9843731, 0, 0, 48, 0, 29197, 2, 6, 1, 0, 0, '', 'DC: and only until Tholo is counted'),
(22, 1, -9843764, 0, 0, 9, 0, 29198, 0, 0, 0, 0, 0, '', 'DC: near only with quest 29198'),
(22, 1, -9843764, 0, 0, 48, 0, 29198, 0, 1, 1, 0, 0, '', 'DC: and only until Malfurion is counted'),
(22, 2, -9843764, 0, 0, 9, 0, 29198, 0, 0, 0, 0, 0, '', 'DC: near only with quest 29198'),
(22, 2, -9843764, 0, 0, 48, 0, 29198, 0, 1, 1, 0, 0, '', 'DC: and only until Malfurion is counted');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 3639453 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 3642671 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 3642673 AND `SourceId` = 0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 3, 3639453, 0, 0, 9, 0, 25330, 0, 0, 0, 0, 0, '', 'DC: click only with quest 25330'),
(22, 2, 3642671, 0, 0, 9, 0, 26294, 0, 0, 0, 0, 0, '', 'DC: click only with quest 26294'),
(22, 1, 3642673, 0, 0, 9, 0, 26294, 0, 0, 0, 0, 0, '', 'DC: click only with quest 26294');

-- 26294: Foreman Glibbs gives it and takes it back (Garrosh is not on this map); the quest before it has no giver
DELETE FROM `creature_questender` WHERE `id` = 3642672 AND `quest` = 26294;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(3642672, 26294);
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 26294;

-- ==========================================================================================
-- 3. Deepholm, Eastern Kingdoms, Un'Goro and Tanaris, Twilight Highlands (maps 646, 751, 752, 753)
-- ==========================================================================================

-- enemies: strength of their neighbours, credit for the right target
UPDATE `creature_template` SET `exp` = 2, `HealthModifier` = 0.35, `DamageModifier` = 0.4, `KillCredit1` = 38214 WHERE `entry` = 38213; -- Juvenile Bloodpetal, 24687: each one counts
UPDATE `creature_template` SET `minlevel` = 148, `maxlevel` = 148, `exp` = 2, `HealthModifier` = 2.9, `DamageModifier` = 1.3 WHERE `entry` = 43007; -- Shadra, 26419 and 26532

-- people and things that give a credit
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 45400; -- Fiona's Caravan, 27373, 27448 and 27489
UPDATE `creature_template` SET `faction` = 35, `unit_flags` = 33555200, `AIName` = 'SmartAI' WHERE `entry` = 45940; -- invisible marker next to Gidwin, 27526
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 43370; -- Red Mist, 26581
UPDATE `creature_template` SET `npcflag` = 16777216, `AIName` = 'SmartAI' WHERE `entry` = 46707; -- Blam Turret, 27789
UPDATE `creature_template` SET `npcflag` = 16777216, `AIName` = 'SmartAI' WHERE `entry` = 53590; -- Moat Monster, 29361
UPDATE `creature_template` SET `name` = 'Stink Bomb', `npcflag` = 16777216, `AIName` = 'SmartAI' WHERE `entry` = 52553; -- the stink bombs of 29375
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 4138925; -- Sedrick Calston, 24974
UPDATE `creature_template` SET `gossip_menu_id` = 8008410, `AIName` = 'SmartAI' WHERE `entry` = 4302920; -- Lucien Tosselwrench, 27714
UPDATE `creature_template` SET `gossip_menu_id` = 8008450, `npcflag` = 3, `AIName` = 'SmartAI' WHERE `entry` = 4153763; -- Candace Fenlow, 29374
UPDATE `creature_template` SET `gossip_menu_id` = 8008400 WHERE `entry` = 4149687; -- Brazie the Botanist, the garden quests
UPDATE `creature_template` SET `gossip_menu_id` = 8008420 WHERE `entry` = 4302941; -- Lanie Reed at Thorium Point, 28052: 5967 is the menu of the original
UPDATE `creature_template` SET `gossip_menu_id` = 8008421 WHERE `entry` = 4303305; -- Grisha at Thorium Point, 28052: 5968 is the menu of the original
UPDATE `creature_template_addon` SET `auras` = '81095 46767' WHERE `entry` = 43370; -- a red cloud, the mist had no picture
UPDATE `creature_template_addon` SET `auras` = '68571' WHERE `entry` = 52553; -- a green cloud
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (46707, 53590, 52553);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(46707, 56685, 1, 0),
(53590, 56685, 1, 0),
(52553, 56685, 1, 0);

-- spawns: six caravans, Fiona at two towers, Tarenar at Northpass Tower, the marker, Shadra, four moat monsters, 16 stink bombs, 19 packs of three lashers
DELETE FROM `creature` WHERE `guid` BETWEEN 3889400 AND 3889487 AND `id` IN (38213, 43007, 45400, 45940, 52553, 53590, 3645417, 3645729);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(3889400, 45400, 751, 1, 1, 0, 1915.03, -2641.71, 59.7066, 5.86431, 120, 0, 0, 'quests 27373 27448 27489'),
(3889401, 45400, 751, 1, 1, 0, 1842.35, -3698.6, 158.769, 6.26573, 120, 0, 0, 'quests 27373 27448 27489'),
(3889402, 45400, 751, 1, 1, 0, 2274.41, -4424.78, 111.814, 6.26573, 120, 0, 0, 'quests 27373 27448 27489'),
(3889403, 45400, 751, 1, 1, 0, 2556.2, -4768.71, 106.076, 6.26573, 120, 0, 0, 'quests 27373 27448 27489'),
(3889404, 45400, 751, 1, 1, 0, 3163.43, -4327.63, 132.83, 6.26573, 120, 0, 0, 'quests 27373 27448 27489'),
(3889405, 45400, 751, 1, 1, 0, 2311, -5254.91, 81.8869, 0, 120, 0, 0, 'quests 27373 27448 27489'),
(3889406, 3645417, 751, 1, 1, 0, 1844.85, -3692.72, 158.708, 3.98634, 120, 0, 0, 'quest 27373'),
(3889407, 3645417, 751, 1, 1, 0, 2277.73, -4422.13, 111.741, 2.76431, 120, 0, 0, 'quest 27448'),
(3889408, 3645729, 751, 1, 1, 0, 3163, -4321, 131.72, 0.9, 120, 0, 0, 'quest 27489'),
(3889409, 45940, 751, 1, 1, 0, 3006.62, -3439.15, 149.709, 0, 120, 0, 0, 'quest 27526'),
(3889410, 43007, 751, 1, 1, 0, -320.29, -2897.85, 78.06, 5.9, 180, 0, 0, 'quests 26419 26532'),
(3889411, 53590, 751, 1, 1, 0, 1762.02, 217.955, 51.98, 5.55906, 120, 0, 0, 'quest 29361'),
(3889412, 53590, 751, 1, 1, 0, 1753.42, 213.187, 51.98, 3.15181, 120, 0, 0, 'quest 29361'),
(3889413, 53590, 751, 1, 1, 0, 1756.76, 250.759, 51.98, 4.70218, 120, 0, 0, 'quest 29361'),
(3889414, 53590, 751, 1, 1, 0, 1750.93, 266.976, 51.98, 5.83158, 120, 0, 0, 'quest 29361'),
(3889415, 52553, 751, 1, 1, 0, 1539.5, 200.251, -62.1814, 0, 60, 0, 0, 'quest 29375 Hallows End'),
(3889416, 52553, 751, 1, 1, 0, 1541.12, 214.052, -62.1769, 1.1, 60, 0, 0, 'quest 29375 Hallows End'),
(3889417, 52553, 751, 1, 1, 0, 1543.75, 233.451, -62.178, 2.2, 60, 0, 0, 'quest 29375 Hallows End'),
(3889418, 52553, 751, 1, 1, 0, 1509.57, 284.851, -62.1717, 3.3, 60, 0, 0, 'quest 29375 Hallows End'),
(3889419, 52553, 751, 1, 1, 0, 1554.91, 331.238, -62.1373, 4.4, 60, 0, 0, 'quest 29375 Hallows End'),
(3889420, 52553, 751, 1, 1, 0, 1590.25, 291.563, -62.1778, 5.5, 60, 0, 0, 'quest 29375 Hallows End'),
(3889421, 52553, 751, 1, 1, 0, 1632.5, 325.526, -62.1627, 0.32, 60, 0, 0, 'quest 29375 Hallows End'),
(3889422, 52553, 751, 1, 1, 0, 1650.58, 282.252, -62.181, 1.42, 60, 0, 0, 'quest 29375 Hallows End'),
(3889423, 52553, 751, 1, 1, 0, 1666.59, 278.663, -61.6819, 2.52, 60, 0, 0, 'quest 29375 Hallows End'),
(3889424, 52553, 751, 1, 1, 0, 1709.98, 235.592, -62.1777, 3.62, 60, 0, 0, 'quest 29375 Hallows End'),
(3889425, 52553, 751, 1, 1, 0, 1659.3, 209.548, -62.18, 4.72, 60, 0, 0, 'quest 29375 Hallows End'),
(3889426, 52553, 751, 1, 1, 0, 1638.64, 184.236, -62.1784, 5.82, 60, 0, 0, 'quest 29375 Hallows End'),
(3889427, 52553, 751, 1, 1, 0, 1654.88, 185.894, -61.9054, 0.64, 60, 0, 0, 'quest 29375 Hallows End'),
(3889428, 52553, 751, 1, 1, 0, 1664.16, 74.5907, -62.1888, 1.74, 60, 0, 0, 'quest 29375 Hallows End'),
(3889429, 52553, 751, 1, 1, 0, 1577.82, 59.8228, -62.1757, 2.84, 60, 0, 0, 'quest 29375 Hallows End'),
(3889430, 52553, 751, 1, 1, 0, 1587.45, 66.1047, -62.1757, 3.94, 60, 0, 0, 'quest 29375 Hallows End'),
(3889431, 38213, 752, 1, 1, 0, -6861.26, -1911.16, -271.52, 0, 120, 4, 1, 'quest 24687'),
(3889432, 38213, 752, 1, 1, 0, -6866.51, -1908.13, -272.6, 2.09, 120, 4, 1, 'quest 24687'),
(3889433, 38213, 752, 1, 1, 0, -6866.51, -1914.19, -272.03, 4.19, 120, 4, 1, 'quest 24687'),
(3889434, 38213, 752, 1, 1, 0, -7048.19, -2278.53, -269.81, 0.6, 120, 4, 1, 'quest 24687'),
(3889435, 38213, 752, 1, 1, 0, -7054.24, -2279.0, -269.75, 2.69, 120, 4, 1, 'quest 24687'),
(3889436, 38213, 752, 1, 1, 0, -7050.81, -2284.0, -269.63, 4.79, 120, 4, 1, 'quest 24687'),
(3889437, 38213, 752, 1, 1, 0, -6956.33, -2205.39, -271.31, 1.2, 120, 4, 1, 'quest 24687'),
(3889438, 38213, 752, 1, 1, 0, -6961.06, -2209.18, -271.38, 3.29, 120, 4, 1, 'quest 24687'),
(3889439, 38213, 752, 1, 1, 0, -6955.41, -2211.38, -271.92, 5.39, 120, 4, 1, 'quest 24687'),
(3889440, 38213, 752, 1, 1, 0, -7021.74, -2242.84, -270.87, 1.8, 120, 4, 1, 'quest 24687'),
(3889441, 38213, 752, 1, 1, 0, -7023.49, -2248.64, -271.11, 3.89, 120, 4, 1, 'quest 24687'),
(3889442, 38213, 752, 1, 1, 0, -7017.59, -2247.27, -271.3, 5.99, 120, 4, 1, 'quest 24687'),
(3889443, 38213, 752, 1, 1, 0, -6918.8, -2169.07, -271.53, 2.4, 120, 4, 1, 'quest 24687'),
(3889444, 38213, 752, 1, 1, 0, -6916.98, -2174.85, -271.77, 4.49, 120, 4, 1, 'quest 24687'),
(3889445, 38213, 752, 1, 1, 0, -6912.88, -2170.38, -271.91, 0.31, 120, 4, 1, 'quest 24687'),
(3889446, 38213, 752, 1, 1, 0, -6971.56, -2156.54, -273.43, 3, 120, 4, 1, 'quest 24687'),
(3889447, 38213, 752, 1, 1, 0, -6966.8, -2160.28, -273.19, 5.09, 120, 4, 1, 'quest 24687'),
(3889448, 38213, 752, 1, 1, 0, -6965.94, -2154.28, -273.47, 0.91, 120, 4, 1, 'quest 24687'),
(3889449, 38213, 752, 1, 1, 0, -7077.3, -2244.09, -271.58, 3.6, 120, 4, 1, 'quest 24687'),
(3889450, 38213, 752, 1, 1, 0, -7071.25, -2244.48, -271.69, 5.69, 120, 4, 1, 'quest 24687'),
(3889451, 38213, 752, 1, 1, 0, -7073.93, -2239.05, -271.75, 1.51, 120, 4, 1, 'quest 24687'),
(3889452, 38213, 752, 1, 1, 0, -7094.66, -2293.94, -268.68, 4.2, 120, 4, 1, 'quest 24687'),
(3889453, 38213, 752, 1, 1, 0, -7089.44, -2290.85, -268.58, 0.01, 120, 4, 1, 'quest 24687'),
(3889454, 38213, 752, 1, 1, 0, -7094.72, -2287.88, -268.04, 2.11, 120, 4, 1, 'quest 24687'),
(3889455, 38213, 752, 1, 1, 0, -7075.69, -2312.73, -266.82, 4.8, 120, 4, 1, 'quest 24687'),
(3889456, 38213, 752, 1, 1, 0, -7073.13, -2307.23, -268.03, 0.61, 120, 4, 1, 'quest 24687'),
(3889457, 38213, 752, 1, 1, 0, -7079.17, -2307.76, -268.05, 2.71, 120, 4, 1, 'quest 24687'),
(3889458, 38213, 752, 1, 1, 0, -6944.32, -1957.57, -269.81, 5.4, 120, 4, 1, 'quest 24687'),
(3889459, 38213, 752, 1, 1, 0, -6945.31, -1951.59, -269.39, 1.21, 120, 4, 1, 'quest 24687'),
(3889460, 38213, 752, 1, 1, 0, -6949.99, -1955.44, -269.23, 3.31, 120, 4, 1, 'quest 24687'),
(3889461, 38213, 752, 1, 1, 0, -6914.03, -2099.95, -272.05, 6, 120, 4, 1, 'quest 24687'),
(3889462, 38213, 752, 1, 1, 0, -6918.22, -2095.57, -272.05, 1.81, 120, 4, 1, 'quest 24687'),
(3889463, 38213, 752, 1, 1, 0, -6919.92, -2101.39, -272.06, 3.91, 120, 4, 1, 'quest 24687'),
(3889464, 38213, 752, 1, 1, 0, -7153.09, -2250.81, -268.67, 0.32, 120, 4, 1, 'quest 24687'),
(3889465, 38213, 752, 1, 1, 0, -7159.03, -2249.56, -270.1, 2.41, 120, 4, 1, 'quest 24687'),
(3889466, 38213, 752, 1, 1, 0, -7157.14, -2255.33, -269.58, 4.51, 120, 4, 1, 'quest 24687'),
(3889467, 38213, 752, 1, 1, 0, -6906.93, -2049.67, -271.21, 0.92, 120, 4, 1, 'quest 24687'),
(3889468, 38213, 752, 1, 1, 0, -6912.53, -2051.99, -271.47, 3.01, 120, 4, 1, 'quest 24687'),
(3889469, 38213, 752, 1, 1, 0, -6907.72, -2055.68, -271.16, 5.11, 120, 4, 1, 'quest 24687'),
(3889470, 38213, 752, 1, 1, 0, -6983.72, -2118.76, -271.31, 1.52, 120, 4, 1, 'quest 24687'),
(3889471, 38213, 752, 1, 1, 0, -6987.03, -2123.83, -270.88, 3.61, 120, 4, 1, 'quest 24687'),
(3889472, 38213, 752, 1, 1, 0, -6980.98, -2124.16, -271.1, 5.71, 120, 4, 1, 'quest 24687'),
(3889473, 38213, 752, 1, 1, 0, -6906.9, -2039.22, -270.82, 2.12, 120, 4, 1, 'quest 24687'),
(3889474, 38213, 752, 1, 1, 0, -6906.76, -2045.28, -270.96, 4.21, 120, 4, 1, 'quest 24687'),
(3889475, 38213, 752, 1, 1, 0, -6901.58, -2042.13, -270.62, 0.03, 120, 4, 1, 'quest 24687'),
(3889476, 38213, 752, 1, 1, 0, -6626.53, -2084.72, -270.98, 2.72, 120, 4, 1, 'quest 24687'),
(3889477, 38213, 752, 1, 1, 0, -6622.99, -2089.64, -272.04, 4.81, 120, 4, 1, 'quest 24687'),
(3889478, 38213, 752, 1, 1, 0, -6620.5, -2084.12, -272.3, 0.63, 120, 4, 1, 'quest 24687'),
(3889479, 38213, 752, 1, 1, 0, -6884.45, -1857.52, -270.08, 3.32, 120, 4, 1, 'quest 24687'),
(3889480, 38213, 752, 1, 1, 0, -6878.75, -1859.59, -270.33, 5.41, 120, 4, 1, 'quest 24687'),
(3889481, 38213, 752, 1, 1, 0, -6879.81, -1853.62, -270.54, 1.23, 120, 4, 1, 'quest 24687'),
(3889482, 38213, 752, 1, 1, 0, -6947.91, -1725.66, -272.06, 3.92, 120, 4, 1, 'quest 24687'),
(3889483, 38213, 752, 1, 1, 0, -6942.04, -1724.15, -272.12, 6.01, 120, 4, 1, 'quest 24687'),
(3889484, 38213, 752, 1, 1, 0, -6946.28, -1719.82, -272.12, 1.83, 120, 4, 1, 'quest 24687'),
(3889485, 38213, 752, 1, 1, 0, -6773.43, -2055.86, -270.39, 4.52, 120, 4, 1, 'quest 24687'),
(3889486, 38213, 752, 1, 1, 0, -6769.44, -2051.3, -270.34, 0.33, 120, 4, 1, 'quest 24687'),
(3889487, 38213, 752, 1, 1, 0, -6775.38, -2050.12, -270.37, 2.43, 120, 4, 1, 'quest 24687');

-- the stink bombs are there during Hallow's End only (event 12)
DELETE FROM `game_event_creature` WHERE `eventEntry` = 12 AND `guid` BETWEEN 3889415 AND 3889430;
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(12, 3889415),
(12, 3889416),
(12, 3889417),
(12, 3889418),
(12, 3889419),
(12, 3889420),
(12, 3889421),
(12, 3889422),
(12, 3889423),
(12, 3889424),
(12, 3889425),
(12, 3889426),
(12, 3889427),
(12, 3889428),
(12, 3889429),
(12, 3889430);

-- talks
DELETE FROM `npc_text` WHERE `ID` IN (8008411, 8008412, 8008413, 8008450);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`) VALUES
(8008411, 'I was so angry that I started to grow. Taller than the houses, taller than the hills! Up and up I went, until my head stuck in the clouds.', 'I was so angry that I started to grow. Taller than the houses, taller than the hills! Up and up I went, until my head stuck in the clouds.', 0, 0, 1),
(8008412, 'So I looked behind the first cloud. No dragon. I looked behind the second, and the third. Five clouds I swatted out of the sky, and every one of them shook!', 'So I looked behind the first cloud. No dragon. I looked behind the second, and the third. Five clouds I swatted out of the sky, and every one of them shook!', 0, 0, 1),
(8008413, 'And there he was, behind the last one, trembling like a wet kitten: Deathwing! I hit him so hard that he fell down right here and left this scar in the ground.$B$BThat, $n, is the real story.', 'And there he was, behind the last one, trembling like a wet kitten: Deathwing! I hit him so hard that he fell down right here and left this scar in the ground.$B$BThat, $n, is the real story.', 0, 0, 1),
(8008450, 'Happy Hallow''s End! My sister keeps the brooms, and I keep the stink bombs. Stormwind won''t smell the same for a year.', 'Happy Hallow''s End! My sister keeps the brooms, and I keep the stink bombs. Stormwind won''t smell the same for a year.', 0, 0, 1);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (12035, 8008400, 8008410, 8008411, 8008412, 8008413, 8008420, 8008421, 8008450);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(12035, 16865),
(8008400, 17706),
(8008410, 17140),
(8008411, 8008411),
(8008412, 8008412),
(8008413, 8008413),
(8008420, 7122),
(8008421, 7123),
(8008450, 8008450);
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (12035, 8008400, 8008410, 8008411, 8008412, 8008420, 8008421, 8008450);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(12035, 0, 0, 'Ride Fiona''s Caravan to Crown Guard Tower.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(12035, 1, 0, 'Ride Fiona''s Caravan to Light''s Shield Tower.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(12035, 2, 0, 'Ride Fiona''s Caravan to Northpass Tower.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(8008400, 0, 0, 'I will help you fight off the zombies.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(8008400, 1, 0, 'Let''s plant the sunflowers and the spitters.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(8008400, 2, 0, 'Let''s block them with your rocknuts.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(8008400, 3, 0, 'Let''s set up the pumpkin bombs.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(8008400, 4, 0, 'I am ready for Warden Stillwater.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(8008400, 5, 0, 'Let''s fight off another wave.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(8008410, 0, 0, 'How did it really happen, Lucien?', 0, 1, 1, 8008411, 0, 0, 0, '', 0, 0),
(8008411, 0, 0, 'And then?', 0, 1, 1, 8008412, 0, 0, 0, '', 0, 0),
(8008412, 0, 0, 'Did you find Deathwing?', 0, 1, 1, 8008413, 0, 0, 0, '', 0, 0),
(8008420, 0, 0, 'I need the Brotherhood Flying Machine. Take me down to the Slag Pit.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(8008421, 0, 0, 'I need the Brotherhood Flying Machine. Take me down to the Slag Pit.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(8008450, 0, 0, 'Give me a broom and the stink bombs. I am ready to fly over Stormwind!', 0, 1, 1, 0, 0, 0, 0, '', 0, 0);
DELETE FROM `creature_text` WHERE `GroupID` = 0 AND `CreatureID` IN (4211811, 4149687, 46707, 4138925, 3616226, 4153763);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(4211811, 0, 0, 'The swarmer crawls into the hive... deeper... deeper... BOOM! No more bugs down there, $n.', 15, 0, 100, 0, 0, 0, 0, 0, 'DC quest credit'),
(4149687, 0, 0, 'That was the last of them! The garden is safe, $n.', 15, 0, 100, 0, 0, 0, 0, 0, 'DC quest credit'),
(46707, 0, 0, 'You hold the turret through four waves of troggs.', 42, 0, 100, 0, 0, 0, 0, 0, 'DC quest credit'),
(4138925, 0, 0, 'You brought it! Finally somebody who listens to me.', 15, 0, 100, 0, 0, 0, 0, 0, 'DC quest credit'),
(3616226, 0, 0, 'Field Marshal Chambers has signed your writ, $n. Take it to Dispatch Commander Metz.', 15, 0, 100, 0, 0, 0, 0, 0, 'DC quest credit'),
(4153763, 0, 0, 'What a flight! Not one street of Stormwind was left out.', 15, 0, 100, 0, 0, 0, 0, 0, 'DC quest credit');

-- scripts
UPDATE `smart_scripts` SET `event_param3` = 10 WHERE `entryorguid` = 38923 AND `source_type` = 0 AND `id` = 1; -- the leashed murloc: 2 yards from Sedrick were never reached
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` = 43370 AND `id` IN (0)) OR (`source_type` = 0 AND `entryorguid` = 45400 AND `id` IN (0, 1, 2, 3, 4, 5, 6, 7, 8)) OR (`source_type` = 0 AND `entryorguid` = 45940 AND `id` IN (0)) OR (`source_type` = 0 AND `entryorguid` = 46707 AND `id` IN (0, 1, 2, 3, 4)) OR (`source_type` = 0 AND `entryorguid` = 48051 AND `id` IN (30)) OR (`source_type` = 0 AND `entryorguid` = 52553 AND `id` IN (0, 1)) OR (`source_type` = 0 AND `entryorguid` = 53590 AND `id` IN (0, 1)) OR (`source_type` = 0 AND `entryorguid` = 3616226 AND `id` IN (30, 31)) OR (`source_type` = 0 AND `entryorguid` = 4101543 AND `id` IN (30, 31)) OR (`source_type` = 0 AND `entryorguid` = 4101544 AND `id` IN (30, 31)) OR (`source_type` = 0 AND `entryorguid` = 4138925 AND `id` IN (0, 1)) OR (`source_type` = 0 AND `entryorguid` = 4149687 AND `id` IN (30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50)) OR (`source_type` = 0 AND `entryorguid` = 4153763 AND `id` IN (0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26)) OR (`source_type` = 0 AND `entryorguid` = 4211811 AND `id` IN (30, 31)) OR (`source_type` = 0 AND `entryorguid` = 4302920 AND `id` IN (0, 1, 2, 3, 4, 5, 6)) OR (`source_type` = 0 AND `entryorguid` = 4302941 AND `id` IN (30, 31, 32)) OR (`source_type` = 0 AND `entryorguid` = 4303305 AND `id` IN (30, 31, 32)) OR (`source_type` = 9 AND `entryorguid` = 3892300 AND `id` IN (0, 1)) OR (`source_type` = 9 AND `entryorguid` = 3892301 AND `id` IN (0));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(43370, 0, 0, 0, 10, 0, 100, 0, 2, 8, 1000, 1000, 1, 0, 33, 43370, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: walked into the red mist: credit'),
(45400, 0, 0, 1, 62, 0, 100, 0, 12035, 0, 0, 0, 0, 0, 33, 45400, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: caravan boarded: credit'),
(45400, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(45400, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 62, 751, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 1850, -3694.5, 158.75, 2.8, 'DC quest credit: arrives at Crown Guard Tower'),
(45400, 0, 3, 4, 62, 0, 100, 0, 12035, 1, 0, 0, 0, 0, 33, 45400, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: caravan boarded: credit'),
(45400, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(45400, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 62, 751, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 2282, -4424, 111.85, 2.7, 'DC quest credit: arrives at Light''s Shield Tower'),
(45400, 0, 6, 7, 62, 0, 100, 0, 12035, 2, 0, 0, 0, 0, 33, 45400, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: caravan boarded: credit'),
(45400, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(45400, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 62, 751, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 3168, -4319, 131.7, 3.6, 'DC quest credit: arrives at Northpass Tower'),
(45940, 0, 0, 0, 10, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 45940, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Gidwin found: credit'),
(46707, 0, 0, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 46737, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: wave 1'),
(46707, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 46738, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: wave 2'),
(46707, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 46739, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: wave 3'),
(46707, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 46740, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: wave 4'),
(46707, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: his line'),
(48051, 0, 30, 0, 19, 0, 100, 0, 27378, 0, 0, 0, 0, 0, 33, 48161, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: The Worldbreaker accepted: credit (the scene is not shown)'),
(52553, 0, 0, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 52553, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: stink bomb removed: credit'),
(52553, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: gone until its respawn'),
(53590, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 53592, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: fed: credit'),
(53590, 0, 1, 0, 8, 0, 100, 0, 99508, 0, 0, 0, 0, 0, 33, 53592, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: hit by a Bloated Frog: credit'),
(3616226, 0, 30, 31, 19, 0, 100, 0, 209165, 0, 0, 0, 0, 0, 33, 16254, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: Writ of Safe Passage accepted: signed'),
(3616226, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: his line'),
(4101543, 0, 30, 31, 8, 0, 100, 0, 73108, 0, 0, 0, 0, 0, 33, 38923, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: murloc on the leash: credit'),
(4101543, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 38923, 3, 600000, 0, 0, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a tame one follows'),
(4101544, 0, 30, 31, 8, 0, 100, 0, 73108, 0, 0, 0, 0, 0, 33, 38923, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: murloc on the leash: credit'),
(4101544, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 38923, 3, 600000, 0, 0, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a tame one follows'),
(4138925, 0, 0, 1, 10, 0, 100, 0, 2, 8, 1000, 1000, 1, 0, 33, 38887, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: back with the murloc: credit'),
(4138925, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: his line'),
(4149687, 0, 30, 31, 62, 0, 100, 0, 8008400, 0, 0, 0, 0, 0, 33, 49189, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: garden defended: credit'),
(4149687, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(4149687, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: his line'),
(4149687, 0, 33, 34, 62, 0, 100, 0, 8008400, 1, 0, 0, 0, 0, 33, 49542, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: garden defended: credit'),
(4149687, 0, 34, 35, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(4149687, 0, 35, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: his line'),
(4149687, 0, 36, 37, 62, 0, 100, 0, 8008400, 2, 0, 0, 0, 0, 33, 49553, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: garden defended: credit'),
(4149687, 0, 37, 38, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 49553, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: garden defended: credit'),
(4149687, 0, 38, 39, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(4149687, 0, 39, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: his line'),
(4149687, 0, 40, 41, 62, 0, 100, 0, 8008400, 3, 0, 0, 0, 0, 33, 49561, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: garden defended: credit'),
(4149687, 0, 41, 42, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 49561, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: garden defended: credit'),
(4149687, 0, 42, 43, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(4149687, 0, 43, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: his line'),
(4149687, 0, 44, 45, 62, 0, 100, 0, 8008400, 4, 0, 0, 0, 0, 33, 49627, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: garden defended: credit'),
(4149687, 0, 45, 46, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(4149687, 0, 46, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: his line'),
(4149687, 0, 47, 48, 62, 0, 100, 0, 8008400, 5, 0, 0, 0, 0, 33, 49626, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: garden defended: credit'),
(4149687, 0, 48, 49, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 49626, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: garden defended: credit'),
(4149687, 0, 49, 50, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(4149687, 0, 50, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: his line'),
(4153763, 0, 0, 1, 62, 0, 100, 0, 8008450, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 9, 10, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 10, 11, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 11, 12, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 12, 13, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 13, 14, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 14, 15, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 15, 16, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 16, 17, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 17, 18, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 18, 19, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 19, 20, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 20, 21, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 21, 22, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 22, 23, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 23, 24, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 24, 25, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 51833, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: a stink bomb dropped: credit'),
(4153763, 0, 25, 26, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(4153763, 0, 26, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: his line'),
(4211811, 0, 30, 31, 62, 0, 100, 0, 4206646, 0, 0, 0, 0, 0, 33, 38996, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: the hive is gone: credit'),
(4211811, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: his line'),
(4302920, 0, 0, 0, 62, 0, 100, 0, 8008410, 0, 0, 0, 0, 0, 33, 47080, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: story: he grows'),
(4302920, 0, 1, 2, 62, 0, 100, 0, 8008411, 0, 0, 0, 0, 0, 33, 47097, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: story: the clouds'),
(4302920, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 47097, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: story: the clouds'),
(4302920, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 47097, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: story: the clouds'),
(4302920, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 47097, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: story: the clouds'),
(4302920, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 47097, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: story: the clouds'),
(4302920, 0, 6, 0, 62, 0, 100, 0, 8008412, 0, 0, 0, 0, 0, 33, 47103, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: story: Deathwing'),
(4302941, 0, 30, 31, 62, 0, 100, 0, 8008420, 0, 0, 0, 0, 0, 33, 47467, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: flying machine: credit'),
(4302941, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(4302941, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 62, 753, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, -7108.5, -1202.6, 324.6, 3.18, 'DC quest credit: lands next to Mountain-Lord Rendan'),
(4303305, 0, 30, 31, 62, 0, 100, 0, 8008421, 0, 0, 0, 0, 0, 33, 47467, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: flying machine: credit'),
(4303305, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: close the talk'),
(4303305, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 62, 753, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, -7108.5, -1202.6, 324.6, 3.18, 'DC quest credit: lands next to Mountain-Lord Rendan'),
(3892300, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: the leashed murloc does not fight'),
(3892300, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 29, 2, 3, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: follows its new owner'),
(3892301, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 5000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: stays with Sedrick, gone');

-- who may
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12035 AND `SourceEntry` IN (0, 1, 2)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008400 AND `SourceEntry` IN (0, 1, 2, 3, 4, 5)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008410 AND `SourceEntry` IN (0)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008411 AND `SourceEntry` IN (0)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008412 AND `SourceEntry` IN (0)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008420 AND `SourceEntry` IN (0)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008421 AND `SourceEntry` IN (0)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008450 AND `SourceEntry` IN (0)) OR (`SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 46707 AND `SourceEntry` IN (56685)) OR (`SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 52553 AND `SourceEntry` IN (56685)) OR (`SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 53590 AND `SourceEntry` IN (56685)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 43370 AND `SourceGroup` IN (1)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 45940 AND `SourceGroup` IN (1)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 46707 AND `SourceGroup` IN (1)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 52553 AND `SourceGroup` IN (1)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 53590 AND `SourceGroup` IN (1, 2)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 4101543 AND `SourceGroup` IN (31)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 4101544 AND `SourceGroup` IN (31)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 4138925 AND `SourceGroup` IN (1));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 12035, 0, 0, 0, 9, 0, 27373, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 27373'),
(15, 12035, 1, 0, 0, 9, 0, 27448, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 27448'),
(15, 12035, 2, 0, 0, 9, 0, 27489, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 27489'),
(15, 8008400, 0, 0, 0, 9, 0, 28733, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 28733'),
(15, 8008400, 1, 0, 0, 9, 0, 28617, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 28617'),
(15, 8008400, 2, 0, 0, 9, 0, 28744, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 28744'),
(15, 8008400, 3, 0, 0, 9, 0, 28747, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 28747'),
(15, 8008400, 4, 0, 0, 9, 0, 28748, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 28748'),
(15, 8008400, 5, 0, 0, 9, 0, 28751, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 28751'),
(15, 8008410, 0, 0, 0, 9, 0, 27714, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 27714'),
(15, 8008411, 0, 0, 0, 9, 0, 27714, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 27714'),
(15, 8008412, 0, 0, 0, 9, 0, 27714, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 27714'),
(15, 8008420, 0, 0, 0, 9, 0, 28052, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 28052'),
(15, 8008421, 0, 0, 0, 9, 0, 28052, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 28052'),
(15, 8008450, 0, 0, 0, 9, 0, 29374, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 29374'),
(18, 46707, 56685, 0, 0, 9, 0, 27789, 0, 0, 0, 0, 0, '', 'DC: click only with quest 27789'),
(22, 1, 46707, 0, 0, 9, 0, 27789, 0, 0, 0, 0, 0, '', 'DC: click only with quest 27789'),
(18, 53590, 56685, 0, 0, 9, 0, 29361, 0, 0, 0, 0, 0, '', 'DC: click only with quest 29361'),
(22, 1, 53590, 0, 0, 9, 0, 29361, 0, 0, 0, 0, 0, '', 'DC: click only with quest 29361'),
(18, 52553, 56685, 0, 0, 9, 0, 29375, 0, 0, 0, 0, 0, '', 'DC: click only with quest 29375'),
(22, 1, 52553, 0, 0, 9, 0, 29375, 0, 0, 0, 0, 0, '', 'DC: click only with quest 29375'),
(22, 2, 53590, 0, 0, 9, 0, 29361, 0, 0, 0, 0, 0, '', 'DC: only with quest 29361'),
(22, 1, 45940, 0, 0, 9, 0, 27526, 0, 0, 0, 0, 0, '', 'DC: only with quest 27526'),
(22, 1, 43370, 0, 0, 9, 0, 26581, 0, 0, 0, 0, 0, '', 'DC: only with quest 26581'),
(22, 31, 4101543, 0, 0, 9, 0, 24974, 0, 0, 0, 0, 0, '', 'DC: only with quest 24974'),
(22, 31, 4101544, 0, 0, 9, 0, 24974, 0, 0, 0, 0, 0, '', 'DC: only with quest 24974'),
(22, 1, 4138925, 0, 0, 9, 0, 24974, 0, 0, 0, 0, 0, '', 'DC: only with quest 24974'),
(22, 1, 4138925, 0, 0, 48, 0, 24974, 0, 1, 0, 0, 0, '', 'DC: only after the murloc was caught');

-- ==========================================================================================
-- 4. Three quests with a neutral person as target, and 16 greetings
-- ==========================================================================================

-- 26315 Imposing Confrontation: the proclamation has no spell here; an option at Boden reads it to him
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 11690 AND `OptionID` = 0;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(11690, 0, 0, '<Read the Earthen Ring Proclamation to Boden.>', 0, 1, 1, 0, 0, 0, 0, '', 0, 0);
UPDATE `smart_scripts` SET `action_param1` = 3 WHERE `entryorguid` = 4247100 AND `source_type` = 9 AND `id` = 2; -- the player's line, group 2 belongs to Boden
-- 27154 Bagging Bisp: his option was hidden and did nothing
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1 WHERE `MenuID` = 11942 AND `OptionID` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (11690, 11942) AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 11690, 0, 0, 0, 9, 0, 26315, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 26315'),
(15, 11942, 0, 0, 0, 9, 0, 27154, 0, 0, 0, 0, 0, '', 'DC: talk only with quest 27154');
DELETE FROM `creature_text` WHERE (`CreatureID` = 42471 AND `GroupID` = 3 AND `ID` = 0) OR (`CreatureID` = 3645152 AND `GroupID` = 0 AND `ID` = 0);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(42471, 3, 0, 'Boden the Imposing, I come on behalf of the Earthen Ring. We wish your kind no harm. We seek to repair the rift between our worlds. Why do you attack us?', 12, 0, 100, 0, 0, 0, 0, 0, 'the proclamation, 26315'),
(3645152, 0, 0, 'All right, all right! It was me, I sent the gnolls those supplies. Now put that weapon away, $c!', 12, 0, 100, 0, 0, 0, 0, 0, 'Magus Bisp, 27154');
-- the talks, and 27738 The Pit of Scales: Tahet's freedom counts (its spell 86747 does not exist here)
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` = 42471 AND `id` IN (30, 31)) OR (`source_type` = 9 AND `entryorguid` = 4247100 AND `id` = 8) OR (`source_type` = 0 AND `entryorguid` = 3645152 AND `id` IN (30, 31, 32)) OR (`source_type` = 9 AND `entryorguid` = 4649601 AND `id` = 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(42471, 0, 30, 31, 62, 0, 100, 0, 11690, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: 26315 close the talk'),
(42471, 0, 31, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 4247100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: 26315 the proclamation is read'),
(4247100, 9, 8, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 42731, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: 26315 heard to the end: credit'),
(3645152, 0, 30, 31, 62, 0, 100, 0, 11942, 0, 0, 0, 0, 0, 33, 3645152, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: 27154 questioned: credit'),
(3645152, 0, 31, 32, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: 27154 close the talk'),
(3645152, 0, 32, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: 27154 he gives in'),
(4649601, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 46496, 0, 0, 0, 0, 0, 18, 60, 0, 0, 0, 0, 0, 0, 0, 'DC quest credit: 27738 Tahet is free: credit for everybody near');

-- 16 people greeted everybody with 'Missing npc_text': five have their original words again, eleven got a line of our own
UPDATE `npc_text` SET `text0_0` = 'Keep your weapon close, $n. The night elves have not given up these woods.', `BroadcastTextID0` = 0, `Probability0` = 1 WHERE `ID` = 14475; -- Kulg Gorespatter (own)
UPDATE `npc_text` SET `text0_0` = 'What is it, $r? Time is money!', `BroadcastTextID0` = 34841, `Probability0` = 1 WHERE `ID` = 14570; -- Foreman Jinx
UPDATE `npc_text` SET `text0_0` = '<The stone hums under your hand. Pale runes light up, one after the other, and fade again.>', `BroadcastTextID0` = 0, `Probability0` = 1 WHERE `ID` = 15064; -- Lorekeeper's Summoning Stone (own)
UPDATE `npc_text` SET `text0_0` = 'If you''re here to help, talk fast. If you''re here to complain, the line starts in Orgrimmar.', `BroadcastTextID0` = 0, `Probability0` = 1 WHERE `ID` = 15113; -- Sergeant Zelks (own)
UPDATE `npc_text` SET `text0_0` = 'And so I see that you have appealed to Diamant. I have been bidden to abide your passing, fleshling. But that shall be the extent of the welcome you shall receive from me.$B$BDo not forget our first conversation. My trust for you is shallow. You have much to prove.$B$BYou would do best to leave. I grow tired of being wary of where my feet fall.', `BroadcastTextID0` = 43125, `Probability0` = 1 WHERE `ID` = 16367; -- Boden the Imposing
UPDATE `npc_text` SET `text0_0` = 'The fleet burns, but we are still standing, $n. That has to be enough for now.', `BroadcastTextID0` = 0, `Probability0` = 1 WHERE `ID` = 16447; -- Ornak (own)
UPDATE `npc_text` SET `text0_0` = 'The wind carries many voices here, $n. Not all of them belong to the living.', `BroadcastTextID0` = 0, `Probability0` = 1 WHERE `ID` = 17340; -- Buunu (own)
UPDATE `npc_text` SET `text0_0` = 'The spirits in this gullet do not rest. Stay close to the light, $n.', `BroadcastTextID0` = 0, `Probability0` = 1 WHERE `ID` = 17341; -- Uchek (own)
UPDATE `npc_text` SET `text0_0` = 'The shrines are waiting, $n. Tell me when you are ready.', `BroadcastTextID0` = 0, `Probability0` = 1 WHERE `ID` = 17343; -- Uchek (own)
UPDATE `npc_text` SET `text0_0` = 'Nothing to see here, citizen. Move along before I find something to fine you for.', `BroadcastTextID0` = 0, `Probability0` = 1 WHERE `ID` = 17458; -- Deputy Clunky (own)
UPDATE `npc_text` SET `text0_0` = 'We have to make our way to the coffer without tipping off Schnottz and his boys.', `BroadcastTextID0` = 48840, `Probability0` = 1 WHERE `ID` = 17501; -- Harrison Jones
UPDATE `npc_text` SET `text0_0` = 'The stone remembers, little one. So do I.', `BroadcastTextID0` = 0, `Probability0` = 1 WHERE `ID` = 17625; -- Myzrael (own)
UPDATE `npc_text` SET `text0_0` = 'Best pilot on the whole coast, that''s me. Ask anybody who made it back.', `BroadcastTextID0` = 0, `Probability0` = 1 WHERE `ID` = 17817; -- Ace (own)
UPDATE `npc_text` SET `text0_0` = 'Tholo and I are joining the Firelands invasion effort. Live together, fight together, die together. That''s what brothers are for!', `BroadcastTextID0` = 52894, `Probability0` = 1 WHERE `ID` = 18241; -- Anren Shadowseeker
UPDATE `npc_text` SET `text0_0` = '<The body has been very badly burned and nearly bitten in half.>$B$B<The red dragonflight may be the guardians of all life on Azeroth, but clearly they are not to be crossed.>', `BroadcastTextID0` = 54987, `Probability0` = 1 WHERE `ID` = 18678; -- Suspicious Infiltrator
UPDATE `npc_text` SET `text0_0` = 'Keep your voice down, $r. You never know who is listening.', `BroadcastTextID0` = 0, `Probability0` = 1 WHERE `ID` = 18819; -- Ragged Jong (own)

COMMIT;
