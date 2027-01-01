-- End Time (map 938): takes back 06_registration.sql
--
-- Needs a restart.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py et: change the tools, not this file.

DELETE FROM `dc_teleporter` WHERE `id` = 184;
DELETE FROM `game_tele` WHERE `id` IN (5842028, 5842029);
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 5789 AND `ID` = 15342;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7250001 AND 7250999 AND `map` = 752 AND `id` IN (209839, 210014);
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11180, 11181);
DELETE FROM `areatrigger` WHERE `entry` IN (11180, 11181, 11182, 11183);
DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3950 AND 3958;
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (434, 435);
DELETE FROM `dungeon_access_template` WHERE `map_id` = 938;
DELETE FROM `instance_template` WHERE `map` = 938;
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 938;
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` = 938;
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 938;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 938;
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 938;
