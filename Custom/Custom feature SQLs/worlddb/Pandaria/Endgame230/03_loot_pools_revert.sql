-- Undo 03_loot_pools.sql

DELETE FROM `dc_heroic_loot_pool` WHERE `source` LIKE 'Level 230 %' AND `item_level_min` BETWEEN 738 AND 742;
DELETE FROM `dc_vault_loot_table` WHERE `source` LIKE 'Level 230 %' AND `item_level_min` BETWEEN 746 AND 761;
