-- Zul'Aman (map 826): takes back 04_spawns.sql
--
-- Needs a restart.
-- Written by tools/world_make_sql.py: change the tools, not this file.

DELETE FROM `gameobject_addon` WHERE `guid` BETWEEN 7210001 AND 7210999;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7210001 AND 7210999 AND `map` = 826;
DELETE FROM `creature_formations` WHERE `leaderGUID` BETWEEN 7210001 AND 7211999;
DELETE FROM `waypoint_data` WHERE `id` BETWEEN 7210001 AND 7211999;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 7210001 AND 7211999;
DELETE FROM `creature` WHERE `guid` BETWEEN 7210001 AND 7211999;
