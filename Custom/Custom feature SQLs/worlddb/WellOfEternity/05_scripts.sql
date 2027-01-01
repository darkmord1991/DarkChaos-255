-- Well of Eternity (map 939): names of the C++ scripts
--
-- Run it again after 03_templates.sql. The core reads the name of the normal entry in all modes, so the heroic and Mythic templates have none.
-- No SmartAI: every kind that does something has a C++ script (HourOfTwilight/06_SCRIPT_NOTES_WELL_OF_ETERNITY.md).
-- Written by HourOfTwilight/tools/cot_world_make_sql.py woe: change the tools, not this file.

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '' WHERE `entry` IN (54500, 54513, 54589, 54612, 54635, 54645, 54728, 54747, 54853, 54865, 54882, 54883, 54884, 54927, 54969, 55085, 55366, 55390, 55391, 55419, 55500, 55502, 55503, 55510, 55519, 55524, 55532, 55541, 55542, 55543, 55570, 55624, 55654, 55656, 55739, 55762, 55868, 55917, 55965, 56001, 56002, 56036, 56579, 57329, 57410, 57458, 57856, 57857, 57858, 57913, 58239, 58240, 58241, 939000, 939001, 939002, 939003, 939004, 7654500, 7654589, 7654612, 7654635, 7654645, 7654728, 7654747, 7654853, 7654865, 7654882, 7654883, 7654884, 7654927, 7654969, 7655085, 7655419, 7655500, 7655502, 7655503, 7655510, 7655519, 7655524, 7655532, 7655570, 7655654, 7655656, 7655739, 7655762, 7655868, 7656001, 7656002, 7656036, 7656579, 7657329, 7657410, 7754500, 7754589, 7754612, 7754635, 7754645, 7754728, 7754747, 7754853, 7754865, 7754882, 7754883, 7754884, 7754927, 7754969, 7755085, 7755419, 7755500, 7755502, 7755503, 7755510, 7755519, 7755524, 7755532, 7755570, 7755654, 7755656, 7755739, 7755762, 7755868, 7756001, 7756002, 7756036, 7756579, 7757329, 7757410);
UPDATE `creature_template` SET `ScriptName` = 'boss_mannoroth_woe' WHERE `entry` IN (54969);
UPDATE `creature_template` SET `ScriptName` = 'boss_perotharn' WHERE `entry` IN (55085);
UPDATE `creature_template` SET `ScriptName` = 'boss_queen_azshara' WHERE `entry` IN (54853);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_debilitator' WHERE `entry` IN (55762);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_doombringer' WHERE `entry` IN (55510);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_enchanted_magus' WHERE `entry` IN (54882, 54883, 54884);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_eye_of_perotharn' WHERE `entry` IN (55868);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_guardian_demon' WHERE `entry` IN (54927);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_hand_of_the_queen' WHERE `entry` IN (54728);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_helper' WHERE `entry` IN (54513, 54635, 54865, 55502, 55541, 55542, 55543, 55917, 55965, 57329, 939000, 939001);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_illidan' WHERE `entry` IN (55500);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_illidan_well' WHERE `entry` IN (55532);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_invader' WHERE `entry` IN (55739, 56001, 56002, 56036, 57410);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_malfurion' WHERE `entry` IN (55570);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_marching_demon' WHERE `entry` IN (54500);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_nozdormu' WHERE `entry` IN (55624);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_trash' WHERE `entry` IN (54589, 54612, 54645, 54747, 55503, 55519, 55654, 55656, 56579);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_tyrande' WHERE `entry` IN (55524);
UPDATE `creature_template` SET `ScriptName` = 'npc_woe_varothen' WHERE `entry` IN (55419);
UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` IN (209366, 209447, 209448, 209541, 209840, 209937, 209997, 209998, 209999, 210000, 210025, 210077, 210078, 210084, 210130, 210234, 939010, 939011);
UPDATE `gameobject_template` SET `ScriptName` = 'go_woe_crystal' WHERE `entry` IN (209366, 209447, 209448);
UPDATE `gameobject_template` SET `ScriptName` = 'go_woe_time_transit_device' WHERE `entry` IN (209997, 209998, 209999, 210000);
