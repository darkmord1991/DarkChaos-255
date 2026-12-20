-- DarkChaos: Twilight Highlands (map 753) fix 31 - simple credits for the quests bots take but never finish, 2026-12-19
--
-- Minipc bot data (12-18, taken / rewarded) and the cause here:
--   27648 Once More Into The Fire          59 / 0      escort of Cayden through the Market Row ambush; the credit is
--                                                      Cayden himself (46174, also giver and ender)
--   27702 / 27703 Coup de Grace             1+7 / 0     the 27 credit Skyterrors (46416) lie on the ground but are
--                                                      immune to players (unit_flags 768) at full elite health
--   27787 / 27788 Skullcrusher the Mountain  6+9 / 0+1  HealthModifier 54.4; the other TH quest bosses have 10-25
--                                                      (bots finish The Beast Unleashed and Darunga, both 15)
--   28758 Battle of Life and Death           1 / 0      aerial vehicle fight over Grim Batol; the 17 Shadowdrakes sit
--                                                      on the peaks (height 333-658), out of reach on foot
-- SkyFire_548 scripts all of these in C++ (dunwald, citadel, skullcrusher, dragons); this file is the data-only route.
-- The bot spawn index (DCQuestSpawnIndex) follows KillCredit and picks the nearest spawn, so KillCredit is also what
-- sends the bots to the new credit sources.
--
-- Takes effect after a worldserver restart. Re-runnable (UPDATEs guarded by the old value, inserts DELETE + INSERT).
-- Re-apply after a re-run of 02_templates.sql (templates, template addon), 04_spawns.sql (spawns), 05_quests.sql
-- (quest POIs) or 08_smartai.sql / 09_conditions.sql. Revert: 31_stuck_quest_credits.revert.sql.

