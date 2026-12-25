-- Two people of the Broken Isles offered a service their menu did not show: Gentle Rosh (shop) and Amisi Azuregaze in Dalaran (inn).
-- Takes effect at the next restart, no hurry.
-- For the database acore_world. Only the rows that differ from the live tables of 2026-12-24 15:55 CET. Can be run again.
-- Undo: 2026_12_24_02_merchant_menus_undo.sql

SET NAMES utf8mb4 COLLATE utf8mb4_unicode_ci;

-- gossip_menu_option: 2 rows
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 18451 AND `OptionID` IN (1);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 8006106 AND `OptionID` IN (2);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(18451, 1, 1, 'I want to browse your goods.', 3370, 3, 128, 0, 0, 0, 0, '', 0, 0),
(8006106, 2, 5, 'Make this inn your home.', 2822, 8, 65536, 0, 0, 0, 0, '', 0, 0);
