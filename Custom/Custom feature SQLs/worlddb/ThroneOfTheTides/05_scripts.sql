-- Throne of the Tides (map 643): names of the C++ scripts and SmartAI of the trash
--
-- Run it again after 03_templates.sql. The core reads name and SmartAI of the normal entry in all modes, so the heroic
-- templates have neither.
--   * SmartAI: Cataclysm's spells and times. The amounts stand in the spell rows: the core takes the heroic row by itself.
--   * Event types 9, 67, 105 and 106 read: first delay, repeat, distance (two numbers each).
--   * No conditions here: those of the spells are in 01_spells.sql.
-- Written by tools/tott_world_make_sql.py: change the tools, not this file.

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '' WHERE `entry` IN (39616, 39959, 39960, 40577, 40579, 40584, 40586, 40597, 40633, 40634, 40655, 40765, 40784, 40788, 40792, 40825, 40861, 40923, 40925, 40935, 40936, 40943, 41096, 41139, 41201, 44404, 44566, 44581, 44648, 44658, 44715, 44752, 44801, 44834, 44841, 45030, 45469, 45620, 45621, 45672, 48571, 48983, 49061, 49062, 49063, 49064, 49065, 49066, 49067, 49068, 49069, 49072, 49073, 49074, 49075, 49077, 49078, 49079, 49080, 49081, 49082, 49084, 49085, 49086, 49087, 49090, 49091, 49092, 49093, 49094, 49095, 49096, 49097, 49100, 49101, 49102, 49103, 49104, 49107, 49108, 50270, 50272, 50276, 50277, 50278, 50279, 51391, 51395, 643000, 643001);
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (39616, 40577, 40579, 40584, 40634, 40935, 40936, 40943, 41096, 41139);
UPDATE `creature_template` SET `ScriptName` = 'boss_commander_ulthok' WHERE `entry` IN (40765);
UPDATE `creature_template` SET `ScriptName` = 'boss_erunak_stonespeaker' WHERE `entry` IN (40825);
UPDATE `creature_template` SET `ScriptName` = 'boss_lady_nazjar' WHERE `entry` IN (40586);
UPDATE `creature_template` SET `ScriptName` = 'boss_mindbender_ghursha' WHERE `entry` IN (40788);
UPDATE `creature_template` SET `ScriptName` = 'boss_ozumat' WHERE `entry` IN (44566);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_blight_beast' WHERE `entry` IN (44841);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_blight_of_ozumat' WHERE `entry` IN (44801, 44834);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_dark_fissure' WHERE `entry` IN (40784);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_deep_murloc_drudge' WHERE `entry` IN (39960);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_earth_shards' WHERE `entry` IN (45469);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_faceless_sapper' WHERE `entry` IN (44752);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_geyser' WHERE `entry` IN (40597);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_lady_nazjar' WHERE `entry` IN (39959);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_mind_fog' WHERE `entry` IN (40861);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_nazjar_honor_guard' WHERE `entry` IN (40633);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_nazjar_tempest_witch' WHERE `entry` IN (44404);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_neptulon' WHERE `entry` IN (40792);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_ozumat_tentacle' WHERE `entry` IN (643000);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_tainted_sentry' WHERE `entry` IN (40925);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_teleporter' WHERE `entry` IN (51391, 51395);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_unstable_corruption' WHERE `entry` IN (40923);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_unyielding_behemoth' WHERE `entry` IN (44648);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_vicious_mindlasher' WHERE `entry` IN (44715);
UPDATE `creature_template` SET `ScriptName` = 'npc_tott_waterspout' WHERE `entry` IN (48571);
UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` IN (202742, 203199, 204338, 204339, 204340, 204341, 204963, 204964, 205216, 205542, 207209, 207406, 207973, 207997, 207998, 208301, 208302, 643000, 643001);
UPDATE `gameobject_template` SET `ScriptName` = 'go_tott_falling_rocks' WHERE `entry` = 202742;
UPDATE `gameobject_template` SET `ScriptName` = 'go_tott_defense_system' WHERE `entry` = 203199;

DELETE FROM `spell_script_names` WHERE `ScriptName` LIKE 'spell\_tott\_%';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(76307, 'spell_tott_absorb_magic'),
(76953, 'spell_tott_purify'),
(90484, 'spell_tott_waterspout'),
(91492, 'spell_tott_absorb_magic');

-- Negative numbers: five aquamages at Erunak's hall play with water while they wait.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND (`entryorguid` IN (39616, 39959, 39960, 40577, 40579, 40584, 40586, 40597, 40633, 40634, 40655, 40765, 40784, 40788, 40792, 40825, 40861, 40923, 40925, 40935, 40936, 40943, 41096, 41139, 41201, 44404, 44566, 44581, 44648, 44658, 44715, 44752, 44801, 44834, 44841, 45030, 45469, 45620, 45621, 45672, 48571, 48983, 50270, 50272, 50276, 50278, 51391, 51395, 643000) OR `entryorguid` BETWEEN -7221999 AND -7220001);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `target_type`, `target_param1`, `comment`) VALUES
(-7220157, 0, 0, 0, 1, 0, 0, 3000, 10000, 13000, 0, 0, 11, 76410, 0, 1, 0, 'Gilgoblin Aquamage - Water Jet'),
(-7220157, 0, 1, 0, 0, 0, 0, 1000, 3400, 4700, 0, 0, 11, 76535, 64, 2, 0, 'Gilgoblin Aquamage - Water Bolt'),
(-7220157, 0, 2, 0, 0, 0, 7000, 9000, 16000, 20000, 0, 0, 11, 1043000, 0, 2, 0, 'Gilgoblin Aquamage - Tsunami'),
(-7220156, 0, 0, 0, 1, 0, 0, 3000, 10000, 13000, 0, 0, 11, 76410, 0, 1, 0, 'Gilgoblin Aquamage - Water Jet'),
(-7220156, 0, 1, 0, 0, 0, 0, 1000, 3400, 4700, 0, 0, 11, 76535, 64, 2, 0, 'Gilgoblin Aquamage - Water Bolt'),
(-7220156, 0, 2, 0, 0, 0, 7000, 9000, 16000, 20000, 0, 0, 11, 1043000, 0, 2, 0, 'Gilgoblin Aquamage - Tsunami'),
(-7220155, 0, 0, 0, 1, 0, 0, 3000, 10000, 13000, 0, 0, 11, 76410, 0, 1, 0, 'Gilgoblin Aquamage - Water Jet'),
(-7220155, 0, 1, 0, 0, 0, 0, 1000, 3400, 4700, 0, 0, 11, 76535, 64, 2, 0, 'Gilgoblin Aquamage - Water Bolt'),
(-7220155, 0, 2, 0, 0, 0, 7000, 9000, 16000, 20000, 0, 0, 11, 1043000, 0, 2, 0, 'Gilgoblin Aquamage - Tsunami'),
(-7220153, 0, 0, 0, 1, 0, 0, 3000, 10000, 13000, 0, 0, 11, 76410, 0, 1, 0, 'Gilgoblin Aquamage - Water Jet'),
(-7220153, 0, 1, 0, 0, 0, 0, 1000, 3400, 4700, 0, 0, 11, 76535, 64, 2, 0, 'Gilgoblin Aquamage - Water Bolt'),
(-7220153, 0, 2, 0, 0, 0, 7000, 9000, 16000, 20000, 0, 0, 11, 1043000, 0, 2, 0, 'Gilgoblin Aquamage - Tsunami'),
(-7220151, 0, 0, 0, 1, 0, 0, 3000, 10000, 13000, 0, 0, 11, 76410, 0, 1, 0, 'Gilgoblin Aquamage - Water Jet'),
(-7220151, 0, 1, 0, 0, 0, 0, 1000, 3400, 4700, 0, 0, 11, 76535, 64, 2, 0, 'Gilgoblin Aquamage - Water Bolt'),
(-7220151, 0, 2, 0, 0, 0, 7000, 9000, 16000, 20000, 0, 0, 11, 1043000, 0, 2, 0, 'Gilgoblin Aquamage - Tsunami'),
(39616, 0, 0, 0, 0, 0, 2000, 3500, 20000, 24000, 0, 0, 11, 76790, 0, 1, 0, 'Naz''jar Invader - Bubble Shield'),
(39616, 0, 1, 0, 9, 0, 3000, 5000, 8000, 11000, 0, 5, 11, 76807, 0, 2, 0, 'Naz''jar Invader - Lacerate'),
(40577, 0, 0, 0, 0, 0, 2000, 3000, 14000, 16000, 0, 0, 11, 76721, 0, 2, 0, 'Naz''jar Sentinel - Waterlogged'),
(40577, 0, 1, 0, 0, 0, 5000, 7500, 9000, 12000, 0, 0, 11, 77218, 0, 5, 60, 'Naz''jar Sentinel - Noxious Mire'),
(40579, 0, 0, 0, 2, 1, 0, 15, 0, 0, 0, 0, 25, 1, 0, 1, 0, 'Deep Murloc Hunter - Flee'),
(40584, 0, 0, 0, 0, 0, 2000, 3500, 20000, 24000, 0, 0, 11, 76790, 0, 1, 0, 'Naz''jar Invader - Bubble Shield'),
(40584, 0, 1, 0, 9, 0, 3000, 5000, 8000, 11000, 0, 5, 11, 76807, 0, 2, 0, 'Naz''jar Invader - Lacerate'),
(40634, 0, 0, 0, 0, 0, 3000, 4500, 12000, 14000, 0, 0, 11, 75813, 0, 2, 0, 'Naz''jar Tempest Witch - Chain Lightning'),
(40634, 0, 1, 0, 0, 0, 6000, 8000, 14000, 19000, 0, 0, 11, 75992, 0, 5, 60, 'Naz''jar Tempest Witch - Lightning Surge'),
(40935, 0, 0, 0, 0, 0, 0, 1000, 2700, 3900, 0, 0, 11, 76516, 64, 2, 0, 'Gilgoblin Hunter - Poisoned Spear'),
(40935, 0, 1, 0, 67, 0, 2000, 4000, 9000, 12000, 0, 5, 11, 76520, 0, 2, 0, 'Gilgoblin Hunter - Backstab'),
(40936, 0, 0, 0, 9, 0, 4000, 6000, 15000, 17000, 0, 8, 11, 76590, 0, 1, 0, 'Faceless Watcher - Ground Pound'),
(40936, 0, 1, 0, 0, 0, 10000, 12000, 22000, 25000, 0, 0, 11, 76604, 0, 1, 0, 'Faceless Watcher - Void Rip'),
(40943, 0, 0, 0, 0, 0, 0, 1000, 3400, 4700, 0, 0, 11, 76535, 64, 2, 0, 'Gilgoblin Aquamage - Water Bolt'),
(40943, 0, 1, 0, 0, 0, 7000, 9000, 16000, 20000, 0, 0, 11, 1043000, 0, 2, 0, 'Gilgoblin Aquamage - Tsunami'),
(41096, 0, 0, 0, 0, 0, 0, 1000, 3400, 4700, 0, 0, 11, 76815, 64, 2, 0, 'Naz''jar Spiritmender - Wrath'),
(41096, 0, 1, 0, 0, 0, 5000, 8000, 18000, 22000, 0, 0, 11, 76820, 0, 6, 60, 'Naz''jar Spiritmender - Hex'),
(41096, 0, 2, 0, 2, 0, 0, 40, 14000, 21000, 0, 0, 11, 76813, 0, 1, 0, 'Naz''jar Spiritmender - Healing Wave'),
(41096, 0, 3, 0, 74, 0, 6000, 9000, 15000, 18000, 50, 30, 11, 76813, 0, 7, 0, 'Naz''jar Spiritmender - Healing Wave on a friend'),
(41139, 0, 0, 0, 0, 0, 0, 1000, 3400, 4700, 0, 0, 11, 76815, 64, 2, 0, 'Naz''jar Spiritmender - Wrath'),
(41139, 0, 1, 0, 0, 0, 5000, 8000, 18000, 22000, 0, 0, 11, 76820, 0, 6, 60, 'Naz''jar Spiritmender - Hex'),
(41139, 0, 2, 0, 2, 0, 0, 40, 14000, 21000, 0, 0, 11, 76813, 0, 1, 0, 'Naz''jar Spiritmender - Healing Wave'),
(41139, 0, 3, 0, 74, 0, 6000, 9000, 15000, 18000, 50, 30, 11, 76813, 0, 7, 0, 'Naz''jar Spiritmender - Healing Wave on a friend');
