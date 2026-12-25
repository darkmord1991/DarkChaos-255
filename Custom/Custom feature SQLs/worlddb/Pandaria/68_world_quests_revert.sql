-- Way back of 68_world_quests.sql: the world quests of Pandaria go, nothing else was changed
--
-- Database: acore_world. Active after a restart of the worldserver.

DELETE FROM `dc_world_quest` WHERE `quest` BETWEEN 940001 AND 940999;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` BETWEEN 8470001 AND 8499999;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 14 AND `SourceGroup` IN (8470001,8470002);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceEntry` BETWEEN 940001 AND 940999;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` BETWEEN 8470001 AND 8499999;
DELETE FROM `dc_quest_phase` WHERE `quest` BETWEEN 940001 AND 940999;
DELETE FROM `dc_quest_auto_complete` WHERE `quest_id` BETWEEN 940001 AND 940999;
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 940001 AND 940999;
DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 940001 AND 940999;
DELETE FROM `quest_poi_points` WHERE `QuestID` BETWEEN 940001 AND 940999;
DELETE FROM `quest_poi` WHERE `QuestID` BETWEEN 940001 AND 940999;
DELETE FROM `quest_request_items` WHERE `ID` BETWEEN 940001 AND 940999;
DELETE FROM `quest_offer_reward` WHERE `ID` BETWEEN 940001 AND 940999;
DELETE FROM `quest_template_addon` WHERE `ID` BETWEEN 940001 AND 940999;
DELETE FROM `quest_template` WHERE `ID` BETWEEN 940001 AND 940999;
DELETE FROM `game_event_gameobject` WHERE `guid` BETWEEN 6110001 AND 6149999;
DELETE FROM `game_event_creature` WHERE `guid` BETWEEN 6110001 AND 6149999;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 6110001 AND 6149999 AND `id` BETWEEN 8470001 AND 8499999;
DELETE FROM `creature` WHERE `guid` BETWEEN 6110001 AND 6149999 AND `id` BETWEEN 8470001 AND 8499999;
DELETE FROM `creature_text` WHERE `CreatureID` BETWEEN 8470001 AND 8499999;
DELETE FROM `gossip_menu` WHERE `MenuID` BETWEEN 8470001 AND 8499999;
DELETE FROM `npc_text` WHERE `ID` BETWEEN 8470001 AND 8499999;
DELETE FROM `creature_loot_template` WHERE `Entry` BETWEEN 8470001 AND 8499999;
DELETE FROM `gameobject_template` WHERE `entry` BETWEEN 8470001 AND 8499999;
DELETE FROM `creature_equip_template` WHERE `CreatureID` BETWEEN 8470001 AND 8499999;
DELETE FROM `creature_template_resistance` WHERE `CreatureID` BETWEEN 8470001 AND 8499999;
DELETE FROM `creature_template_movement` WHERE `CreatureId` BETWEEN 8470001 AND 8499999;
DELETE FROM `creature_template_addon` WHERE `entry` BETWEEN 8470001 AND 8499999;
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 8470001 AND 8499999;
DELETE FROM `creature_template` WHERE `entry` BETWEEN 8470001 AND 8499999;
