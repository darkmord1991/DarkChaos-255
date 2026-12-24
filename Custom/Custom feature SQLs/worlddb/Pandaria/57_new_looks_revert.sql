-- Undo of 57_new_looks.sql (database: acore_world): none of these rows existed before it.
-- Active after a restart of the worldserver.

START TRANSACTION;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceId` = 0 AND `SourceEntry` IN (117821, 118131);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (60831, 60956);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (60831, 60956, 65298, 65334, 66024, 66037, 66038, 66768);
DELETE FROM `creature_template` WHERE `entry` IN (60831, 60956, 65298, 65334, 66024, 66037, 66038, 66768);
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (41007, 41008, 43890, 44743, 44750, 44751, 45436);

COMMIT;
