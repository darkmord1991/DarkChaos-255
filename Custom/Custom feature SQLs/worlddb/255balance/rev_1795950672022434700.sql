-- DarkChaos: cheaper levels 70-80 (owner's decision 2026-11-29).
-- Measured on the minipc on 11-29 (bots, played hours per level): 61-70 took 15 h, 71-79 27.5 h, the single
-- level 80 -> 81 23-26 h, 81-129 8.2 h and 130-159 11.4 h. Levels 70-79 were twice as slow as both neighbours,
-- and 80 -> 81 (1,670,800 XP) was the most expensive level below 160.
-- What:
--   * Levels 70-79 (70 -> 71 up to 79 -> 80, Northrend): 65% of the stock 3.3.5 cost (-35%), rounded to 100.
--   * Level 80 (80 -> 81): 334,160, the start of the post-80 curve 334,160 + (Level - 80) * 10,000 that levels
--     81-129 already use. The 11-13 file left level 80 at the stock value on purpose; this changes that.
--   * Levels 1-69 and 81+ are unchanged.
-- Apply TOGETHER WITH pending_db_characters/<same date> (stored XP of characters at 70-80 rescaled), and apply
-- both with the worldserver STOPPED: online characters would save their old XP over the rescale, and the curve
-- only loads at startup. Re-runnable (absolute values).
UPDATE `player_xp_for_level` SET `Experience` = 990500 WHERE `Level` = 70;
UPDATE `player_xp_for_level` SET `Experience` = 1000700 WHERE `Level` = 71;
UPDATE `player_xp_for_level` SET `Experience` = 1011200 WHERE `Level` = 72;
UPDATE `player_xp_for_level` SET `Experience` = 1021700 WHERE `Level` = 73;
UPDATE `player_xp_for_level` SET `Experience` = 1032100 WHERE `Level` = 74;
UPDATE `player_xp_for_level` SET `Experience` = 1042700 WHERE `Level` = 75;
UPDATE `player_xp_for_level` SET `Experience` = 1053500 WHERE `Level` = 76;
UPDATE `player_xp_for_level` SET `Experience` = 1064300 WHERE `Level` = 77;
UPDATE `player_xp_for_level` SET `Experience` = 1075000 WHERE `Level` = 78;
UPDATE `player_xp_for_level` SET `Experience` = 1086000 WHERE `Level` = 79;
UPDATE `player_xp_for_level` SET `Experience` = 334160 WHERE `Level` = 80;
