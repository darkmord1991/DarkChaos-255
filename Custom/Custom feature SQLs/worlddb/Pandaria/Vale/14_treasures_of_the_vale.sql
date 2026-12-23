-- Vale of Eternal Blossoms: what the bag 90625 Treasures of the Vale holds. The 18 elite dailies give it; no source has its loot (the
-- 5.4.8 dump, the BfA dump and SkyFire have no rows), so this is made by hand: one blue gem of Pandaria, two or three Motes of
-- Harmony and 10 to 20 gold. Run it after 03_items.sql, and again whenever that is run again.

DELETE FROM `item_loot_template` WHERE `Entry` = 90625;
INSERT INTO `item_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(90625,76131,0,0,0,1,1,1,1,'Treasures of the Vale - Primordial Ruby (DC)'),
(90625,76138,0,0,0,1,1,1,1,'Treasures of the Vale - River''s Heart (DC)'),
(90625,76139,0,0,0,1,1,1,1,'Treasures of the Vale - Wild Jade (DC)'),
(90625,76140,0,0,0,1,1,1,1,'Treasures of the Vale - Vermilion Onyx (DC)'),
(90625,76141,0,0,0,1,1,1,1,'Treasures of the Vale - Imperial Amethyst (DC)'),
(90625,76142,0,0,0,1,1,1,1,'Treasures of the Vale - Sun''s Radiance (DC)'),
(90625,89112,0,100,0,1,0,2,3,'Treasures of the Vale - Mote of Harmony (DC)');

UPDATE `item_template` SET `minMoneyLoot` = 100000, `maxMoneyLoot` = 200000 WHERE `entry` = 90625;
