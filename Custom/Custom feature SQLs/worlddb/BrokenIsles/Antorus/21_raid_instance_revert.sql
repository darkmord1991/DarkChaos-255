-- Broken Isles: Antorus (map 1712): instance, ways in and out, encounters, access, group finder
-- Undo: 21_raid_instance.sql

DELETE FROM `instance_template` WHERE `map` = 1712;

DELETE FROM `areatrigger` WHERE `entry` IN (11040,11041);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11040,11041);

DELETE FROM `game_graveyard` WHERE `ID` = 6161;

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 8638;

DELETE FROM `instance_encounters` WHERE `entry` IN (3680,3681,3682,3683,3684,3685,3686,3687,3688,3689,3690,3691,3692,3693,3694,3695,3696,3697,3698,3699,3700,3701,3702,3703,3704,3705,3706,3707,3708,3709,3710,3711,3712,3713,3714,3715,3716,3717,3718,3719,3720,3721,3722,3723);

DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1640,1641);

DELETE FROM `dungeon_access_template` WHERE `map_id` = 1712;

DELETE FROM `game_tele` WHERE `name` IN ('Antorus','AntorusInside');

DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 1712;
