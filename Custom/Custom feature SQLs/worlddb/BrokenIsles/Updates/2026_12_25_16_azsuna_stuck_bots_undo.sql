-- Takes 2026_12_25_16_azsuna_stuck_bots.sql back
-- For the database acore_world.

DELETE FROM `spell_script_names` WHERE `spell_id` = 212754 AND `ScriptName` = 'spell_eye_see_you_eye_of_kilrogg_dc';
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5721351 AND `source_type` = 0;
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (
91082, 91084, 91799, 91800, 92117, 92118, 92375, 92630, 92701, 93333, 93561, 93750, 94208, 94290, 94347, 94929,
95030, 95224, 97143, 97976, 98303, 98743, 101110, 102632, 103549, 104646, 106086, 112444, 5692630);
UPDATE `creature_template_movement` SET `Flight` = 0 WHERE `CreatureId` IN (97953, 108004, 114793);
