-- Inns, shops, a flight master and talent lines that nobody could reach (database: acore_world)
--
-- A line of a menu is only shown when its service fits the person. Older imports of Cataclysm menus wrote "no service" into
-- many lines, also into some menus of the original game. Found by a check of everybody in the world who offers a service.
--  1. Menus of the original game get their own lines back: 347, 1290, 1581, 1582, 7046 (Vi'el in Winterspring), 8903, 9868.
--     At ten inns a line "I want to browse your goods." set the hearthstone, and "Trick or Treat!" of Hallow's End was gone.
--     Raene Wolfrunner answers with her own text again (5502).
--  2. Victor's Point in the Twilight Highlands: Angus Stillmountain (45904) had no flight line, so his flight point could be
--     neither learned nor used.
--  3. Innkeepers: Caretaker Nuunwa, The Great Pisani, Denmother Ulrica, Commander Hickley, Provisioner Elda.
--  4. Shops: Gorbold Steelhand (also the one of the original game), Hegrid Blazewing, D'lom the Collector, Fiona, Urk Gagbaz,
--     Argus Highbeacon, Eliza Darkgrin, Apprentice Crispin, Roman Garner, Sprinkle Noggenfogger, and on the Giant Isles Tinker
--     Sprocketwrench and Grizzek Fizzlecrank.
--  5. Su'ura Swiftarrow leads to her battleground again. Seven class trainers can reset talents. Lareth Beld (750), a mage
--     trainer, had the menu of a paladin trainer, so no mage could learn from him.
--  6. Nedric and Therisa Sallow teach Inscription, the one profession they have lessons for here.
--  7. Bodley in Blackrock, Deputy Willem in Northshire and Remy "Two Times" in Goldshire spoke the texts of our dungeon quest
--     masters.
--
-- Active after a restart of the worldserver. Can be run twice. Way back: 07_menus_and_texts.revert.sql

START TRANSACTION;

-- 1. Menus of the original game (8903 also gets a shop line; it shows only for a vendor, Roman Garner)

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 347 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(347, 0, 0, 'Trick or Treat!', 10693, 1, 1, 0, 0, 0, 0, '', 0, 0),
(347, 2, 5, 'Make this inn your home.', 2822, 8, 65536, 0, 0, 0, 0, '', 0, 0),
(347, 3, 1, 'Let me browse your goods.', 2823, 3, 128, 0, 0, 0, 0, '', 0, 0);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 1290 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(1290, 0, 0, 'Trick or Treat!', 10693, 1, 1, 0, 0, 0, 0, '', 0, 0),
(1290, 2, 5, 'Make this inn your home.', 2822, 8, 65536, 0, 0, 0, 0, '', 0, 0),
(1290, 3, 0, 'What can I do at an inn?', 4308, 1, 1, 1221, 0, 0, 0, '', 0, 0),
(1290, 4, 1, 'I want to browse your goods.', 3370, 3, 128, 0, 0, 0, 0, '', 0, 0);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 1581 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(1581, 0, 0, 'Trick or Treat!', 10693, 1, 1, 0, 0, 0, 0, '', 0, 0),
(1581, 2, 5, 'Make this inn your home.', 2822, 8, 65536, 0, 0, 0, 0, '', 0, 0),
(1581, 3, 1, 'I want to browse your goods.', 3370, 3, 128, 0, 0, 0, 0, '', 0, 0);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 1582 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(1582, 2, 5, 'Make this inn your home.', 2822, 8, 65536, 0, 0, 0, 0, '', 0, 0),
(1582, 3, 1, 'I want to browse your goods.', 3370, 3, 128, 0, 0, 0, 0, '', 0, 0);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 9868 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(9868, 1, 5, 'Make this inn your home.', 2822, 8, 65536, 0, 0, 0, 0, '', 0, 0),
(9868, 2, 1, 'Let me browse your goods.', 8097, 3, 128, 0, 0, 0, 0, '', 0, 0);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 8903 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(8903, 0, 5, 'Make this inn your home.', 2822, 8, 65536, 0, 0, 0, 0, '', 0, 0),
(8903, 1, 1, 'Let me browse your goods.', 2823, 3, 128, 0, 0, 0, 0, '', 0, 0);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 7046 AND `OptionID` IN (0, 1, 2, 3, 4);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(7046, 0, 1, 'Hey Vi''el, show me your wares!', 11913, 3, 128, 0, 0, 0, 0, '', 0, 0);

UPDATE `gossip_menu_option` SET `ActionMenuID` = 5501 WHERE `MenuID` = 5502 AND `OptionID` = 0;

-- 2. The flight point of Victor's Point
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12059 AND `OptionID` = 1;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(12059, 1, 2, 'I need a ride.', 3409, 4, 8192, 0, 0, 0, 0, '', 0, 0);

-- 3. Inns
UPDATE `gossip_menu_option` SET `OptionType` = 8, `OptionNpcFlag` = 65536 WHERE `MenuID` = 12003 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 8, `OptionNpcFlag` = 65536 WHERE `MenuID` = 12025 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 8, `OptionNpcFlag` = 65536 WHERE `MenuID` = 12101 AND `OptionID` = 2;
UPDATE `gossip_menu_option` SET `OptionType` = 8, `OptionNpcFlag` = 65536 WHERE `MenuID` = 12433 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 8, `OptionNpcFlag` = 65536 WHERE `MenuID` = 12596 AND `OptionID` = 0;

-- 4. Shops
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12433 AND `OptionID` = 1;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(12433, 1, 1, 'Let me browse your goods.', 2823, 3, 128, 0, 0, 0, 0, '', 0, 0);

UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128 WHERE `MenuID` = 11143 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128 WHERE `MenuID` = 11646 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128 WHERE `MenuID` = 11731 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128 WHERE `MenuID` = 12012 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128 WHERE `MenuID` = 12015 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128 WHERE `MenuID` = 12022 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128 WHERE `MenuID` = 12025 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128 WHERE `MenuID` = 12033 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128 WHERE `MenuID` = 12034 AND `OptionID` = 2;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128 WHERE `MenuID` = 12101 AND `OptionID` = 3;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128 WHERE `MenuID` = 12726 AND `OptionID` = 0;

UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128, `OptionIcon` = 1, `OptionText` = 'Show me your goods and repair my equipment.'
    WHERE `MenuID` = 400101 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128, `OptionIcon` = 1, `OptionText` = 'Show me your goods and repair my equipment.'
    WHERE `MenuID` = 400106 AND `OptionID` = 0;

-- 5. Battleground and talents
UPDATE `gossip_menu_option` SET `OptionType` = 12, `OptionNpcFlag` = 1048576 WHERE `MenuID` = 8077 AND `OptionID` = 0;

UPDATE `gossip_menu_option` SET `OptionType` = 16, `OptionNpcFlag` = 16, `ActionMenuID` = 4461 WHERE `MenuID` = 11154 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 16, `OptionNpcFlag` = 16, `ActionMenuID` = 4461 WHERE `MenuID` = 12048 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 16, `OptionNpcFlag` = 16, `ActionMenuID` = 4461 WHERE `MenuID` = 12527 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 16, `OptionNpcFlag` = 16, `ActionMenuID` = 4461 WHERE `MenuID` = 12537 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 16, `OptionNpcFlag` = 16, `ActionMenuID` = 4461 WHERE `MenuID` = 12539 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 16, `OptionNpcFlag` = 16, `ActionMenuID` = 4461 WHERE `MenuID` = 12540 AND `OptionID` = 1;

UPDATE `creature_template` SET `gossip_menu_id` = 4484 WHERE `entry` = 3749968 AND `gossip_menu_id` = 4463;

-- 6. Inscription
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12180 AND `OptionID` = 5;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(12180, 5, 3, 'Train me in Inscription.', 47113, 5, 16, 0, 0, 0, 0, '', 0, 0);

-- 7. Bodley, Deputy Willem and Remy "Two Times" tell their own stories again. Texts of our dungeon quest masters had taken
--    their numbers 50002 to 50017; those move to 700002 to 700017.
UPDATE `npc_text` SET `ID` = `ID` + 650000 WHERE `ID` BETWEEN 50002 AND 50017 AND `BroadcastTextID0` = 0 AND `Probability0` = 1;
UPDATE `gossip_menu` SET `TextID` = `TextID` + 650000 WHERE `MenuID` BETWEEN 700002 AND 700017 AND `TextID` BETWEEN 50002 AND 50017;
DELETE FROM `npc_text` WHERE `ID` BETWEEN 50002 AND 50017;
INSERT INTO `npc_text` (`ID`, `text0_0`, `BroadcastTextID0`, `Probability0`, `VerifiedBuild`) VALUES
(50002, NULL, 11772, 1, 0),
(50003, NULL, 11916, 1, 0),
(50004, NULL, 11918, 1, 0),
(50005, NULL, 11920, 1, 0),
(50006, NULL, 11922, 1, 0),
(50007, NULL, 11924, 1, 0),
(50008, NULL, 11926, 1, 0),
(50009, NULL, 11830, 1, 0),
(50010, NULL, 11774, 1, 0),
(50011, NULL, 11777, 1, 0),
(50012, NULL, 11779, 1, 0),
(50013, NULL, 11781, 1, 0),
(50014, NULL, 11785, 1, 0),
(50015, NULL, 11787, 1, 0),
(50016, 'Hello there, $c.  Normally I\'d be out on the beat looking after the folk of Stormwind, but a lot of the Stormwind guards are fighting in the other lands.  So here I am, deputized and offering bounties when I\'d rather be on patrol...', 0, 0, 1),
(50017, 'Hey there, friend.  My name\'s Remy.$BI\'m from Redridge to the east, and came here looking for business, looking for business.  You got any...got any??', 0, 0, 1);

COMMIT;
