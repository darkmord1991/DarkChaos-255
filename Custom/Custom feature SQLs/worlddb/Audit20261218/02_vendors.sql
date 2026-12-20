-- DarkChaos audit 2026-12-18: vendors on the downported maps that have the vendor flag but sell nothing.
-- Item lists come from the reference DBs (per vendor the source with the most usable rows; cata_world first).
-- Kept only: plain items (no currency type), ExtendedCost 0 (our ItemExtendedCost ids differ from Cata's),
-- item present in item_template AND in the server Item.dbc. Slot order, maxcount and incrtime as in the source.
-- All 47 vendors had 0 npc_vendor rows when this was generated (2026-12-18), so the DELETEs only touch rows this
-- file adds. Re-runnable. Revert: 02_vendors.revert.sql.
-- Left out:
--   45407 Ibdil the Mender: no source list with items we have
--   48959 Rusty Anvil: no source list with items we have
--   49554 Kanath: stable master: shared stock menu 9821 has no vendor option
--   49577 Baird Darkfeather: stable master: shared stock menu 9821 has no vendor option
--   49593 Tarm Deepgale: stable master: shared stock menu 9821 has no vendor option
--   49689 Bonnie Hennigan: stable master: shared stock menu 9821 has no vendor option
--   49755 Zay'hana: stable master: shared stock menu 9821 has no vendor option
--   49767 Rukh Zumtarg: stable master: shared stock menu 9821 has no vendor option
--   49803 Kennen: stable master: shared stock menu 9821 has no vendor option
--   50134 Senthii: no source list with items we have
--   50146 Agatian Fallanos: no source list with items we have
--   50172 Threm Blackscalp: no source list with items we have
--   50375 Kuldar Steeltooth: no source list with items we have
--   50381 Misty Merriweather: no source list with items we have
--   50382 Brundall Chiselgut: no source list with items we have
--   50386 Sal Ferraga: no source list with items we have
--   50433 Aristaleon Sunweaver: no source list with items we have

-- 1. Browse options stored as hidden Cata 0/0 options: switched to vendor (3) / npcflag 128.
-- menu 11920 option 0 "I would like to buy from you." (43405)
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128
    WHERE `MenuID` = 11920 AND `OptionID` = 0 AND `OptionType` = 0;
-- menu 12602 option 0 "Let me browse your goods." (49386)
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128
    WHERE `MenuID` = 12602 AND `OptionID` = 0 AND `OptionType` = 0;
-- menu 12607 option 0 "Let me browse your goods." (49387)
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128
    WHERE `MenuID` = 12607 AND `OptionID` = 0 AND `OptionType` = 0;

-- 2. Item lists.
-- 38847 Grohk <General Goods> map 752: 9 of 9 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 38847;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(38847, 0, 159, 0, 0, 0, 0),
(38847, 0, 1205, 0, 0, 0, 0),
(38847, 0, 1645, 0, 0, 0, 0),
(38847, 0, 1708, 0, 0, 0, 0),
(38847, 0, 4470, 0, 0, 0, 0),
(38847, 0, 4497, 0, 0, 0, 0),
(38847, 0, 4499, 0, 0, 0, 0),
(38847, 0, 4542, 0, 0, 0, 0),
(38847, 0, 4601, 0, 0, 0, 0);
-- 43405 Mariahn the Soulcleanser <Reagents Vendor> map 646: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 43405;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(43405, 0, 17020, 0, 0, 0, 0),
(43405, 0, 17030, 0, 0, 0, 0),
(43405, 0, 17031, 0, 0, 0, 0),
(43405, 0, 17032, 0, 0, 0, 0),
(43405, 0, 17034, 0, 0, 0, 0),
(43405, 0, 63388, 0, 0, 0, 0);
-- 43972 Cordelia Everseek <Food & Drink> map 752: 12 of 12 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 43972;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(43972, 0, 159, 0, 0, 0, 0),
(43972, 0, 414, 0, 0, 0, 0),
(43972, 0, 422, 0, 0, 0, 0),
(43972, 0, 1179, 0, 0, 0, 0),
(43972, 0, 1205, 0, 0, 0, 0),
(43972, 0, 1645, 0, 0, 0, 0),
(43972, 0, 1707, 0, 0, 0, 0),
(43972, 0, 1708, 0, 0, 0, 0),
(43972, 0, 2070, 0, 0, 0, 0),
(43972, 0, 3927, 0, 0, 0, 0),
(43972, 0, 8766, 0, 0, 0, 0),
(43972, 0, 8932, 0, 0, 0, 0);
-- 43980 Chase Everseek <Trade Goods> map 752: 26 of 26 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 43980;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(43980, 0, 2320, 0, 0, 0, 0),
(43980, 0, 2321, 0, 0, 0, 0),
(43980, 0, 2324, 0, 0, 0, 0),
(43980, 0, 2325, 0, 0, 0, 0),
(43980, 0, 2604, 0, 0, 0, 0),
(43980, 0, 2678, 0, 0, 0, 0),
(43980, 0, 2880, 0, 0, 0, 0),
(43980, 0, 2901, 0, 0, 0, 0),
(43980, 0, 3371, 0, 0, 0, 0),
(43980, 0, 3466, 0, 0, 0, 0),
(43980, 0, 3857, 0, 0, 0, 0),
(43980, 0, 4289, 0, 0, 0, 0),
(43980, 0, 4291, 0, 0, 0, 0),
(43980, 0, 4340, 0, 0, 0, 0),
(43980, 0, 4341, 0, 0, 0, 0),
(43980, 0, 4342, 0, 0, 0, 0),
(43980, 0, 4399, 0, 0, 0, 0),
(43980, 0, 4400, 0, 0, 0, 0),
(43980, 0, 5956, 0, 0, 0, 0),
(43980, 0, 6217, 0, 0, 0, 0),
(43980, 0, 6256, 0, 0, 0, 0),
(43980, 0, 6530, 0, 0, 0, 0),
(43980, 0, 6532, 0, 0, 0, 0),
(43980, 0, 7005, 0, 0, 0, 0),
(43980, 0, 8343, 0, 0, 0, 0),
(43980, 0, 14341, 0, 0, 0, 0);
-- 48064 Milly Brewtap <Barmaid> map 753: 15 of 15 TC_Cata_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 48064;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(48064, 1, 61982, 0, 0, 0, 0),
(48064, 2, 61983, 0, 0, 0, 0),
(48064, 3, 61984, 0, 0, 0, 0),
(48064, 4, 61985, 0, 0, 0, 0),
(48064, 5, 61986, 0, 0, 0, 0),
(48064, 6, 2723, 0, 0, 0, 0),
(48064, 7, 2593, 0, 0, 0, 0),
(48064, 8, 2596, 0, 0, 0, 0),
(48064, 9, 2594, 0, 0, 0, 0),
(48064, 10, 2595, 0, 0, 0, 0),
(48064, 15, 44570, 0, 0, 0, 0),
(48064, 16, 44571, 0, 0, 0, 0),
(48064, 17, 44575, 0, 0, 0, 0),
(48064, 18, 44573, 0, 0, 0, 0),
(48064, 19, 44574, 0, 0, 0, 0);
-- 48122 Ramah Goldenray <General Goods> map 753: 9 of 9 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 48122;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(48122, 0, 159, 0, 0, 0, 0),
(48122, 0, 1205, 0, 0, 0, 0),
(48122, 0, 1645, 0, 0, 0, 0),
(48122, 0, 1708, 0, 0, 0, 0),
(48122, 0, 4470, 0, 0, 0, 0),
(48122, 0, 4497, 0, 0, 0, 0),
(48122, 0, 4499, 0, 0, 0, 0),
(48122, 0, 4542, 0, 0, 0, 0),
(48122, 0, 4601, 0, 0, 0, 0);
-- 48123 Senara Swiftsilver <Trade Goods> map 753: 27 of 27 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 48123;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(48123, 0, 2320, 0, 0, 0, 0),
(48123, 0, 2321, 0, 0, 0, 0),
(48123, 0, 2324, 0, 0, 0, 0),
(48123, 0, 2520, 0, 0, 0, 0),
(48123, 0, 2521, 0, 0, 0, 0),
(48123, 0, 2526, 0, 0, 0, 0),
(48123, 0, 2528, 0, 0, 0, 0),
(48123, 0, 2529, 0, 0, 0, 0),
(48123, 0, 2534, 0, 0, 0, 0),
(48123, 0, 2678, 0, 0, 0, 0),
(48123, 0, 2880, 0, 0, 0, 0),
(48123, 0, 2901, 0, 0, 0, 0),
(48123, 0, 3371, 0, 0, 0, 0),
(48123, 0, 3466, 0, 0, 0, 0),
(48123, 0, 3857, 0, 0, 0, 0),
(48123, 0, 4289, 0, 0, 0, 0),
(48123, 0, 4291, 0, 0, 0, 0),
(48123, 0, 4399, 0, 0, 0, 0),
(48123, 0, 4400, 0, 0, 0, 0),
(48123, 0, 5956, 0, 0, 0, 0),
(48123, 0, 6217, 0, 0, 0, 0),
(48123, 0, 6530, 0, 0, 0, 0),
(48123, 0, 6532, 0, 0, 0, 0),
(48123, 0, 20815, 0, 0, 0, 0),
(48123, 0, 29010, 0, 0, 0, 0),
(48123, 0, 39354, 0, 0, 0, 0),
(48123, 0, 39505, 0, 0, 0, 0);
-- 48125 Advisor Sarophas <Food & Drink> map 753: 17 of 17 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 48125;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(48125, 0, 159, 0, 0, 0, 0),
(48125, 0, 414, 0, 0, 0, 0),
(48125, 0, 422, 0, 0, 0, 0),
(48125, 0, 1179, 0, 0, 0, 0),
(48125, 0, 1205, 0, 0, 0, 0),
(48125, 0, 1645, 0, 0, 0, 0),
(48125, 0, 1707, 0, 0, 0, 0),
(48125, 0, 1708, 0, 0, 0, 0),
(48125, 0, 2070, 0, 0, 0, 0),
(48125, 0, 3927, 0, 0, 0, 0),
(48125, 0, 8766, 0, 0, 0, 0),
(48125, 0, 8932, 0, 0, 0, 0),
(48125, 0, 44570, 0, 0, 0, 0),
(48125, 0, 44571, 0, 0, 0, 0),
(48125, 0, 44573, 0, 0, 0, 0),
(48125, 0, 44574, 0, 0, 0, 0),
(48125, 0, 44575, 0, 0, 0, 0);
-- 48856 Husani <Butcher> map 752: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 48856;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(48856, 0, 33454, 0, 0, 0, 0),
(48856, 0, 35953, 0, 0, 0, 0),
(48856, 0, 58268, 0, 0, 0, 0),
(48856, 0, 58269, 0, 0, 0, 0),
(48856, 0, 58280, 0, 0, 0, 0),
(48856, 5, 33545, 0, 0, 0, 0);
-- 48860 Hanbal <Inscription & Tailoring Supplies> map 752: 24 of 24 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 48860;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(48860, 0, 2320, 0, 0, 0, 0),
(48860, 0, 2321, 0, 0, 0, 0),
(48860, 0, 2324, 0, 0, 0, 0),
(48860, 0, 2325, 0, 0, 0, 0),
(48860, 0, 2604, 0, 0, 0, 0),
(48860, 0, 2605, 0, 0, 0, 0),
(48860, 0, 4291, 0, 0, 0, 0),
(48860, 0, 4340, 0, 0, 0, 0),
(48860, 0, 4341, 0, 0, 0, 0),
(48860, 0, 4342, 0, 0, 0, 0),
(48860, 0, 6260, 0, 0, 0, 0),
(48860, 0, 6261, 0, 0, 0, 0),
(48860, 0, 8343, 0, 0, 0, 0),
(48860, 0, 10290, 0, 0, 0, 0),
(48860, 0, 10648, 0, 0, 0, 0),
(48860, 0, 14341, 0, 0, 0, 0),
(48860, 0, 38426, 0, 0, 0, 0),
(48860, 0, 39354, 0, 0, 0, 0),
(48860, 0, 39489, 0, 0, 0, 0),
(48860, 0, 39501, 0, 0, 0, 0),
(48860, 0, 39502, 0, 0, 0, 0),
(48860, 0, 39505, 0, 0, 0, 0),
(48860, 0, 63388, 0, 0, 0, 0),
(48860, 0, 64670, 0, 0, 0, 0);
-- 48861 Umi <Produce> map 752: 5 of 5 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 48861;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(48861, 0, 35948, 0, 0, 0, 0),
(48861, 0, 35949, 0, 0, 0, 0),
(48861, 0, 58264, 0, 0, 0, 0),
(48861, 0, 58265, 0, 0, 0, 0),
(48861, 0, 58278, 0, 0, 0, 0);
-- 48884 Jahi <General Goods> map 752: 5 of 5 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 48884;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(48884, 0, 159, 0, 0, 0, 0),
(48884, 0, 4470, 0, 0, 0, 0),
(48884, 0, 58274, 0, 0, 0, 0),
(48884, 0, 58275, 0, 0, 0, 0),
(48884, 0, 60335, 0, 0, 0, 0);
-- 49386 Craw MacGraw <Wildhammer Clan Quartermaster> map 753: 13 of 15 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49386;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49386, 0, 62423, 0, 0, 0, 0),
(49386, 0, 62424, 0, 0, 0, 0),
(49386, 0, 62425, 0, 0, 0, 0),
(49386, 0, 62426, 0, 0, 0, 0),
(49386, 0, 62427, 0, 0, 0, 0),
(49386, 0, 62428, 0, 0, 0, 0),
(49386, 0, 62429, 0, 0, 0, 0),
(49386, 0, 62430, 0, 0, 0, 0),
(49386, 0, 62431, 0, 0, 0, 0),
(49386, 0, 62432, 0, 0, 0, 0),
(49386, 0, 62433, 0, 0, 0, 0),
(49386, 0, 62434, 0, 0, 0, 0),
(49386, 0, 65908, 0, 0, 0, 0);
-- 49387 Grot Deathblow <Dragonmaw Clan Quartermaster> map 753: 13 of 15 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49387;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49387, 0, 62404, 0, 0, 0, 0),
(49387, 0, 62405, 0, 0, 0, 0),
(49387, 0, 62406, 0, 0, 0, 0),
(49387, 0, 62407, 0, 0, 0, 0),
(49387, 0, 62408, 0, 0, 0, 0),
(49387, 0, 62409, 0, 0, 0, 0),
(49387, 0, 62410, 0, 0, 0, 0),
(49387, 0, 62415, 0, 0, 0, 0),
(49387, 0, 62416, 0, 0, 0, 0),
(49387, 0, 62417, 0, 0, 0, 0),
(49387, 0, 62418, 0, 0, 0, 0),
(49387, 0, 62420, 0, 0, 0, 0),
(49387, 0, 65909, 0, 0, 0, 0);
-- 49575 Carrick Irongrin <Blacksmith> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49575;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49575, 0, 2880, 0, 0, 0, 0),
(49575, 0, 2901, 0, 0, 0, 0),
(49575, 0, 3466, 0, 0, 0, 0),
(49575, 0, 3857, 0, 0, 0, 0),
(49575, 0, 5956, 0, 0, 0, 0),
(49575, 0, 18567, 0, 0, 0, 0);
-- 49578 Glenda Breezeboot <Reagents> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49578;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49578, 0, 17020, 0, 0, 0, 0),
(49578, 0, 17030, 0, 0, 0, 0),
(49578, 0, 17031, 0, 0, 0, 0),
(49578, 0, 17032, 0, 0, 0, 0),
(49578, 0, 17034, 0, 0, 0, 0),
(49578, 0, 63388, 0, 0, 0, 0);
-- 49579 Logan Breezeboot <Trade Goods> map 753: 8 of 8 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49579;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49579, 0, 3371, 5, 3600, 0, 0),
(49579, 0, 6532, 0, 0, 0, 0),
(49579, 0, 10648, 0, 0, 0, 0),
(49579, 0, 14341, 0, 0, 0, 0),
(49579, 0, 38426, 0, 0, 0, 0),
(49579, 0, 39354, 0, 0, 0, 0),
(49579, 0, 39501, 0, 0, 0, 0),
(49579, 0, 39502, 0, 0, 0, 0);
-- 49581 Cecily Stormbrow <Food & Drink> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49581;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49581, 0, 58256, 0, 0, 0, 0),
(49581, 0, 58257, 0, 0, 0, 0),
(49581, 0, 58260, 0, 0, 0, 0),
(49581, 0, 58261, 0, 0, 0, 0),
(49581, 0, 58274, 0, 0, 0, 0),
(49581, 0, 58275, 0, 0, 0, 0);
-- 49592 Caelyb Coppercrag <Blacksmith> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49592;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49592, 0, 2880, 0, 0, 0, 0),
(49592, 0, 2901, 0, 0, 0, 0),
(49592, 0, 3466, 0, 0, 0, 0),
(49592, 0, 3857, 0, 0, 0, 0),
(49592, 0, 5956, 0, 0, 0, 0),
(49592, 0, 18567, 0, 0, 0, 0);
-- 49594 Berkan Thunderfist <Reagents> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49594;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49594, 0, 17020, 0, 0, 0, 0),
(49594, 0, 17030, 0, 0, 0, 0),
(49594, 0, 17031, 0, 0, 0, 0),
(49594, 0, 17032, 0, 0, 0, 0),
(49594, 0, 17034, 0, 0, 0, 0),
(49594, 0, 63388, 0, 0, 0, 0);
-- 49595 Winifred Earlywind <Trade Goods> map 753: 8 of 8 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49595;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49595, 0, 3371, 5, 3600, 0, 0),
(49595, 0, 6532, 0, 0, 0, 0),
(49595, 0, 10648, 0, 0, 0, 0),
(49595, 0, 14341, 0, 0, 0, 0),
(49595, 0, 38426, 0, 0, 0, 0),
(49595, 0, 39354, 0, 0, 0, 0),
(49595, 0, 39501, 0, 0, 0, 0),
(49595, 0, 39502, 0, 0, 0, 0);
-- 49596 Sloan Simmersquall <Food & Drink> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49596;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49596, 0, 58256, 0, 0, 0, 0),
(49596, 0, 58257, 0, 0, 0, 0),
(49596, 0, 58260, 0, 0, 0, 0),
(49596, 0, 58261, 0, 0, 0, 0),
(49596, 0, 58274, 0, 0, 0, 0),
(49596, 0, 58275, 0, 0, 0, 0);
-- 49599 Ben Mora <Innkeeper> map 753: 9 of 9 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49599;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49599, 0, 58256, 0, 0, 0, 0),
(49599, 0, 58257, 0, 0, 0, 0),
(49599, 0, 58260, 0, 0, 0, 0),
(49599, 0, 58261, 0, 0, 0, 0),
(49599, 0, 58268, 0, 0, 0, 0),
(49599, 0, 58269, 0, 0, 0, 0),
(49599, 0, 58274, 0, 0, 0, 0),
(49599, 0, 58275, 0, 0, 0, 0),
(49599, 0, 58280, 0, 0, 0, 0);
-- 49605 Brian Terrel <Bowyer> map 753: 22 of 22 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49605;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49605, 0, 2528, 0, 0, 0, 0),
(49605, 0, 2529, 0, 0, 0, 0),
(49605, 0, 2530, 0, 0, 0, 0),
(49605, 0, 2531, 0, 0, 0, 0),
(49605, 0, 2532, 0, 0, 0, 0),
(49605, 0, 2533, 0, 0, 0, 0),
(49605, 0, 2534, 0, 0, 0, 0),
(49605, 0, 2535, 0, 0, 0, 0),
(49605, 0, 2880, 0, 0, 0, 0),
(49605, 0, 2901, 0, 0, 0, 0),
(49605, 0, 3025, 0, 0, 0, 0),
(49605, 0, 3026, 0, 0, 0, 0),
(49605, 0, 3027, 0, 0, 0, 0),
(49605, 0, 3466, 0, 0, 0, 0),
(49605, 0, 3857, 0, 0, 0, 0),
(49605, 0, 5956, 0, 0, 0, 0),
(49605, 0, 11308, 1, 3600, 0, 0),
(49605, 0, 18567, 0, 0, 0, 0),
(49605, 0, 25876, 0, 0, 0, 0),
(49605, 0, 29010, 0, 0, 0, 0),
(49605, 0, 44637, 0, 0, 0, 0),
(49605, 0, 44643, 0, 0, 0, 0);
-- 49686 Innkeeper Teresa <Innkeeper> map 753: 9 of 9 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49686;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49686, 0, 58256, 0, 0, 0, 0),
(49686, 0, 58257, 0, 0, 0, 0),
(49686, 0, 58258, 0, 0, 0, 0),
(49686, 0, 58259, 0, 0, 0, 0),
(49686, 0, 58260, 0, 0, 0, 0),
(49686, 0, 58261, 0, 0, 0, 0),
(49686, 0, 58274, 0, 0, 0, 0),
(49686, 0, 58275, 0, 0, 0, 0),
(49686, 0, 58276, 0, 0, 0, 0);
-- 49688 Innkeeper Francis <Innkeeper> map 753: 10 of 10 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49688;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49688, 0, 28265, 0, 0, 0, 0),
(49688, 0, 58256, 0, 0, 0, 0),
(49688, 0, 58257, 0, 0, 0, 0),
(49688, 0, 58264, 0, 0, 0, 0),
(49688, 0, 58265, 0, 0, 0, 0),
(49688, 0, 58268, 0, 0, 0, 0),
(49688, 0, 58269, 0, 0, 0, 0),
(49688, 0, 58274, 0, 0, 0, 0),
(49688, 0, 58278, 0, 0, 0, 0),
(49688, 0, 58280, 0, 0, 0, 0);
-- 49751 Malo'wa <Food & Drink> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49751;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49751, 0, 58256, 5, 3600, 0, 0),
(49751, 0, 58257, 0, 0, 0, 0),
(49751, 0, 58260, 5, 3600, 0, 0),
(49751, 0, 58261, 0, 0, 0, 0),
(49751, 0, 58274, 5, 3600, 0, 0),
(49751, 0, 58275, 5, 3600, 0, 0);
-- 49754 Hama Brightleaf <Reagents> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49754;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49754, 0, 17020, 0, 0, 0, 0),
(49754, 0, 17030, 0, 0, 0, 0),
(49754, 0, 17031, 0, 0, 0, 0),
(49754, 0, 17032, 0, 0, 0, 0),
(49754, 0, 17034, 0, 0, 0, 0),
(49754, 0, 63388, 0, 0, 0, 0);
-- 49763 Garm Bonehew <Food & Drink> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49763;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49763, 0, 58256, 5, 3600, 0, 0),
(49763, 0, 58257, 0, 0, 0, 0),
(49763, 0, 58260, 5, 3600, 0, 0),
(49763, 0, 58261, 0, 0, 0, 0),
(49763, 0, 58274, 5, 3600, 0, 0),
(49763, 0, 58275, 5, 3600, 0, 0);
-- 49765 Raug <Trade Goods> map 753: 8 of 8 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49765;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49765, 0, 3371, 5, 3600, 0, 0),
(49765, 0, 6532, 0, 0, 0, 0),
(49765, 0, 10648, 0, 0, 0, 0),
(49765, 0, 14341, 0, 0, 0, 0),
(49765, 0, 38426, 0, 0, 0, 0),
(49765, 0, 39354, 0, 0, 0, 0),
(49765, 0, 39501, 0, 0, 0, 0),
(49765, 0, 39502, 0, 0, 0, 0);
-- 49766 Laka Scaleblade <Reagents> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49766;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49766, 0, 17020, 0, 0, 0, 0),
(49766, 0, 17030, 0, 0, 0, 0),
(49766, 0, 17031, 0, 0, 0, 0),
(49766, 0, 17032, 0, 0, 0, 0),
(49766, 0, 17034, 0, 0, 0, 0),
(49766, 0, 63388, 0, 0, 0, 0);
-- 49768 Naka Scaleblade <Blacksmith> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49768;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49768, 0, 2880, 0, 0, 0, 0),
(49768, 0, 2901, 0, 0, 0, 0),
(49768, 0, 3466, 0, 0, 0, 0),
(49768, 0, 3857, 0, 0, 0, 0),
(49768, 0, 5956, 0, 0, 0, 0),
(49768, 0, 18567, 0, 0, 0, 0);
-- 49775 Provisioner Graka <Repairs> map 753: 5 of 5 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49775;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49775, 0, 159, 0, 0, 0, 0),
(49775, 0, 4470, 0, 0, 0, 0),
(49775, 0, 58274, 5, 3600, 0, 0),
(49775, 0, 58275, 5, 3600, 0, 0),
(49775, 0, 60335, 0, 0, 0, 0);
-- 49785 Chef Sizzlebang <Food & Drink> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49785;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49785, 0, 58256, 0, 0, 0, 0),
(49785, 0, 58257, 0, 0, 0, 0),
(49785, 0, 58268, 0, 0, 0, 0),
(49785, 0, 58269, 0, 0, 0, 0),
(49785, 0, 58274, 0, 0, 0, 0),
(49785, 0, 58280, 0, 0, 0, 0);
-- 49788 Meks Megaflux <Engineering Supplies> map 753: 17 of 18 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49788;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49788, 0, 2880, 0, 0, 0, 0),
(49788, 0, 2901, 0, 0, 0, 0),
(49788, 0, 3466, 0, 0, 0, 0),
(49788, 0, 4357, 1, 3600, 0, 0),
(49788, 0, 4361, 1, 3600, 0, 0),
(49788, 0, 4363, 1, 3600, 0, 0),
(49788, 0, 4364, 1, 3600, 0, 0),
(49788, 0, 4371, 1, 3600, 0, 0),
(49788, 0, 4382, 1, 3600, 0, 0),
(49788, 0, 4389, 1, 3600, 0, 0),
(49788, 0, 4399, 0, 0, 0, 0),
(49788, 0, 4400, 0, 0, 0, 0),
(49788, 0, 4404, 1, 3600, 0, 0),
(49788, 0, 10647, 0, 0, 0, 0),
(49788, 0, 10648, 0, 0, 0, 0),
(49788, 0, 39684, 0, 0, 0, 0),
(49788, 0, 40533, 0, 0, 0, 0);
-- 49802 Hurley Hoppleham <Food & Drink> map 753: 6 of 6 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49802;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49802, 0, 58256, 5, 3600, 0, 0),
(49802, 0, 58257, 0, 0, 0, 0),
(49802, 0, 58260, 5, 3600, 0, 0),
(49802, 0, 58261, 0, 0, 0, 0),
(49802, 0, 58274, 5, 3600, 0, 0),
(49802, 0, 58275, 5, 3600, 0, 0);
-- 49805 Dierdre <Trade Goods> map 753: 8 of 8 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49805;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49805, 0, 3371, 5, 3600, 0, 0),
(49805, 0, 6532, 0, 0, 0, 0),
(49805, 0, 10648, 0, 0, 0, 0),
(49805, 0, 14341, 0, 0, 0, 0),
(49805, 0, 38426, 0, 0, 0, 0),
(49805, 0, 39354, 0, 0, 0, 0),
(49805, 0, 39501, 0, 0, 0, 0),
(49805, 0, 39502, 0, 0, 0, 0);
-- 49920 Colt Carbine <Gun Merchant> map 753: 3 of 3 TC_Cata_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 49920;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49920, 1, 3023, 0, 0, 0, 0),
(49920, 2, 3024, 0, 0, 0, 0),
(49920, 3, 3025, 0, 0, 0, 0);
-- 50456 Hortak Kenzo <Tailoring Supplies> map 753: 16 of 16 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 50456;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(50456, 0, 2320, 0, 0, 0, 0),
(50456, 0, 2321, 0, 0, 0, 0),
(50456, 0, 2324, 0, 0, 0, 0),
(50456, 0, 2325, 0, 0, 0, 0),
(50456, 0, 2604, 0, 0, 0, 0),
(50456, 0, 2605, 0, 0, 0, 0),
(50456, 0, 4291, 0, 0, 0, 0),
(50456, 0, 4340, 0, 0, 0, 0),
(50456, 0, 4341, 0, 0, 0, 0),
(50456, 0, 4342, 0, 0, 0, 0),
(50456, 0, 6260, 0, 0, 0, 0),
(50456, 0, 6261, 0, 0, 0, 0),
(50456, 0, 8343, 0, 0, 0, 0),
(50456, 0, 10290, 0, 0, 0, 0),
(50456, 0, 14341, 0, 0, 0, 0),
(50456, 0, 38426, 0, 0, 0, 0);
-- 4144040 Kramlod Farsight <Bowyer & Gunsmith> map 751: 11 of 11 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 4144040;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(4144040, 0, 2504, 0, 0, 0, 0),
(4144040, 0, 2505, 0, 0, 0, 0),
(4144040, 0, 2506, 0, 0, 0, 0),
(4144040, 0, 2507, 0, 0, 0, 0),
(4144040, 0, 2509, 0, 0, 0, 0),
(4144040, 0, 2511, 0, 0, 0, 0),
(4144040, 0, 3023, 0, 0, 0, 0),
(4144040, 0, 3024, 0, 0, 0, 0),
(4144040, 0, 3025, 0, 0, 0, 0),
(4144040, 0, 3026, 0, 0, 0, 0),
(4144040, 0, 3027, 0, 0, 0, 0);
-- 4147712 Harland Waldek <Weaponsmith> map 751: 4 of 4 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 4147712;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(4147712, 0, 4817, 2, 86400, 0, 0),
(4147712, 0, 4818, 2, 86400, 0, 0),
(4147712, 0, 15810, 0, 0, 0, 0),
(4147712, 0, 15811, 0, 0, 0, 0);
-- 4149401 Gordon Finley <Poisons & Reagents> map 751: 11 of 11 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 4149401;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(4149401, 0, 2892, 0, 0, 0, 0),
(4149401, 0, 3775, 0, 0, 0, 0),
(4149401, 0, 5237, 0, 0, 0, 0),
(4149401, 0, 6947, 0, 0, 0, 0),
(4149401, 0, 10918, 0, 0, 0, 0),
(4149401, 0, 17020, 0, 0, 0, 0),
(4149401, 0, 17030, 0, 0, 0, 0),
(4149401, 0, 17031, 0, 0, 0, 0),
(4149401, 0, 17032, 0, 0, 0, 0),
(4149401, 0, 17034, 0, 0, 0, 0),
(4149401, 0, 63388, 0, 0, 0, 0);
-- 4149403 Karren Dresner <Alchemy> map 751: 1 of 1 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 4149403;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(4149403, 0, 3371, 0, 0, 0, 0);
-- 4149404 Marcus Hagnod <Leatherworking Supplies> map 751: 17 of 17 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 4149404;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(4149404, 0, 2320, 0, 0, 0, 0),
(4149404, 0, 2321, 0, 0, 0, 0),
(4149404, 0, 2325, 0, 0, 0, 0),
(4149404, 0, 2604, 0, 0, 0, 0),
(4149404, 0, 2605, 0, 0, 0, 0),
(4149404, 0, 4289, 0, 0, 0, 0),
(4149404, 0, 4291, 0, 0, 0, 0),
(4149404, 0, 4340, 0, 0, 0, 0),
(4149404, 0, 4341, 0, 0, 0, 0),
(4149404, 0, 4342, 0, 0, 0, 0),
(4149404, 0, 6260, 0, 0, 0, 0),
(4149404, 0, 6261, 0, 0, 0, 0),
(4149404, 0, 7005, 0, 0, 0, 0),
(4149404, 0, 8343, 0, 0, 0, 0),
(4149404, 0, 10290, 0, 0, 0, 0),
(4149404, 0, 14341, 0, 0, 0, 0),
(4149404, 0, 38426, 0, 0, 0, 0);
-- 4149433 Evan Banlip <Engineering Supplies> map 751: 19 of 19 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 4149433;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(4149433, 0, 2880, 0, 0, 0, 0),
(4149433, 0, 2901, 0, 0, 0, 0),
(4149433, 0, 3466, 0, 0, 0, 0),
(4149433, 0, 4357, 4, 3600, 0, 0),
(4149433, 0, 4361, 1, 3600, 0, 0),
(4149433, 0, 4363, 2, 3600, 0, 0),
(4149433, 0, 4364, 4, 3600, 0, 0),
(4149433, 0, 4371, 1, 3600, 0, 0),
(4149433, 0, 4382, 1, 3600, 0, 0),
(4149433, 0, 4389, 1, 3600, 0, 0),
(4149433, 0, 4399, 0, 0, 0, 0),
(4149433, 0, 4400, 0, 0, 0, 0),
(4149433, 0, 4404, 3, 3600, 0, 0),
(4149433, 0, 5956, 0, 0, 0, 0),
(4149433, 0, 10647, 0, 0, 0, 0),
(4149433, 0, 10648, 0, 0, 0, 0),
(4149433, 0, 39354, 0, 0, 0, 0),
(4149433, 0, 39684, 0, 0, 0, 0),
(4149433, 0, 40533, 0, 0, 0, 0);
-- 4149434 Patricia Eyesley <Herbalism Supplies> map 751: 2 of 2 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 4149434;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(4149434, 0, 3371, 0, 0, 0, 0),
(4149434, 0, 22250, 0, 0, 0, 0);
-- 4152588 Sara Lanner <Jewelcrafting Supplies> map 751: 3 of 92 nelt_world rows
DELETE FROM `npc_vendor` WHERE `entry` = 4152588;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(4152588, 0, 20815, 0, 0, 0, 0),
(4152588, 0, 20824, 0, 0, 0, 0),
(4152588, 0, 52188, 0, 0, 0, 0);
