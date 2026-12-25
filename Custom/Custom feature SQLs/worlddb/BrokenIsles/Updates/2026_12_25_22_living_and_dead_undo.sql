-- Takes back 2026_12_25_22_living_and_dead.sql. For the database acore_world.

UPDATE `creature_template` SET `unit_flags` = 537166592, `unit_flags2` = 2049 WHERE `entry` = 90899;
UPDATE `creature_template` SET `unit_flags` = 294976, `unit_flags2` = 2048 WHERE `entry` = 90901;
UPDATE `creature_template` SET `unit_flags` = 537165824, `unit_flags2` = 2048 WHERE `entry` = 91244;
UPDATE `creature_template` SET `unit_flags` = 570720256, `unit_flags2` = 2049 WHERE `entry` = 91288;
UPDATE `creature_template` SET `unit_flags` = 537166592, `unit_flags2` = 2049 WHERE `entry` = 91414;
UPDATE `creature_template` SET `unit_flags` = 360512, `unit_flags2` = 2048 WHERE `entry` = 91579;
UPDATE `creature_template` SET `unit_flags` = 294976, `unit_flags2` = 2048 WHERE `entry` = 92763;
UPDATE `creature_template` SET `unit_flags` = 33587200, `unit_flags2` = 2048 WHERE `entry` = 93094;
UPDATE `creature_template` SET `unit_flags` = 536904448, `unit_flags2` = 2049 WHERE `entry` = 95073;
UPDATE `creature_template` SET `unit_flags` = 294912, `unit_flags2` = 2048 WHERE `entry` = 96146;
UPDATE `creature_template` SET `unit_flags` = 537165824, `unit_flags2` = 2048 WHERE `entry` = 96229;
UPDATE `creature_template` SET `unit_flags` = 294912, `unit_flags2` = 2048 WHERE `entry` = 99481;
UPDATE `creature_template` SET `unit_flags` = 278528, `unit_flags2` = 2048 WHERE `entry` = 101870;
UPDATE `creature_template` SET `unit_flags` = 537166080, `unit_flags2` = 2049 WHERE `entry` = 102960;
UPDATE `creature_template` SET `unit_flags` = 33024, `unit_flags2` = 2048 WHERE `entry` = 103827;
UPDATE `creature_template` SET `unit_flags` = 536904448, `unit_flags2` = 2049 WHERE `entry` = 108029;
UPDATE `creature_template` SET `unit_flags` = 294912, `unit_flags2` = 2048 WHERE `entry` = 109807;
UPDATE `creature_template` SET `unit_flags` = 537166592, `unit_flags2` = 2049 WHERE `entry` = 112796;
UPDATE `creature_template` SET `unit_flags` = 536870912, `unit_flags2` = 2049 WHERE `entry` = 8454300;
UPDATE `creature_template` SET `unit_flags` = 536903680, `unit_flags2` = 2048 WHERE `entry` = 8459301;
UPDATE `creature_template` SET `unit_flags` = 536903680, `unit_flags2` = 2049 WHERE `entry` = 8459801;
UPDATE `creature_template` SET `unit_flags` = 536903680, `unit_flags2` = 2048 WHERE `entry` = 8460104;
UPDATE `creature_template` SET `flags_extra` = 0 WHERE `entry` = 92792;
UPDATE `creature_template` SET `flags_extra` = 0 WHERE `entry` = 92877;
UPDATE `creature_template` SET `flags_extra` = 0 WHERE `entry` = 96080;
UPDATE `creature_template` SET `flags_extra` = 0 WHERE `entry` = 96264;
UPDATE `creature_template` SET `flags_extra` = 0 WHERE `entry` = 106751;
UPDATE `creature_template` SET `flags_extra` = 0 WHERE `entry` = 111524;
UPDATE `creature_template` SET `flags_extra` = 0 WHERE `entry` = 113861;
UPDATE `creature_template_addon` SET `bytes1` = 262144, `auras` = '145363' WHERE `entry` = 90899;
UPDATE `creature_template_addon` SET `bytes1` = 262144, `auras` = '145363' WHERE `entry` = 91288;
UPDATE `creature_template_addon` SET `bytes1` = 262144, `auras` = '145363' WHERE `entry` = 112796;
UPDATE `creature_template_addon` SET `bytes1` = 262144, `auras` = '130966 192445' WHERE `entry` = 8454300;
UPDATE `creature` SET `unit_flags` = 0 WHERE `id` = 90899 AND `guid` IN (5732831);
UPDATE `creature` SET `unit_flags` = 0 WHERE `id` = 91288 AND `guid` IN (5737693, 5737781, 5737784, 5737785, 5737787);
UPDATE `creature` SET `unit_flags` = 0 WHERE `id` = 91414 AND `guid` IN (5741763, 5741778);
UPDATE `creature` SET `unit_flags` = 0 WHERE `id` = 95073 AND `guid` IN (5736678);
UPDATE `creature` SET `unit_flags` = 0 WHERE `id` = 93094 AND `guid` IN (6041052, 6041056, 6041059, 6041061);
UPDATE `creature_addon` SET `bytes1` = 262144 WHERE `guid` = 5732831;
UPDATE `creature_addon` SET `bytes1` = 50593792 WHERE `guid` = 5736678;
UPDATE `creature_addon` SET `bytes1` = 262144 WHERE `guid` = 5737693;
UPDATE `creature_addon` SET `bytes1` = 262144 WHERE `guid` = 5737781;
UPDATE `creature_addon` SET `bytes1` = 262144 WHERE `guid` = 5737784;
UPDATE `creature_addon` SET `bytes1` = 262144 WHERE `guid` = 5737785;
UPDATE `creature_addon` SET `bytes1` = 262144 WHERE `guid` = 5737787;
UPDATE `creature_addon` SET `bytes1` = 50593792 WHERE `guid` = 5741763;
UPDATE `creature_addon` SET `bytes1` = 50593792 WHERE `guid` = 5741778;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 35845 AND `source_type` = 0 AND `id` IN (3, 4, 5, 8, 9);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(35845, 0, 3, 4, 60, 0, 100, 0, 0, 5000, 3000, 8000, 0, 0, 11, 206750, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Event Update - Cast Spell'),
(35845, 0, 4, 0, 61, 0, 100, 1, 0, 0, 0, 0, 0, 0, 11, 181569, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Link - Cast Spell'),
(35845, 0, 5, 0, 60, 0, 100, 1, 0, 0, 1000, 1000, 0, 0, 45, 3, 3, 0, 0, 0, 0, 19, 104902, 5, 0, 0, 0, 0, 0, 0, 'Event Update - Send Data'),
(35845, 0, 8, 0, 60, 0, 100, 0, 0, 5000, 2000, 3000, 0, 0, 11, 199886, 0, 0, 0, 0, 0, 21, 100, 0, 0, 0, 0, 0, 0, 0, 'Event Update - Cast Spell'),
(35845, 0, 9, 0, 60, 0, 100, 1, 0, 0, 0, 0, 0, 0, 28, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Event Update - Unaura');
