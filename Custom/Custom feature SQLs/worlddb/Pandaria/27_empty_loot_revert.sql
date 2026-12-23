-- Undo of 27_empty_loot.sql
UPDATE `creature_template` SET `lootid` = `entry` % 100000 WHERE `lootid` = 0
  AND `entry` IN (68313, 70448, 72412, 72744, 73012, 73188, 468313, 470448, 472412, 472744, 473012, 473188,
  568313, 570448, 572412, 572744, 573012, 573188, 668313, 670448, 672412, 672744, 673012, 673188);
UPDATE `creature_template_addon` SET `auras` = '115762 115762' WHERE `entry` = 62465 AND `auras` = '115762';
