-- Hour of Twilight (map 940): names of the C++ scripts
--
-- Run it again after 03_templates.sql. The core reads the name of the normal entry in all modes, so the heroic and Mythic templates have none.
-- No SmartAI: every kind that does something has a C++ script (02_SCRIPT_NOTES.md).
-- The conditions of spell 102230 are in 01_spells.sql.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py hot: change the tools, not this file.

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '' WHERE `entry` IN (54548, 54555, 54590, 54600, 54628, 54632, 54633, 54634, 54663, 54664, 54665, 54666, 54686, 54696, 54938, 54953, 54955, 54968, 54971, 54972, 54995, 55106, 55107, 55109, 55111, 55112, 55377, 55415, 55427, 55441, 55447, 55467, 55468, 55469, 55474, 55549, 55559, 55563, 55779, 55911, 55912, 55913, 55914, 55967, 55969, 55971, 940000, 940001, 940002, 7654548, 7654555, 7654590, 7654600, 7654628, 7654632, 7654633, 7654634, 7654686, 7654696, 7654938, 7654955, 7654968, 7654971, 7654972, 7654995, 7655106, 7655107, 7655109, 7655111, 7655112, 7655377, 7655415, 7655427, 7655441, 7655447, 7655467, 7655468, 7655469, 7655474, 7655559, 7655563, 7655779, 7754548, 7754555, 7754590, 7754600, 7754628, 7754632, 7754633, 7754634, 7754686, 7754696, 7754938, 7754955, 7754968, 7754971, 7754972, 7754995, 7755106, 7755107, 7755109, 7755111, 7755112, 7755377, 7755415, 7755427, 7755441, 7755447, 7755467, 7755468, 7755469, 7755474, 7755559, 7755563, 7755779);
UPDATE `creature_template` SET `ScriptName` = 'boss_archbishop_benedictus' WHERE `entry` IN (54938);
UPDATE `creature_template` SET `ScriptName` = 'boss_arcurion' WHERE `entry` IN (54590);
UPDATE `creature_template` SET `ScriptName` = 'boss_asira_dawnslayer' WHERE `entry` IN (54968);
UPDATE `creature_template` SET `ScriptName` = 'npc_hot_helper' WHERE `entry` IN (54628, 54696, 54955, 55377, 55415, 55427, 55441, 55447, 55467, 55468, 55469, 940000);
UPDATE `creature_template` SET `ScriptName` = 'npc_hot_icy_tomb' WHERE `entry` IN (54995);
UPDATE `creature_template` SET `ScriptName` = 'npc_hot_ledge_servitor' WHERE `entry` IN (54600);
UPDATE `creature_template` SET `ScriptName` = 'npc_hot_life_warden' WHERE `entry` IN (55549);
UPDATE `creature_template` SET `ScriptName` = 'npc_hot_rising_fire_totem' WHERE `entry` IN (55474);
UPDATE `creature_template` SET `ScriptName` = 'npc_hot_thrall' WHERE `entry` IN (54548, 54634, 54971, 54972, 55779);
UPDATE `creature_template` SET `ScriptName` = 'npc_hot_trash' WHERE `entry` IN (54555, 54632, 54633, 54686, 55106, 55107, 55109, 55111, 55112, 55559, 55563);
UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` IN (209080, 209081, 209841, 210009, 210026, 210048, 210049, 210081, 210082, 210095, 210096);
UPDATE `gameobject_template` SET `ScriptName` = 'go_hot_time_transit_device' WHERE `entry` IN (210026);
