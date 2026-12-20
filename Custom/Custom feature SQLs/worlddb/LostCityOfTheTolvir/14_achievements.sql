-- Lost City of the Tol'vir (map 755): achievement criteria data for the Cataclysm achievements
--
-- The achievements, their criteria and the Cataclysm Dungeon / Raid categories are client DBC rows
-- (Achievement.dbc, Achievement_Criteria.dbc, Achievement_Category.dbc, appended 2026-12-17). A kill or
-- spell-target criterion only counts when it has a row here (type 12 = map difficulty: 0 normal, 1 heroic,
-- 2 / 3 heroic 10 / 25; type 20 = map id; type 11 = an AchievementCriteriaScript in the DC scripts).
-- Undo: 14_achievements_revert.sql.

-- Criteria (id, achievement, criterion):
--   13572  4848 Lost City of the Tol'vir: Siamat
--   14488  5066 Heroic: Lost City of the Tol'vir: Siamat
--   62964  5291 Acrocalypse Now: Defeat 20 Frenzied Crocolisks within 10 seconds
--   15993  5292 Headed South: Siamat
--   13586  5736 Siamat kills (Lost City of the Tol'vir): Siamat
--   13587  5737 Siamat kills (Heroic Lost City of the Tol'vir): Siamat

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (13572,13586,13587,14488,15993,62964);
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(13572, 12, 0, 0, ''),
(14488, 12, 1, 0, ''),
(62964, 12, 1, 0, ''),
(15993, 11, 0, 0, 'achievement_headed_south'),
(15993, 12, 1, 0, ''),
(13586, 12, 0, 0, ''),
(13587, 12, 1, 0, '');
