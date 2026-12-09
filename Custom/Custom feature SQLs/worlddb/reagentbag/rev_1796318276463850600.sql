-- DarkChaos: more reagent bags, and places to get them (native client's reagent bag slot).
-- Sizes 16 / 20 / 24 are sold by trade goods vendors; 28 / 30 / 32 drop from rares and dungeon final bosses;
-- 36 drops from raid final bosses. Every new item also needs its Item.dbc row (Custom/CSV DBC/Item.csv).
REPLACE INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `BuyPrice`, `SellPrice`, `InventoryType`, `ItemLevel`, `stackable`, `ContainerSlots`, `bonding`, `description`, `Material`, `sheath`, `BagFamily`, `VerifiedBuild`) VALUES
(900304, 1, 11, -1, 'Sturdy Reagent Pouch', 34779, 1, 30000, 7500, 18, 35, 1, 20, 0, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(900305, 1, 11, -1, 'Forager''s Reagent Satchel', 31783, 2, 120000, 30000, 18, 55, 1, 28, 2, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340),
(900306, 1, 11, -1, 'Deepdelver''s Reagent Pack', 50663, 3, 150000, 37500, 18, 70, 1, 30, 2, 'Holds trade goods, reagents and uncut gems.', 8, 0, 0, 12340);

-- Vendors: every trade supplies / trade goods / tradesman vendor sells the three small bags, listed last
DELETE FROM `npc_vendor` WHERE `item` IN (900300, 900304, 900301);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`)
SELECT `ct`.`entry`, 900 + `b`.`n`, `b`.`item`, 0, 0, 0, 0
FROM `creature_template` `ct`
JOIN (SELECT 900300 AS `item`, 0 AS `n` UNION ALL SELECT 900304, 1 UNION ALL SELECT 900301, 2) `b`
WHERE (`ct`.`npcflag` & 128) <> 0
  AND (`ct`.`subname` LIKE '%Trade Supplies%' OR `ct`.`subname` LIKE '%Trade Goods%' OR `ct`.`subname` LIKE '%Tradesman%');

-- Drop references: one bag per roll, equal chance within the group
DELETE FROM `reference_loot_template` WHERE `Entry` IN (752300, 752301, 752302, 752303);
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(752300, 900301, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares below 60: Woven Reagent Satchel'),
(752300, 900305, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares below 60: Forager''s Reagent Satchel'),
(752301, 900305, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares 60+: Forager''s Reagent Satchel'),
(752301, 900306, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares 60+: Deepdelver''s Reagent Pack'),
(752301, 900302, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - rares 60+: Expedition Reagent Bag'),
(752302, 900306, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - dungeon final bosses: Deepdelver''s Reagent Pack'),
(752302, 900302, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - dungeon final bosses: Expedition Reagent Bag'),
(752303, 900303, 0, 0, 0, 1, 1, 1, 1, 'Reagent bags - raid final bosses: Bottomless Reagent Hoard');

-- Rares (rank 2 and 4) that are spawned
DELETE FROM `creature_loot_template` WHERE `Item` = 0 AND `Reference` IN (752300, 752301);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT DISTINCT `ct`.`lootid`, 0, IF(`ct`.`maxlevel` < 60, 752300, 752301), 6, 0, 1, 0, 1, 1, 'Reagent bags - rare'
FROM `creature_template` `ct`
WHERE `ct`.`rank` IN (2, 4) AND `ct`.`lootid` > 0
  AND EXISTS (SELECT 1 FROM `creature` `c` WHERE `c`.`id` = `ct`.`entry`);

-- Dungeon final bosses, normal and heroic entries
DELETE FROM `creature_loot_template` WHERE `Item` = 0 AND `Reference` = 752302;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(639, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(1716, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(1853, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(2748, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(3654, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(3975, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(3977, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(4275, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(4421, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(4543, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(4829, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(5709, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(6487, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(7267, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(7358, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(7800, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(9018, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(9019, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(9568, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(10440, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(10813, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(11486, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(11492, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(11501, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(11520, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(12201, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(12236, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(12258, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(16808, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(17377, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(17537, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(17798, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(17881, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(17882, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(17942, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(17977, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(18096, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(18344, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(18373, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(18473, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(18607, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(18708, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(19220, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(19894, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(20184, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(20266, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(20306, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(20531, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(20597, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(20633, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(20657, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(20706, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(20737, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(20912, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(21537, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(21582, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(21601, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(23954, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(24664, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(24857, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(26723, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(26861, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(27656, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(27978, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(28923, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(29120, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(29306, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(29311, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(30540, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(30788, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(31134, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(31368, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(31386, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(31464, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(31506, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(31538, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(31561, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(31610, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(31673, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(36502, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(36658, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(36938, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss'),
(37677, 0, 752302, 5, 0, 1, 0, 1, 1, 'Reagent bags - dungeon final boss');

-- Raid final bosses, every difficulty entry
DELETE FROM `creature_loot_template` WHERE `Item` = 0 AND `Reference` = 752303;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(10184, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(10363, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(11502, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(11583, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(14834, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(15339, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(15690, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(15727, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(15990, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(17257, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(17968, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(19044, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(19622, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(21212, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(22917, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(23863, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(25315, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(28860, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(30061, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(31311, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(34564, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(34566, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(35615, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(35616, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(36538, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(36597, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(38433, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(38462, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(39166, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(39167, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(39168, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(39863, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(39864, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(39944, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss'),
(39945, 0, 752303, 10, 0, 1, 0, 1, 1, 'Reagent bags - raid final boss');
