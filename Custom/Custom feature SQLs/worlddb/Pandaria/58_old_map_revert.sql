-- Undo of 58_old_map.sql (database: acore_world)

START TRANSACTION;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (14423, 14424, 14426, 14430) AND `SourceEntry` = 0;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (64312, 64313, 64315, 64327, 64328, 64329);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (64312, 64313, 64315, 64327) AND `AIName` = 'SmartAI';
DELETE FROM `creature` WHERE `id` IN (64328, 64329) AND `guid` IN (3872100, 3872101);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (64328, 64329);
DELETE FROM `creature_template` WHERE `entry` IN (64328, 64329);
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (31312, 31313, 31314, 31315);
DELETE FROM `quest_poi` WHERE `QuestID` IN (31312, 31313, 31314, 31315);
UPDATE `item_template` SET `startquest` = 0 WHERE `entry` = 86404 AND `startquest` = 31312;
DELETE FROM `gameobject_queststarter` WHERE `id` = 213767 AND `quest` = 31315;
DELETE FROM `gameobject_questender` WHERE `id` = 213767 AND `quest` = 31314;
DELETE FROM `creature_questender` WHERE (`id` = 58705 AND `quest` IN (31312, 31313)) OR (`id` = 64314 AND `quest` = 31315);
DELETE FROM `creature_queststarter` WHERE `id` = 58705 AND `quest` IN (31313, 31314);
DELETE FROM `quest_request_items` WHERE `ID` IN (31312, 31315);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (31312, 31313, 31314, 31315);
DELETE FROM `quest_template_addon` WHERE `ID` IN (31312, 31313, 31314, 31315);
DELETE FROM `quest_template` WHERE `ID` IN (31312, 31313, 31314, 31315);

COMMIT;
