-- Undo of 49_missing_summons.sql (database: acore_world): none of these rows existed before it.
-- Active after a restart of the worldserver.

START TRANSACTION;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceId` = 0 AND `SourceEntry` IN (3734367);
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (373436700);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (3734328, 3734367);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (52226, 54128, 54539, 54541, 63559, 70098, 70257, 70258, 70259, 70260, 65096, 65325, 65409, 65562, 3734328, 3734367);
DELETE FROM `creature_template` WHERE `entry` IN (52226, 54128, 54539, 54541, 63559, 70098, 70257, 70258, 70259, 70260, 65096, 65325, 65409, 65562, 3734328, 3734367);
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (65562);
DELETE FROM `creature_template_addon` WHERE `entry` IN (65562);

COMMIT;
