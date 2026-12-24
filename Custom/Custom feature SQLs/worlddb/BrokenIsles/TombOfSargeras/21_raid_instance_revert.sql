-- Broken Isles: Tomb of Sargeras (map 1676): instance, ways in and out, encounters, access, group finder
-- Undo: 21_raid_instance.sql

DELETE FROM `instance_template` WHERE `map` = 1676;

DELETE FROM `areatrigger` WHERE `entry` IN (11020,11021);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11020,11021);

DELETE FROM `game_graveyard` WHERE `ID` = 5890;

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 8524;

DELETE FROM `instance_encounters` WHERE `entry` IN (3640,3641,3642,3643,3644,3645,3646,3647,3648,3649,3650,3651,3652,3653,3654,3655,3656,3657,3658,3659,3660,3661,3662,3663,3664,3665,3666,3667,3668,3669,3670,3671,3672,3673,3674,3675);

DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1525,1526);

DELETE FROM `dungeon_access_template` WHERE `map_id` = 1676;

DELETE FROM `game_tele` WHERE `name` IN ('TombOfSargeras','TombOfSargerasInside');

DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 1676;
