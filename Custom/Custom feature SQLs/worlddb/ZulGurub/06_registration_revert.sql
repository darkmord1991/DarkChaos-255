-- Zul'Gurub (map 859): takes back 06_registration.sql
--
-- Needs a restart.
-- Written by tools/zg_world_make_sql.py: change the tools, not this file.

DELETE FROM `dc_teleporter` WHERE `id` = 178;
DELETE FROM `game_tele` WHERE `id` IN (5842024, 5842025);
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 17213 AND `ID` = 15345;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7230001 AND 7230999 AND `map` = 752 AND `id` IN (859000, 859001);
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11160, 11161);
DELETE FROM `areatrigger` WHERE `entry` IN (11160, 11161, 11162);
DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3920 AND 3937;
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (333, 334);
DELETE FROM `dungeon_access_template` WHERE `map_id` = 859;
DELETE FROM `instance_template` WHERE `map` = 859;
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 859;
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` = 859;
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 859;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 859;
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 859;
