-- Timbermaw Hold (map 819): takes 19_exit_and_vault.sql back.

UPDATE `creature` SET `spawnMask` = 1 WHERE `guid` = 16712042 AND `id` = 800002 AND `map` = 819;

DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 819;
