-- --------------------------------------------------------------------------
-- Gilneas City (map 815): takes everything of the other files out again
--
-- All of these ids were empty before the import, so deleting them restores the old state.
-- Written by tools/gen_gilneas_city.py: change the script, not this file.
-- --------------------------------------------------------------------------

DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3730 AND 3737;
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11140, 11141);
DELETE FROM `areatrigger` WHERE `entry` IN (11140, 11141);
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 815;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 815;
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 815;
DELETE FROM `reference_loot_template` WHERE `Entry` = 5840900;
DELETE FROM `creature_loot_template` WHERE `Entry` BETWEEN 5840000 AND 5840999;
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 5841134;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` BETWEEN 5840000 AND 5840999;
DELETE FROM `creature_text` WHERE `CreatureID` BETWEEN 5840000 AND 5840999;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 16580000 AND 16580999 AND `id` BETWEEN 5841001 AND 5841999;
DELETE FROM `gameobject_template_addon` WHERE `entry` BETWEEN 5841001 AND 5841999;
DELETE FROM `gameobject_template` WHERE `entry` BETWEEN 5841001 AND 5841999;
DELETE FROM `page_text` WHERE `ID` BETWEEN 5840000 AND 5840099;
DELETE FROM `creature_formations` WHERE `leaderGUID` BETWEEN 16760000 AND 16760999 OR `memberGUID` BETWEEN 16760000 AND 16760999;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 16760000 AND 16760999;
DELETE FROM `waypoint_data` WHERE `id` BETWEEN 167600000 AND 167609990;
DELETE FROM `creature` WHERE `guid` BETWEEN 16760000 AND 16760999 AND `id` BETWEEN 5840000 AND 5840999;
DELETE FROM `creature_template_movement` WHERE `CreatureId` BETWEEN 5840000 AND 5840999;
DELETE FROM `creature_equip_template` WHERE `CreatureID` BETWEEN 5840000 AND 5840999;
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 5840000 AND 5840999;
DELETE FROM `creature_template` WHERE `entry` BETWEEN 5840000 AND 5840999;
DELETE FROM `game_tele` WHERE `id` IN (5840000, 5840001);
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 5208;
DELETE FROM `dungeon_access_template` WHERE `id` IN (1290, 1291, 1292);
DELETE FROM `instance_template` WHERE `map` = 815;
