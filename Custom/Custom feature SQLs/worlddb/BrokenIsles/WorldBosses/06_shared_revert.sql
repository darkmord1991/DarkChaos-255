-- World bosses of the Broken Isles: the ring on the ground
--
-- Undo 06_shared.sql.

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (8600002);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (8600002);

DELETE FROM `creature_template` WHERE `entry` IN (8600002);
