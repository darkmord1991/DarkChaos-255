-- Lost City of the Tol'vir (map 755): undo 14_achievements.sql

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (13572,13586,13587,14488,15993,62964);
