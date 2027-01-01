-- Throne of the Tides (map 643): bosses, Neptulon's Cache, trash, and their gear made for level 165-178
--
-- The rows of Cataclysm. A boss drops one piece, the cache holds 2 of ten and in heroic mode a Chaos Orb, as the last bosses of Grim Batol
-- and Lost City do. Trash: cata_world without three quest things of Vashj'ir; one list for both modes, as in Grim Batol.
-- Gear: 48 pieces stood in item_template without item level or stats (normal) or with Cataclysm's level 346 (heroic). They get the
-- rules of Grim Batol and Lost City: item level 582, required level 165 (normal), 626 and 178 (heroic).
-- No other place of the server gives one of them. Two cloaks of the same names are rewards of the quests 26799 and 26800 at level 130:
-- those stay as they are, the dungeon has copies of its own, 643000 and 643001 (new rows in Item.dbc).
-- 8 pieces had no icon: their display is in item_template and item_dbc here and has to go into Item.dbc of the clients too.
-- Left out: Conch of Thundering Waves (55248, 56279), a relic of Cataclysm that fits no slot here.
-- Written by tools/tott_world_make_sql.py: change the tools, not this file.

-- Our copies of two cloaks (the rows of their heroic twins at the normal level)
DELETE FROM `item_template` WHERE `entry` IN (643000, 643001);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `name`, `displayid`, `Quality`, `FlagsExtra`, `BuyPrice`, `SellPrice`, `InventoryType`, `ItemLevel`, `RequiredLevel`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `armor`, `delay`, `bonding`, `Material`, `MaxDurability`, `RequiredDisenchantSkill`, `DisenchantID`) VALUES
(643000, 4, 1, 'Periwinkle Cloak', 83351, 3, 8192, 347476, 69495, 16, 582, 165, 5, 313, 7, 470, 36, 420, 1536, 0, 1, 7, 60, 725, 3618),
(643001, 4, 1, 'Eagle Ray Cloak', 83205, 3, 8192, 319019, 63803, 16, 582, 165, 4, 313, 7, 470, 36, 420, 1536, 0, 1, 7, 60, 725, 3618);

DELETE FROM `item_dbc` WHERE `ID` IN (643000, 643001);
INSERT INTO `item_dbc` (`ID`, `ClassID`, `SubclassID`, `Sound_Override_Subclassid`, `Material`, `DisplayInfoID`, `InventoryType`) VALUES
(643000, 4, 1, -1, 7, 83351, 16),
(643001, 4, 1, -1, 7, 83205, 16);

