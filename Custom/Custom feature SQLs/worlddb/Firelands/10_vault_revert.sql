-- Undo of 10_vault.sql
DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 720;
DELETE FROM `dc_vault_loot_table` WHERE `source` = 'Firelands';
UPDATE `dc_vault_loot_table` SET `item_level_max` = 470 WHERE `source` IN ('Timbermaw Hold', 'Emerald Sanctum');
