-- The Stonecore (map 725): achievement criteria data for the Cataclysm achievements
--
-- The achievements, their criteria and the Cataclysm Dungeon / Raid categories are client DBC rows
-- (Achievement.dbc, Achievement_Criteria.dbc, Achievement_Category.dbc, appended 2026-12-17). A kill or
-- spell-target criterion only counts when it has a row here (type 12 = map difficulty: 0 normal, 1 heroic,
-- 2 / 3 heroic 10 / 25; type 20 = map id; type 11 = an AchievementCriteriaScript in the DC scripts).
-- Undo: 14_achievements_revert.sql.

-- Criteria (id, achievement, criterion):
--   13561  4846 The Stonecore: High Priestess Azil
--   14484  5063 Heroic: The Stonecore: High Priestess Azil
--   63582  5287 Rotten to the Core: Defeat 60 Devout Followers within 10 seconds
--   13582  5728 High Priestess Azil kills (Stonecore): High Priestess Azil
--   13583  5729 High Priestess Azil kills (Heroic Stonecore): High Priestess Azil

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (13561,13582,13583,14484,63582);
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(13561, 12, 0, 0, ''),
(14484, 12, 1, 0, ''),
(63582, 12, 1, 0, ''),
(13582, 12, 0, 0, ''),
(13583, 12, 1, 0, '');
