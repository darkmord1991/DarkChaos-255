-- DarkChaos: smaller reagent bags (native client's reagent bag slot). 10 slots is the starter bag every character
-- gets once, at its first login with the native client (DC.ReagentBag.StarterItem); 12 and 14 slots are sold by the
-- trade goods vendors, before the 16 / 20 / 24 they sold already. Every new item also needs its Item.dbc row
-- (Custom/CSV DBC/Item.csv).
REPLACE INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `BuyPrice`, `SellPrice`, `InventoryType`, `ItemLevel`, `stackable`, `ContainerSlots`, `bonding`, `description`, `Material`, `sheath`, `BagFamily`, `VerifiedBuild`) VALUES
(900307, 1, 11, -1, 'Apprentice''s Reagent Pouch', 8271, 1, 0, 0, 18, 5, 1, 10, 1, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(900308, 1, 11, -1, 'Linen Reagent Pouch', 1277, 1, 2500, 625, 18, 10, 1, 12, 0, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(900309, 1, 11, -1, 'Woolen Reagent Pouch', 8442, 1, 5000, 1250, 18, 15, 1, 14, 0, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340);

-- Vendors: every trade supplies / trade goods / tradesman vendor sells the five small bags, smallest first, listed last
DELETE FROM `npc_vendor` WHERE `item` IN (900308, 900309, 900300, 900304, 900301);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`)
SELECT `ct`.`entry`, 900 + `b`.`n`, `b`.`item`, 0, 0, 0, 0
FROM `creature_template` `ct`
JOIN (SELECT 900308 AS `item`, 0 AS `n` UNION ALL SELECT 900309, 1 UNION ALL SELECT 900300, 2 UNION ALL SELECT 900304, 3 UNION ALL SELECT 900301, 4) `b`
WHERE (`ct`.`npcflag` & 128) <> 0
  AND (`ct`.`subname` LIKE '%Trade Supplies%' OR `ct`.`subname` LIKE '%Trade Goods%' OR `ct`.`subname` LIKE '%Tradesman%');
