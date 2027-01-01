-- Zul'Aman (map 826): takes back 06_registration.sql
--
-- Needs a restart.
-- Written by tools/world_make_sql.py: change the tools, not this file.

DELETE FROM `dc_teleporter` WHERE `id` = 814;
DELETE FROM `game_tele` WHERE `id` IN (5842004, 5842005);
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 3805 AND `ID` IN (15113, 15132);
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7210001 AND 7210999 AND `map` = 751;
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11150, 11151);
DELETE FROM `areatrigger` WHERE `entry` IN (11150, 11151);
DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3890 AND 3907;
DELETE FROM `dungeon_access_template` WHERE `map_id` = 826;
DELETE FROM `instance_template` WHERE `map` = 826;
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 826;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 826;
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 826;
