-- Broken Isles: Emerald Nightmare (map 1520): instance, ways in and out, encounters, access, group finder
-- Undo: 21_raid_instance.sql

DELETE FROM `instance_template` WHERE `map` = 1520;

DELETE FROM `areatrigger` WHERE `entry` IN (10960,10961);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10960,10961);

DELETE FROM `game_graveyard` WHERE `ID` = 5687;

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 8026;

DELETE FROM `instance_encounters` WHERE `entry` IN (3520,3521,3522,3523,3524,3525,3526,3527,3528,3529,3530,3531,3532,3533,3534,3535,3536,3537,3538,3539,3540,3541,3542,3543,3544,3545,3546,3547);

DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1348,1349);

DELETE FROM `dungeon_access_template` WHERE `map_id` = 1520;

DELETE FROM `game_tele` WHERE `name` IN ('EmeraldNightmare','EmeraldNightmareInside');

DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 1520;