-- 1. 27648: killing a Twilight Ambusher (46527, 12 spawns, 11 of them within 90 yd of the objective marker at the
--    end of Market Row) also counts as "Accompany Cayden". KillCredit1 46144 stays (another quest's credit).
UPDATE `creature_template` SET `KillCredit2` = 46174 WHERE `entry` = 46527 AND `KillCredit2` = 0;

-- 2. 27702 / 27703: the downed Skyterrors, as SkyFire has them: attackable by players, passive, 1% health, lying on
--    the ground. IMMUNE_TO_NPC (512) stays so guards cannot take the kill. Their death row (id 0) already gives the
--    credit. Template addon bytes1 0x03000000 (flying anim tier) -> 3 (ground, sleeping). One spawn hung 15 yd above
--    the terrain: onto the ground (terrain height 326.1 from the server map file).
UPDATE `creature_template` SET `unit_flags` = 512 WHERE `entry` = 46416 AND `unit_flags` = 768;
UPDATE `creature_template_addon` SET `bytes1` = 3 WHERE `entry` = 46416 AND `bytes1` = 50331648;
UPDATE `creature` SET `position_z` = 326.2 WHERE `guid` = 8226221 AND `position_z` > 340.9 AND `position_z` < 341.0;
-- On spawn and after combat (reset) and on respawn (the core refills health there): passive, no regen, 1% health.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46416 AND `source_type` = 0 AND `id` BETWEEN 1 AND 6;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_flags`, `event_param1`,
    `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `target_type`, `target_param1`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(46416, 0, 1, 2, 25, 0, 0, 0, 0, 0, 8, 0, 0, 0, 1, 0, 0, 0, 0, 0,
    'Twilight Skyterror - On reset - Passive (TH fix 31)'),
(46416, 0, 2, 3, 61, 0, 0, 0, 0, 0, 102, 0, 0, 0, 1, 0, 0, 0, 0, 0,
    'Twilight Skyterror - Linked - No health regen (TH fix 31)'),
(46416, 0, 3, 0, 61, 0, 0, 0, 0, 0, 142, 1, 0, 0, 1, 0, 0, 0, 0, 0,
    'Twilight Skyterror - Linked - Health 1% (TH fix 31)'),
(46416, 0, 4, 5, 11, 0, 0, 0, 0, 0, 8, 0, 0, 0, 1, 0, 0, 0, 0, 0,
    'Twilight Skyterror - On respawn - Passive (TH fix 31)'),
(46416, 0, 5, 6, 61, 0, 0, 0, 0, 0, 102, 0, 0, 0, 1, 0, 0, 0, 0, 0,
    'Twilight Skyterror - Linked - No health regen (TH fix 31)'),
(46416, 0, 6, 0, 61, 0, 0, 0, 0, 0, 142, 1, 0, 0, 1, 0, 0, 0, 0, 0,
    'Twilight Skyterror - Linked - Health 1% (TH fix 31)');

-- 3. 27787 / 27788: Skullcrusher the Mountain (46732) health 54.42 -> 15, like the zone's other quest bosses. Kill
--    credit 46967 ("Survive Skullcrusher's backhand") is already on his template (fix 19), so one kill completes both
--    objectives. Single spawn with up to 15 bots waiting: respawn 300 s -> 120 s.
UPDATE `creature_template` SET `HealthModifier` = 15
    WHERE `entry` = 46732 AND `HealthModifier` > 54.42 AND `HealthModifier` < 54.43;
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `guid` = 8227487 AND `id` = 46732 AND `spawntimesecs` = 300;

-- 4. 28758: "Mount a Vermillion Vanguard" now completes the quest. A player with 28758 who comes within 20 yd of one
--    of the 4 Vanguards (49910, 100-150 yd from the giver Calen 49810) gets all 8 Shadowdrake credits; the turn-in
--    stays at Calen 47605 by Grim Batol, where the original flight ends. KillCredit1 49873 on the (friendly, faction
--    2330) Vanguard only routes the bots there: their index takes the nearest credit source, and the Vanguards are
--    nearer than the Shadowdrakes. The objective marker moves from the sky over Grim Batol onto the Vanguards.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 49910 AND `AIName` = '';
UPDATE `creature_template` SET `KillCredit1` = 49873 WHERE `entry` = 49910 AND `KillCredit1` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49910 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_flags`, `event_param1`,
    `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`,
    `action_param3`, `target_type`, `target_param1`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(49910, 0, 0, 1, 10, 0, 2, 20, 10000, 10000, 1, 33, 49873, 0, 0, 7, 0, 0, 0, 0, 0,
    'Vermillion Vanguard - Player with 28758 in LOS 20 yd - Shadowdrake credit 1 of 8 (TH fix 31)'),
(49910, 0, 1, 2, 61, 0, 0, 0, 0, 0, 0, 33, 49873, 0, 0, 7, 0, 0, 0, 0, 0, 'Vermillion Vanguard - Link - Credit 2 of 8'),
(49910, 0, 2, 3, 61, 0, 0, 0, 0, 0, 0, 33, 49873, 0, 0, 7, 0, 0, 0, 0, 0, 'Vermillion Vanguard - Link - Credit 3 of 8'),
(49910, 0, 3, 4, 61, 0, 0, 0, 0, 0, 0, 33, 49873, 0, 0, 7, 0, 0, 0, 0, 0, 'Vermillion Vanguard - Link - Credit 4 of 8'),
(49910, 0, 4, 5, 61, 0, 0, 0, 0, 0, 0, 33, 49873, 0, 0, 7, 0, 0, 0, 0, 0, 'Vermillion Vanguard - Link - Credit 5 of 8'),
(49910, 0, 5, 6, 61, 0, 0, 0, 0, 0, 0, 33, 49873, 0, 0, 7, 0, 0, 0, 0, 0, 'Vermillion Vanguard - Link - Credit 6 of 8'),
(49910, 0, 6, 7, 61, 0, 0, 0, 0, 0, 0, 33, 49873, 0, 0, 7, 0, 0, 0, 0, 0, 'Vermillion Vanguard - Link - Credit 7 of 8'),
(49910, 0, 7, 0, 61, 0, 0, 0, 0, 0, 0, 33, 49873, 0, 0, 7, 0, 0, 0, 0, 0, 'Vermillion Vanguard - Link - Credit 8 of 8');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 49910;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 49910, 0, 0, 9, 0, 28758, 0, 0, 0, 0, 0, '', 'Highlands quest fix 31: SAI 49910/0, taken 28758');
-- Objective marker (quest_poi 28758 id 0, 8 points): from the ring over Grim Batol onto a ring around the Vanguards.
UPDATE `quest_poi_points` SET `X` = -2623, `Y` = -3175
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -3903 AND `Y` = -3576;
UPDATE `quest_poi_points` SET `X` = -2636, `Y` = -3143
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 1 AND `X` = -3853 AND `Y` = -3568;
UPDATE `quest_poi_points` SET `X` = -2668, `Y` = -3130
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 2 AND `X` = -3789 AND `Y` = -3505;
UPDATE `quest_poi_points` SET `X` = -2700, `Y` = -3143
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 3 AND `X` = -3812 AND `Y` = -3410;
UPDATE `quest_poi_points` SET `X` = -2713, `Y` = -3175
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 4 AND `X` = -3910 AND `Y` = -3381;
UPDATE `quest_poi_points` SET `X` = -2700, `Y` = -3207
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 5 AND `X` = -3988 AND `Y` = -3465;
UPDATE `quest_poi_points` SET `X` = -2668, `Y` = -3220
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 6 AND `X` = -3975 AND `Y` = -3520;
UPDATE `quest_poi_points` SET `X` = -2636, `Y` = -3207
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 7 AND `X` = -3937 AND `Y` = -3558;
