-- Halls of Origination (map 644): achievement criteria data for the Cataclysm achievements
--
-- The achievements, their criteria and the Cataclysm Dungeon / Raid categories are client DBC rows
-- (Achievement.dbc, Achievement_Criteria.dbc, Achievement_Category.dbc, appended 2026-12-17). A kill or
-- spell-target criterion only counts when it has a row here (type 12 = map difficulty: 0 normal, 1 heroic,
-- 2 / 3 heroic 10 / 25; type 20 = map id; type 11 = an AchievementCriteriaScript in the DC scripts).
-- Undo: 14_achievements_revert.sql.

-- Criteria (id, achievement, criterion):
--   13536  4841 Halls of Origination: Rajh
--   14487  5065 Heroic: Halls of Origination: Rajh
--   15989  5294 Straw That Broke the Camel's Back: Earthrager Ptah
--   63601  5296 Faster Than the Speed of Light: Complete the Vault of Lights within 5 minutes
--   13588  5734 Rajh kills (Halls of Origination): Rajh
--   13589  5735 Rajh kills (Heroic Halls of Origination): Rajh

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (13536,13588,13589,14487,15989,63601);
INSERT INTO `achievement_criteria_data` (`criteria_id`, `type`, `value1`, `value2`, `ScriptName`) VALUES
(13536, 12, 0, 0, ''),
(14487, 12, 1, 0, ''),
(15989, 11, 0, 0, 'achievement_straw_broke_camels_back'),
(15989, 12, 1, 0, ''),
(63601, 12, 1, 0, ''),
(13588, 12, 0, 0, ''),
(13589, 12, 1, 0, '');
