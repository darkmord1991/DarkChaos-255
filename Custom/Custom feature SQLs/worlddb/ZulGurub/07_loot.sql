-- Zul'Gurub (map 859): bosses, trash, and their gear made for level 170 and 190
--
-- A boss drops one piece, Jin'do two (never the same twice) and in heroic and Mythic mode a Chaos Orb. The Cache of Madness is no chest (no
-- reference database has one): what lies in it is on the boss who comes out of it, four pieces that all of them have and two of his own.
-- Trash: the rows of cata_world, and every elite has with 1 % one of eight pieces of the trash list (reference 859000 normal, 859001 heroic).
-- Gear: Cataclysm has one set only, because its Zul'Gurub was heroic only. It becomes the heroic one: epic, item level 634, required
-- level 180. For the normal mode it has copies of our own, 859000 and up: rare, item level 558, required level 158 (new rows in Item.dbc).
-- Rules: Grim Batol, Lost City, Throne (_shared/tools/gen_cata_dungeon_band_loot.py). No other place of the server gives one of the pieces.
-- Left out: Jeklik's Smasher (69628, no stats in our source); the mounts 68823 and 68824, which this server does not have; the chests of
-- the strong single ones (69817, 69818, 69822, 69823).
-- Written by tools/zg_world_make_sql.py: change the tools, not this file.

-- The normal pieces: our copies
DELETE FROM `item_template` WHERE `entry` IN (859000, 859001, 859002, 859003, 859004, 859005, 859006, 859007, 859008, 859009, 859010, 859011, 859012, 859013, 859014, 859015, 859016, 859017, 859018, 859019, 859020, 859021, 859022, 859023, 859024, 859025, 859026, 859027, 859029, 859030, 859031, 859032, 859033, 859034, 859035, 859036, 859037, 859038, 859039, 859040, 859041, 859050, 859051, 859052, 859053, 859054, 859055, 859056, 859057);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyPrice`, `SellPrice`, `InventoryType`, `ItemLevel`, `RequiredLevel`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `armor`, `delay`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `bonding`, `Material`, `sheath`, `MaxDurability`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketColor_2`, `socketBonus`, `RequiredDisenchantSkill`, `DisenchantID`) VALUES
(859000, 4, 2, 'Belt of Slithering Serpents', 691624, 3, 0, 8192, 422545, 84509, 6, 558, 158, 3, 276, 7, 452, 36, 373, 0, 0, 0, 0, 0, 1989, 0, 0, 0, 0, 1, 8, 0, 40, 0, 0, 8, 0, 4163, 725, 3618),
(859001, 4, 1, 'Serpentine Leggings', 67433, 3, 0, 8192, 678572, 135714, 7, 558, 158, 5, 414, 7, 708, 31, 308, 36, 257, 0, 0, 0, 2477, 0, 0, 0, 0, 1, 7, 0, 75, 0, 0, 2, 8, 4140, 725, 3618),
(859002, 4, 0, 'Signet of Venoxis', 8133379, 3, 524288, 8192, 491088, 122772, 11, 558, 158, 5, 287, 7, 430, 36, 383, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 0, 0, 725, 3618),
(859003, 4, 3, 'Breastplate of Serenity', 693821, 3, 0, 8192, 1025259, 205051, 5, 558, 158, 5, 413, 6, 289, 7, 706, 36, 279, 0, 0, 0, 4825, 0, 0, 0, 0, 1, 5, 0, 140, 0, 0, 4, 8, 4144, 725, 3618),
(859004, 4, 4, 'Coils of Hate', 42848, 3, 0, 8192, 603685, 120737, 6, 558, 158, 4, 276, 7, 451, 13, 183, 36, 190, 0, 0, 0, 3656, 0, 0, 0, 0, 1, 6, 0, 55, 0, 0, 8, 0, 4163, 725, 3618),
(859005, 4, 0, 'Amulet of the Watcher', 8514300, 3, 0, 8192, 491088, 122772, 2, 558, 158, 3, 289, 7, 433, 32, 200, 36, 178, 0, 0, 0, 0, 0, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 0, 0, 725, 3618),
(859006, 4, 1, 'Hakkari Loa Drape', 26175, 3, 0, 8192, 518204, 103640, 16, 558, 158, 5, 289, 7, 434, 31, 204, 36, 173, 0, 0, 0, 1415, 0, 0, 0, 0, 1, 7, 0, 60, 0, 0, 0, 0, 0, 725, 3618),
(859007, 2, 19, 'Touch of Discord', 184648, 3, 0, 8192, 2167001, 433400, 26, 558, 158, 5, 288, 7, 433, 32, 174, 36, 205, 7651, 10351, 5, 0, 1600, 100, 0, 0, 1, 2, 3, 75, 0, 0, 0, 0, 0, 725, 3618),
(859008, 4, 4, 'Deathcharged Wristguards', 97356, 3, 0, 8192, 612427, 122485, 9, 558, 158, 4, 289, 7, 433, 32, 178, 37, 200, 0, 0, 0, 2844, 0, 0, 0, 0, 1, 6, 0, 55, 0, 0, 0, 0, 0, 725, 3618),
(859009, 2, 7, 'Bloodlord''s Protector', 694682, 3, 0, 8192, 1745934, 349186, 13, 558, 158, 4, 383, 7, 574, 13, 255, 14, 255, 6525, 8828, 0, 0, 2600, 0, 0, 0, 1, 1, 3, 105, 0, 0, 0, 0, 0, 725, 3618),
(859010, 4, 0, 'Arlokk''s Signet', 8514514, 3, 524288, 8192, 491088, 122772, 11, 558, 158, 3, 287, 7, 431, 32, 195, 36, 187, 0, 0, 0, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 0, 0, 725, 3618),
(859011, 4, 1, 'Sash of Anguish', 10061, 3, 0, 8192, 326817, 65363, 6, 558, 158, 5, 276, 7, 451, 32, 182, 36, 192, 0, 0, 0, 1592, 0, 0, 0, 0, 1, 7, 0, 35, 0, 0, 4, 0, 4143, 725, 3618),
(859012, 4, 1, 'Claw-Fringe Mantle', 56275, 3, 0, 8192, 492102, 98420, 3, 558, 158, 5, 370, 6, 215, 7, 606, 32, 276, 0, 0, 0, 2123, 0, 0, 0, 0, 1, 7, 0, 60, 0, 0, 2, 0, 4211, 725, 3618),
(859013, 4, 2, 'Leggings of the Pride', 57609, 3, 0, 8192, 823211, 164642, 7, 558, 158, 5, 416, 6, 299, 7, 712, 32, 260, 0, 0, 0, 3094, 0, 0, 0, 0, 1, 8, 0, 90, 0, 0, 4, 4, 4144, 725, 3618),
(859014, 4, 4, 'Roaring Mask of Bethekk', 98324, 3, 0, 8192, 866000, 173200, 1, 558, 158, 4, 398, 7, 733, 32, 291, 36, 265, 0, 0, 0, 5281, 0, 0, 0, 0, 1, 2, 0, 100, 0, 0, 1, 2, 4153, 725, 3618),
(859015, 4, 3, 'Zombie Walker Legguards', 693815, 3, 0, 8192, 995354, 199070, 7, 558, 158, 3, 413, 7, 706, 32, 281, 36, 287, 0, 0, 0, 4222, 0, 0, 0, 0, 1, 5, 0, 105, 0, 0, 2, 8, 4140, 725, 3618),
(859016, 4, 3, 'Spiritbinder Spaulders', 47214, 3, 0, 8192, 752659, 150531, 3, 558, 158, 5, 368, 6, 229, 7, 602, 36, 268, 0, 0, 0, 3619, 0, 0, 0, 0, 1, 5, 0, 85, 0, 0, 8, 0, 4142, 725, 3618),
(859017, 4, 4, 'Plumed Medicine Helm', 98771, 3, 0, 8192, 875739, 175147, 1, 558, 158, 5, 401, 6, 242, 7, 738, 36, 306, 0, 0, 0, 5281, 0, 0, 0, 0, 1, 6, 0, 100, 0, 0, 1, 2, 4153, 725, 3618),
(859018, 2, 7, 'Zulian Slasher', 677438, 3, 0, 8192, 1677509, 335501, 13, 558, 158, 4, 385, 7, 577, 31, 268, 32, 237, 6525, 8828, 0, 0, 2600, 0, 24591, 1, 1, 1, 3, 105, 8, 166, 0, 0, 0, 725, 3618),
(859019, 4, 4, 'Bone Plate Handguards', 53735, 3, 0, 8192, 592683, 118536, 10, 558, 158, 4, 277, 7, 453, 13, 165, 14, 206, 0, 0, 0, 4063, 0, 0, 0, 0, 1, 6, 0, 55, 0, 0, 4, 0, 4155, 725, 3618),
(859020, 2, 15, 'Twinblade of the Hakkari', 32722, 3, 0, 8192, 1689842, 337968, 13, 558, 158, 3, 383, 7, 574, 31, 255, 37, 255, 3513, 4754, 0, 0, 1400, 0, 0, 0, 1, 1, 1, 75, 0, 0, 0, 0, 0, 725, 3618),
(859021, 2, 15, 'Twinblade of the Hakkari', 32722, 3, 0, 8192, 1696094, 339218, 13, 558, 158, 3, 383, 7, 574, 32, 255, 36, 255, 4517, 6112, 0, 0, 1800, 0, 0, 0, 1, 1, 1, 75, 0, 0, 0, 0, 0, 725, 3618),
(859022, 4, 1, 'The Hexxer''s Mask', 98933, 3, 0, 8192, 510703, 102140, 1, 558, 158, 5, 400, 6, 249, 7, 736, 36, 301, 0, 0, 0, 2300, 0, 0, 0, 0, 1, 7, 0, 60, 0, 0, 1, 2, 4153, 725, 3618),
(859023, 4, 2, 'Vestments of the Soulflayer', 57607, 3, 0, 8192, 854298, 170859, 5, 558, 158, 5, 414, 7, 711, 32, 304, 36, 257, 0, 0, 0, 3536, 0, 0, 0, 0, 1, 8, 0, 120, 0, 0, 2, 4, 4129, 725, 3618),
(859024, 2, 10, 'Legacy of Arlokk', 32612, 3, 0, 8704, 1714678, 342935, 17, 558, 158, 5, 281, 7, 421, 36, 374, 45, 391, 4141, 5602, 0, 0, 3300, 0, 0, 0, 1, 2, 2, 120, 0, 0, 0, 0, 0, 725, 3618),
(859025, 2, 2, 'Mandokir''s Tribute', 32570, 3, 0, 8192, 2151162, 430232, 15, 558, 158, 3, 287, 7, 432, 32, 199, 36, 182, 9813, 13276, 0, 0, 2900, 100, 0, 0, 1, 2, 4, 90, 0, 0, 0, 0, 0, 725, 3618),
(859026, 2, 10, 'Jin''do''s Verdict', 184807, 3, 0, 8192, 1727180, 345436, 17, 558, 158, 3, 383, 7, 574, 32, 255, 36, 255, 11166, 15108, 0, 0, 3300, 0, 0, 0, 1, 2, 2, 120, 0, 0, 0, 0, 0, 725, 3618),
(859027, 4, 6, 'Zulian Ward', 32560, 3, 0, 8192, 1029814, 205962, 14, 558, 158, 5, 287, 7, 431, 32, 195, 36, 187, 0, 0, 0, 20069, 0, 0, 0, 0, 1, 6, 4, 120, 0, 0, 0, 0, 0, 725, 3618),
(859029, 4, 6, 'Shield of the Blood God', 32561, 3, 0, 8192, 1037707, 207541, 14, 558, 158, 4, 287, 7, 431, 13, 195, 36, 187, 0, 0, 0, 20069, 0, 0, 0, 0, 1, 6, 4, 120, 0, 0, 0, 0, 0, 725, 3618),
(859030, 4, 3, 'Handguards of the Tormented', 693819, 3, 0, 8192, 488300, 97660, 10, 558, 158, 3, 276, 7, 452, 31, 178, 32, 194, 0, 0, 0, 3016, 0, 0, 0, 0, 1, 5, 0, 50, 0, 0, 2, 0, 4151, 725, 3618),
(859031, 2, 19, 'Zulian Voodoo Stick', 675814, 3, 0, 8192, 2042400, 408480, 26, 558, 158, 5, 286, 7, 431, 31, 187, 36, 196, 7651, 10351, 3, 0, 1600, 100, 0, 0, 1, 2, 3, 75, 0, 0, 0, 0, 0, 725, 3618),
(859032, 4, 0, 'Lost Bag of Whammies', 23316, 3, 0, 8192, 491088, 122772, 23, 558, 158, 5, 289, 6, 173, 7, 434, 32, 204, 0, 0, 0, 0, 0, 0, 0, 0, 1, 7, 8, 0, 0, 0, 0, 0, 0, 725, 3618),
(859033, 4, 4, 'Plunderer''s Gauntlets', 53743, 3, 0, 8192, 579481, 115896, 10, 558, 158, 4, 277, 7, 453, 36, 172, 37, 199, 0, 0, 0, 4063, 0, 0, 0, 0, 1, 6, 0, 55, 0, 0, 8, 0, 4135, 725, 3618),
(859034, 4, 2, 'Fasc''s Preserved Boots', 98409, 3, 0, 8192, 619689, 123937, 8, 558, 158, 3, 278, 7, 454, 37, 198, 36, 170, 0, 0, 0, 2431, 0, 0, 0, 0, 1, 8, 0, 60, 0, 0, 2, 0, 4151, 725, 3618),
(859035, 4, 0, 'Amulet of Protection', 8133300, 3, 0, 8192, 491088, 122772, 2, 558, 158, 4, 290, 7, 435, 13, 210, 36, 165, 0, 0, 0, 0, 0, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 0, 0, 725, 3618),
(859036, 2, 13, 'Thekal''s Claws', 694685, 3, 0, 8192, 1664838, 332967, 13, 558, 158, 3, 385, 7, 577, 32, 268, 36, 237, 6525, 8828, 0, 0, 2600, 0, 0, 0, 1, 1, 8, 75, 0, 0, 0, 0, 0, 725, 3618),
(859037, 2, 3, 'Gurubashi Destroyer', 169291, 3, 0, 8192, 2088861, 417772, 26, 558, 158, 4, 288, 7, 433, 13, 205, 36, 174, 9813, 13276, 0, 0, 2900, 100, 0, 0, 1, 1, 1, 90, 0, 0, 0, 0, 0, 725, 3618),
(859038, 2, 13, 'Arlokk''s Claws', 694685, 3, 0, 8192, 1677340, 335468, 13, 558, 158, 3, 383, 7, 574, 31, 261, 36, 250, 6525, 8828, 0, 0, 2600, 0, 0, 0, 1, 1, 8, 75, 0, 0, 0, 0, 0, 725, 3618),
(859039, 2, 7, 'Renataki''s Soul Slicer', 32438, 3, 0, 8192, 1683422, 336684, 13, 558, 158, 4, 383, 7, 575, 37, 264, 36, 244, 6525, 8828, 0, 0, 2600, 0, 0, 0, 1, 1, 3, 105, 0, 0, 0, 0, 0, 725, 3618),
(859040, 4, 3, 'Kilt of Forgotten Rites', 693816, 3, 0, 8192, 1013804, 202760, 7, 558, 158, 5, 416, 6, 252, 7, 712, 32, 307, 0, 0, 0, 4222, 0, 0, 0, 0, 1, 5, 0, 105, 0, 0, 2, 8, 4130, 725, 3618),
(859041, 4, 4, 'Troll Skull Chestplate', 46998, 3, 0, 8192, 1187147, 237429, 5, 558, 158, 5, 413, 6, 276, 7, 706, 32, 293, 0, 0, 0, 6500, 0, 0, 0, 0, 1, 6, 0, 165, 0, 0, 4, 8, 4144, 725, 3618),
(859050, 4, 1, 'Spiritcaller Cloak', 687488, 3, 0, 8192, 525807, 105161, 16, 558, 158, 5, 292, 6, 148, 7, 438, 32, 222, 0, 0, 0, 1415, 0, 0, 0, 0, 2, 7, 0, 60, 0, 0, 0, 0, 0, 725, 3618),
(859051, 4, 1, 'Charmbinder Grips', 56279, 3, 0, 8192, 351754, 70350, 10, 558, 158, 5, 289, 7, 433, 32, 201, 36, 178, 0, 0, 0, 1769, 0, 0, 0, 0, 2, 7, 0, 35, 0, 0, 0, 0, 0, 725, 3618),
(859052, 4, 2, 'Knotted Handwraps', 46855, 3, 0, 8192, 441256, 88251, 10, 558, 158, 3, 292, 7, 439, 36, 222, 37, 147, 0, 0, 0, 2210, 0, 0, 0, 0, 2, 8, 0, 40, 0, 0, 0, 0, 0, 725, 3618),
(859053, 4, 0, 'Quickfinger Ring', 8133374, 3, 524288, 8192, 491088, 122772, 11, 558, 158, 3, 292, 7, 437, 36, 219, 37, 152, 0, 0, 0, 0, 0, 0, 0, 0, 2, 3, 0, 0, 0, 0, 0, 0, 0, 725, 3618),
(859054, 4, 1, 'Spiritguard Drape', 25232, 3, 0, 8192, 482522, 96504, 16, 558, 158, 4, 289, 7, 434, 13, 207, 14, 169, 0, 0, 0, 1415, 0, 0, 0, 0, 2, 7, 0, 60, 0, 0, 0, 0, 0, 725, 3618),
(859055, 4, 4, 'Amani Armguards', 98627, 3, 0, 8192, 568300, 113660, 9, 558, 158, 4, 291, 7, 436, 13, 213, 37, 160, 0, 0, 0, 2844, 0, 0, 0, 0, 2, 6, 0, 55, 0, 0, 0, 0, 0, 725, 3618),
(859056, 4, 0, 'Band of the Gurubashi Berserker', 8133346, 3, 524288, 8192, 491088, 122772, 11, 558, 158, 4, 292, 7, 437, 31, 152, 37, 219, 0, 0, 0, 0, 0, 0, 0, 0, 2, 3, 0, 0, 0, 0, 0, 0, 0, 725, 3618),
(859057, 2, 4, 'Gurubashi Punisher', 46840, 3, 0, 8192, 1626993, 325398, 13, 558, 158, 4, 387, 7, 581, 31, 216, 36, 283, 6525, 8828, 0, 0, 2600, 0, 0, 0, 2, 2, 3, 105, 0, 0, 0, 0, 0, 725, 3618);

