-- Darkshore: Thessera carries the player for "The Eye of All Storms" (13588) (2026-12-27).
--
-- The quest asks for 12 Twilight Riders and the Twilight Portal. They hang 180 to 260 yards above the vortex, and the ride there
-- was never imported, so nobody could do it. Now:
--
-- 1. Thessera waits beside Malfurion Stormrage. A player with the quest clicks her and steers her freely, like the dragons of
--    Dragonblight. Everything the clients need is stock: the look of the Thessera from "Leaving the Dream", the vehicle of the
--    Frostbrood Vanquisher and the four spells of the Wyrmrest Defender (Flame Breath, Immolation, Renew, Blazing Speed).
-- 2. Whoever leaves her in the air gets a parachute. More than 400 yards from the vortex she puts the player down the same way.
-- 3. Seven riders were there for a count of 12, each back after 5 minutes. Now 15 of them circle there and return after 2 minutes.
--    They are marked as flyers now, so that they stay in the air when they attack.
-- 4. The portal had no look at all and could not enter combat. Now it can be seen and destroyed, and it stays in its place.

DELETE FROM `creature_template` WHERE `entry` IN (3734243, 3734401);
INSERT INTO `creature_template` (`entry`, `name`, `IconName`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_flight`, `rank`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `type_flags`, `VehicleId`, `AIName`, `HealthModifier`, `RegenHealth`, `VerifiedBuild`) VALUES
(3734401, 'Thessera', 'vehichleCursor', 84, 84, 2, 35, 16777216, 1, 1.14286, 1, 0, 1, 768, 2048, 2, 0, 0, 'SmartAI', 10, 1, 0),
(3734243, 'Thessera', '', 84, 84, 2, 35, 0, 2, 2, 1, 1, 1, 0, 2048, 2, 0, 156, 'SmartAI', 25, 1, 0);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3734243, 3734401);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(3734401, 0, 32711, 1, 1, 0),
(3734243, 0, 32711, 1, 1, 0);

-- The flying Thessera: 57403 is the flight of the dragons in the Eye of Eternity. 40280 is a stock portal of shadow.
DELETE FROM `creature_template_addon` WHERE `entry` IN (3734243, 3734316);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(3734243, 0, 0, 33554432, 1, 0, 3, '57403'),
(3734316, 0, 0, 0, 0, 0, 3, '40280');

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (3734243, 3734282, 3734316);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`) VALUES
(3734243, 0, 1, 1, 0, 0, 0),
(3734282, 0, 0, 1, 0, 0, 0),
(3734316, 0, 0, 1, 1, 0, 0);

DELETE FROM `creature_template_spell` WHERE `CreatureID` = 3734243;
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(3734243, 0, 49161, 0),
(3734243, 1, 49243, 0),
(3734243, 2, 49263, 0),
(3734243, 3, 49264, 0);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 3734401;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(3734401, 56685, 1, 0);

