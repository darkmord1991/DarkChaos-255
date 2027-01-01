-- Hour of Twilight (map 940): takes back 06_registration.sql
--
-- Needs a restart.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py hot: change the tools, not this file.

DELETE FROM `dc_teleporter` WHERE `id` = 179;
DELETE FROM `game_tele` WHERE `id` IN (5842026, 5842027);
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 5844 AND `ID` = 15342;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7240001 AND 7240999 AND `map` = 752 AND `id` IN (209841, 210009);
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11170, 11171);
DELETE FROM `areatrigger` WHERE `entry` IN (11170, 11171, 11172);
DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3940 AND 3948;
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (438, 439);
DELETE FROM `dungeon_access_template` WHERE `map_id` = 940;
DELETE FROM `instance_template` WHERE `map` = 940;
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 940;
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` = 940;
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 940;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 940;
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 940;
