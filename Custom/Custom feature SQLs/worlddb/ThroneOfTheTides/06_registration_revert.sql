-- Throne of the Tides (map 643): takes back 06_registration.sql
--
-- Needs a restart.
-- Written by tools/tott_world_make_sql.py: change the tools, not this file.

DELETE FROM `dc_teleporter` WHERE `id` = 177;
DELETE FROM `game_tele` WHERE `id` IN (5842006, 5842007);
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 4738 AND `ID` = 1805;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7220001 AND 7220999 AND `map` = 753 AND `id` IN (643000, 643001);
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (6073, 6197, 6201);
DELETE FROM `areatrigger` WHERE `entry` IN (6073, 6197, 6201);
DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3908 AND 3919;
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (302, 324);
DELETE FROM `dungeon_access_template` WHERE `map_id` = 643;
DELETE FROM `instance_template` WHERE `map` = 643;
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 643;
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` = 643;
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 643;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 643;
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 643;
