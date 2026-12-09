-- DarkChaos: repair the 70-80 XP rescale of 2026-11-29 (characters rev_1795950672022434700).
-- That file ran at 11:11:26 UTC while the worldserver was still up; the shutdown at 11:12:43 saved the online
-- characters' in-memory XP (old curve) back over the rescale. Found before the restart: 283 characters on the new
-- scale, 549 back on the old scale (276 of them at or above the new cost of their level, so they would have
-- jumped levels on the next kill), 1 recorded at another level, 1 with no record.
-- This file rescales, once, every character at 70-80 whose XP is still on the old scale:
--   no rescale record, or recorded at another level, or XP >= the recorded old XP (reverted, or gained on top).
-- Characters below their recorded old XP are on the new scale already and are left alone.
-- new_xp = FLOOR(xp * new_cost / old_cost) for the current level; done ones are recorded in dc_xp_curve_7080_repair.
-- Apply with the worldserver STOPPED. Re-runnable.
CREATE TABLE IF NOT EXISTS `dc_xp_curve_7080_repair` (
  `guid` INT UNSIGNED NOT NULL,
  `level` TINYINT UNSIGNED NOT NULL,
  `xp_before` INT UNSIGNED NOT NULL,
  `xp_after` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`guid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- records of characters that no longer exist are dropped first (nothing else is deleted)
DELETE FROM `dc_xp_curve_7080_repair` WHERE `guid` NOT IN (SELECT `guid` FROM `characters`);
INSERT INTO `dc_xp_curve_7080_repair` (`guid`, `level`, `xp_before`, `xp_after`)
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
LEFT JOIN `dc_xp_curve_7080_rescale` `r` ON `r`.`guid` = `c`.`guid`
WHERE `c`.`xp` > 0 AND NOT EXISTS (SELECT 1 FROM `dc_xp_curve_7080_repair` `p` WHERE `p`.`guid` = `c`.`guid`)
    AND (`r`.`guid` IS NULL OR `r`.`level` <> `c`.`level` OR `c`.`xp` >= `r`.`old_xp`);

UPDATE `characters` `c` JOIN `dc_xp_curve_7080_repair` `p` ON `p`.`guid` = `c`.`guid`
SET `c`.`xp` = `p`.`xp_after` WHERE `c`.`level` = `p`.`level` AND `c`.`xp` = `p`.`xp_before`;
