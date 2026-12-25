-- Undo of 2026_12_24_12_empty_containers.sql. For the database acore_world. Can be run again. Takes effect at the next restart.
UPDATE `item_template` SET `minMoneyLoot` = 0, `maxMoneyLoot` = 0 WHERE `entry` = 133549 AND `minMoneyLoot` = 100000 AND `maxMoneyLoot` = 250000;
UPDATE `item_template` SET `minMoneyLoot` = 0, `maxMoneyLoot` = 0 WHERE `entry` = 153202 AND `minMoneyLoot` = 200000 AND `maxMoneyLoot` = 400000;
