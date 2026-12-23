-- Undo 09_cpp_port_bindings.sql (Stormstout Brewery C++ port bindings): the three spell_script_names rows go, and
-- 55091 gets back the ScriptName 03_ writes.

DELETE FROM `spell_script_names` WHERE `spell_id` IN (107351,106784) AND `ScriptName` = 'spell_barrel_hostile';
DELETE FROM `spell_script_names` WHERE `spell_id` = 106560 AND `ScriptName` = 'spell_ssb_gushing_brew';

UPDATE `creature_template` SET `ScriptName` = 'npc_general_purpose_bunnyJMF'
WHERE `entry` = 55091 AND `ScriptName` = '';
