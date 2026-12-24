-- Shaman relics for levels 80-160: they stand in for the four totem items again.
-- acore_world. Seven relics had TotemCategory 0. All 84 other shaman relics have 21 (they replace Earth, Fire, Water and Air Totem).
-- Without it no totem can be cast. Elemental and Restoration bots cast Call of the Elements again and again, never attacked and died.
-- Run it before the server starts, or afterwards with a restart. No build, no client file. Way back: 2026_12_24_shaman_relics_totem_category_revert.sql
UPDATE `item_template` SET `TotemCategory` = 21
WHERE `entry` IN (400836, 400851, 400866, 400881, 410201, 55852, 56372) AND `class` = 4 AND `subclass` = 9 AND `TotemCategory` = 0;
SELECT IF(COUNT(*) = 7, 'OK', 'CHECK') AS `result`, COUNT(*) AS `relics_with_category_21_of_7`
FROM `item_template` WHERE `entry` IN (400836, 400851, 400866, 400881, 410201, 55852, 56372) AND `TotemCategory` = 21;
