-- Zul'Aman (map 826): takes back 05_scripts.sql
--
-- Needs a restart.
-- Written by tools/world_make_sql.py: change the tools, not this file.

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` BETWEEN 7400000 AND 7499999;
DELETE FROM `spell_script_names` WHERE `ScriptName` LIKE 'spell\_%\_za826';
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '' WHERE `entry` BETWEEN 7400000 AND 7599999;
UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` = 7591460;
