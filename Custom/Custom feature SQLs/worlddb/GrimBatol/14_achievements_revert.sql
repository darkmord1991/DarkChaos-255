-- Grim Batol (map 670): undo 14_achievements.sql

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (13529,13590,13591,14486);
