-- Undo of 18_missing_quest_enders.sql
-- For the database acore_world. Can be run again. Takes effect at the next restart.

DELETE FROM `creature_queststarter` WHERE `id` = 3641678 AND `quest` = 25945;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(3641678, 25945);
DELETE FROM `gameobject_questender` WHERE `id` = 4806944 AND `quest` = 28189;
DELETE FROM `creature_queststarter` WHERE `id` = 56112 AND `quest` = 30128;
DELETE FROM `creature_questender` WHERE (`id` = 3652488 AND `quest` = 29284) OR (`id` = 3652986 AND `quest` = 29202) OR (`id` = 53524 AND `quest` = 29335) OR (`id` = 56112 AND `quest` = 30129);
DELETE FROM `creature` WHERE `guid` IN (15351030, 15351031) AND `id` IN (3652488, 3652986);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 3652986;
DELETE FROM `creature_model_info` WHERE `DisplayID` = 38116;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3652488, 3652986);
DELETE FROM `creature_template` WHERE `entry` IN (3652488, 3652986);
