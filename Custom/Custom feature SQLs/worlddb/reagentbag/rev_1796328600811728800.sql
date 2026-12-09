-- DarkChaos: the reagent bags of retail and WoW Forever, under their Blizzard item IDs (native client's reagent
-- bag slot). The Forever crafted line (Linen to Bottomless) joins the trade goods vendors; the rest drop from rares,
-- dungeon final bosses and raid final bosses through the reagent bag references 752300-752303. The client shows
-- at most 36 slots, so the 38 and 40 slot bags hold 36 here. Every item also needs its Item.dbc row
-- (Custom/CSV DBC/Item.csv); nine new icons need ItemDisplayInfo rows and their BLPs.
REPLACE INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `BuyPrice`, `SellPrice`, `InventoryType`, `ItemLevel`, `stackable`, `ContainerSlots`, `bonding`, `description`, `Material`, `sheath`, `BagFamily`, `VerifiedBuild`) VALUES
(176398, 1, 11, -1, 'Torgok''s Reagent Pouch', 9519435, 1, 400, 100, 18, 10, 1, 6, 2, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(208016, 1, 11, -1, 'Deviate Scale Pouch', 3237, 1, 400, 100, 18, 15, 1, 6, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(253664, 1, 11, -1, 'Linen Reagent Bag', 8348520, 1, 500, 125, 18, 5, 1, 6, 0, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(277715, 1, 11, -1, 'Light Leather Reagent Bag', 19595, 1, 500, 125, 18, 5, 1, 6, 0, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(282286, 1, 11, -1, 'Shipwright''s Satchel', 3237, 1, 400, 100, 18, 20, 1, 6, 2, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(253667, 1, 11, -1, 'Woolen Reagent Bag', 8348520, 1, 1000, 250, 18, 15, 1, 8, 0, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(202691, 1, 11, -1, 'Henry''s Handbag', 9519421, 1, 2000, 500, 18, 25, 1, 10, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(253973, 1, 11, -1, 'Silk Reagent Bag', 362, 1, 1500, 375, 18, 25, 1, 10, 0, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(276892, 1, 11, -1, 'Spidersilk Sack', 2593, 2, 2000, 500, 18, 29, 1, 10, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(254035, 1, 11, -1, 'Mageweave Reagent Bag', 362, 1, 2500, 625, 18, 35, 1, 12, 0, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(254079, 1, 11, -1, 'Runecloth Reagent Bag', 362, 1, 5000, 1250, 18, 52, 1, 14, 0, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(208031, 1, 11, -1, 'Convenient Crate', 7914, 1, 10000, 2500, 18, 35, 1, 16, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(254133, 1, 11, -1, 'Mooncloth Reagent Bag', 362, 1, 20000, 5000, 18, 60, 1, 18, 0, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(202188, 1, 11, -1, 'Storm-Battered Reagent Bag', 9519434, 1, 30000, 7500, 18, 45, 1, 20, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(254139, 1, 11, -1, 'Bottomless Reagent Bag', 362, 1, 30000, 7500, 18, 62, 1, 20, 0, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(194715, 1, 11, -1, 'Gatherer''s Reagent Pouch', 8270, 1, 80000, 20000, 18, 60, 1, 26, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(219243, 1, 11, -1, 'Recruit''s Reagent Bag', 34778, 2, 150000, 37500, 18, 65, 1, 30, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(194019, 1, 11, -1, 'Simply Stitched Reagent Bag', 12549254, 2, 200000, 50000, 18, 70, 1, 32, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(202287, 1, 11, -1, 'Paw-Made Winterpelt Reagent Bag', 9519433, 3, 240000, 60000, 18, 75, 1, 34, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(250352, 1, 11, -1, 'Worn Supply Bag', 20503, 2, 240000, 60000, 18, 75, 1, 34, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(194020, 1, 11, -1, 'Chronocloth Reagent Bag', 12549226, 3, 300000, 75000, 18, 80, 1, 36, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(222854, 1, 11, -1, 'Dawnweave Reagent Bag', 13931423, 3, 300000, 75000, 18, 80, 1, 36, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(222855, 1, 11, -1, 'Weavercloth Reagent Bag', 12549253, 2, 300000, 75000, 18, 80, 1, 36, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(240158, 1, 11, -1, 'Arcanoweave Reagent Rucksack', 15549304, 3, 300000, 75000, 18, 80, 1, 36, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340),
(240159, 1, 11, -1, 'Bright Linen Reagent Satchel', 13931423, 2, 300000, 75000, 18, 80, 1, 36, 2, 'Holds trade goods, reagents and uncut gems.', 7, 0, 0, 12340);

-- Our 12 and 14 slot pouches, renamed so they do not read like the Linen and Woolen Reagent Bag
UPDATE `item_template` SET `name` = 'Merchant''s Reagent Pouch' WHERE `entry` = 900308 AND `name` = 'Linen Reagent Pouch';
UPDATE `item_template` SET `name` = 'Tradesman''s Reagent Pouch' WHERE `entry` = 900309 AND `name` = 'Woolen Reagent Pouch';

-- Vendors: every trade supplies / trade goods / tradesman vendor sells the Forever line next to ours, smallest
-- first, listed last
DELETE FROM `npc_vendor` WHERE `item` IN (253664, 277715, 253667, 253973, 900308, 254035, 900309, 254079, 900300, 254133, 900304, 254139, 900301);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`)
SELECT `ct`.`entry`, 900 + `b`.`n`, `b`.`item`, 0, 0, 0, 0
FROM `creature_template` `ct`
JOIN (SELECT 253664 AS `item`, 0 AS `n` UNION ALL SELECT 277715, 1 UNION ALL SELECT 253667, 2
      UNION ALL SELECT 253973, 3 UNION ALL SELECT 900308, 4 UNION ALL SELECT 254035, 5
      UNION ALL SELECT 900309, 6 UNION ALL SELECT 254079, 7 UNION ALL SELECT 900300, 8
      UNION ALL SELECT 254133, 9 UNION ALL SELECT 900304, 10 UNION ALL SELECT 254139, 11
      UNION ALL SELECT 900301, 12) `b`
WHERE (`ct`.`npcflag` & 128) <> 0
  AND (`ct`.`subname` LIKE '%Trade Supplies%' OR `ct`.`subname` LIKE '%Trade Goods%' OR `ct`.`subname` LIKE '%Tradesman%');

-- Drops: added to the reagent bag references, one bag per roll with an equal chance within the group
DELETE FROM `reference_loot_template` WHERE `Entry` IN (752300, 752301, 752302, 752303) AND `Item` IN (176398, 208016, 282286, 202691, 276892, 208031, 202188, 194715, 219243, 194019, 202287, 250352, 194020, 222854, 222855, 240158, 240159);
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(752300, 176398, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares below 60: Torgok''s Reagent Pouch'),
(752300, 208016, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares below 60: Deviate Scale Pouch'),
(752300, 282286, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares below 60: Shipwright''s Satchel'),
(752300, 202691, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares below 60: Henry''s Handbag'),
(752300, 276892, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares below 60: Spidersilk Sack'),
(752300, 208031, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares below 60: Convenient Crate'),
(752300, 202188, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares below 60: Storm-Battered Reagent Bag'),
(752301, 194715, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares 60+: Gatherer''s Reagent Pouch'),
(752301, 219243, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares 60+: Recruit''s Reagent Bag'),
(752302, 194019, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - dungeon final bosses: Simply Stitched Reagent Bag'),
(752302, 202287, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - dungeon final bosses: Paw-Made Winterpelt Reagent Bag'),
(752302, 250352, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - dungeon final bosses: Worn Supply Bag'),
(752303, 194020, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - raid final bosses: Chronocloth Reagent Bag'),
(752303, 222854, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - raid final bosses: Dawnweave Reagent Bag'),
(752303, 222855, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - raid final bosses: Weavercloth Reagent Bag'),
(752303, 240158, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - raid final bosses: Arcanoweave Reagent Rucksack'),
(752303, 240159, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - raid final bosses: Bright Linen Reagent Satchel');