DELETE FROM `item_dbc` WHERE `ID` IN (859000, 859001, 859002, 859003, 859004, 859005, 859006, 859007, 859008, 859009, 859010, 859011, 859012, 859013, 859014, 859015, 859016, 859017, 859018, 859019, 859020, 859021, 859022, 859023, 859024, 859025, 859026, 859027, 859029, 859030, 859031, 859032, 859033, 859034, 859035, 859036, 859037, 859038, 859039, 859040, 859041, 859050, 859051, 859052, 859053, 859054, 859055, 859056, 859057);
INSERT INTO `item_dbc` (`ID`, `ClassID`, `SubclassID`, `Sound_Override_Subclassid`, `Material`, `DisplayInfoID`, `InventoryType`, `SheatheType`) VALUES
(859000, 4, 2, -1, 8, 691624, 6, 0), (859001, 4, 1, -1, 7, 67433, 7, 0), (859002, 4, 0, -1, 3, 8133379, 11, 0), (859003, 4, 3, -1, 5, 693821, 5, 0),
(859004, 4, 4, -1, 6, 42848, 6, 0), (859005, 4, 0, -1, 4, 8514300, 2, 0), (859006, 4, 1, -1, 7, 26175, 16, 0), (859007, 2, 19, -1, 2, 184648, 26, 3),
(859008, 4, 4, -1, 6, 97356, 9, 0), (859009, 2, 7, -1, 1, 694682, 13, 3), (859010, 4, 0, -1, 3, 8514514, 11, 0), (859011, 4, 1, -1, 7, 10061, 6, 0),
(859012, 4, 1, -1, 7, 56275, 3, 0), (859013, 4, 2, -1, 8, 57609, 7, 0), (859014, 4, 4, -1, 2, 98324, 1, 0), (859015, 4, 3, -1, 5, 693815, 7, 0),
(859016, 4, 3, -1, 5, 47214, 3, 0), (859017, 4, 4, -1, 6, 98771, 1, 0), (859018, 2, 7, -1, 1, 677438, 13, 3), (859019, 4, 4, -1, 6, 53735, 10, 0),
(859020, 2, 15, -1, 1, 32722, 13, 1), (859021, 2, 15, -1, 1, 32722, 13, 1), (859022, 4, 1, -1, 7, 98933, 1, 0), (859023, 4, 2, -1, 8, 57607, 5, 0),
(859024, 2, 10, -1, 2, 32612, 17, 2), (859025, 2, 2, -1, 2, 32570, 15, 4), (859026, 2, 10, -1, 2, 184807, 17, 2), (859027, 4, 6, -1, 6, 32560, 14, 4),
(859029, 4, 6, -1, 6, 32561, 14, 4), (859030, 4, 3, -1, 5, 693819, 10, 0), (859031, 2, 19, -1, 2, 675814, 26, 3), (859032, 4, 0, -1, 7, 23316, 23, 8),
(859033, 4, 4, -1, 6, 53743, 10, 0), (859034, 4, 2, -1, 8, 98409, 8, 0), (859035, 4, 0, -1, 4, 8133300, 2, 0), (859036, 2, 13, -1, 1, 694685, 13, 8),
(859037, 2, 3, -1, 1, 169291, 26, 1), (859038, 2, 13, -1, 1, 694685, 13, 8), (859039, 2, 7, -1, 1, 32438, 13, 3), (859040, 4, 3, -1, 5, 693816, 7, 0),
(859041, 4, 4, -1, 6, 46998, 5, 0), (859050, 4, 1, -1, 7, 687488, 16, 0), (859051, 4, 1, -1, 7, 56279, 10, 0), (859052, 4, 2, -1, 8, 46855, 10, 0),
(859053, 4, 0, -1, 3, 8133374, 11, 0), (859054, 4, 1, -1, 7, 25232, 16, 0), (859055, 4, 4, -1, 6, 98627, 9, 0), (859056, 4, 0, -1, 3, 8133346, 11, 0),
(859057, 2, 4, -1, 2, 46840, 13, 3);

