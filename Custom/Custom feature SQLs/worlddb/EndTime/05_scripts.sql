-- End Time (map 938): names of the C++ scripts
--
-- Run it again after 03_templates.sql. The core reads the name of the normal entry in all modes, so the heroic and Mythic templates have none.
-- No SmartAI: every kind that does something has a C++ script (HourOfTwilight/05_SCRIPT_NOTES_END_TIME.md).
-- Written by HourOfTwilight/tools/cot_world_make_sql.py et: change the tools, not this file.

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '' WHERE `entry` IN (54123, 54191, 54403, 54431, 54432, 54434, 54445, 54446, 54476, 54486, 54488, 54489, 54494, 54507, 54508, 54511, 54512, 54517, 54542, 54543, 54544, 54550, 54552, 54553, 54556, 54566, 54574, 54580, 54581, 54582, 54585, 54594, 54597, 54639, 54687, 54688, 54690, 54691, 54693, 54699, 54700, 54701, 54751, 54795, 54867, 54920, 54923, 54945, 57855, 57864, 938000, 938001, 938002, 938003, 938004, 938005, 938006, 7654123, 7654191, 7654403, 7654431, 7654432, 7654434, 7654445, 7654446, 7654494, 7654507, 7654508, 7654511, 7654512, 7654543, 7654544, 7654550, 7654552, 7654553, 7654566, 7654574, 7654580, 7654581, 7654582, 7654585, 7654594, 7654597, 7654639, 7654687, 7654688, 7654690, 7654691, 7654693, 7654699, 7654700, 7654701, 7654795, 7654920, 7654923, 7754123, 7754191, 7754403, 7754431, 7754432, 7754434, 7754445, 7754446, 7754494, 7754507, 7754508, 7754511, 7754512, 7754543, 7754544, 7754550, 7754552, 7754553, 7754566, 7754574, 7754580, 7754581, 7754582, 7754585, 7754594, 7754597, 7754639, 7754687, 7754688, 7754690, 7754691, 7754693, 7754699, 7754700, 7754701, 7754795, 7754920, 7754923);
UPDATE `creature_template` SET `ScriptName` = 'boss_echo_of_baine' WHERE `entry` IN (54431);
UPDATE `creature_template` SET `ScriptName` = 'boss_echo_of_jaina' WHERE `entry` IN (54445);
UPDATE `creature_template` SET `ScriptName` = 'boss_echo_of_sylvanas' WHERE `entry` IN (54123);
UPDATE `creature_template` SET `ScriptName` = 'boss_echo_of_tyrande' WHERE `entry` IN (54544);
UPDATE `creature_template` SET `ScriptName` = 'boss_murozond' WHERE `entry` IN (54432);
UPDATE `creature_template` SET `ScriptName` = 'npc_et_arcane_circle' WHERE `entry` IN (54639);
UPDATE `creature_template` SET `ScriptName` = 'npc_et_baines_totem' WHERE `entry` IN (54434);
UPDATE `creature_template` SET `ScriptName` = 'npc_et_burning_ground' WHERE `entry` IN (54550, 54566, 54585);
UPDATE `creature_template` SET `ScriptName` = 'npc_et_flarecore_ember' WHERE `entry` IN (54446);
UPDATE `creature_template` SET `ScriptName` = 'npc_et_fountain_of_light' WHERE `entry` IN (54795);
UPDATE `creature_template` SET `ScriptName` = 'npc_et_frost_blade' WHERE `entry` IN (54494);
UPDATE `creature_template` SET `ScriptName` = 'npc_et_helper' WHERE `entry` IN (54403, 54508, 54542, 54594, 54597, 938000, 938001);
UPDATE `creature_template` SET `ScriptName` = 'npc_et_moonlance' WHERE `entry` IN (54574, 54580, 54581, 54582);
UPDATE `creature_template` SET `ScriptName` = 'npc_et_nozdormu' WHERE `entry` IN (54476, 54751, 54867);
UPDATE `creature_template` SET `ScriptName` = 'npc_et_risen_ghoul' WHERE `entry` IN (54191);
UPDATE `creature_template` SET `ScriptName` = 'npc_et_trash' WHERE `entry` IN (54507, 54511, 54512, 54543, 54552, 54553, 54687, 54688, 54690, 54691, 54693, 54699, 54700, 54701, 54920, 54923);
UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` IN (209249, 209318, 209437, 209438, 209439, 209440, 209441, 209442, 209443, 209670, 209693, 209694, 209695, 209839, 209990, 210014, 210104, 210105);
UPDATE `gameobject_template` SET `ScriptName` = 'go_et_fragment_of_jainas_staff' WHERE `entry` IN (209318);
UPDATE `gameobject_template` SET `ScriptName` = 'go_et_hourglass_of_time' WHERE `entry` IN (209249);
UPDATE `gameobject_template` SET `ScriptName` = 'go_et_time_transit_device' WHERE `entry` IN (209437, 209438, 209439, 209440, 209441, 209442, 209443);
