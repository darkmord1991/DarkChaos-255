-- The Bastion of Twilight (map 671): achievement criteria data for the Cataclysm achievements
--
-- The achievements, their criteria and the Cataclysm Dungeon / Raid categories are client DBC rows
-- (Achievement.dbc, Achievement_Criteria.dbc, Achievement_Category.dbc, appended 2026-12-17). A kill or
-- spell-target criterion only counts when it has a row here (type 12 = map difficulty: 0 normal, 1 heroic,
-- 2 / 3 heroic 10 / 25; type 20 = map id; type 11 = an AchievementCriteriaScript in the DC scripts).
-- Undo: 14_achievements_revert.sql.

-- Criteria (id, achievement, criterion):
--   13576  4850 The Bastion of Twilight: Valiona and Theralion
--   13577  4850 The Bastion of Twilight: Halfus Wyrmbreaker
--   13578  4850 The Bastion of Twilight: Ascendant Council
--   13579  4850 The Bastion of Twilight: Cho'gall
--   13592  5117 Heroic: Valiona and Theralion: Valiona and Theralion (25 player)
--   14007  5117 Heroic: Valiona and Theralion: Valiona and Theralion (10 player)
--   13593  5118 Heroic: Halfus Wyrmbreaker: Halfus Wyrmbreaker (25 player)
--   14008  5118 Heroic: Halfus Wyrmbreaker: Halfus Wyrmbreaker (10 player)
--   13599  5119 Heroic: Ascendant Council: Ascendant Council (25 player)
--   14009  5119 Heroic: Ascendant Council: Ascendant Council (10 player)
--   15695  5120 Heroic: Cho'gall: Cho'gall (10 player)
--   15696  5120 Heroic: Cho'gall: Cho'gall (25 player)
--   15701  5121 Heroic: Sinestra: Sinestra (10 player)
--   15702  5121 Heroic: Sinestra: Sinestra (25 player)

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (13576,13577,13578,13579,13592,13593,13599,14007,14008,
    14009,15695,15696,15701,15702);
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(13576, 20, 671, 0, ''),
(13577, 20, 671, 0, ''),
(13578, 20, 671, 0, ''),
(13579, 20, 671, 0, ''),
(13592, 12, 3, 0, ''),
(14007, 12, 2, 0, ''),
(13593, 12, 3, 0, ''),
(14008, 12, 2, 0, ''),
(13599, 12, 3, 0, ''),
(14009, 12, 2, 0, ''),
(15695, 12, 2, 0, ''),
(15696, 12, 3, 0, ''),
(15701, 12, 2, 0, ''),
(15702, 12, 3, 0, '');