-- The heroic pieces: only the columns that change
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 416, `stat_value2` = 681, `stat_value3` = 562, `armor` = 2577 WHERE `entry` = 69600;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 624, `stat_value2` = 1068, `stat_value3` = 466, `stat_value4` = 388, `stat_type5` = 0, `stat_value5` = 0, `armor` = 3208 WHERE `entry` = 69601;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 433, `stat_value2` = 650, `stat_value3` = 577, `stat_type4` = 0, `stat_value4` = 0 WHERE `entry` = 69602;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 623, `stat_value2` = 436, `stat_value3` = 1066, `stat_type4` = 36, `stat_value4` = 421, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 6250 WHERE `entry` = 69603;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 416, `stat_value2` = 681, `stat_value3` = 276, `stat_type4` = 36, `stat_value4` = 287, `armor` = 4736 WHERE `entry` = 69604;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 436, `stat_value2` = 653, `stat_value3` = 302, `stat_type4` = 36, `stat_value4` = 269 WHERE `entry` = 69605;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 436, `stat_value2` = 654, `stat_value3` = 308, `stat_type4` = 36, `stat_value4` = 262, `armor` = 1833 WHERE `entry` = 69606;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 434, `stat_value2` = 654, `stat_value3` = 262, `stat_value4` = 310, `stat_type5` = 0, `stat_value5` = 0, `dmg_min1` = 15532, `dmg_max1` = 21014 WHERE `entry` = 69607;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 436, `stat_value2` = 653, `stat_value3` = 269, `stat_value4` = 302, `armor` = 3684 WHERE `entry` = 69608;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 578, `stat_value2` = 866, `stat_value3` = 385, `stat_value4` = 385, `dmg_min1` = 13247, `dmg_max1` = 17922 WHERE `entry` = 69609;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 434, `stat_value2` = 651, `stat_value3` = 294, `stat_type4` = 36, `stat_value4` = 282 WHERE `entry` = 69610;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 416, `stat_value2` = 681, `stat_value3` = 274, `stat_value4` = 289, `stat_type5` = 0, `stat_value5` = 0, `armor` = 2062 WHERE `entry` = 69611;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 559, `stat_value2` = 325, `stat_value3` = 914, `stat_value4` = 416, `stat_type5` = 0, `stat_value5` = 0, `armor` = 2750 WHERE `entry` = 69612;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 628, `stat_value2` = 451, `stat_value3` = 1074, `stat_value4` = 393, `stat_type5` = 0, `stat_value5` = 0, `armor` = 4008 WHERE `entry` = 69613;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 601, `stat_value2` = 1106, `stat_value3` = 439, `stat_value4` = 400, `armor` = 6841 WHERE `entry` = 69614;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 623, `stat_value2` = 1065, `stat_value3` = 425, `stat_value4` = 434, `armor` = 5468 WHERE `entry` = 69615;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 555, `stat_value2` = 346, `stat_value3` = 909, `stat_value4` = 404, `stat_type5` = 0, `stat_value5` = 0, `armor` = 4687 WHERE `entry` = 69616;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 605, `stat_value2` = 366, `stat_value3` = 1113, `stat_type4` = 36, `stat_value4` = 462, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 6841 WHERE `entry` = 69617;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 581, `stat_value2` = 871, `stat_value3` = 404, `stat_value4` = 358, `dmg_min1` = 13247, `dmg_max1` = 17922 WHERE `entry` = 69618;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 417, `stat_value2` = 683, `stat_value3` = 249, `stat_value4` = 311, `armor` = 5262 WHERE `entry` = 69619;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 578, `stat_value2` = 866, `stat_value3` = 385, `stat_value4` = 385, `dmg_min1` = 7133, `dmg_max1` = 9651 WHERE `entry` = 69620;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 578, `stat_value2` = 866, `stat_value3` = 385, `stat_value4` = 385, `dmg_min1` = 9171, `dmg_max1` = 12408 WHERE `entry` = 69621;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 604, `stat_value2` = 377, `stat_value3` = 1111, `stat_value4` = 455, `stat_type5` = 0, `stat_value5` = 0, `armor` = 2979 WHERE `entry` = 69622;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 625, `stat_value2` = 1073, `stat_value3` = 459, `stat_type4` = 36, `stat_value4` = 388, `armor` = 4581 WHERE `entry` = 69623;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 424, `stat_value2` = 636, `stat_value3` = 565, `stat_value4` = 590, `dmg_min1` = 8407, `dmg_max1` = 11374 WHERE `entry` = 69624;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 433, `stat_value2` = 652, `stat_value3` = 300, `stat_value4` = 275, `dmg_min1` = 19922, `dmg_max1` = 26953 WHERE `entry` = 69625;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 578, `stat_value2` = 866, `stat_value3` = 385, `stat_type4` = 36, `stat_value4` = 385, `dmg_min1` = 22670, `dmg_max1` = 30671 WHERE `entry` = 69626;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 434, `stat_value2` = 651, `stat_value3` = 294, `stat_value4` = 282, `stat_type5` = 0, `stat_value5` = 0, `armor` = 25994 WHERE `entry` = 69627;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 434, `stat_value2` = 651, `stat_value3` = 294, `stat_type4` = 36, `stat_value4` = 282, `armor` = 25994 WHERE `entry` = 69629;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 416, `stat_value2` = 681, `stat_value3` = 269, `stat_value4` = 293, `armor` = 3906 WHERE `entry` = 69630;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 432, `stat_value2` = 650, `stat_value3` = 282, `stat_type4` = 36, `stat_value4` = 295, `dmg_min1` = 15532, `dmg_max1` = 21014 WHERE `entry` = 69631;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 436, `stat_value2` = 262, `stat_value3` = 654, `stat_value4` = 308, `stat_type5` = 0, `stat_value5` = 0 WHERE `entry` = 69632;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 417, `stat_value2` = 683, `stat_value3` = 260, `stat_value4` = 300, `armor` = 5262 WHERE `entry` = 69633;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 419, `stat_value2` = 685, `stat_value3` = 299, `stat_type4` = 36, `stat_value4` = 257, `armor` = 3149 WHERE `entry` = 69634;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 438, `stat_value2` = 657, `stat_value3` = 316, `stat_type4` = 36, `stat_value4` = 248 WHERE `entry` = 69635;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 581, `stat_value2` = 871, `stat_value3` = 404, `stat_type4` = 36, `stat_value4` = 358, `dmg_min1` = 13247, `dmg_max1` = 17922 WHERE `entry` = 69636;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 434, `stat_value2` = 654, `stat_value3` = 310, `stat_type4` = 36, `stat_value4` = 262, `dmg_min1` = 19922, `dmg_max1` = 26953 WHERE `entry` = 69637;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 578, `stat_value2` = 866, `stat_value3` = 393, `stat_value4` = 377, `dmg_min1` = 13247, `dmg_max1` = 17922 WHERE `entry` = 69638;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 579, `stat_value2` = 868, `stat_value3` = 398, `stat_type4` = 36, `stat_value4` = 369, `dmg_min1` = 13247, `dmg_max1` = 17922 WHERE `entry` = 69639;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 628, `stat_value2` = 380, `stat_value3` = 1074, `stat_value4` = 464, `stat_type5` = 0, `stat_value5` = 0, `armor` = 5468 WHERE `entry` = 69640;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 623, `stat_value2` = 416, `stat_value3` = 1065, `stat_value4` = 442, `stat_type5` = 0, `stat_value5` = 0, `armor` = 8419 WHERE `entry` = 69641;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 441, `stat_value2` = 223, `stat_value3` = 661, `stat_value4` = 335, `stat_type5` = 0, `stat_value5` = 0, `armor` = 1833 WHERE `entry` = 69796;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 435, `stat_value2` = 653, `stat_value3` = 303, `stat_type4` = 36, `stat_value4` = 269, `armor` = 2292 WHERE `entry` = 69797;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 441, `stat_value2` = 662, `stat_value3` = 335, `stat_value4` = 222, `armor` = 2863 WHERE `entry` = 69798;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 440, `stat_value2` = 660, `stat_value3` = 330, `stat_value4` = 230 WHERE `entry` = 69799;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 437, `stat_value2` = 655, `stat_value3` = 313, `stat_value4` = 255, `armor` = 1833 WHERE `entry` = 69800;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 439, `stat_value2` = 658, `stat_value3` = 322, `stat_value4` = 241, `armor` = 3684 WHERE `entry` = 69801;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 440, `stat_value2` = 660, `stat_value3` = 230, `stat_value4` = 330 WHERE `entry` = 69802;
UPDATE `item_template` SET `ItemLevel` = 634, `RequiredLevel` = 180, `DisenchantID` = 3619, `RequiredDisenchantSkill` = 725, `stat_value1` = 584, `stat_value2` = 876, `stat_value3` = 326, `stat_value4` = 428, `dmg_min1` = 13247, `dmg_max1` = 17922 WHERE `entry` = 69803;

DELETE FROM `reference_loot_template` WHERE `Entry` IN (859000, 859001);
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `GroupId`, `Comment`) VALUES
(859000, 859050, 0, 0, 1, 'Zul''Gurub trash - Spiritcaller Cloak'), (859000, 859051, 0, 0, 1, 'Zul''Gurub trash - Charmbinder Grips'),
(859000, 859052, 0, 0, 1, 'Zul''Gurub trash - Knotted Handwraps'), (859000, 859053, 0, 0, 1, 'Zul''Gurub trash - Quickfinger Ring'),
(859000, 859054, 0, 0, 1, 'Zul''Gurub trash - Spiritguard Drape'), (859000, 859055, 0, 0, 1, 'Zul''Gurub trash - Amani Armguards'),
(859000, 859056, 0, 0, 1, 'Zul''Gurub trash - Band of the Gurubashi Berserker'), (859000, 859057, 0, 0, 1, 'Zul''Gurub trash - Gurubashi Punisher'),
(859001, 69796, 0, 0, 1, 'Zul''Gurub trash - Spiritcaller Cloak'), (859001, 69797, 0, 0, 1, 'Zul''Gurub trash - Charmbinder Grips'),
(859001, 69798, 0, 0, 1, 'Zul''Gurub trash - Knotted Handwraps'), (859001, 69799, 0, 0, 1, 'Zul''Gurub trash - Quickfinger Ring'),
(859001, 69800, 0, 0, 1, 'Zul''Gurub trash - Spiritguard Drape'), (859001, 69801, 0, 0, 1, 'Zul''Gurub trash - Amani Armguards'),
(859001, 69802, 0, 0, 1, 'Zul''Gurub trash - Band of the Gurubashi Berserker'), (859001, 69803, 0, 0, 1, 'Zul''Gurub trash - Gurubashi Punisher');

