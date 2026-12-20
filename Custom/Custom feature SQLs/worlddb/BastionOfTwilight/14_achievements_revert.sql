-- The Bastion of Twilight (map 671): undo 14_achievements.sql

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (13576,13577,13578,13579,13592,13593,13599,14007,14008,
    14009,15695,15696,15701,15702);