-- The gear: only the columns that change
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 338879, `SellPrice` = 67775, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 3, `stat_value1` = 319, `stat_type2` = 7, `stat_value2` = 479, `stat_type3` = 32, `stat_value3` = 162, `stat_type4` = 36, `stat_value4` = 243, `armor` = 3272, `MaxDurability` = 50, `delay` = 0 WHERE `entry` = 55195;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 342578, `SellPrice` = 68515, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 5, `stat_value1` = 485, `stat_type2` = 7, `stat_value2` = 729, `stat_type3` = 6, `stat_value3` = 283, `stat_type4` = 36, `stat_value4` = 348, `armor` = 2496, `MaxDurability` = 60, `delay` = 0 WHERE `entry` = 55198;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 213737, `SellPrice` = 53434, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 4, `stat_value1` = 243, `stat_type2` = 7, `stat_value2` = 480, `stat_type3` = 13, `stat_value3` = 318, `stat_type4` = 31, `stat_value4` = 162, `Flags` = 524288, `delay` = 0, `displayid` = 800014 WHERE `entry` = 55201;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 1162253, `SellPrice` = 232450, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 3, `stat_value1` = 418, `stat_type2` = 7, `stat_value2` = 625, `stat_type3` = 32, `stat_value3` = 280, `stat_type4` = 31, `stat_value4` = 280, `delay` = 2600, `dmg_min1` = 8160, `dmg_max1` = 11040, `MaxDurability` = 105 WHERE `entry` = 55203;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 395692, `SellPrice` = 79138, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 3, `stat_value1` = 419, `stat_type2` = 7, `stat_value2` = 628, `stat_type3` = 37, `stat_value3` = 278, `stat_type4` = 36, `stat_value4` = 278, `armor` = 2878, `MaxDurability` = 70, `delay` = 0 WHERE `entry` = 55204;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 635573, `SellPrice` = 127114, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 5, `stat_value1` = 480, `stat_type2` = 7, `stat_value2` = 722, `stat_type3` = 6, `stat_value3` = 321, `stat_type4` = 36, `stat_value4` = 321, `armor` = 5236, `MaxDurability` = 140, `delay` = 0 WHERE `entry` = 55205;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 559316, `SellPrice` = 111863, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 5, `stat_value1` = 419, `stat_type2` = 7, `stat_value2` = 628, `stat_type3` = 6, `stat_value3` = 278, `stat_type4` = 36, `stat_value4` = 278, `armor` = 5290, `MaxDurability` = 100, `delay` = 0 WHERE `entry` = 55207;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 1376038, `SellPrice` = 275207, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 45, `stat_value1` = 427, `stat_type2` = 5, `stat_value2` = 307, `stat_type3` = 7, `stat_value3` = 460, `stat_type4` = 36, `stat_value4` = 205, `stat_type5` = 31, `stat_value5` = 205, `delay` = 2100, `dmg_min1` = 3295, `dmg_max1` = 4459, `MaxDurability` = 120 WHERE `entry` = 55228;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 578930, `SellPrice` = 115786, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 4, `stat_value1` = 480, `stat_type2` = 7, `stat_value2` = 722, `stat_type3` = 32, `stat_value3` = 321, `stat_type4` = 36, `stat_value4` = 321, `armor` = 5731, `MaxDurability` = 100, `delay` = 0 WHERE `entry` = 55229;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 423516, `SellPrice` = 84703, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 5, `stat_value1` = 319, `stat_type2` = 7, `stat_value2` = 479, `stat_type3` = 6, `stat_value3` = 162, `stat_type4` = 32, `stat_value4` = 243, `armor` = 2638, `MaxDurability` = 60, `delay` = 0 WHERE `entry` = 55235;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 213737, `SellPrice` = 53434, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 5, `stat_value1` = 316, `stat_type2` = 7, `stat_value2` = 474, `stat_type3` = 31, `stat_value3` = 185, `stat_type4` = 36, `stat_value4` = 228, `Flags` = 524288, `delay` = 0, `displayid` = 800069 WHERE `entry` = 55236;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 322031, `SellPrice` = 80507, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 13, `stat_value1` = 1203, `spellid_1` = 92175, `spelltrigger_1` = 1, `spellcooldown_1` = 0, `spellcategorycooldown_1` = 0, `Flags` = 524288, `delay` = 0, `displayid` = 800102 WHERE `entry` = 55237;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 773302, `SellPrice` = 154660, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 4, `stat_value1` = 371, `stat_type2` = 7, `stat_value2` = 736, `stat_type3` = 14, `stat_value3` = 489, `stat_type4` = 37, `stat_value4` = 249, `armor` = 6172, `MaxDurability` = 120, `delay` = 0 WHERE `entry` = 55249;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 213737, `SellPrice` = 53434, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 3, `stat_value1` = 313, `stat_type2` = 7, `stat_value2` = 470, `stat_type3` = 32, `stat_value3` = 210, `stat_type4` = 36, `stat_value4` = 210, `Flags` = 524288, `delay` = 0, `displayid` = 800046 WHERE `entry` = 55250;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 322031, `SellPrice` = 80507, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 31, `stat_value1` = 1203, `spellid_1` = 91340, `spellcooldown_1` = 90000, `spellcategory_1` = 1141, `spellcategorycooldown_1` = 15000, `Flags` = 524288, `delay` = 0, `displayid` = 800115 WHERE `entry` = 55251;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 1396170, `SellPrice` = 279234, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 4, `stat_value1` = 421, `stat_type2` = 7, `stat_value2` = 634, `stat_type3` = 32, `stat_value3` = 302, `stat_type4` = 36, `stat_value4` = 246, `delay` = 3600, `dmg_min1` = 15234, `dmg_max1` = 20611, `MaxDurability` = 120 WHERE `entry` = 55252;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 672627, `SellPrice` = 134525, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 3, `stat_value1` = 480, `stat_type2` = 7, `stat_value2` = 722, `stat_type3` = 32, `stat_value3` = 321, `stat_type4` = 36, `stat_value4` = 321, `armor` = 5236, `MaxDurability` = 140, `delay` = 0 WHERE `entry` = 55253;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 787608, `SellPrice` = 157521, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 5, `stat_value1` = 480, `stat_type2` = 7, `stat_value2` = 722, `stat_type3` = 6, `stat_value3` = 321, `stat_type4` = 36, `stat_value4` = 321, `armor` = 7054, `MaxDurability` = 165, `delay` = 0 WHERE `entry` = 55254;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 225853, `SellPrice` = 45170, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 471, `stat_type3` = 32, `stat_value3` = 209, `stat_type4` = 31, `stat_value4` = 209, `armor` = 1920, `MaxDurability` = 35, `delay` = 0 WHERE `entry` = 55255;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 322031, `SellPrice` = 80507, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 6, `stat_value1` = 1203, `spellid_1` = 91136, `spellcooldown_1` = 120000, `spellcategory_1` = 1141, `spellcategorycooldown_1` = 20000, `Flags` = 524288, `delay` = 0, `displayid` = 800101 WHERE `entry` = 55256;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 213737, `SellPrice` = 53434, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 5, `stat_value1` = 316, `stat_type2` = 7, `stat_value2` = 474, `stat_type3` = 36, `stat_value3` = 228, `stat_type4` = 32, `stat_value4` = 185, `delay` = 0, `displayid` = 800078 WHERE `entry` = 55258;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 1, `BuyPrice` = 213737, `SellPrice` = 53434, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 5, `stat_value1` = 316, `stat_type2` = 7, `stat_value2` = 474, `stat_type3` = 6, `stat_value3` = 228, `stat_type4` = 32, `stat_value4` = 185, `delay` = 0 WHERE `entry` = 55259;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 2, `BuyPrice` = 747489, `SellPrice` = 149497, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 4, `stat_value1` = 485, `stat_type2` = 7, `stat_value2` = 729, `stat_type3` = 32, `stat_value3` = 348, `stat_type4` = 31, `stat_value4` = 283, `armor` = 6172, `MaxDurability` = 120, `delay` = 0 WHERE `entry` = 55260;
UPDATE `item_template` SET `ItemLevel` = 582, `bonding` = 2, `BuyPrice` = 213737, `SellPrice` = 53434, `RequiredLevel` = 165, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_type1` = 3, `stat_value1` = 316, `stat_type2` = 7, `stat_value2` = 474, `stat_type3` = 37, `stat_value3` = 228, `stat_type4` = 36, `stat_value4` = 185, `delay` = 0, `displayid` = 9858 WHERE `entry` = 55262;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 488, `stat_value2` = 734, `stat_value3` = 326, `stat_value4` = 326, `dmg_min1` = 12295, `dmg_max1` = 16635 WHERE `entry` = 56266;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 367, `stat_value2` = 550, `stat_value3` = 489, `stat_type4` = 0, `stat_value4` = 0, `armor` = 1784 WHERE `entry` = 56267;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 357, `stat_value2` = 587, `stat_value3` = 198, `stat_type4` = 36, `stat_value4` = 263, `armor` = 3801 WHERE `entry` = 56268;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 507, `stat_value2` = 951, `stat_value3` = 329, `stat_value4` = 369, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 2899 WHERE `entry` = 56269;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 284, `stat_value2` = 561, `stat_value3` = 370, `stat_value4` = 191 WHERE `entry` = 56270;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 498, `stat_value2` = 358, `stat_value3` = 538, `stat_value4` = 240, `stat_value5` = 240, `dmg_min1` = 4965, `dmg_max1` = 6718 WHERE `entry` = 56271;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 467, `stat_value2` = 768, `stat_value3` = 296, `stat_value4` = 342, `stat_type5` = 0, `stat_value5` = 0, `armor` = 6145 WHERE `entry` = 56272;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 467, `stat_value2` = 768, `stat_value3` = 342, `stat_value4` = 296, `armor` = 3343 WHERE `entry` = 56273;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 523, `stat_value2` = 906, `stat_value3` = 383, `stat_type4` = 36, `stat_value4` = 343, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 6082 WHERE `entry` = 56274;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 367, `stat_value2` = 550, `stat_value3` = 489, `armor` = 1784 WHERE `entry` = 56275;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 370, `stat_value2` = 555, `stat_value3` = 216, `stat_type4` = 36, `stat_value4` = 264 WHERE `entry` = 56276;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 357, `stat_value2` = 587, `stat_value3` = 198, `stat_value4` = 263, `stat_type5` = 0, `stat_value5` = 0, `armor` = 3065 WHERE `entry` = 56277;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 501, `stat_value2` = 941, `stat_value3` = 336, `stat_type4` = 36, `stat_value4` = 377, `armor` = 6657 WHERE `entry` = 56278;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 1405 WHERE `entry` = 56280;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 523, `stat_value2` = 906, `stat_value3` = 383, `stat_value4` = 343, `armor` = 6082 WHERE `entry` = 56281;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 367, `stat_value2` = 550, `stat_value3` = 244, `stat_value4` = 244 WHERE `entry` = 56282;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 427, `stat_value2` = 924, `stat_value3` = 533, `stat_value4` = 271, `armor` = 7169 WHERE `entry` = 56283;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 493, `stat_value2` = 740, `stat_value3` = 352, `stat_value4` = 289, `dmg_min1` = 22955, `dmg_max1` = 31056 WHERE `entry` = 56284;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 1405 WHERE `entry` = 56285;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 350, `stat_value2` = 576, `stat_value3` = 222, `stat_value4` = 256, `stat_type5` = 0, `stat_value5` = 0, `armor` = 2230 WHERE `entry` = 56286;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 370, `stat_value2` = 555, `stat_value3` = 480, `stat_type4` = 0, `stat_value4` = 0 WHERE `entry` = 56288;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 370, `stat_value2` = 555, `stat_value3` = 264, `stat_value4` = 216, `stat_type5` = 0, `stat_value5` = 0 WHERE `entry` = 56289;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 1405 WHERE `entry` = 56290;
UPDATE `item_template` SET `ItemLevel` = 626, `RequiredLevel` = 178, `DisenchantID` = 3618, `RequiredDisenchantSkill` = 725, `stat_value1` = 523, `stat_value2` = 906, `stat_value3` = 343, `stat_type4` = 36, `stat_value4` = 383, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 8193 WHERE `entry` = 56291;

-- item_dbc covers Item.dbc when the server starts: the same icons there
UPDATE `item_dbc` SET `DisplayInfoID` = 800014 WHERE `ID` = 55201 AND `DisplayInfoID` = 0;
UPDATE `item_dbc` SET `DisplayInfoID` = 800069 WHERE `ID` = 55236 AND `DisplayInfoID` = 0;
UPDATE `item_dbc` SET `DisplayInfoID` = 800102 WHERE `ID` = 55237 AND `DisplayInfoID` = 0;
UPDATE `item_dbc` SET `DisplayInfoID` = 800046 WHERE `ID` = 55250 AND `DisplayInfoID` = 0;
UPDATE `item_dbc` SET `DisplayInfoID` = 800115 WHERE `ID` = 55251 AND `DisplayInfoID` = 0;
UPDATE `item_dbc` SET `DisplayInfoID` = 800101 WHERE `ID` = 55256 AND `DisplayInfoID` = 0;
UPDATE `item_dbc` SET `DisplayInfoID` = 800078 WHERE `ID` = 55258 AND `DisplayInfoID` = 0;
UPDATE `item_dbc` SET `DisplayInfoID` = 9858 WHERE `ID` = 55262 AND `DisplayInfoID` = 0;

DELETE FROM `creature_loot_template` WHERE `Entry` IN (39616, 39959, 39960, 40577, 40579, 40584, 40586, 40597, 40633, 40634, 40655, 40765, 40784, 40788, 40792, 40825, 40861, 40923, 40925, 40935, 40936, 40943, 41096, 41139, 41201, 44404, 44566, 44581, 44648, 44658, 44715, 44752, 44801, 44834, 44841, 45030, 45469, 45620, 45621, 45672, 48571, 48983, 49061, 49062, 49063, 49064, 49065, 49066, 49067, 49068, 49069, 49072, 49073, 49074, 49075, 49077, 49078, 49079, 49080, 49081, 49082, 49084, 49085, 49086, 49087, 49090, 49091, 49092, 49093, 49094, 49095, 49096, 49097, 49100, 49101, 49102, 49103, 49104, 49107, 49108, 50270, 50272, 50276, 50277, 50278, 50279, 51391, 51395, 643000, 643001);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(39616, 17057, 0, 27.85, 0, 0, 1, 1, 'Naz''jar Invader - Shiny Fish Scales'), (39616, 17058, 0, 28.73, 0, 0, 1, 1, 'Naz''jar Invader - Fish Oil'),
(39616, 52340, 0, 17.43, 0, 0, 1, 1, 'Naz''jar Invader - Abyssal Clam'), (39616, 53010, 0, 24.4, 0, 0, 1, 10, 'Naz''jar Invader - Embersilk Cloth'),
(39616, 68198, 0, 7.81, 0, 0, 1, 2, 'Naz''jar Invader - Ruined Embersilk Scraps'), (40577, 17057, 0, 27.72, 0, 0, 1, 1, 'Naz''jar Sentinel - Shiny Fish Scales'),
(40577, 17058, 0, 27.87, 0, 0, 1, 1, 'Naz''jar Sentinel - Fish Oil'), (40577, 52340, 0, 17.12, 0, 0, 1, 1, 'Naz''jar Sentinel - Abyssal Clam'),
(40577, 53010, 0, 23.93, 0, 0, 1, 6, 'Naz''jar Sentinel - Embersilk Cloth'), (40577, 68198, 0, 7.77, 0, 0, 1, 2, 'Naz''jar Sentinel - Ruined Embersilk Scraps'),
(40579, 58263, 0, 18.18, 0, 0, 1, 1, 'Deep Murloc Hunter - Grilled Shark'), (40579, 63300, 0, 13.64, 0, 0, 1, 1, 'Deep Murloc Hunter - Rogue''s Draught'),
(40584, 17057, 0, 28.33, 0, 0, 1, 1, 'Naz''jar Invader - Shiny Fish Scales'), (40584, 17058, 0, 28.74, 0, 0, 1, 1, 'Naz''jar Invader - Fish Oil'),
(40584, 52340, 0, 17.94, 0, 0, 1, 1, 'Naz''jar Invader - Abyssal Clam'), (40584, 53010, 0, 22.32, 0, 0, 1, 6, 'Naz''jar Invader - Embersilk Cloth'),
(40584, 68198, 0, 7.85, 0, 0, 1, 2, 'Naz''jar Invader - Ruined Embersilk Scraps'), (40586, 55195, 0, 0, 0, 1, 1, 1, 'Lady Naz''jar - Wrasse Handwraps'),
(40586, 55198, 0, 0, 0, 1, 1, 1, 'Lady Naz''jar - Aurelian Miter'), (40586, 55201, 0, 0, 0, 1, 1, 1, 'Lady Naz''jar - Entwined Nereis'),
(40586, 55203, 0, 0, 0, 1, 1, 1, 'Lady Naz''jar - Lightning Whelk Axe'), (40586, 643000, 0, 0, 0, 1, 1, 1, 'Lady Naz''jar - Periwinkle Cloak'),
(40634, 17057, 0, 28.12, 0, 0, 1, 1, 'Naz''jar Tempest Witch - Shiny Fish Scales'), (40634, 17058, 0, 28.75, 0, 0, 1, 1, 'Naz''jar Tempest Witch - Fish Oil'),
(40634, 52340, 0, 17.17, 0, 0, 1, 1, 'Naz''jar Tempest Witch - Abyssal Clam'), (40634, 53010, 0, 24.16, 0, 0, 1, 6, 'Naz''jar Tempest Witch - Embersilk Cloth'),
(40634, 68198, 0, 7.92, 0, 0, 1, 2, 'Naz''jar Tempest Witch - Ruined Embersilk Scraps'), (40765, 55204, 0, 0, 0, 1, 1, 1, 'Commander Ulthok - Caridean Epaulets'),
(40765, 55205, 0, 0, 0, 1, 1, 1, 'Commander Ulthok - Chromis Chestpiece'), (40765, 55207, 0, 0, 0, 1, 1, 1, 'Commander Ulthok - Harp Shell Pauldrons'),
(40765, 55228, 0, 0, 0, 1, 1, 1, 'Commander Ulthok - Cerith Spire Staff'), (40765, 643001, 0, 0, 0, 1, 1, 1, 'Commander Ulthok - Eagle Ray Cloak'),
(40788, 55229, 0, 0, 0, 1, 1, 1, 'Mindbender Ghur''sha - Anomuran Helm'), (40788, 55235, 0, 0, 0, 1, 1, 1, 'Mindbender Ghur''sha - Decapod Slippers'),
(40788, 55236, 0, 0, 0, 1, 1, 1, 'Mindbender Ghur''sha - Anthia''s Ring'), (40788, 55237, 0, 0, 0, 1, 1, 1, 'Mindbender Ghur''sha - Porcelain Crab'),
(40925, 17057, 0, 27.85, 0, 0, 1, 1, 'Tainted Sentry - Shiny Fish Scales'), (40925, 17058, 0, 29.38, 0, 0, 1, 1, 'Tainted Sentry - Fish Oil'),
(40925, 52326, 0, 12.8, 0, 0, 2, 6, 'Tainted Sentry - Volatile Water'), (40925, 52340, 0, 17.28, 0, 0, 1, 1, 'Tainted Sentry - Abyssal Clam'),
(40925, 52506, 0, 100, 1, 0, 1, 1, 'Tainted Sentry - Elemental Goo'), (40935, 17057, 0, 27.28, 0, 0, 1, 1, 'Gilgoblin Hunter - Shiny Fish Scales'),
(40935, 17058, 0, 27.43, 0, 0, 1, 1, 'Gilgoblin Hunter - Fish Oil'), (40935, 52340, 0, 16.91, 0, 0, 1, 1, 'Gilgoblin Hunter - Abyssal Clam'),
(40935, 53010, 0, 21.57, 0, 0, 1, 6, 'Gilgoblin Hunter - Embersilk Cloth'), (40935, 68198, 0, 7.35, 0, 0, 1, 2, 'Gilgoblin Hunter - Ruined Embersilk Scraps'),
(40936, 52326, 0, 19.57, 0, 0, 2, 4, 'Faceless Watcher - Volatile Water'), (40936, 55260, 0, 3.33, 0, 0, 1, 1, 'Faceless Watcher - Alpheus Legguards'),
(40936, 55262, 0, 3.18, 0, 0, 1, 1, 'Faceless Watcher - Barnacle Pendant'), (40943, 17057, 0, 27.03, 0, 0, 1, 1, 'Gilgoblin Aquamage - Shiny Fish Scales'),
(40943, 17058, 0, 27.99, 0, 0, 1, 1, 'Gilgoblin Aquamage - Fish Oil'), (40943, 52340, 0, 16.93, 0, 0, 1, 1, 'Gilgoblin Aquamage - Abyssal Clam'),
(40943, 53010, 0, 21.63, 0, 0, 1, 6, 'Gilgoblin Aquamage - Embersilk Cloth'), (40943, 68198, 0, 7.22, 0, 0, 1, 2, 'Gilgoblin Aquamage - Ruined Embersilk Scraps'),
(41096, 17057, 0, 27.7, 0, 0, 1, 1, 'Naz''jar Spiritmender - Shiny Fish Scales'), (41096, 17058, 0, 28.61, 0, 0, 1, 1, 'Naz''jar Spiritmender - Fish Oil'),
(41096, 52340, 0, 17.52, 0, 0, 1, 1, 'Naz''jar Spiritmender - Abyssal Clam'), (41096, 53010, 0, 24.04, 0, 0, 1, 6, 'Naz''jar Spiritmender - Embersilk Cloth'),
(41096, 68198, 0, 7.92, 0, 0, 1, 2, 'Naz''jar Spiritmender - Ruined Embersilk Scraps'), (41139, 17057, 0, 28.15, 0, 0, 1, 1, 'Naz''jar Spiritmender - Shiny Fish Scales'),
(41139, 17058, 0, 28.69, 0, 0, 1, 1, 'Naz''jar Spiritmender - Fish Oil'), (41139, 52340, 0, 17.2, 0, 0, 1, 1, 'Naz''jar Spiritmender - Abyssal Clam'),
(41139, 53010, 0, 22.31, 0, 0, 1, 6, 'Naz''jar Spiritmender - Embersilk Cloth'), (41139, 68198, 0, 7.82, 0, 0, 1, 2, 'Naz''jar Spiritmender - Ruined Embersilk Scraps'),
(49064, 56271, 0, 0, 0, 1, 1, 1, 'Commander Ulthok - Cerith Spire Staff'), (49064, 56272, 0, 0, 0, 1, 1, 1, 'Commander Ulthok - Harp Shell Pauldrons'),
(49064, 56273, 0, 0, 0, 1, 1, 1, 'Commander Ulthok - Caridean Epaulets'), (49064, 56274, 0, 0, 0, 1, 1, 1, 'Commander Ulthok - Chromis Chestpiece'),
(49064, 56275, 0, 0, 0, 1, 1, 1, 'Commander Ulthok - Eagle Ray Cloak'), (49080, 56266, 0, 0, 0, 1, 1, 1, 'Lady Naz''jar - Lightning Whelk Axe'),
(49080, 56267, 0, 0, 0, 1, 1, 1, 'Lady Naz''jar - Periwinkle Cloak'), (49080, 56268, 0, 0, 0, 1, 1, 1, 'Lady Naz''jar - Wrasse Handwraps'),
(49080, 56269, 0, 0, 0, 1, 1, 1, 'Lady Naz''jar - Aurelian Miter'), (49080, 56270, 0, 0, 0, 1, 1, 1, 'Lady Naz''jar - Entwined Nereis'),
(49082, 56276, 0, 0, 0, 1, 1, 1, 'Mindbender Ghur''sha - Anthia''s Ring'), (49082, 56277, 0, 0, 0, 1, 1, 1, 'Mindbender Ghur''sha - Decapod Slippers'),
(49082, 56278, 0, 0, 0, 1, 1, 1, 'Mindbender Ghur''sha - Anomuran Helm'), (49082, 56280, 0, 0, 0, 1, 1, 1, 'Mindbender Ghur''sha - Porcelain Crab');

-- Two groups of five pieces: one of each, so never the same piece twice
DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (205216, 207973);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Chance`, `GroupId`, `Comment`) VALUES
(205216, 55249, 0, 1, 'Triton Legplates'), (205216, 55250, 0, 2, 'Nautilus Ring'),
(205216, 55251, 0, 1, 'Might of the Ocean'), (205216, 55252, 0, 2, 'Whitefin Axe'),
(205216, 55253, 0, 1, 'Wentletrap Vest'), (205216, 55254, 0, 2, 'Abalone Plate Armor'),
(205216, 55255, 0, 1, 'Mnemiopsis Gloves'), (205216, 55256, 0, 2, 'Sea Star'),
(205216, 55258, 0, 1, 'Pipefish Cord'), (205216, 55259, 0, 2, 'Bioluminescent Lamp'),
(207973, 52078, 100, 0, 'Chaos Orb'), (207973, 56281, 0, 1, 'Wentletrap Vest'),
(207973, 56282, 0, 2, 'Nautilus Ring'), (207973, 56283, 0, 1, 'Triton Legplates'),
(207973, 56284, 0, 2, 'Whitefin Axe'), (207973, 56285, 0, 1, 'Might of the Ocean'),
(207973, 56286, 0, 2, 'Mnemiopsis Gloves'), (207973, 56288, 0, 1, 'Pipefish Cord'),
(207973, 56289, 0, 2, 'Bioluminescent Lamp'), (207973, 56290, 0, 1, 'Sea Star'),
(207973, 56291, 0, 2, 'Abalone Plate Armor');

-- the clients ask for the items again
UPDATE `version` SET `cache_id` = `cache_id` + 1;
