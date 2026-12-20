-- Throne of the Four Winds (map 754): undo 14_achievements.sql

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (13581,13601,14097,14146,15699,15700,16011,16012);
