-- Emerald Sanctum (map 824): takes 25_weekly_boss_credit_exit_vault.sql back.

UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` IN (4030003, 4030004, 4030005) AND `KillCredit1` = 4030002;

UPDATE `creature` SET `spawnMask` = 1 WHERE `guid` = 16622011 AND `id` = 800002 AND `map` = 824;

DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 824;
