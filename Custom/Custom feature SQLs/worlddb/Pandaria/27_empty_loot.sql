-- DarkChaos Pandaria: six creatures of the raids have no loot entry any more (2026-12-23).
-- Their only drop was a recipe nobody can use, 26_unusable_recipes.sql took it out; the server log names the empty entry at every start.
-- Undo: 27_empty_loot_revert.sql. Active after a restart of the worldserver.
UPDATE `creature_template` SET `lootid` = 0 WHERE `lootid` IN (68313, 70448, 72412, 72744, 73012, 73188)
  AND `entry` IN (68313, 70448, 72412, 72744, 73012, 73188, 468313, 470448, 472412, 472744, 473012, 473188,
  568313, 570448, 572412, 572744, 573012, 573188, 668313, 670448, 672412, 672744, 673012, 673188);

-- 62465 had the same aura twice
UPDATE `creature_template_addon` SET `auras` = '115762' WHERE `entry` = 62465 AND `auras` = '115762 115762';
