-- Well of Eternity (map 939): takes back 06_registration.sql
--
-- Needs a restart.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py woe: change the tools, not this file.

DELETE FROM `dc_teleporter` WHERE `id` = 185;
DELETE FROM `game_tele` WHERE `id` IN (5842030, 5842031);
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 17234 AND `ID` = 15342;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7260001 AND 7260999 AND `map` = 752 AND `id` IN (209840);
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11190, 11191);
DELETE FROM `areatrigger` WHERE `entry` IN (11190, 11191);
DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3970 AND 3978;
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (436, 437);
DELETE FROM `dungeon_access_template` WHERE `map_id` = 939;
DELETE FROM `instance_template` WHERE `map` = 939;
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 939;
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` = 939;
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 939;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 939;
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 939;
