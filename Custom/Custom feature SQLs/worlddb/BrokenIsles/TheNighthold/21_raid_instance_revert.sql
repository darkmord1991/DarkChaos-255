-- Broken Isles: The Nighthold (map 1530): instance, ways in and out, encounters, access, group finder
-- Undo: 21_raid_instance.sql

DELETE FROM `instance_template` WHERE `map` = 1530;

DELETE FROM `areatrigger` WHERE `entry` IN (11000,11001);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11000,11001);

DELETE FROM `game_graveyard` WHERE `ID` = 5708;

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 8025;

DELETE FROM `instance_encounters` WHERE `entry` IN (3600,3601,3602,3603,3604,3605,3606,3607,3608,3609,3610,3611,3612,3613,3614,3615,3616,3617,3618,3619,3620,3621,3622,3623,3624,3625,3626,3627,3628,3629,3630,3631,3632,3633,3634,3635,3636,3637,3638,3639);

DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1351,1352);

DELETE FROM `dungeon_access_template` WHERE `map_id` = 1530;

DELETE FROM `game_tele` WHERE `name` IN ('TheNighthold','TheNightholdInside');

DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 1530;
