-- Broken Isles: Trial of Valor (map 1648): instance, ways in and out, encounters, access, group finder
-- Undo: 21_raid_instance.sql

DELETE FROM `instance_template` WHERE `map` = 1648;

DELETE FROM `areatrigger` WHERE `entry` IN (10980,10981);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10980,10981);

DELETE FROM `game_graveyard` WHERE `ID` = 5779;

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 8440;

DELETE FROM `instance_encounters` WHERE `entry` IN (3560,3561,3562,3563,3564,3565,3566,3567,3568,3569,3570,3571);

DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1437,1439);

DELETE FROM `dungeon_access_template` WHERE `map_id` = 1648;

DELETE FROM `game_tele` WHERE `name` IN ('TrialOfValor','TrialOfValorInside');

DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 1648;
