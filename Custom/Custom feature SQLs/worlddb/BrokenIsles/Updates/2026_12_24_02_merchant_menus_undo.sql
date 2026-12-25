-- Undo of 2026_12_24_02_merchant_menus.sql
-- For the database acore_world. Only the rows that differ from the live tables of 2026-12-24 15:55 CET. Can be run again.
-- Only as long as nobody changed the same rows later.

SET NAMES utf8mb4 COLLATE utf8mb4_unicode_ci;

-- gossip_menu_option: 2 rows, 0 of them stay
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 18451 AND `OptionID` IN (1);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 8006106 AND `OptionID` IN (2);
