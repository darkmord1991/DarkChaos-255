-- Scarlet Citadel (map 816): takes back 01 to 08. All rows are inside the ids reserved for this dungeon; nothing else is touched.
-- Characters standing inside should leave first. Needs a restart, like the files themselves.

DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 816;
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 816;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 816;
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 816;
DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3740 AND 3754;
DELETE FROM `creature_loot_template` WHERE `Entry` BETWEEN 5842000 AND 5842999;
DELETE FROM `creature_text` WHERE `CreatureID` BETWEEN 5842000 AND 5842999;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` BETWEEN 5842000 AND 5842999;
DELETE FROM `creature_formations` WHERE `memberGUID` BETWEEN 16761000 AND 16761999;
DELETE FROM `creature` WHERE `guid` BETWEEN 16761000 AND 16761999 AND `id` BETWEEN 5842000 AND 5842999;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 16581000 AND 16581001 AND `id` = 5843000;
DELETE FROM `gameobject_template` WHERE `entry` = 5843000;
DELETE FROM `creature_equip_template` WHERE `CreatureID` BETWEEN 5842000 AND 5842999;
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 5842000 AND 5842999;
DELETE FROM `creature_template` WHERE `entry` BETWEEN 5842000 AND 5842999;
DELETE FROM `game_tele` WHERE `id` = 5842000;
DELETE FROM `areatrigger_teleport` WHERE `ID` = 70816;
DELETE FROM `areatrigger` WHERE `entry` = 70816;
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 17100;
DELETE FROM `dungeon_access_template` WHERE `id` BETWEEN 1293 AND 1295 AND `map_id` = 816;
DELETE FROM `instance_template` WHERE `map` = 816;

SELECT 'rows left in creature_template (want 0)' AS `check`,
    CAST(COUNT(*) AS CHAR) AS `result`
    FROM `creature_template` WHERE `entry` BETWEEN 5842000 AND 5842999
UNION ALL SELECT 'rows left in creature (want 0)',
    CAST(COUNT(*) AS CHAR)
    FROM `creature` WHERE `guid` BETWEEN 16761000 AND 16761999
UNION ALL SELECT 'rows left in instance_template (want 0)',
    CAST(COUNT(*) AS CHAR)
    FROM `instance_template` WHERE `map` = 816;
