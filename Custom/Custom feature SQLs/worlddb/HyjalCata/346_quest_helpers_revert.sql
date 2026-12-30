-- Hyjal (map 750): takes 346_quest_helpers.sql back.

DELETE FROM `creature_template` WHERE `entry` IN (3640955, 3640956, 3640999, 3641287, 3641942);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3640955, 3640956, 3640999, 3641287, 3641942);
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 3641287;
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (32208, 32367, 34372);
DELETE FROM `event_scripts` WHERE `id` IN (24583, 24606, 24699);
UPDATE `item_template` SET `spellid_1` = 0, `spellcooldown_1` = -1 WHERE `entry` IN (54814, 55153, 55179, 56003);
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND (`entryorguid` IN (3640955, 3640956, 3640999, 3641287, 3641942, 3641255, 3640845) OR (`entryorguid` IN (3640814, 3640998, 3639726) AND `id` > 0))) OR (`source_type` = 1 AND `entryorguid` BETWEEN 3803092 AND 3803096);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3641255, 3640845);
UPDATE `creature_template` SET `flags_extra` = `flags_extra` & ~2097152 WHERE `entry` IN (3640814, 3640998, 3641255, 3640845);
UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` BETWEEN 3803092 AND 3803096;
DELETE FROM `creature_text` WHERE `CreatureID` IN (3640955, 3641287, 3640814, 3641255, 3640845);
