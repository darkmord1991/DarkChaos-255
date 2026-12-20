-- Throne of the Four Winds (map 754): achievement criteria data for the Cataclysm achievements
--
-- The achievements, their criteria and the Cataclysm Dungeon / Raid categories are client DBC rows
-- (Achievement.dbc, Achievement_Criteria.dbc, Achievement_Category.dbc, appended 2026-12-17). A kill or
-- spell-target criterion only counts when it has a row here (type 12 = map difficulty: 0 normal, 1 heroic,
-- 2 / 3 heroic 10 / 25; type 20 = map id; type 11 = an AchievementCriteriaScript in the DC scripts).
-- Undo: 14_achievements_revert.sql.

-- Criteria (id, achievement, criterion):
--   13581  4851 Throne of the Four Winds: Al'Akir
--   14097  4851 Throne of the Four Winds: Conclave of Wind
--   13601  5122 Heroic: Conclave of Wind: Conclave of Wind (25 player)
--   14146  5122 Heroic: Conclave of Wind: Conclave of Wind (10 player)
--   15699  5123 Heroic: Al'Akir: Al'Akir (10 player)
--   15700  5123 Heroic: Al'Akir: Al'Akir (25 player)
--   16012  5304 Stay Chill: Conclave of Wind
--   16011  5305 Four Play: Al'Akir

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (13581,13601,14097,14146,15699,15700,16011,16012);
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(13581, 20, 754, 0, ''),
(14097, 20, 754, 0, ''),
(13601, 12, 3, 0, ''),
(14146, 12, 2, 0, ''),
(15699, 12, 2, 0, ''),
(15700, 12, 3, 0, ''),
(16012, 20, 754, 0, ''),
(16011, 11, 0, 0, 'achievement_four_play'),
(16011, 20, 754, 0, '');
