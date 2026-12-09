-- DarkChaos: reagent bags for the native client's fifth bag slot (Player REAGENT_BAG_SLOT = 150).
-- Container subclass 11 (ITEM_SUBCLASS_REAGENT_CONTAINER) holds trade goods (not explosives or devices),
-- reagents and uncut gems. Each entry also needs its Item.dbc row (Custom/CSV DBC/Item.csv).
DELETE FROM `item_template` WHERE `entry` IN (900300, 900301, 900302, 900303);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `BuyPrice`, `SellPrice`, `InventoryType`, `ItemLevel`, `stackable`, `ContainerSlots`, `bonding`, `description`, `Material`, `sheath`, `BagFamily`, `VerifiedBuild`) VALUES
(900300, 1, 11, -1, 'Simple Reagent Pouch', 34797, 1, 10000, 2500, 18, 20, 1, 16, 0, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(900301, 1, 11, -1, 'Woven Reagent Satchel', 39457, 2, 60000, 15000, 18, 60, 1, 24, 2, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(900302, 1, 11, -1, 'Expedition Reagent Bag', 50459, 3, 200000, 50000, 18, 80, 1, 32, 2, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(900303, 1, 11, -1, 'Bottomless Reagent Hoard', 34796, 4, 1000000, 250000, 18, 150, 1, 36, 1, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340);
