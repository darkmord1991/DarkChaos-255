-- DarkChaos: revert of 10_zone_scripts_round7.sql (Pandaria zone scripts round 7, Valley of the Four Winds).
-- Puts back the values FourWinds/02-09 write. Re-runnable. Restart the worldserver after it. Run
-- 11_zone_scripts_round7_spellclick_revert.sql with it.
--
-- What it reverts: the faction of 58439 (back to 35); the npcflag and AIName of the Untilled Soil 59985; the
-- smart_scripts rows 56133 id 3, 59985 and 59849 id 4; the creatures 3871002 and 3871003 (59985).
--
-- What it leaves (trimmed 2026-12-21 CET): the ScriptNames of 56723, 59874, 56474 and 58341, the spell_script_names
-- rows 106266, 106276, 106309, 108817 and 115092, and faction 14 on 58014 and 58017. Since round 7 of the generator,
-- FourWinds/02_templates.sql and 08_smartai.sql write them (the ScriptNames and spells from
-- tools/data/ported_scripts.json, the two factions as template fixes), so reverting 10 must not undo them.

UPDATE `creature_template` SET `faction` = 35 WHERE `entry` = 58439;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 59985;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 56133 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 59985;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 59849 AND `id` = 4;
DELETE FROM `creature` WHERE `guid` IN (3871002, 3871003) AND `id` = 59985;