DELETE FROM `creature_loot_template` WHERE `Entry` IN (52053, 52054, 52055, 52059, 52061, 52062, 52076, 52077, 52079, 52081, 52082, 52085, 52086, 52087, 52088, 52089, 52137, 52147, 52148, 52151, 52154, 52155, 52156, 52157, 52160, 52167, 52191, 52197, 52222, 52258, 52269, 52271, 52284, 52286, 52288, 52302, 52305, 52306, 52311, 52320, 52322, 52323, 52324, 52325, 52327, 52331, 52332, 52339, 52340, 52345, 52347, 52348, 52351, 52353, 52354, 52362, 52364, 52373, 52375, 52376, 52377, 52379, 52380, 52381, 52387, 52392, 52400, 52402, 52405, 52407, 52413, 52414, 52417, 52418, 52419, 52422, 52429, 52430, 52434, 52435, 52436, 52437, 52438, 52439, 52440, 52441, 52442, 52443, 52446, 52449, 52450, 52451, 52452, 52453, 52454, 52455, 52525, 52529, 52532, 52598, 52602, 52606, 52622, 52624, 52650, 52730, 52820, 52956, 52958, 52962, 53007, 53022, 53023, 53024, 53025, 53040, 53043, 53044, 53088, 53151, 859000, 859001, 859002, 7652053, 7652054, 7652055, 7652059, 7652061, 7652062, 7652076, 7652077, 7652079, 7652081, 7652082, 7652085, 7652086, 7652087, 7652088, 7652089, 7652137, 7652148, 7652151, 7652155, 7652157, 7652160, 7652167, 7652197, 7652258, 7652269, 7652271, 7652284, 7652286, 7652288, 7652302, 7652305, 7652306, 7652311, 7652320, 7652322, 7652323, 7652325, 7652327, 7652331, 7652332, 7652339, 7652340, 7652345, 7652348, 7652351, 7652353, 7652354, 7652362, 7652364, 7652373, 7652375, 7652376, 7652377, 7652379, 7652380, 7652381, 7652387, 7652392, 7652405, 7652413, 7652414, 7652417, 7652418, 7652419, 7652422, 7652430, 7652434, 7652435, 7652436, 7652437, 7652438, 7652440, 7652442, 7652525, 7652532, 7652598, 7652606, 7652624, 7652730, 7652956, 7652958, 7652962, 7752053, 7752054, 7752055, 7752059, 7752061, 7752062, 7752076, 7752077, 7752079, 7752081, 7752082, 7752085, 7752086, 7752087, 7752088, 7752089, 7752137, 7752148, 7752151, 7752155, 7752157, 7752160, 7752167, 7752197, 7752258, 7752269, 7752271, 7752284, 7752286, 7752288, 7752302, 7752305, 7752306, 7752311, 7752320, 7752322, 7752323, 7752325, 7752327, 7752331, 7752332, 7752339, 7752340, 7752345, 7752348, 7752351, 7752353, 7752354, 7752362, 7752364, 7752373, 7752375, 7752376, 7752377, 7752379, 7752380, 7752381, 7752387, 7752392, 7752405, 7752413, 7752414, 7752417, 7752418, 7752419, 7752422, 7752430, 7752434, 7752435, 7752436, 7752437, 7752438, 7752440, 7752442, 7752525, 7752532, 7752598, 7752606, 7752624, 7752730, 7752956, 7752958, 7752962);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(52053, 859015, 0, 0, 0, 1, 1, 1, 'Zanzil - Zombie Walker Legguards'), (52053, 859016, 0, 0, 0, 1, 1, 1, 'Zanzil - Spiritbinder Spaulders'),
(52053, 859017, 0, 0, 0, 1, 1, 1, 'Zanzil - Plumed Medicine Helm'), (52053, 859018, 0, 0, 0, 1, 1, 1, 'Zanzil - Zulian Slasher'),
(52053, 859019, 0, 0, 0, 1, 1, 1, 'Zanzil - Bone Plate Handguards'), (52059, 859010, 0, 0, 0, 1, 1, 1, 'High Priestess Kilnara - Arlokk''s Signet'),
(52059, 859011, 0, 0, 0, 1, 1, 1, 'High Priestess Kilnara - Sash of Anguish'), (52059, 859012, 0, 0, 0, 1, 1, 1, 'High Priestess Kilnara - Claw-Fringe Mantle'),
(52059, 859013, 0, 0, 0, 1, 1, 1, 'High Priestess Kilnara - Leggings of the Pride'), (52059, 859014, 0, 0, 0, 1, 1, 1, 'High Priestess Kilnara - Roaring Mask of Bethekk'),
(52076, 53010, 0, 45.05, 0, 0, 2, 6, 'Gurubashi Cauldron-Mixer - Embersilk Cloth'), (52076, 58256, 0, 3.91, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - Sparkling Oasis Water'),
(52076, 58268, 0, 7.26, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - Roasted Beef'), (52076, 68197, 0, 4.67, 0, 0, 1, 2, 'Gurubashi Cauldron-Mixer - Scavenged Animal Parts'),
(52076, 68198, 0, 13.53, 0, 0, 1, 2, 'Gurubashi Cauldron-Mixer - Ruined Embersilk Scraps'), (52076, 859000, 859000, 1, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - trash list'),
(52077, 53010, 0, 43.53, 0, 0, 2, 6, 'Gurubashi Berserker - Embersilk Cloth'), (52077, 58256, 0, 3.63, 0, 0, 1, 1, 'Gurubashi Berserker - Sparkling Oasis Water'),
(52077, 58268, 0, 7.33, 0, 0, 1, 1, 'Gurubashi Berserker - Roasted Beef'), (52077, 68197, 0, 4.83, 0, 0, 1, 2, 'Gurubashi Berserker - Scavenged Animal Parts'),
(52077, 68198, 0, 13.37, 0, 0, 1, 2, 'Gurubashi Berserker - Ruined Embersilk Scraps'), (52077, 859000, 859000, 1, 0, 0, 1, 1, 'Gurubashi Berserker - trash list'),
(52079, 53010, 0, 44.58, 0, 0, 2, 6, 'Gurubashi Bloodrager - Embersilk Cloth'), (52079, 58256, 0, 3.79, 0, 0, 1, 1, 'Gurubashi Bloodrager - Sparkling Oasis Water'),
(52079, 58268, 0, 7.59, 0, 0, 1, 1, 'Gurubashi Bloodrager - Roasted Beef'), (52079, 68197, 0, 4.95, 0, 0, 1, 2, 'Gurubashi Bloodrager - Scavenged Animal Parts'),
(52079, 68198, 0, 13.39, 0, 0, 1, 2, 'Gurubashi Bloodrager - Ruined Embersilk Scraps'), (52079, 859000, 859000, 1, 0, 0, 1, 1, 'Gurubashi Bloodrager - trash list'),
(52081, 53010, 0, 40.86, 0, 0, 2, 6, 'Gurubashi Cauldron-Mixer - Embersilk Cloth'), (52081, 859000, 859000, 1, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - trash list'),
(52082, 53010, 0, 44.23, 0, 0, 2, 6, 'Gurubashi Cauldron-Mixer - Embersilk Cloth'), (52082, 859000, 859000, 1, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - trash list'),
(52085, 62270, 0, 17.25, 0, 0, 1, 1, 'Razzashi Adder - Grooved Fang'), (52085, 62271, 0, 71.69, 0, 0, 1, 1, 'Razzashi Adder - Battered Scale'),
(52085, 62778, 0, 44.59, 0, 0, 1, 1, 'Razzashi Adder - Toughened Flesh'), (52086, 53010, 0, 43.79, 0, 0, 2, 6, 'Hakkari Witch Doctor - Embersilk Cloth'),
(52086, 58256, 0, 3.78, 0, 0, 1, 1, 'Hakkari Witch Doctor - Sparkling Oasis Water'), (52086, 58268, 0, 7.95, 0, 0, 1, 1, 'Hakkari Witch Doctor - Roasted Beef'),
(52086, 68197, 0, 4.82, 0, 0, 1, 2, 'Hakkari Witch Doctor - Scavenged Animal Parts'), (52086, 68198, 0, 13.63, 0, 0, 1, 2, 'Hakkari Witch Doctor - Ruined Embersilk Scraps'),
(52086, 859000, 859000, 1, 0, 0, 1, 1, 'Hakkari Witch Doctor - trash list'), (52088, 53010, 0, 45.47, 0, 0, 2, 6, 'Gurubashi Cauldron-Mixer - Embersilk Cloth'),
(52088, 58268, 0, 7.4, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - Roasted Beef'), (52088, 68198, 0, 15.26, 0, 0, 1, 2, 'Gurubashi Cauldron-Mixer - Ruined Embersilk Scraps'),
(52088, 859000, 859000, 1, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - trash list'), (52089, 53010, 0, 49.95, 0, 0, 1, 4, 'Gurubashi Worker - Embersilk Cloth'),
(52089, 58256, 0, 5.21, 0, 0, 1, 1, 'Gurubashi Worker - Sparkling Oasis Water'), (52089, 58268, 0, 9.94, 0, 0, 1, 1, 'Gurubashi Worker - Roasted Beef'),
(52089, 68197, 0, 6.39, 0, 0, 1, 2, 'Gurubashi Worker - Scavenged Animal Parts'), (52089, 68198, 0, 17.92, 0, 0, 1, 2, 'Gurubashi Worker - Ruined Embersilk Scraps'),
(52148, 69774, 0, 100, 1, 0, 1, 1, 'Jin''do the Godbreaker - Zul''Gurub Stone'), (52148, 859020, 0, 0, 0, 1, 1, 1, 'Jin''do the Godbreaker - Twinblade of the Hakkari'),
(52148, 859021, 0, 0, 0, 2, 1, 1, 'Jin''do the Godbreaker - Twinblade of the Hakkari'), (52148, 859022, 0, 0, 0, 1, 1, 1, 'Jin''do the Godbreaker - The Hexxer''s Mask'),
(52148, 859023, 0, 0, 0, 2, 1, 1, 'Jin''do the Godbreaker - Vestments of the Soulflayer'), (52148, 859024, 0, 0, 0, 1, 1, 1, 'Jin''do the Godbreaker - Legacy of Arlokk'),
(52148, 859025, 0, 0, 0, 2, 1, 1, 'Jin''do the Godbreaker - Mandokir''s Tribute'), (52148, 859026, 0, 0, 0, 1, 1, 1, 'Jin''do the Godbreaker - Jin''do''s Verdict'),
(52148, 859027, 0, 0, 0, 2, 1, 1, 'Jin''do the Godbreaker - Zulian Ward'), (52148, 859029, 0, 0, 0, 1, 1, 1, 'Jin''do the Godbreaker - Shield of the Blood God'),
(52151, 859005, 0, 0, 0, 1, 1, 1, 'Bloodlord Mandokir - Amulet of the Watcher'), (52151, 859006, 0, 0, 0, 1, 1, 1, 'Bloodlord Mandokir - Hakkari Loa Drape'),
(52151, 859007, 0, 0, 0, 1, 1, 1, 'Bloodlord Mandokir - Touch of Discord'), (52151, 859008, 0, 0, 0, 1, 1, 1, 'Bloodlord Mandokir - Deathcharged Wristguards'),
(52151, 859009, 0, 0, 0, 1, 1, 1, 'Bloodlord Mandokir - Bloodlord''s Protector'), (52155, 859000, 0, 0, 0, 1, 1, 1, 'High Priest Venoxis - Belt of Slithering Serpents'),
(52155, 859001, 0, 0, 0, 1, 1, 1, 'High Priest Venoxis - Serpentine Leggings'), (52155, 859002, 0, 0, 0, 1, 1, 1, 'High Priest Venoxis - Signet of Venoxis'),
(52155, 859003, 0, 0, 0, 1, 1, 1, 'High Priest Venoxis - Breastplate of Serenity'), (52155, 859004, 0, 0, 0, 1, 1, 1, 'High Priest Venoxis - Coils of Hate'),
(52167, 53010, 0, 38.56, 0, 0, 2, 6, 'Gurubashi Spirit Warrior - Embersilk Cloth'), (52167, 58256, 0, 3.52, 0, 0, 1, 1, 'Gurubashi Spirit Warrior - Sparkling Oasis Water'),
(52167, 58268, 0, 7.24, 0, 0, 1, 1, 'Gurubashi Spirit Warrior - Roasted Beef'), (52167, 68197, 0, 4.65, 0, 0, 1, 2, 'Gurubashi Spirit Warrior - Scavenged Animal Parts'),
(52167, 68198, 0, 13.11, 0, 0, 1, 2, 'Gurubashi Spirit Warrior - Ruined Embersilk Scraps'), (52167, 68729, 0, 2.45, 0, 0, 1, 1, 'Gurubashi Spirit Warrior - Elementium Lockbox'),
(52167, 859000, 859000, 1, 0, 0, 1, 1, 'Gurubashi Spirit Warrior - trash list'), (52258, 69647, 0, 100, 1, 0, 1, 1, 'Gri''lek - Mysterious Gurubashi Bijou'),
(52258, 859030, 0, 0, 0, 1, 1, 1, 'Gri''lek - Handguards of the Tormented'), (52258, 859031, 0, 0, 0, 1, 1, 1, 'Gri''lek - Zulian Voodoo Stick'),
(52258, 859032, 0, 0, 0, 1, 1, 1, 'Gri''lek - Lost Bag of Whammies'), (52258, 859033, 0, 0, 0, 1, 1, 1, 'Gri''lek - Plunderer''s Gauntlets'),
(52258, 859034, 0, 0, 0, 1, 1, 1, 'Gri''lek - Fasc''s Preserved Boots'), (52258, 859035, 0, 0, 0, 1, 1, 1, 'Gri''lek - Amulet of Protection'),
(52269, 69647, 0, 100, 1, 0, 1, 1, 'Renataki - Mysterious Gurubashi Bijou'), (52269, 859030, 0, 0, 0, 1, 1, 1, 'Renataki - Handguards of the Tormented'),
(52269, 859031, 0, 0, 0, 1, 1, 1, 'Renataki - Zulian Voodoo Stick'), (52269, 859032, 0, 0, 0, 1, 1, 1, 'Renataki - Lost Bag of Whammies'),
(52269, 859033, 0, 0, 0, 1, 1, 1, 'Renataki - Plunderer''s Gauntlets'), (52269, 859038, 0, 0, 0, 1, 1, 1, 'Renataki - Arlokk''s Claws'),
(52269, 859039, 0, 0, 0, 1, 1, 1, 'Renataki - Renataki''s Soul Slicer'), (52271, 69647, 0, 100, 1, 0, 1, 1, 'Hazza''rah - Mysterious Gurubashi Bijou'),
(52271, 859030, 0, 0, 0, 1, 1, 1, 'Hazza''rah - Handguards of the Tormented'), (52271, 859031, 0, 0, 0, 1, 1, 1, 'Hazza''rah - Zulian Voodoo Stick'),
(52271, 859032, 0, 0, 0, 1, 1, 1, 'Hazza''rah - Lost Bag of Whammies'), (52271, 859033, 0, 0, 0, 1, 1, 1, 'Hazza''rah - Plunderer''s Gauntlets'),
(52271, 859036, 0, 0, 0, 1, 1, 1, 'Hazza''rah - Thekal''s Claws'), (52271, 859037, 0, 0, 0, 1, 1, 1, 'Hazza''rah - Gurubashi Destroyer'),
(52286, 69647, 0, 100, 1, 0, 1, 1, 'Wushoolay - Mysterious Gurubashi Bijou'), (52286, 859030, 0, 0, 0, 1, 1, 1, 'Wushoolay - Handguards of the Tormented'),
(52286, 859031, 0, 0, 0, 1, 1, 1, 'Wushoolay - Zulian Voodoo Stick'), (52286, 859032, 0, 0, 0, 1, 1, 1, 'Wushoolay - Lost Bag of Whammies'),
(52286, 859033, 0, 0, 0, 1, 1, 1, 'Wushoolay - Plunderer''s Gauntlets'), (52286, 859040, 0, 0, 0, 1, 1, 1, 'Wushoolay - Kilt of Forgotten Rites'),
(52286, 859041, 0, 0, 0, 1, 1, 1, 'Wushoolay - Troll Skull Chestplate'), (52311, 53010, 0, 43.38, 0, 0, 2, 6, 'Venomguard Destroyer - Embersilk Cloth'),
(52311, 58256, 0, 3.67, 0, 0, 1, 1, 'Venomguard Destroyer - Sparkling Oasis Water'), (52311, 58268, 0, 7.56, 0, 0, 1, 1, 'Venomguard Destroyer - Roasted Beef'),
(52311, 68197, 0, 4.46, 0, 0, 1, 2, 'Venomguard Destroyer - Scavenged Animal Parts'), (52311, 68198, 0, 12.64, 0, 0, 1, 2, 'Venomguard Destroyer - Ruined Embersilk Scraps'),
(52311, 859000, 859000, 1, 0, 0, 1, 1, 'Venomguard Destroyer - trash list'), (52322, 53010, 0, 46.19, 0, 0, 2, 6, 'Witch Doctor Qu''in - Embersilk Cloth'),
(52322, 58256, 0, 3.82, 0, 0, 1, 1, 'Witch Doctor Qu''in - Sparkling Oasis Water'), (52322, 58268, 0, 7.42, 0, 0, 1, 1, 'Witch Doctor Qu''in - Roasted Beef'),
(52322, 68198, 0, 13.95, 0, 0, 1, 2, 'Witch Doctor Qu''in - Ruined Embersilk Scraps'), (52322, 859000, 859000, 1, 0, 0, 1, 1, 'Witch Doctor Qu''in - trash list'),
(52323, 53010, 0, 54.08, 0, 0, 1, 4, 'Chosen of Hethiss - Embersilk Cloth'), (52323, 58256, 0, 4.46, 0, 0, 1, 1, 'Chosen of Hethiss - Sparkling Oasis Water'),
(52323, 58268, 0, 9.03, 0, 0, 1, 1, 'Chosen of Hethiss - Roasted Beef'), (52323, 68197, 0, 5.54, 0, 0, 1, 2, 'Chosen of Hethiss - Scavenged Animal Parts'),
(52323, 68198, 0, 16.23, 0, 0, 1, 2, 'Chosen of Hethiss - Ruined Embersilk Scraps'), (52325, 53010, 0, 45.72, 0, 0, 2, 6, 'Gurubashi Blood Drinker - Embersilk Cloth'),
(52325, 58256, 0, 3.74, 0, 0, 1, 1, 'Gurubashi Blood Drinker - Sparkling Oasis Water'), (52325, 58268, 0, 7.75, 0, 0, 1, 1, 'Gurubashi Blood Drinker - Roasted Beef'),
(52325, 68197, 0, 4.9, 0, 0, 1, 2, 'Gurubashi Blood Drinker - Scavenged Animal Parts'), (52325, 68198, 0, 13.75, 0, 0, 1, 2, 'Gurubashi Blood Drinker - Ruined Embersilk Scraps'),
(52325, 859000, 859000, 1, 0, 0, 1, 1, 'Gurubashi Blood Drinker - trash list'), (52327, 53010, 0, 45.87, 0, 0, 2, 6, 'Gurubashi Shadow Hunter - Embersilk Cloth'),
(52327, 58256, 0, 3.89, 0, 0, 1, 1, 'Gurubashi Shadow Hunter - Sparkling Oasis Water'), (52327, 58268, 0, 7.61, 0, 0, 1, 1, 'Gurubashi Shadow Hunter - Roasted Beef'),
(52327, 68197, 0, 4.95, 0, 0, 1, 2, 'Gurubashi Shadow Hunter - Scavenged Animal Parts'), (52327, 68198, 0, 13.88, 0, 0, 1, 2, 'Gurubashi Shadow Hunter - Ruined Embersilk Scraps'),
(52327, 859000, 859000, 1, 0, 0, 1, 1, 'Gurubashi Shadow Hunter - trash list'), (52339, 53010, 0, 45.68, 0, 0, 2, 6, 'Lesser Priest of Bethekk - Embersilk Cloth'),
(52339, 58256, 0, 3.78, 0, 0, 1, 1, 'Lesser Priest of Bethekk - Sparkling Oasis Water'), (52339, 58268, 0, 7.87, 0, 0, 1, 1, 'Lesser Priest of Bethekk - Roasted Beef'),
(52339, 68198, 0, 13.34, 0, 0, 1, 2, 'Lesser Priest of Bethekk - Ruined Embersilk Scraps'), (52339, 859000, 859000, 1, 0, 0, 1, 1, 'Lesser Priest of Bethekk - trash list'),
(52340, 53010, 0, 43.92, 0, 0, 2, 6, 'Tiki Lord Mu''Loa - Embersilk Cloth'), (52340, 68197, 0, 4.94, 0, 0, 1, 2, 'Tiki Lord Mu''Loa - Scavenged Animal Parts'),
(52340, 68198, 0, 14.38, 0, 0, 1, 2, 'Tiki Lord Mu''Loa - Ruined Embersilk Scraps'), (52340, 859000, 859000, 1, 0, 0, 1, 1, 'Tiki Lord Mu''Loa - trash list'),
(52345, 60576, 0, 72.26, 0, 0, 1, 1, 'Pride of Bethekk - Rending Fang'), (52345, 60577, 0, 17.07, 0, 0, 1, 1, 'Pride of Bethekk - Fire-Scorched Claw'),
(52345, 62778, 0, 45.23, 0, 0, 1, 1, 'Pride of Bethekk - Toughened Flesh'), (52345, 859000, 859000, 1, 0, 0, 1, 1, 'Pride of Bethekk - trash list'),
(52348, 53010, 0, 41.78, 0, 0, 2, 6, 'Berserking Boulder Roller - Embersilk Cloth'), (52348, 58256, 0, 3.61, 0, 0, 1, 1, 'Berserking Boulder Roller - Sparkling Oasis Water'),
(52348, 58268, 0, 7.1, 0, 0, 1, 1, 'Berserking Boulder Roller - Roasted Beef'), (52348, 68197, 0, 4.85, 0, 0, 1, 2, 'Berserking Boulder Roller - Scavenged Animal Parts'),
(52348, 68198, 0, 13.2, 0, 0, 1, 2, 'Berserking Boulder Roller - Ruined Embersilk Scraps'), (52348, 859000, 859000, 1, 0, 0, 1, 1, 'Berserking Boulder Roller - trash list'),
(52362, 53010, 0, 40.38, 0, 0, 2, 6, 'Tiki Lord Zim''wae - Embersilk Cloth'), (52362, 68198, 0, 13.73, 0, 0, 1, 2, 'Tiki Lord Zim''wae - Ruined Embersilk Scraps'),
(52362, 68729, 0, 2.96, 0, 0, 1, 1, 'Tiki Lord Zim''wae - Elementium Lockbox'), (52362, 859000, 859000, 1, 0, 0, 1, 1, 'Tiki Lord Zim''wae - trash list'),
(52364, 53010, 0, 59.61, 0, 0, 1, 4, 'Ritual Tiki Mask - Embersilk Cloth'), (52364, 68197, 0, 6.59, 0, 0, 1, 2, 'Ritual Tiki Mask - Scavenged Animal Parts'),
(52364, 68198, 0, 19.37, 0, 0, 1, 2, 'Ritual Tiki Mask - Ruined Embersilk Scraps'), (52373, 44771, 0, 15.54, 0, 0, 1, 1, 'Florawing Needler - Spiked Leg'),
(52373, 67509, 0, 82.82, 0, 0, 1, 1, 'Florawing Needler - Sundered Carapace'), (52375, 44771, 0, 15.33, 0, 0, 1, 1, 'Florawing Needler - Spiked Leg'),
(52375, 67509, 0, 81.5, 0, 0, 1, 1, 'Florawing Needler - Sundered Carapace'), (52376, 44771, 0, 14.75, 0, 0, 1, 1, 'Florawing Needler - Spiked Leg'),
(52376, 67509, 0, 83.82, 0, 0, 1, 1, 'Florawing Needler - Sundered Carapace'), (52377, 44771, 0, 13.74, 0, 0, 1, 1, 'Florawing Needler - Spiked Leg'),
(52377, 67509, 0, 82.91, 0, 0, 1, 1, 'Florawing Needler - Sundered Carapace'), (52379, 44771, 0, 15.28, 0, 0, 1, 1, 'Venomtip Needler - Spiked Leg'),
(52379, 67509, 0, 81.9, 0, 0, 1, 1, 'Venomtip Needler - Sundered Carapace'), (52380, 53010, 0, 42.43, 0, 0, 2, 6, 'Venomancer Mauri - Embersilk Cloth'),
(52380, 58256, 0, 3.78, 0, 0, 1, 1, 'Venomancer Mauri - Sparkling Oasis Water'), (52380, 58268, 0, 7.66, 0, 0, 1, 1, 'Venomancer Mauri - Roasted Beef'),
(52380, 68197, 0, 4.99, 0, 0, 1, 2, 'Venomancer Mauri - Scavenged Animal Parts'), (52380, 68198, 0, 14.14, 0, 0, 1, 2, 'Venomancer Mauri - Ruined Embersilk Scraps'),
(52380, 859000, 859000, 1, 0, 0, 1, 1, 'Venomancer Mauri - trash list'), (52381, 53010, 0, 46.21, 0, 0, 2, 6, 'Venomancer T''Kulu - Embersilk Cloth'),
(52381, 58256, 0, 3.96, 0, 0, 1, 1, 'Venomancer T''Kulu - Sparkling Oasis Water'), (52381, 58268, 0, 7.28, 0, 0, 1, 1, 'Venomancer T''Kulu - Roasted Beef'),
(52381, 68197, 0, 4.73, 0, 0, 1, 2, 'Venomancer T''Kulu - Scavenged Animal Parts'), (52381, 68198, 0, 13.58, 0, 0, 1, 2, 'Venomancer T''Kulu - Ruined Embersilk Scraps'),
(52381, 859000, 859000, 1, 0, 0, 1, 1, 'Venomancer T''Kulu - trash list'), (52392, 53010, 0, 7.53, 0, 0, 2, 6, 'Gurubashi Master Chef - Embersilk Cloth'),
(52392, 859000, 859000, 1, 0, 0, 1, 1, 'Gurubashi Master Chef - trash list'), (52405, 53010, 0, 8.07, 0, 0, 2, 6, 'Mor''Lek the Dismantler - Embersilk Cloth'),
(52405, 859000, 859000, 1, 0, 0, 1, 1, 'Mor''Lek the Dismantler - trash list'), (52413, 62270, 0, 18.57, 0, 0, 1, 1, 'Zulian Gnasher - Grooved Fang'),
(52413, 62271, 0, 76.49, 0, 0, 1, 1, 'Zulian Gnasher - Battered Scale'), (52413, 62784, 0, 47.63, 0, 0, 1, 1, 'Zulian Gnasher - Crocolisk Tail'),
(52413, 859000, 859000, 1, 0, 0, 1, 1, 'Zulian Gnasher - trash list'), (52414, 52327, 0, 75.81, 0, 0, 5, 8, 'Tor-Tun - Volatile Earth'),
(52414, 60396, 0, 70.27, 0, 0, 1, 1, 'Tor-Tun - Clubbed Tail'), (52414, 60397, 0, 12.81, 0, 0, 1, 1, 'Tor-Tun - Punctured Shell Fragment'),
(52414, 62781, 0, 41.11, 0, 0, 1, 1, 'Tor-Tun - Giant Turtle Tongue'), (52414, 859000, 859000, 1, 0, 0, 1, 1, 'Tor-Tun - trash list'),
(52417, 53069, 0, 16.36, 0, 0, 1, 1, 'Shredtooth Frenzy - Murglesnout'), (52417, 53070, 0, 2.98, 0, 0, 1, 1, 'Shredtooth Frenzy - Fathom Eel'),
(52417, 53071, 0, 2.98, 0, 0, 1, 1, 'Shredtooth Frenzy - Algaefin Rockfish'), (52417, 53072, 0, 5.95, 0, 0, 1, 1, 'Shredtooth Frenzy - Deepsea Sagefish'),
(52417, 62268, 0, 79.01, 0, 0, 1, 1, 'Shredtooth Frenzy - Mangled Flipper'), (52417, 62269, 0, 14.05, 0, 0, 1, 1, 'Shredtooth Frenzy - Immense Jaws'),
(52417, 68729, 0, 1.82, 0, 0, 1, 1, 'Shredtooth Frenzy - Elementium Lockbox'), (52418, 62268, 0, 70.74, 0, 0, 1, 1, 'Lost Offspring of Gahz''ranka - Mangled Flipper'),
(52418, 62269, 0, 18.3, 0, 0, 1, 1, 'Lost Offspring of Gahz''ranka - Immense Jaws'), (52418, 859000, 859000, 1, 0, 0, 1, 1, 'Lost Offspring of Gahz''ranka - trash list'),
(52422, 53010, 0, 8.27, 0, 0, 2, 6, 'Kaulema the Mover - Embersilk Cloth'), (52422, 859000, 859000, 1, 0, 0, 1, 1, 'Kaulema the Mover - trash list'),
(52434, 53010, 0, 53.63, 0, 0, 1, 4, 'Gurubashi Villager - Embersilk Cloth'), (52434, 58256, 0, 4.49, 0, 0, 1, 1, 'Gurubashi Villager - Sparkling Oasis Water'),
(52434, 58268, 0, 9.19, 0, 0, 1, 1, 'Gurubashi Villager - Roasted Beef'), (52434, 68197, 0, 5.96, 0, 0, 1, 2, 'Gurubashi Villager - Scavenged Animal Parts'),
(52434, 68198, 0, 18.7, 0, 0, 1, 2, 'Gurubashi Villager - Ruined Embersilk Scraps'), (52435, 53010, 0, 52.31, 0, 0, 1, 4, 'Gurubashi Villager - Embersilk Cloth'),
(52435, 58256, 0, 4.67, 0, 0, 1, 1, 'Gurubashi Villager - Sparkling Oasis Water'), (52435, 58268, 0, 9.84, 0, 0, 1, 1, 'Gurubashi Villager - Roasted Beef'),
(52435, 68197, 0, 5.97, 0, 0, 1, 2, 'Gurubashi Villager - Scavenged Animal Parts'), (52435, 68198, 0, 18.19, 0, 0, 1, 2, 'Gurubashi Villager - Ruined Embersilk Scraps'),
(52436, 53010, 0, 52.41, 0, 0, 1, 4, 'Gurubashi Refugee - Embersilk Cloth'), (52436, 58256, 0, 5.4, 0, 0, 1, 1, 'Gurubashi Refugee - Sparkling Oasis Water'),
(52436, 58268, 0, 10.59, 0, 0, 1, 1, 'Gurubashi Refugee - Roasted Beef'), (52436, 68198, 0, 16.89, 0, 0, 1, 2, 'Gurubashi Refugee - Ruined Embersilk Scraps'),
(52437, 53010, 0, 51.9, 0, 0, 1, 4, 'Gurubashi Refugee - Embersilk Cloth'), (52437, 58256, 0, 5.77, 0, 0, 1, 1, 'Gurubashi Refugee - Sparkling Oasis Water'),
(52437, 58268, 0, 10.36, 0, 0, 1, 1, 'Gurubashi Refugee - Roasted Beef'), (52437, 68198, 0, 17.33, 0, 0, 1, 2, 'Gurubashi Refugee - Ruined Embersilk Scraps'),
(52438, 53010, 0, 8.54, 0, 0, 2, 6, 'Mortaxx - Embersilk Cloth'), (52438, 859000, 859000, 1, 0, 0, 1, 1, 'Mortaxx - trash list'),
(52440, 53010, 0, 8.51, 0, 0, 2, 6, 'Gub - Embersilk Cloth'), (52440, 859000, 859000, 1, 0, 0, 1, 1, 'Gub - trash list'),
(52442, 859000, 859000, 1, 0, 0, 1, 1, 'Florawing Hive Queen - trash list'), (52598, 53010, 0, 45, 0, 0, 2, 6, 'Gurubashi Soul-Eater - Embersilk Cloth'),
(52598, 859000, 859000, 1, 0, 0, 1, 1, 'Gurubashi Soul-Eater - trash list'), (52606, 53010, 0, 45.82, 0, 0, 2, 6, 'Gurubashi Warmonger - Embersilk Cloth'),
(52606, 58256, 0, 3.68, 0, 0, 1, 1, 'Gurubashi Warmonger - Sparkling Oasis Water'), (52606, 58268, 0, 7.74, 0, 0, 1, 1, 'Gurubashi Warmonger - Roasted Beef'),
(52606, 68197, 0, 4.59, 0, 0, 1, 2, 'Gurubashi Warmonger - Scavenged Animal Parts'), (52606, 68198, 0, 13.61, 0, 0, 1, 2, 'Gurubashi Warmonger - Ruined Embersilk Scraps'),
(52606, 859000, 859000, 1, 0, 0, 1, 1, 'Gurubashi Warmonger - trash list'), (52956, 53010, 0, 42.56, 0, 0, 2, 6, 'Zandalari Juggernaut - Embersilk Cloth'),
(52956, 58256, 0, 3.89, 0, 0, 1, 1, 'Zandalari Juggernaut - Sparkling Oasis Water'), (52956, 58268, 0, 7.44, 0, 0, 1, 1, 'Zandalari Juggernaut - Roasted Beef'),
(52956, 68197, 0, 4.55, 0, 0, 1, 2, 'Zandalari Juggernaut - Scavenged Animal Parts'), (52956, 68198, 0, 13.36, 0, 0, 1, 2, 'Zandalari Juggernaut - Ruined Embersilk Scraps'),
(52956, 859000, 859000, 1, 0, 0, 1, 1, 'Zandalari Juggernaut - trash list'), (52958, 53010, 0, 42.93, 0, 0, 2, 6, 'Zandalari Hierophant - Embersilk Cloth'),
(52958, 58256, 0, 3.9, 0, 0, 1, 1, 'Zandalari Hierophant - Sparkling Oasis Water'), (52958, 58268, 0, 7.73, 0, 0, 1, 1, 'Zandalari Hierophant - Roasted Beef'),
(52958, 68198, 0, 13.7, 0, 0, 1, 2, 'Zandalari Hierophant - Ruined Embersilk Scraps'), (52958, 859000, 859000, 1, 0, 0, 1, 1, 'Zandalari Hierophant - trash list'),
(52962, 53010, 0, 42.39, 0, 0, 2, 6, 'Zandalari Archon - Embersilk Cloth'), (52962, 58256, 0, 3.73, 0, 0, 1, 1, 'Zandalari Archon - Sparkling Oasis Water'),
(52962, 58268, 0, 7.59, 0, 0, 1, 1, 'Zandalari Archon - Roasted Beef'), (52962, 68197, 0, 4.89, 0, 0, 1, 2, 'Zandalari Archon - Scavenged Animal Parts'),
(52962, 68198, 0, 13.7, 0, 0, 1, 2, 'Zandalari Archon - Ruined Embersilk Scraps'), (52962, 859000, 859000, 1, 0, 0, 1, 1, 'Zandalari Archon - trash list'),
(7652053, 69615, 0, 0, 0, 1, 1, 1, 'Zanzil - Zombie Walker Legguards'), (7652053, 69616, 0, 0, 0, 1, 1, 1, 'Zanzil - Spiritbinder Spaulders'),
(7652053, 69617, 0, 0, 0, 1, 1, 1, 'Zanzil - Plumed Medicine Helm'), (7652053, 69618, 0, 0, 0, 1, 1, 1, 'Zanzil - Zulian Slasher'),
(7652053, 69619, 0, 0, 0, 1, 1, 1, 'Zanzil - Bone Plate Handguards'), (7652059, 69610, 0, 0, 0, 1, 1, 1, 'High Priestess Kilnara - Arlokk''s Signet'),
(7652059, 69611, 0, 0, 0, 1, 1, 1, 'High Priestess Kilnara - Sash of Anguish'), (7652059, 69612, 0, 0, 0, 1, 1, 1, 'High Priestess Kilnara - Claw-Fringe Mantle'),
(7652059, 69613, 0, 0, 0, 1, 1, 1, 'High Priestess Kilnara - Leggings of the Pride'), (7652059, 69614, 0, 0, 0, 1, 1, 1, 'High Priestess Kilnara - Roaring Mask of Bethekk'),
(7652076, 53010, 0, 45.05, 0, 0, 2, 6, 'Gurubashi Cauldron-Mixer - Embersilk Cloth'), (7652076, 58256, 0, 3.91, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - Sparkling Oasis Water'),
(7652076, 58268, 0, 7.26, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - Roasted Beef'), (7652076, 68197, 0, 4.67, 0, 0, 1, 2, 'Gurubashi Cauldron-Mixer - Scavenged Animal Parts'),
(7652076, 68198, 0, 13.53, 0, 0, 1, 2, 'Gurubashi Cauldron-Mixer - Ruined Embersilk Scraps'), (7652076, 859001, 859001, 1, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - trash list'),
(7652077, 53010, 0, 43.53, 0, 0, 2, 6, 'Gurubashi Berserker - Embersilk Cloth'), (7652077, 58256, 0, 3.63, 0, 0, 1, 1, 'Gurubashi Berserker - Sparkling Oasis Water'),
(7652077, 58268, 0, 7.33, 0, 0, 1, 1, 'Gurubashi Berserker - Roasted Beef'), (7652077, 68197, 0, 4.83, 0, 0, 1, 2, 'Gurubashi Berserker - Scavenged Animal Parts'),
(7652077, 68198, 0, 13.37, 0, 0, 1, 2, 'Gurubashi Berserker - Ruined Embersilk Scraps'), (7652077, 859001, 859001, 1, 0, 0, 1, 1, 'Gurubashi Berserker - trash list'),
(7652079, 53010, 0, 44.58, 0, 0, 2, 6, 'Gurubashi Bloodrager - Embersilk Cloth'), (7652079, 58256, 0, 3.79, 0, 0, 1, 1, 'Gurubashi Bloodrager - Sparkling Oasis Water'),
(7652079, 58268, 0, 7.59, 0, 0, 1, 1, 'Gurubashi Bloodrager - Roasted Beef'), (7652079, 68197, 0, 4.95, 0, 0, 1, 2, 'Gurubashi Bloodrager - Scavenged Animal Parts'),
(7652079, 68198, 0, 13.39, 0, 0, 1, 2, 'Gurubashi Bloodrager - Ruined Embersilk Scraps'), (7652079, 859001, 859001, 1, 0, 0, 1, 1, 'Gurubashi Bloodrager - trash list'),
(7652081, 53010, 0, 40.86, 0, 0, 2, 6, 'Gurubashi Cauldron-Mixer - Embersilk Cloth'), (7652081, 859001, 859001, 1, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - trash list'),
(7652082, 53010, 0, 44.23, 0, 0, 2, 6, 'Gurubashi Cauldron-Mixer - Embersilk Cloth'), (7652082, 859001, 859001, 1, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - trash list'),
(7652085, 62270, 0, 17.25, 0, 0, 1, 1, 'Razzashi Adder - Grooved Fang'), (7652085, 62271, 0, 71.69, 0, 0, 1, 1, 'Razzashi Adder - Battered Scale'),
(7652085, 62778, 0, 44.59, 0, 0, 1, 1, 'Razzashi Adder - Toughened Flesh'), (7652086, 53010, 0, 43.79, 0, 0, 2, 6, 'Hakkari Witch Doctor - Embersilk Cloth'),
(7652086, 58256, 0, 3.78, 0, 0, 1, 1, 'Hakkari Witch Doctor - Sparkling Oasis Water'), (7652086, 58268, 0, 7.95, 0, 0, 1, 1, 'Hakkari Witch Doctor - Roasted Beef'),
(7652086, 68197, 0, 4.82, 0, 0, 1, 2, 'Hakkari Witch Doctor - Scavenged Animal Parts'), (7652086, 68198, 0, 13.63, 0, 0, 1, 2, 'Hakkari Witch Doctor - Ruined Embersilk Scraps'),
(7652086, 859001, 859001, 1, 0, 0, 1, 1, 'Hakkari Witch Doctor - trash list'), (7652088, 53010, 0, 45.47, 0, 0, 2, 6, 'Gurubashi Cauldron-Mixer - Embersilk Cloth'),
(7652088, 58268, 0, 7.4, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - Roasted Beef'), (7652088, 68198, 0, 15.26, 0, 0, 1, 2, 'Gurubashi Cauldron-Mixer - Ruined Embersilk Scraps'),
(7652088, 859001, 859001, 1, 0, 0, 1, 1, 'Gurubashi Cauldron-Mixer - trash list'), (7652089, 53010, 0, 49.95, 0, 0, 1, 4, 'Gurubashi Worker - Embersilk Cloth'),
(7652089, 58256, 0, 5.21, 0, 0, 1, 1, 'Gurubashi Worker - Sparkling Oasis Water'), (7652089, 58268, 0, 9.94, 0, 0, 1, 1, 'Gurubashi Worker - Roasted Beef'),
(7652089, 68197, 0, 6.39, 0, 0, 1, 2, 'Gurubashi Worker - Scavenged Animal Parts'), (7652089, 68198, 0, 17.92, 0, 0, 1, 2, 'Gurubashi Worker - Ruined Embersilk Scraps'),
(7652148, 52078, 0, 100, 0, 0, 1, 1, 'Jin''do the Godbreaker - Chaos Orb'), (7652148, 69620, 0, 0, 0, 1, 1, 1, 'Jin''do the Godbreaker - Twinblade of the Hakkari'),
(7652148, 69621, 0, 0, 0, 2, 1, 1, 'Jin''do the Godbreaker - Twinblade of the Hakkari'), (7652148, 69622, 0, 0, 0, 1, 1, 1, 'Jin''do the Godbreaker - The Hexxer''s Mask'),
(7652148, 69623, 0, 0, 0, 2, 1, 1, 'Jin''do the Godbreaker - Vestments of the Soulflayer'), (7652148, 69624, 0, 0, 0, 1, 1, 1, 'Jin''do the Godbreaker - Legacy of Arlokk'),
(7652148, 69625, 0, 0, 0, 2, 1, 1, 'Jin''do the Godbreaker - Mandokir''s Tribute'), (7652148, 69626, 0, 0, 0, 1, 1, 1, 'Jin''do the Godbreaker - Jin''do''s Verdict'),
(7652148, 69627, 0, 0, 0, 2, 1, 1, 'Jin''do the Godbreaker - Zulian Ward'), (7652148, 69629, 0, 0, 0, 1, 1, 1, 'Jin''do the Godbreaker - Shield of the Blood God'),
(7652148, 69774, 0, 100, 1, 0, 1, 1, 'Jin''do the Godbreaker - Zul''Gurub Stone'), (7652151, 69605, 0, 0, 0, 1, 1, 1, 'Bloodlord Mandokir - Amulet of the Watcher'),
(7652151, 69606, 0, 0, 0, 1, 1, 1, 'Bloodlord Mandokir - Hakkari Loa Drape'), (7652151, 69607, 0, 0, 0, 1, 1, 1, 'Bloodlord Mandokir - Touch of Discord'),
(7652151, 69608, 0, 0, 0, 1, 1, 1, 'Bloodlord Mandokir - Deathcharged Wristguards'), (7652151, 69609, 0, 0, 0, 1, 1, 1, 'Bloodlord Mandokir - Bloodlord''s Protector'),
(7652155, 69600, 0, 0, 0, 1, 1, 1, 'High Priest Venoxis - Belt of Slithering Serpents'), (7652155, 69601, 0, 0, 0, 1, 1, 1, 'High Priest Venoxis - Serpentine Leggings'),
(7652155, 69602, 0, 0, 0, 1, 1, 1, 'High Priest Venoxis - Signet of Venoxis'), (7652155, 69603, 0, 0, 0, 1, 1, 1, 'High Priest Venoxis - Breastplate of Serenity'),
(7652155, 69604, 0, 0, 0, 1, 1, 1, 'High Priest Venoxis - Coils of Hate'), (7652167, 53010, 0, 38.56, 0, 0, 2, 6, 'Gurubashi Spirit Warrior - Embersilk Cloth'),
(7652167, 58256, 0, 3.52, 0, 0, 1, 1, 'Gurubashi Spirit Warrior - Sparkling Oasis Water'), (7652167, 58268, 0, 7.24, 0, 0, 1, 1, 'Gurubashi Spirit Warrior - Roasted Beef'),
(7652167, 68197, 0, 4.65, 0, 0, 1, 2, 'Gurubashi Spirit Warrior - Scavenged Animal Parts'), (7652167, 68198, 0, 13.11, 0, 0, 1, 2, 'Gurubashi Spirit Warrior - Ruined Embersilk Scraps'),
(7652167, 68729, 0, 2.45, 0, 0, 1, 1, 'Gurubashi Spirit Warrior - Elementium Lockbox'), (7652167, 859001, 859001, 1, 0, 0, 1, 1, 'Gurubashi Spirit Warrior - trash list'),
(7652258, 69630, 0, 0, 0, 1, 1, 1, 'Gri''lek - Handguards of the Tormented'), (7652258, 69631, 0, 0, 0, 1, 1, 1, 'Gri''lek - Zulian Voodoo Stick'),
(7652258, 69632, 0, 0, 0, 1, 1, 1, 'Gri''lek - Lost Bag of Whammies'), (7652258, 69633, 0, 0, 0, 1, 1, 1, 'Gri''lek - Plunderer''s Gauntlets'),
(7652258, 69634, 0, 0, 0, 1, 1, 1, 'Gri''lek - Fasc''s Preserved Boots'), (7652258, 69635, 0, 0, 0, 1, 1, 1, 'Gri''lek - Amulet of Protection'),
(7652258, 69647, 0, 100, 1, 0, 1, 1, 'Gri''lek - Mysterious Gurubashi Bijou'), (7652269, 69630, 0, 0, 0, 1, 1, 1, 'Renataki - Handguards of the Tormented'),
(7652269, 69631, 0, 0, 0, 1, 1, 1, 'Renataki - Zulian Voodoo Stick'), (7652269, 69632, 0, 0, 0, 1, 1, 1, 'Renataki - Lost Bag of Whammies'),
(7652269, 69633, 0, 0, 0, 1, 1, 1, 'Renataki - Plunderer''s Gauntlets'), (7652269, 69638, 0, 0, 0, 1, 1, 1, 'Renataki - Arlokk''s Claws'),
(7652269, 69639, 0, 0, 0, 1, 1, 1, 'Renataki - Renataki''s Soul Slicer'), (7652269, 69647, 0, 100, 1, 0, 1, 1, 'Renataki - Mysterious Gurubashi Bijou'),
(7652271, 69630, 0, 0, 0, 1, 1, 1, 'Hazza''rah - Handguards of the Tormented'), (7652271, 69631, 0, 0, 0, 1, 1, 1, 'Hazza''rah - Zulian Voodoo Stick'),
(7652271, 69632, 0, 0, 0, 1, 1, 1, 'Hazza''rah - Lost Bag of Whammies'), (7652271, 69633, 0, 0, 0, 1, 1, 1, 'Hazza''rah - Plunderer''s Gauntlets'),
(7652271, 69636, 0, 0, 0, 1, 1, 1, 'Hazza''rah - Thekal''s Claws'), (7652271, 69637, 0, 0, 0, 1, 1, 1, 'Hazza''rah - Gurubashi Destroyer'),
(7652271, 69647, 0, 100, 1, 0, 1, 1, 'Hazza''rah - Mysterious Gurubashi Bijou'), (7652286, 69630, 0, 0, 0, 1, 1, 1, 'Wushoolay - Handguards of the Tormented'),
(7652286, 69631, 0, 0, 0, 1, 1, 1, 'Wushoolay - Zulian Voodoo Stick'), (7652286, 69632, 0, 0, 0, 1, 1, 1, 'Wushoolay - Lost Bag of Whammies'),
(7652286, 69633, 0, 0, 0, 1, 1, 1, 'Wushoolay - Plunderer''s Gauntlets'), (7652286, 69640, 0, 0, 0, 1, 1, 1, 'Wushoolay - Kilt of Forgotten Rites'),
(7652286, 69641, 0, 0, 0, 1, 1, 1, 'Wushoolay - Troll Skull Chestplate'), (7652286, 69647, 0, 100, 1, 0, 1, 1, 'Wushoolay - Mysterious Gurubashi Bijou'),
(7652311, 53010, 0, 43.38, 0, 0, 2, 6, 'Venomguard Destroyer - Embersilk Cloth'), (7652311, 58256, 0, 3.67, 0, 0, 1, 1, 'Venomguard Destroyer - Sparkling Oasis Water'),
(7652311, 58268, 0, 7.56, 0, 0, 1, 1, 'Venomguard Destroyer - Roasted Beef'), (7652311, 68197, 0, 4.46, 0, 0, 1, 2, 'Venomguard Destroyer - Scavenged Animal Parts'),
(7652311, 68198, 0, 12.64, 0, 0, 1, 2, 'Venomguard Destroyer - Ruined Embersilk Scraps'), (7652311, 859001, 859001, 1, 0, 0, 1, 1, 'Venomguard Destroyer - trash list'),
(7652322, 53010, 0, 46.19, 0, 0, 2, 6, 'Witch Doctor Qu''in - Embersilk Cloth'), (7652322, 58256, 0, 3.82, 0, 0, 1, 1, 'Witch Doctor Qu''in - Sparkling Oasis Water'),
(7652322, 58268, 0, 7.42, 0, 0, 1, 1, 'Witch Doctor Qu''in - Roasted Beef'), (7652322, 68198, 0, 13.95, 0, 0, 1, 2, 'Witch Doctor Qu''in - Ruined Embersilk Scraps'),
(7652322, 859001, 859001, 1, 0, 0, 1, 1, 'Witch Doctor Qu''in - trash list'), (7652323, 53010, 0, 54.08, 0, 0, 1, 4, 'Chosen of Hethiss - Embersilk Cloth'),
(7652323, 58256, 0, 4.46, 0, 0, 1, 1, 'Chosen of Hethiss - Sparkling Oasis Water'), (7652323, 58268, 0, 9.03, 0, 0, 1, 1, 'Chosen of Hethiss - Roasted Beef'),
(7652323, 68197, 0, 5.54, 0, 0, 1, 2, 'Chosen of Hethiss - Scavenged Animal Parts'), (7652323, 68198, 0, 16.23, 0, 0, 1, 2, 'Chosen of Hethiss - Ruined Embersilk Scraps'),
(7652325, 53010, 0, 45.72, 0, 0, 2, 6, 'Gurubashi Blood Drinker - Embersilk Cloth'), (7652325, 58256, 0, 3.74, 0, 0, 1, 1, 'Gurubashi Blood Drinker - Sparkling Oasis Water'),
(7652325, 58268, 0, 7.75, 0, 0, 1, 1, 'Gurubashi Blood Drinker - Roasted Beef'), (7652325, 68197, 0, 4.9, 0, 0, 1, 2, 'Gurubashi Blood Drinker - Scavenged Animal Parts'),
(7652325, 68198, 0, 13.75, 0, 0, 1, 2, 'Gurubashi Blood Drinker - Ruined Embersilk Scraps'), (7652325, 859001, 859001, 1, 0, 0, 1, 1, 'Gurubashi Blood Drinker - trash list'),
(7652327, 53010, 0, 45.87, 0, 0, 2, 6, 'Gurubashi Shadow Hunter - Embersilk Cloth'), (7652327, 58256, 0, 3.89, 0, 0, 1, 1, 'Gurubashi Shadow Hunter - Sparkling Oasis Water'),
(7652327, 58268, 0, 7.61, 0, 0, 1, 1, 'Gurubashi Shadow Hunter - Roasted Beef'), (7652327, 68197, 0, 4.95, 0, 0, 1, 2, 'Gurubashi Shadow Hunter - Scavenged Animal Parts'),
(7652327, 68198, 0, 13.88, 0, 0, 1, 2, 'Gurubashi Shadow Hunter - Ruined Embersilk Scraps'), (7652327, 859001, 859001, 1, 0, 0, 1, 1, 'Gurubashi Shadow Hunter - trash list'),
(7652339, 53010, 0, 45.68, 0, 0, 2, 6, 'Lesser Priest of Bethekk - Embersilk Cloth'), (7652339, 58256, 0, 3.78, 0, 0, 1, 1, 'Lesser Priest of Bethekk - Sparkling Oasis Water'),
(7652339, 58268, 0, 7.87, 0, 0, 1, 1, 'Lesser Priest of Bethekk - Roasted Beef'), (7652339, 68198, 0, 13.34, 0, 0, 1, 2, 'Lesser Priest of Bethekk - Ruined Embersilk Scraps'),
(7652339, 859001, 859001, 1, 0, 0, 1, 1, 'Lesser Priest of Bethekk - trash list'), (7652340, 53010, 0, 43.92, 0, 0, 2, 6, 'Tiki Lord Mu''Loa - Embersilk Cloth'),
(7652340, 68197, 0, 4.94, 0, 0, 1, 2, 'Tiki Lord Mu''Loa - Scavenged Animal Parts'), (7652340, 68198, 0, 14.38, 0, 0, 1, 2, 'Tiki Lord Mu''Loa - Ruined Embersilk Scraps'),
(7652340, 859001, 859001, 1, 0, 0, 1, 1, 'Tiki Lord Mu''Loa - trash list'), (7652345, 60576, 0, 72.26, 0, 0, 1, 1, 'Pride of Bethekk - Rending Fang'),
(7652345, 60577, 0, 17.07, 0, 0, 1, 1, 'Pride of Bethekk - Fire-Scorched Claw'), (7652345, 62778, 0, 45.23, 0, 0, 1, 1, 'Pride of Bethekk - Toughened Flesh'),
(7652345, 859001, 859001, 1, 0, 0, 1, 1, 'Pride of Bethekk - trash list'), (7652348, 53010, 0, 41.78, 0, 0, 2, 6, 'Berserking Boulder Roller - Embersilk Cloth'),
(7652348, 58256, 0, 3.61, 0, 0, 1, 1, 'Berserking Boulder Roller - Sparkling Oasis Water'), (7652348, 58268, 0, 7.1, 0, 0, 1, 1, 'Berserking Boulder Roller - Roasted Beef'),
(7652348, 68197, 0, 4.85, 0, 0, 1, 2, 'Berserking Boulder Roller - Scavenged Animal Parts'), (7652348, 68198, 0, 13.2, 0, 0, 1, 2, 'Berserking Boulder Roller - Ruined Embersilk Scraps'),
(7652348, 859001, 859001, 1, 0, 0, 1, 1, 'Berserking Boulder Roller - trash list'), (7652362, 53010, 0, 40.38, 0, 0, 2, 6, 'Tiki Lord Zim''wae - Embersilk Cloth'),
(7652362, 68198, 0, 13.73, 0, 0, 1, 2, 'Tiki Lord Zim''wae - Ruined Embersilk Scraps'), (7652362, 68729, 0, 2.96, 0, 0, 1, 1, 'Tiki Lord Zim''wae - Elementium Lockbox'),
(7652362, 859001, 859001, 1, 0, 0, 1, 1, 'Tiki Lord Zim''wae - trash list'), (7652364, 53010, 0, 59.61, 0, 0, 1, 4, 'Ritual Tiki Mask - Embersilk Cloth'),
(7652364, 68197, 0, 6.59, 0, 0, 1, 2, 'Ritual Tiki Mask - Scavenged Animal Parts'), (7652364, 68198, 0, 19.37, 0, 0, 1, 2, 'Ritual Tiki Mask - Ruined Embersilk Scraps'),
(7652373, 44771, 0, 15.54, 0, 0, 1, 1, 'Florawing Needler - Spiked Leg'), (7652373, 67509, 0, 82.82, 0, 0, 1, 1, 'Florawing Needler - Sundered Carapace'),
(7652375, 44771, 0, 15.33, 0, 0, 1, 1, 'Florawing Needler - Spiked Leg'), (7652375, 67509, 0, 81.5, 0, 0, 1, 1, 'Florawing Needler - Sundered Carapace'),
(7652376, 44771, 0, 14.75, 0, 0, 1, 1, 'Florawing Needler - Spiked Leg'), (7652376, 67509, 0, 83.82, 0, 0, 1, 1, 'Florawing Needler - Sundered Carapace'),
(7652377, 44771, 0, 13.74, 0, 0, 1, 1, 'Florawing Needler - Spiked Leg'), (7652377, 67509, 0, 82.91, 0, 0, 1, 1, 'Florawing Needler - Sundered Carapace'),
(7652379, 44771, 0, 15.28, 0, 0, 1, 1, 'Venomtip Needler - Spiked Leg'), (7652379, 67509, 0, 81.9, 0, 0, 1, 1, 'Venomtip Needler - Sundered Carapace'),
(7652380, 53010, 0, 42.43, 0, 0, 2, 6, 'Venomancer Mauri - Embersilk Cloth'), (7652380, 58256, 0, 3.78, 0, 0, 1, 1, 'Venomancer Mauri - Sparkling Oasis Water'),
(7652380, 58268, 0, 7.66, 0, 0, 1, 1, 'Venomancer Mauri - Roasted Beef'), (7652380, 68197, 0, 4.99, 0, 0, 1, 2, 'Venomancer Mauri - Scavenged Animal Parts'),
(7652380, 68198, 0, 14.14, 0, 0, 1, 2, 'Venomancer Mauri - Ruined Embersilk Scraps'), (7652380, 859001, 859001, 1, 0, 0, 1, 1, 'Venomancer Mauri - trash list'),
(7652381, 53010, 0, 46.21, 0, 0, 2, 6, 'Venomancer T''Kulu - Embersilk Cloth'), (7652381, 58256, 0, 3.96, 0, 0, 1, 1, 'Venomancer T''Kulu - Sparkling Oasis Water'),
(7652381, 58268, 0, 7.28, 0, 0, 1, 1, 'Venomancer T''Kulu - Roasted Beef'), (7652381, 68197, 0, 4.73, 0, 0, 1, 2, 'Venomancer T''Kulu - Scavenged Animal Parts'),
(7652381, 68198, 0, 13.58, 0, 0, 1, 2, 'Venomancer T''Kulu - Ruined Embersilk Scraps'), (7652381, 859001, 859001, 1, 0, 0, 1, 1, 'Venomancer T''Kulu - trash list'),
(7652392, 53010, 0, 7.53, 0, 0, 2, 6, 'Gurubashi Master Chef - Embersilk Cloth'), (7652392, 859001, 859001, 1, 0, 0, 1, 1, 'Gurubashi Master Chef - trash list'),
(7652405, 53010, 0, 8.07, 0, 0, 2, 6, 'Mor''Lek the Dismantler - Embersilk Cloth'), (7652405, 859001, 859001, 1, 0, 0, 1, 1, 'Mor''Lek the Dismantler - trash list'),
(7652413, 62270, 0, 18.57, 0, 0, 1, 1, 'Zulian Gnasher - Grooved Fang'), (7652413, 62271, 0, 76.49, 0, 0, 1, 1, 'Zulian Gnasher - Battered Scale'),
(7652413, 62784, 0, 47.63, 0, 0, 1, 1, 'Zulian Gnasher - Crocolisk Tail'), (7652413, 859001, 859001, 1, 0, 0, 1, 1, 'Zulian Gnasher - trash list'),
(7652414, 52327, 0, 75.81, 0, 0, 5, 8, 'Tor-Tun - Volatile Earth'), (7652414, 60396, 0, 70.27, 0, 0, 1, 1, 'Tor-Tun - Clubbed Tail'),
(7652414, 60397, 0, 12.81, 0, 0, 1, 1, 'Tor-Tun - Punctured Shell Fragment'), (7652414, 62781, 0, 41.11, 0, 0, 1, 1, 'Tor-Tun - Giant Turtle Tongue'),
(7652414, 859001, 859001, 1, 0, 0, 1, 1, 'Tor-Tun - trash list'), (7652417, 53069, 0, 16.36, 0, 0, 1, 1, 'Shredtooth Frenzy - Murglesnout'),
(7652417, 53070, 0, 2.98, 0, 0, 1, 1, 'Shredtooth Frenzy - Fathom Eel'), (7652417, 53071, 0, 2.98, 0, 0, 1, 1, 'Shredtooth Frenzy - Algaefin Rockfish'),
(7652417, 53072, 0, 5.95, 0, 0, 1, 1, 'Shredtooth Frenzy - Deepsea Sagefish'), (7652417, 62268, 0, 79.01, 0, 0, 1, 1, 'Shredtooth Frenzy - Mangled Flipper'),
(7652417, 62269, 0, 14.05, 0, 0, 1, 1, 'Shredtooth Frenzy - Immense Jaws'), (7652417, 68729, 0, 1.82, 0, 0, 1, 1, 'Shredtooth Frenzy - Elementium Lockbox'),
(7652418, 62268, 0, 70.74, 0, 0, 1, 1, 'Lost Offspring of Gahz''ranka - Mangled Flipper'), (7652418, 62269, 0, 18.3, 0, 0, 1, 1, 'Lost Offspring of Gahz''ranka - Immense Jaws'),
(7652418, 859001, 859001, 1, 0, 0, 1, 1, 'Lost Offspring of Gahz''ranka - trash list'), (7652422, 53010, 0, 8.27, 0, 0, 2, 6, 'Kaulema the Mover - Embersilk Cloth'),
(7652422, 859001, 859001, 1, 0, 0, 1, 1, 'Kaulema the Mover - trash list'), (7652434, 53010, 0, 53.63, 0, 0, 1, 4, 'Gurubashi Villager - Embersilk Cloth'),
(7652434, 58256, 0, 4.49, 0, 0, 1, 1, 'Gurubashi Villager - Sparkling Oasis Water'), (7652434, 58268, 0, 9.19, 0, 0, 1, 1, 'Gurubashi Villager - Roasted Beef'),
(7652434, 68197, 0, 5.96, 0, 0, 1, 2, 'Gurubashi Villager - Scavenged Animal Parts'), (7652434, 68198, 0, 18.7, 0, 0, 1, 2, 'Gurubashi Villager - Ruined Embersilk Scraps'),
(7652435, 53010, 0, 52.31, 0, 0, 1, 4, 'Gurubashi Villager - Embersilk Cloth'), (7652435, 58256, 0, 4.67, 0, 0, 1, 1, 'Gurubashi Villager - Sparkling Oasis Water'),
(7652435, 58268, 0, 9.84, 0, 0, 1, 1, 'Gurubashi Villager - Roasted Beef'), (7652435, 68197, 0, 5.97, 0, 0, 1, 2, 'Gurubashi Villager - Scavenged Animal Parts'),
(7652435, 68198, 0, 18.19, 0, 0, 1, 2, 'Gurubashi Villager - Ruined Embersilk Scraps'), (7652436, 53010, 0, 52.41, 0, 0, 1, 4, 'Gurubashi Refugee - Embersilk Cloth'),
(7652436, 58256, 0, 5.4, 0, 0, 1, 1, 'Gurubashi Refugee - Sparkling Oasis Water'), (7652436, 58268, 0, 10.59, 0, 0, 1, 1, 'Gurubashi Refugee - Roasted Beef'),
(7652436, 68198, 0, 16.89, 0, 0, 1, 2, 'Gurubashi Refugee - Ruined Embersilk Scraps'), (7652437, 53010, 0, 51.9, 0, 0, 1, 4, 'Gurubashi Refugee - Embersilk Cloth'),
(7652437, 58256, 0, 5.77, 0, 0, 1, 1, 'Gurubashi Refugee - Sparkling Oasis Water'), (7652437, 58268, 0, 10.36, 0, 0, 1, 1, 'Gurubashi Refugee - Roasted Beef'),
(7652437, 68198, 0, 17.33, 0, 0, 1, 2, 'Gurubashi Refugee - Ruined Embersilk Scraps'), (7652438, 53010, 0, 8.54, 0, 0, 2, 6, 'Mortaxx - Embersilk Cloth'),
(7652438, 859001, 859001, 1, 0, 0, 1, 1, 'Mortaxx - trash list'), (7652440, 53010, 0, 8.51, 0, 0, 2, 6, 'Gub - Embersilk Cloth'),
(7652440, 859001, 859001, 1, 0, 0, 1, 1, 'Gub - trash list'), (7652442, 859001, 859001, 1, 0, 0, 1, 1, 'Florawing Hive Queen - trash list'),
(7652598, 53010, 0, 45, 0, 0, 2, 6, 'Gurubashi Soul-Eater - Embersilk Cloth'), (7652598, 859001, 859001, 1, 0, 0, 1, 1, 'Gurubashi Soul-Eater - trash list'),
(7652606, 53010, 0, 45.82, 0, 0, 2, 6, 'Gurubashi Warmonger - Embersilk Cloth'), (7652606, 58256, 0, 3.68, 0, 0, 1, 1, 'Gurubashi Warmonger - Sparkling Oasis Water'),
(7652606, 58268, 0, 7.74, 0, 0, 1, 1, 'Gurubashi Warmonger - Roasted Beef'), (7652606, 68197, 0, 4.59, 0, 0, 1, 2, 'Gurubashi Warmonger - Scavenged Animal Parts'),
(7652606, 68198, 0, 13.61, 0, 0, 1, 2, 'Gurubashi Warmonger - Ruined Embersilk Scraps'), (7652606, 859001, 859001, 1, 0, 0, 1, 1, 'Gurubashi Warmonger - trash list'),
(7652956, 53010, 0, 42.56, 0, 0, 2, 6, 'Zandalari Juggernaut - Embersilk Cloth'), (7652956, 58256, 0, 3.89, 0, 0, 1, 1, 'Zandalari Juggernaut - Sparkling Oasis Water'),
(7652956, 58268, 0, 7.44, 0, 0, 1, 1, 'Zandalari Juggernaut - Roasted Beef'), (7652956, 68197, 0, 4.55, 0, 0, 1, 2, 'Zandalari Juggernaut - Scavenged Animal Parts'),
(7652956, 68198, 0, 13.36, 0, 0, 1, 2, 'Zandalari Juggernaut - Ruined Embersilk Scraps'), (7652956, 859001, 859001, 1, 0, 0, 1, 1, 'Zandalari Juggernaut - trash list'),
(7652958, 53010, 0, 42.93, 0, 0, 2, 6, 'Zandalari Hierophant - Embersilk Cloth'), (7652958, 58256, 0, 3.9, 0, 0, 1, 1, 'Zandalari Hierophant - Sparkling Oasis Water'),
(7652958, 58268, 0, 7.73, 0, 0, 1, 1, 'Zandalari Hierophant - Roasted Beef'), (7652958, 68198, 0, 13.7, 0, 0, 1, 2, 'Zandalari Hierophant - Ruined Embersilk Scraps'),
(7652958, 859001, 859001, 1, 0, 0, 1, 1, 'Zandalari Hierophant - trash list'), (7652962, 53010, 0, 42.39, 0, 0, 2, 6, 'Zandalari Archon - Embersilk Cloth'),
(7652962, 58256, 0, 3.73, 0, 0, 1, 1, 'Zandalari Archon - Sparkling Oasis Water'), (7652962, 58268, 0, 7.59, 0, 0, 1, 1, 'Zandalari Archon - Roasted Beef'),
(7652962, 68197, 0, 4.89, 0, 0, 1, 2, 'Zandalari Archon - Scavenged Animal Parts'), (7652962, 68198, 0, 13.7, 0, 0, 1, 2, 'Zandalari Archon - Ruined Embersilk Scraps'),
(7652962, 859001, 859001, 1, 0, 0, 1, 1, 'Zandalari Archon - trash list');

-- the clients ask for the items again
UPDATE `version` SET `cache_id` = `cache_id` + 1;
