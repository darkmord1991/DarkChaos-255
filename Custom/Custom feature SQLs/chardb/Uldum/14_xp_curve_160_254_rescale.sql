-- DarkChaos: rescale the stored XP of characters at levels 160-254 to the curve of 2026-12-12
-- (world file worlddb/Uldum/14_xp_curve_160_254.sql: every level 160-254 now costs a fifth of what it did).
-- Without this a character keeps its old XP inside the level, up to five times what the level now costs: on the
-- next kill it would level up several times in a row. Each character keeps its progress fraction:
--   new_xp = FLOOR(old_xp * new_cost / old_cost) for its current level, here FLOOR(old_xp / 5)
--   old_cost = 1,670,800 + 50,000 * (level - 80)     new_cost = 334,160 + 10,000 * (level - 80)
-- Old and new values are recorded in dc_xp_curve_160_rescale (same layout as dc_xp_curve_7080_rescale).
-- A character is rescaled once: only if it has no record yet, and its XP is still the recorded old value.
--
-- Apply with the worldserver STOPPED, together with the world file. On 2026-11-29 the 70-80 rescale ran while
-- the server was up and the shutdown saved the online characters' old XP back over it. This file therefore does
-- nothing while any character is flagged online: a running worldserver keeps its bots and players at online = 1,
-- and a clean shutdown clears every flag (Main.cpp ClearOnlineAccounts). After a crash the flags stay set until
-- the next start; only then, with the server down, clear them first: UPDATE `characters` SET `online` = 0;
-- The report at the end says how many characters were rescaled and how many are still flagged online.
-- Re-runnable: a second run finds every character recorded and changes nothing.
CREATE TABLE IF NOT EXISTS `dc_xp_curve_160_rescale` (
  `guid` INT UNSIGNED NOT NULL,
  `level` TINYINT UNSIGNED NOT NULL,
  `old_xp` INT UNSIGNED NOT NULL,
  `new_xp` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`guid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- records of characters that no longer exist are dropped first (nothing else is deleted)
DELETE FROM `dc_xp_curve_160_rescale` WHERE `guid` NOT IN (SELECT `guid` FROM `characters`);
INSERT INTO `dc_xp_curve_160_rescale` (`guid`, `level`, `old_xp`, `new_xp`)
SELECT `c`.`guid`, `c`.`level`, `c`.`xp`,
    FLOOR(`c`.`xp` * (334160 + 10000 * (CAST(`c`.`level` AS SIGNED) - 80))
        / (1670800 + 50000 * (CAST(`c`.`level` AS SIGNED) - 80)))
FROM `characters` `c`
WHERE `c`.`level` BETWEEN 160 AND 254
    AND NOT EXISTS (SELECT 1 FROM `dc_xp_curve_160_rescale` `r` WHERE `r`.`guid` = `c`.`guid`)
    AND NOT EXISTS (SELECT 1 FROM `characters` `o` WHERE `o`.`online` <> 0);

UPDATE `characters` `c` JOIN `dc_xp_curve_160_rescale` `r` ON `r`.`guid` = `c`.`guid`
SET `c`.`xp` = `r`.`new_xp` WHERE `c`.`level` = `r`.`level` AND `c`.`xp` = `r`.`old_xp`;

-- Report
SELECT 'characters flagged online (want 0, else nothing was rescaled)' AS `check`,
    CAST(COUNT(*) AS CHAR) AS `result` FROM `characters` WHERE `online` <> 0
UNION ALL SELECT 'characters at 160-254', CAST(COUNT(*) AS CHAR) FROM `characters` WHERE `level` BETWEEN 160 AND 254
UNION ALL SELECT 'of them recorded in dc_xp_curve_160_rescale (want all)', CAST(COUNT(*) AS CHAR)
    FROM `characters` `c` JOIN `dc_xp_curve_160_rescale` `r` ON `r`.`guid` = `c`.`guid`
    WHERE `c`.`level` BETWEEN 160 AND 254
UNION ALL SELECT 'characters at 160-254 with XP >= the new level cost (want 0)', CAST(COUNT(*) AS CHAR)
    FROM `characters` WHERE `level` BETWEEN 160 AND 254 AND `xp` >= 334160 + 10000 * (CAST(`level` AS SIGNED) - 80);
