-- DarkChaos: rescale the stored XP of characters at levels 70-80 to the cheaper curve of 2026-11-29
-- (pending_db_world file of the same date: 70-79 at 65%, 80 -> 81 at 334,160).
-- Without this a character keeps its old XP inside the level, which is now more than the level costs: on the next
-- kill it would level up several times in a row. Each character keeps its progress fraction:
--   new_xp = FLOOR(old_xp * new_cost / old_cost) for its current level.
-- Old and new values are recorded in dc_xp_curve_7080_rescale (same layout as the 11-13 dc_xp_curve_750_rescale).
-- A character is rescaled once: only if it has no record yet and its XP is still the recorded old value.
-- Apply with the worldserver STOPPED (online characters would save their old XP over this), together with the
-- world file. Re-runnable.
CREATE TABLE IF NOT EXISTS `dc_xp_curve_7080_rescale` (
  `guid` INT UNSIGNED NOT NULL,
  `level` TINYINT UNSIGNED NOT NULL,
  `old_xp` INT UNSIGNED NOT NULL,
  `new_xp` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`guid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- records of characters that no longer exist are dropped first (nothing else is deleted)
DELETE FROM `dc_xp_curve_7080_rescale` WHERE `guid` NOT IN (SELECT `guid` FROM `characters`);
INSERT INTO `dc_xp_curve_7080_rescale` (`guid`, `level`, `old_xp`, `new_xp`)
SELECT `c`.`guid`, `c`.`level`, `c`.`xp`,
    FLOOR(`c`.`xp` * `t`.`new_cost` / `t`.`old_cost`)
FROM `characters` `c` JOIN (
    SELECT 70 AS `lvl`, 1523800 AS `old_cost`, 990500 AS `new_cost` UNION ALL
    SELECT 71, 1539600, 1000700 UNION ALL
    SELECT 72, 1555700, 1011200 UNION ALL
    SELECT 73, 1571800, 1021700 UNION ALL
    SELECT 74, 1587900, 1032100 UNION ALL
    SELECT 75, 1604200, 1042700 UNION ALL
    SELECT 76, 1620700, 1053500 UNION ALL
    SELECT 77, 1637400, 1064300 UNION ALL
    SELECT 78, 1653900, 1075000 UNION ALL
    SELECT 79, 1670800, 1086000 UNION ALL
    SELECT 80, 1670800, 334160) `t` ON `t`.`lvl` = `c`.`level`
WHERE NOT EXISTS (SELECT 1 FROM `dc_xp_curve_7080_rescale` `r` WHERE `r`.`guid` = `c`.`guid`);

UPDATE `characters` `c` JOIN `dc_xp_curve_7080_rescale` `r` ON `r`.`guid` = `c`.`guid`
SET `c`.`xp` = `r`.`new_xp` WHERE `c`.`level` = `r`.`level` AND `c`.`xp` = `r`.`old_xp`;
