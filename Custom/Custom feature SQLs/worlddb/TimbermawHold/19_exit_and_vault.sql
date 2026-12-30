-- Timbermaw Hold (map 819): teleporter in every mode, Great Vault item level
--
-- The teleporter at the entrance stood in one mode of three. The Great Vault had no item level for this raid and offered item
-- level 264 (level 80 gear); the raid's own items in dc_vault_loot_table cover 440 to 470.
-- Can be run again. Works from the next server start. Undo: 19_exit_and_vault_undo.sql.

UPDATE `creature` SET `spawnMask` = 7 WHERE `guid` = 16712042 AND `id` = 800002 AND `map` = 819;

DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 819;
INSERT INTO `dc_vault_raid_item_level` (`map_id`, `difficulty`, `item_level`, `comment`) VALUES
(819, 0, 450, 'Timbermaw Hold, first mode'),
(819, 1, 450, 'Timbermaw Hold, second mode'),
(819, 2, 450, 'Timbermaw Hold, third mode');
