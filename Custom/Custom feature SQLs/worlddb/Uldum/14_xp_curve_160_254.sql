-- DarkChaos: levels 160-254 move onto the post-80 line (owner's decision 2026-12-12, Uldum step 6).
-- Until now levels 81-159 cost 334,160 + 10,000 * (Level - 80) (a fifth of the stock-style curve, files of 11-13
-- for 750 and 751), while 160 and up kept the full curve 1,670,800 + 50,000 * (Level - 80): 5,670,800 at 160,
-- five times the 1,124,160 of level 159. With it, Uldum (160-170) would have needed 58M XP for ten levels.
-- New: every level 160-254 costs 334,160 + 10,000 * (Level - 80), exactly a fifth of the old value:
--   160 -> 1,134,160   170 -> 1,234,160   189 -> 1,424,160   254 -> 2,074,160
-- 160-189 together: 38,374,800, the band the Uldum + Twilight Highlands plan is sized for.
-- Level 255 is the level cap and has no next level; its row is left alone.
-- Apply TOGETHER WITH chardb/Uldum/14_xp_curve_160_254_rescale.sql (stored XP of characters at 160-254 divided
-- by 5), and apply both with the worldserver STOPPED: the curve only loads at startup, and online characters
-- would save their old XP over the rescale. Re-runnable (the values come from the level).
UPDATE `player_xp_for_level` SET `Experience` = 334160 + (CAST(`Level` AS SIGNED) - 80) * 10000
    WHERE `Level` BETWEEN 160 AND 254;

-- Report
SELECT 'levels 160-254 on the line (want 95)' AS `check`, COUNT(*) AS `result` FROM `player_xp_for_level`
    WHERE `Level` BETWEEN 160 AND 254 AND `Experience` = 334160 + (CAST(`Level` AS SIGNED) - 80) * 10000
UNION ALL SELECT 'levels 81-254 off the line (want 0)', COUNT(*) FROM `player_xp_for_level`
    WHERE `Level` BETWEEN 81 AND 254 AND `Experience` <> 334160 + (CAST(`Level` AS SIGNED) - 80) * 10000
UNION ALL SELECT 'XP for 160-189 (want 38374800)', SUM(`Experience`) FROM `player_xp_for_level`
    WHERE `Level` BETWEEN 160 AND 189;