DELETE FROM `creature_text` WHERE `CreatureID` = 3734243;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3734243, 0, 0, 'Hold on tight. The riders circle high above the vortex. My breath is yours to command.', 15, 0, 100, 0, 0, 0, 0, 0, 'Thessera - the player mounts (DC)'),
(3734243, 1, 0, 'I must stay with the vortex. Here our ways part.', 15, 0, 100, 0, 0, 0, 0, 0, 'Thessera - too far from the vortex (DC)');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3734401;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `comment`) VALUES
(3734401, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 12, 3734243, 3, 900000, 0, 0, 2, 7, 'Thessera - On Spellclick - Summon the player''s Thessera (DC)');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3734243;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `comment`) VALUES
(3734243, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 134, 43671, 2, 0, 0, 0, 0, 1, 'Thessera - On Just Summoned - The player casts ''Ride Vehicle'' on her (DC)'),
(3734243, 0, 1, 0, 27, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 'Thessera - On Passenger Boarded - Say Line 0 (DC)'),
(3734243, 0, 2, 3, 28, 0, 100, 0, 0, 0, 0, 0, 134, 44795, 2, 0, 0, 0, 0, 7, 'Thessera - On Passenger Removed - The player casts ''Parachute'' (DC)'),
(3734243, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 3000, 0, 0, 0, 0, 0, 1, 'Thessera - On Link - Despawn in 3 s (DC)'),
(3734243, 0, 4, 5, 60, 0, 100, 0, 10000, 10000, 5000, 5000, 1, 1, 0, 0, 0, 0, 0, 23, 'Thessera - Every 5 s, too far from the vortex - Say Line 1 (DC)'),
(3734243, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 11, 50630, 2, 0, 0, 0, 0, 1, 'Thessera - On Link - Cast ''Eject All Passengers'' (DC)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 3734401;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(18, 3734401, 56685, 0, 0, 9, 0, 13588, 0, 0, 0, 'DC: click Thessera only with quest 13588');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 3734243;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 5, 3734243, 0, 0, 29, 1, 3734401, 400, 0, 1, 'DC: Thessera is more than 400 yd away from the vortex');

-- Flame Breath and Immolation only work on the dragons of their own quest. Two more targets for each.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `SourceEntry` IN (49161, 49243) AND `ElseGroup` IN (10, 11);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(17, 0, 49161, 0, 10, 31, 1, 3, 3734282, 0, 0, 'DC: Flame Breath on a Twilight Rider'),
(17, 0, 49161, 0, 11, 31, 1, 3, 3734316, 0, 0, 'DC: Flame Breath on a Twilight Portal'),
(17, 0, 49243, 0, 10, 31, 1, 3, 3734282, 0, 0, 'DC: Immolation on a Twilight Rider'),
(17, 0, 49243, 0, 11, 31, 1, 3, 3734316, 0, 0, 'DC: Immolation on a Twilight Portal');

UPDATE `creature_template` SET `flags_extra` = 0 WHERE `entry` = 3734316;
UPDATE `creature` SET `spawntimesecs` = 120, `wander_distance` = 10, `MovementType` = 1 WHERE `id` = 3734282 AND `guid` IN (15861651, 15861652, 15861653, 15861654, 15861655, 15861656, 15861657);
DELETE FROM `creature` WHERE `id` IN (3734282, 3734401) AND `guid` BETWEEN 15862500 AND 15862508;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(15862500, 3734282, 750, 4929, 4929, 1, 1, 5970.88, 157.97, 239.52, 2.52, 120, 10, 1, 'Darkshore: The Eye of All Storms (DC)'),
(15862501, 3734282, 750, 4929, 4929, 1, 1, 5875.83, 109.8, 269.89, 2.7, 120, 10, 1, 'Darkshore: The Eye of All Storms (DC)'),
(15862502, 3734282, 750, 4929, 4929, 1, 1, 5818.94, 194.43, 246.89, 1.06, 120, 10, 1, 'Darkshore: The Eye of All Storms (DC)'),
(15862503, 3734282, 750, 4929, 4929, 1, 1, 5883.32, 279.01, 262.7, 5.08, 120, 10, 1, 'Darkshore: The Eye of All Storms (DC)'),
(15862504, 3734282, 750, 4929, 4929, 1, 1, 5842.31, 278.5, 342.31, 5.07, 120, 10, 1, 'Darkshore: The Eye of All Storms (DC)'),
(15862505, 3734282, 750, 4929, 4929, 1, 1, 5915.61, 289.57, 342.19, 5.17, 120, 10, 1, 'Darkshore: The Eye of All Storms (DC)'),
(15862506, 3734282, 750, 4929, 4929, 1, 1, 5903.09, 185.02, 277.7, 1.94, 120, 10, 1, 'Darkshore: The Eye of All Storms (DC)'),
(15862507, 3734282, 750, 4929, 4929, 1, 1, 5869.21, 223.45, 306.88, 0.45, 120, 10, 1, 'Darkshore: The Eye of All Storms (DC)'),
(15862508, 3734401, 750, 4929, 4929, 1, 1, 5907.78, 202.1, 61.28, 0.04, 30, 0, 0, 'Darkshore: The Eye of All Storms (DC)');
