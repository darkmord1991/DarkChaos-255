-- Way back for 08_wretched_and_wulon.sql

-- 1. The Wretched, 2. Names
UPDATE `creature_template` SET `name` = 'Woodsman', `faction` = 1576 WHERE `entry` = 3608563;
UPDATE `creature_template` SET `name` = 'Ranger', `faction` = 1576 WHERE `entry` = 3608564;
UPDATE `creature_template` SET `name` = 'Pathstrider', `faction` = 1576 WHERE `entry` = 3608565;
UPDATE `creature_template` SET `name` = 'Shadethicket Moss Eater' WHERE `entry` = 3603780;
UPDATE `creature_template` SET `name` = 'Crab' WHERE `entry` = 3606827;
UPDATE `creature_template` SET `name` = 'Frostsaber Cub' WHERE `entry` = 3607430;
UPDATE `creature_template` SET `name` = 'Frostsaber Cub' WHERE `entry` = 3707430;
UPDATE `creature_template` SET `name` = 'Ranger Lord Hawkspear', `faction` = 1576 WHERE `entry` = 3610824;
UPDATE `creature_template` SET `name` = 'Horde Deforester' WHERE `entry` = 3611681;
UPDATE `creature_template` SET `name` = 'Warsong Shredder' WHERE `entry` = 3611684;
UPDATE `creature_template` SET `name` = 'Korfax, Champion of the Light' WHERE `entry` = 3616112;
UPDATE `creature_template` SET `name` = 'Commander Eligor Dawnbringer' WHERE `entry` = 3616115;
UPDATE `creature_template` SET `name` = 'Forsaken Thug' WHERE `entry` = 3703734;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` IN (3608563, 3608564, 3608565) AND `guid` IN (13062683, 13062684, 13062685, 13062687, 13062688, 13062690, 13062691, 13062693, 13062697, 13062698, 13062699, 13062701, 13062703, 13062705, 13062706, 13062710, 13062711, 13062712, 13062713, 13062715, 13062717, 13062718, 13062719, 13062720, 13062722, 13062723, 13062725, 13062726, 13062727, 13062728, 13062729, 13062731, 13062732, 13062733, 13062736, 13062737);

-- 3. Wulon
UPDATE `creature_template` SET `rank` = 0, `HealthModifier` = 0.9167, `DamageModifier` = 0.8417, `AIName` = '', `lootid` = 0 WHERE `entry` = 63509;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 63509 AND `source_type` = 0;
DELETE FROM `creature` WHERE `guid` = 4482674 AND `id` = 63509;

-- 4. Mulberry barrels
UPDATE `gameobject` SET `spawntimesecs` = 120 WHERE `id` IN (210080) AND `guid` IN (4413200, 4413201, 4413203);

-- 5. Leftovers
DELETE FROM `smart_scripts` WHERE `entryorguid` = 7499802 AND `source_type` = 9 AND `id` = 3;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(7499802, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 15, 400309, 0, 0, 0, 0, 0, 18, 30, 0, 0, 0, 0, 0, 0, 0, '');
DELETE FROM `creature_loot_template` WHERE `Entry` = 8470022;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(8470022, 870230, 870230, 6, 0, 1, 0, 1, 1, 'World quests: 230 gear ladder'),
(8470022, 870730, 870730, 0.5, 0, 1, 0, 1, 1, 'World quests: 230 world epic');

UPDATE `version` SET `cache_id` = `cache_id` + 1;
