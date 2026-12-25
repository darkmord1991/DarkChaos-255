-- Way back of 62_quest_targets.sql (database: acore_world). Active after a restart of the worldserver.

START TRANSACTION;

UPDATE `creature_template` SET `ScriptName` = 'npc_training_dummy', `AIName` = '', `unit_flags` = 294912, `HealthModifier` = 15
WHERE `entry` = 55183 AND `AIName` = 'PassiveAI';
UPDATE `creature_template` SET `AIName` = '', `HealthModifier` = 15 WHERE `entry` = 55184 AND `AIName` = 'PassiveAI';
UPDATE `creature_template_addon` SET `auras` = '103079' WHERE `entry` = 55183 AND `auras` IS NULL;

UPDATE `creature_template` SET `HealthModifier` = 405.5804138183594 WHERE `entry` = 56703 AND `HealthModifier` = 8;

UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 59857 AND `AIName` = 'SmartAI';
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 13665 AND `OptionID` = 0;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 59857 AND `id` IN (0, 1);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 13665 AND `SourceEntry` = 0;

UPDATE `gameobject` SET `state` = 1 WHERE `id` = 213313 AND `guid` IN (4438872, 4438898) AND `state` = 0;

COMMIT;
