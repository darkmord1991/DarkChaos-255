-- The Vortex Pinnacle (map 657): achievement criteria data for the Cataclysm achievements
--
-- The achievements, their criteria and the Cataclysm Dungeon / Raid categories are client DBC rows
-- (Achievement.dbc, Achievement_Criteria.dbc, Achievement_Category.dbc, appended 2026-12-17). A kill or
-- spell-target criterion only counts when it has a row here (type 12 = map difficulty: 0 normal, 1 heroic,
-- 2 / 3 heroic 10 / 25; type 20 = map id; type 11 = an AchievementCriteriaScript in the DC scripts).
-- Undo: 14_achievements_revert.sql.

-- Criteria (id, achievement, criterion):
--   13566  4847 The Vortex Pinnacle: Asaad
--   14485  5064 Heroic: The Vortex Pinnacle: Asaad
--   13602  5289 Extra Credit Bonus Stage: Collect 5 Golden Orbs
--   13584  5730 Asaad kills (Vortex Pinnacle): Asaad
--   13585  5731 Asaad kills (Heroic Vortex Pinnacle): Asaad

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (13566,13584,13585,13602,14485);
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(13566, 12, 0, 0, ''),
(14485, 12, 1, 0, ''),
(13602, 12, 1, 0, ''),
(13584, 12, 0, 0, ''),
(13585, 12, 1, 0, '');
