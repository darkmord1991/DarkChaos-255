-- Two containers of the Broken Isles import opened empty: no source has contents for them. They now hold some gold.
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 2026_12_24_12_empty_containers_undo.sql

-- 133549 Muck-Covered Shoes, reward of quest 37657 (Making the World Safe for Profit): 10 to 25 gold
UPDATE `item_template` SET `minMoneyLoot` = 100000, `maxMoneyLoot` = 250000 WHERE `entry` = 133549 AND `minMoneyLoot` = 0 AND `maxMoneyLoot` = 0;

-- 153202 Argunite Cluster, 1 % from the Darkguard Wizards: 20 to 40 gold instead of a currency that we do not have
UPDATE `item_template` SET `minMoneyLoot` = 200000, `maxMoneyLoot` = 400000 WHERE `entry` = 153202 AND `minMoneyLoot` = 0 AND `maxMoneyLoot` = 0;
