-- Grim Batol (map 670): achievement criteria data for the Cataclysm achievements
--
-- The achievements, their criteria and the Cataclysm Dungeon / Raid categories are client DBC rows
-- (Achievement.dbc, Achievement_Criteria.dbc, Achievement_Category.dbc, appended 2026-12-17). A kill or
-- spell-target criterion only counts when it has a row here (type 12 = map difficulty: 0 normal, 1 heroic,
-- 2 / 3 heroic 10 / 25; type 20 = map id; type 11 = an AchievementCriteriaScript in the DC scripts).
-- Undo: 14_achievements_revert.sql.

-- Criteria (id, achievement, criterion):
--   13529  4840 Grim Batol: Erudax
--   14486  5062 Heroic: Grim Batol: Erudax
--   13590  5732 Erudax kills (Grim Batol): Erudax
--   13591  5733 Erudax kills (Heroic Grim Batol): Erudax

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (13529,13590,13591,14486);
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(13529, 12, 0, 0, ''),
(14486, 12, 1, 0, ''),
(13590, 12, 0, 0, ''),
(13591, 12, 1, 0, '');
