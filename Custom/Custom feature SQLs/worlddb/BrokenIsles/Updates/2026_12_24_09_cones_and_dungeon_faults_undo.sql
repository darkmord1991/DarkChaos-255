-- Undo of 2026_12_24_09_cones_and_dungeon_faults.sql: the values of 2026-12-24 before it. None of the cone rows existed then.
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Neltharion's Lair
DELETE FROM `spell_cone` WHERE `ID` IN (183465, 188169, 193505, 226296, 226406);

-- Violet Hold
DELETE FROM `spell_cone` WHERE `ID` IN (201354, 201355, 201380, 201598, 202414, 203641, 204895, 204901);

-- Emerald Nightmare
DELETE FROM `spell_cone` WHERE `ID` IN (223704, 225296, 523704, 525296);

-- Nighthold
DELETE FROM `spell_cone` WHERE `ID` IN (224510, 230438, 524510, 530438);

-- Trial of Valor
DELETE FROM `spell_cone` WHERE `ID` IN (228891, 528891);

-- Tomb of Sargeras
DELETE FROM `spell_cone` WHERE `ID` IN (231854, 233426, 234129, 235569, 235573, 239439, 241173, 241233, 241343, 531854, 533426, 534129, 535569, 535573, 539439, 541173, 541233, 541343);

-- Antorus
DELETE FROM `spell_cone` WHERE `ID` IN (243960, 244892, 244899, 245098, 245857, 246444, 248499, 250701, 250703, 251445, 258039, 543960, 544892, 544899, 545098, 545857, 546444, 548499, 550701, 550703, 551445);

-- Creatures of the open world
DELETE FROM `spell_cone` WHERE `ID` IN (181346, 181393, 183202, 183386, 185119, 185827, 186409, 187341, 187482, 189150, 189601, 189707, 190419, 192270, 194425, 194501, 196122, 196198, 200431, 201026, 201203, 201574, 201873, 203294, 203323, 203360, 203414, 203671, 204041, 204052, 204083, 204114, 204221, 204311, 204312, 204339, 204478, 205646, 209612, 209619, 211713, 211949, 212179, 212513, 212967, 213208, 213232, 213582, 214301, 215348, 215395, 215450, 215746, 215820, 215825, 216142, 216194, 217221, 218077, 218389, 218401, 218404, 218500, 218524, 218613, 219032, 219126, 219200, 219286, 219596, 219859, 220089, 220139, 220145, 220622, 220786, 220980, 220987, 221504, 222165, 222198, 223204, 224667, 224801, 226837, 230484, 230487, 231043, 231044, 231225, 231461, 232114, 232212);

DELETE FROM `spell_custom_attr` WHERE `spell_id` IN (250701, 550701);

-- Seat of the Triumvirate, Zuraal
UPDATE `spell_dbc` SET `EffectBasePoints_2` = 60 WHERE `ID` = 247038 AND `EffectBasePoints_2` = -60;
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 50 WHERE `ID` = 246677 AND `EffectBasePoints_1` = -50;

-- Karazhan, Moroes
UPDATE `spell_dbc` SET `Effect_1` = 28 WHERE `ID` = 227469 AND `Effect_1` = 0;

-- Cathedral of Eternal Night, Agronox
UPDATE `creature_template` SET `unit_flags` = 33554432 WHERE `entry` = 120014 AND `unit_flags` = 0;

-- Violet Hold, Shivermaw
UPDATE `creature_model_info` SET `BoundingRadius` = 0, `CombatReach` = 0 WHERE `DisplayID` = 27767 AND `BoundingRadius` BETWEEN 0.92 AND 0.94 AND `CombatReach` BETWEEN 9.8 AND 10;

-- Black Rook Hold, the doors
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND ((`entryorguid` IN (245104, 247402, 247498) AND `id` = 0) OR (`entryorguid` = 245105 AND `id` IN (0, 1)));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(245104, 1, 0, 0, 38, 0, 100, 1, 1, 1, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'UD - AGO'),
(245105, 1, 0, 0, 38, 0, 100, 1, 1, 1, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'UD - AGO'),
(245105, 1, 1, 0, 38, 0, 100, 1, 2, 2, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'UD - AGO'),
(247402, 1, 0, 0, 60, 0, 100, 1, 0, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'EU - AGO'),
(247498, 1, 0, 0, 38, 0, 100, 1, 1, 1, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'UD - AGO');
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` IN (245104, 245105, 247402, 247498) AND `AIName` = '';
