-- DarkChaos: 99 foods of the newer expansions get their kind, so that hunter pets can eat them (2026-12-28)
--
-- They came without one, and Feed Pet refused them. Only foods that are clearly meat, fish, cheese, bread, fungus or
-- fruit; drinks, feasts and mixed dishes stay as they are. Database: acore_world. Can be run at any time and again,
-- works from the next start. The last result must say OK. Undo: 22_food_kinds_undo.sql.

USE `acore_world`;

-- Meat
UPDATE `item_template` SET `FoodType` = 1 WHERE `class` = 0 AND `subclass` = 5 AND `entry` IN (
  58268, 58269, 58280, 59231, 59232, 62909, 64641, 67230, 67270, 67272, 81413, 83097,
  105723, 128839, 128840, 136551, 136552, 138974, 140202, 140207, 140337, 140342);

-- Fish
UPDATE `item_template` SET `FoodType` = 2 WHERE `class` = 0 AND `subclass` = 5 AND `entry` IN (
  58262, 58263, 58277, 74609, 74641, 81175, 81402, 81410, 86073, 105719, 133981, 136547,
  136548, 138285, 138290, 140206, 140341);

-- Cheese
UPDATE `item_template` SET `FoodType` = 3 WHERE `class` = 0 AND `subclass` = 5 AND `entry` IN (
  58258, 58259, 58276, 81401, 81921, 81922, 128763, 128764, 136544, 138973, 138978, 138979,
  138980, 140205, 140339);

-- Bread
UPDATE `item_template` SET `FoodType` = 4 WHERE `class` = 0 AND `subclass` = 5 AND `entry` IN (
  58260, 58261, 58275, 59227, 81400, 81408, 82451, 88379, 88586, 105722, 117471, 128835,
  128836, 136549, 136558, 136559, 138976, 138977, 140301);

-- Fungus
UPDATE `item_template` SET `FoodType` = 5 WHERE `class` = 0 AND `subclass` = 5 AND `entry` IN (
  58266, 58267, 58279, 59228, 81404, 81412, 105717, 141208);

-- Fruit
UPDATE `item_template` SET `FoodType` = 6 WHERE `class` = 0 AND `subclass` = 5 AND `entry` IN (
  58264, 58265, 58278, 79320, 81403, 86057, 105720, 128761, 128837, 128838, 128843, 128844,
  136553, 136554, 138972, 140201, 140300, 140631);

SELECT IF(COUNT(*) = 99, 'OK', 'MISSING') AS `result`, COUNT(*) AS `foods with a kind`
FROM `item_template` WHERE `class` = 0 AND `subclass` = 5 AND `FoodType` BETWEEN 1 AND 6 AND `entry` IN (
  58258, 58259, 58260, 58261, 58262, 58263, 58264, 58265, 58266, 58267, 58268, 58269,
  58275, 58276, 58277, 58278, 58279, 58280, 59227, 59228, 59231, 59232, 62909, 64641,
  67230, 67270, 67272, 74609, 74641, 79320, 81175, 81400, 81401, 81402, 81403, 81404,
  81408, 81410, 81412, 81413, 81921, 81922, 82451, 83097, 86057, 86073, 88379, 88586,
  105717, 105719, 105720, 105722, 105723, 117471, 128761, 128763, 128764, 128835, 128836, 128837,
  128838, 128839, 128840, 128843, 128844, 133981, 136544, 136547, 136548, 136549, 136551, 136552,
  136553, 136554, 136558, 136559, 138285, 138290, 138972, 138973, 138974, 138976, 138977, 138978,
  138979, 138980, 140201, 140202, 140205, 140206, 140207, 140300, 140301, 140337, 140339, 140341,
  140342, 140631, 141208);
