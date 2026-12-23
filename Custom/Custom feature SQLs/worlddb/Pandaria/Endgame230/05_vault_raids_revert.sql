-- Undo 05_vault_raids.sql
DELETE FROM `dc_vault_loot_table` WHERE `source` LIKE 'Level 230 raid - %';
DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` IN (1008,1009,996,1098,1136);
