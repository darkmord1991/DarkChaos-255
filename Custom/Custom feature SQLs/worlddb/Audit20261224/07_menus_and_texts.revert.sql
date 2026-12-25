-- Undo of 07_menus_and_texts.sql (database: acore_world)

START TRANSACTION;

UPDATE `creature_template` SET `gossip_menu_id` = 4463 WHERE `entry` = 3749968 AND `gossip_menu_id` = 4484;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 50001 WHERE `MenuID` = 5502 AND `OptionID` = 0;

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 347 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(347, 0, 5, 'Make this inn your home.', 2822, 0, 0, 0, 0, 0, 0, NULL, 0, 0),
(347, 2, 5, 'Make this inn your home.', 2822, 8, 65536, 0, 0, 0, 0, NULL, 0, 0);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 1290 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(1290, 0, 0, 'What can I do at an inn?', 4308, 1, 1, 1221, 0, 0, 0, NULL, 0, 0),
(1290, 1, 5, 'Make this inn your home.', 2822, 0, 0, 0, 0, 0, 0, NULL, 0, 0),
(1290, 2, 1, 'I want to browse your goods.', 3370, 8, 65536, 0, 0, 0, 0, NULL, 0, 0),
(1290, 3, 0, 'What can I do at an inn?', 4308, 1, 1, 1221, 0, 0, 0, NULL, 0, 0),
(1290, 4, 1, 'I want to browse your goods.', 3370, 3, 128, 0, 0, 0, 0, NULL, 0, 0);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 1581 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(1581, 0, 1, 'I want to browse your goods.', 3370, 1, 1, 0, 0, 0, 0, NULL, 0, 0),
(1581, 1, 5, 'Make this inn your home.', 2822, 0, 0, 0, 0, 0, 0, NULL, 0, 0),
(1581, 2, 5, 'Make this inn your home.', 2822, 8, 65536, 0, 0, 0, 0, NULL, 0, 0),
(1581, 3, 1, 'I want to browse your goods.', 3370, 3, 128, 0, 0, 0, 0, NULL, 0, 0);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 1582 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(1582, 0, 5, 'Make this inn your home.', 2822, 0, 0, 0, 0, 0, 0, NULL, 0, 0),
(1582, 1, 1, 'I want to browse your goods.', 3370, 0, 0, 0, 0, 0, 0, NULL, 0, 0),
(1582, 2, 5, 'Make this inn your home.', 2822, 8, 65536, 0, 0, 0, 0, NULL, 0, 0),
(1582, 3, 1, 'I want to browse your goods.', 3370, 3, 128, 0, 0, 0, 0, NULL, 0, 0);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 7046 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(7046, 0, 1, 'Hey Vi''el, show me your wares!', 11913, 0, 0, 0, 0, 0, 0, NULL, 0, 0);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 8903 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(8903, 0, 5, 'Make this inn your home.', 2822, 8, 65536, 0, 0, 0, 0, '', 0, 0),
(8903, 1, 5, 'Make this inn your home.', 2822, 0, 0, 0, 0, 0, 0, NULL, 0, 13623);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 9868 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(9868, 0, 5, 'Make this inn your home.', 2822, 8, 128, 0, 0, 0, 0, NULL, 0, 0),
(9868, 1, 1, 'Let me browse your goods.', 2823, 3, 65536, 0, 0, 0, 0, NULL, 0, 0),
(9868, 2, 1, 'Let me browse your goods.', 2823, 0, 0, 0, 0, 0, 0, NULL, 0, 0);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12059 AND `OptionID` = 1;
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12433 AND `OptionID` = 1;
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12180 AND `OptionID` = 5;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 5, `OptionText` = 'Make this inn your home.'
    WHERE `MenuID` = 12003 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 5, `OptionText` = 'Make this inn your home.'
    WHERE `MenuID` = 12025 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 5, `OptionText` = 'Make this inn your home.'
    WHERE `MenuID` = 12101 AND `OptionID` = 2;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 5, `OptionText` = 'Make this inn your home.'
    WHERE `MenuID` = 12433 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 5, `OptionText` = 'I''d like to make this my home.'
    WHERE `MenuID` = 12596 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 1, `OptionText` = 'I wish to buy from you.'
    WHERE `MenuID` = 11143 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 1, `OptionText` = 'I would like to buy from you.'
    WHERE `MenuID` = 11646 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 1, `OptionText` = 'Make mine Noggenfogger!'
    WHERE `MenuID` = 11731 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 1, `OptionText` = 'Do you have any supplies?'
    WHERE `MenuID` = 12012 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 1, `OptionText` = 'Do you have any supplies?'
    WHERE `MenuID` = 12015 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 1, `OptionText` = 'Let me see what you have for sale, Fiona.'
    WHERE `MenuID` = 12022 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 1, `OptionText` = 'Let me browse your goods.'
    WHERE `MenuID` = 12025 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 1, `OptionText` = 'I want to browse your goods.'
    WHERE `MenuID` = 12033 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 1, `OptionText` = 'Could you repair my gear, Argus?'
    WHERE `MenuID` = 12034 AND `OptionID` = 2;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 1, `OptionText` = 'Let me browse your goods.'
    WHERE `MenuID` = 12101 AND `OptionID` = 3;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 1, `OptionText` = 'Let me browse your goods.'
    WHERE `MenuID` = 12726 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 5, `OptionNpcFlag` = 4096, `ActionMenuID` = 0, `OptionIcon` = 5, `OptionText` = 'Repair my equipment.'
    WHERE `MenuID` = 400101 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 5, `OptionNpcFlag` = 4096, `ActionMenuID` = 0, `OptionIcon` = 5, `OptionText` = 'Repair my equipment.'
    WHERE `MenuID` = 400106 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 9, `OptionText` = 'I would like to go to the battleground.'
    WHERE `MenuID` = 8077 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 0, `OptionText` = 'I wish to unlearn my talents.'
    WHERE `MenuID` = 11154 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 4461, `OptionIcon` = 0, `OptionText` = 'I wish to unlearn my talents.'
    WHERE `MenuID` = 12048 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 0, `OptionText` = 'I wish to unlearn my talents.'
    WHERE `MenuID` = 12527 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 0, `OptionText` = 'I wish to unlearn my talents.'
    WHERE `MenuID` = 12537 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 0, `OptionText` = 'I wish to unlearn my talents.'
    WHERE `MenuID` = 12539 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0, `OptionIcon` = 0, `OptionText` = 'I wish to unlearn my talents.'
    WHERE `MenuID` = 12540 AND `OptionID` = 1;

DELETE FROM `npc_text` WHERE `ID` BETWEEN 50002 AND 50017;
UPDATE `npc_text` SET `ID` = `ID` - 650000 WHERE `ID` BETWEEN 700002 AND 700017;
UPDATE `gossip_menu` SET `TextID` = `TextID` - 650000 WHERE `MenuID` BETWEEN 700002 AND 700017 AND `TextID` BETWEEN 700002 AND 700017;

COMMIT;
