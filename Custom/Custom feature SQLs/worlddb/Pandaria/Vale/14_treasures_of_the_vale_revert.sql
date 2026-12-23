-- Vale of Eternal Blossoms: takes 14_treasures_of_the_vale.sql back (the bag itself is 03_items.sql's)

UPDATE `item_template` SET `minMoneyLoot` = 0, `maxMoneyLoot` = 0 WHERE `entry` = 90625;
DELETE FROM `item_loot_template` WHERE `Entry` = 90625;
