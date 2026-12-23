-- Revert of 02_release3.sql: removes its rows, nothing else.

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (19243,19697,21051,21058,21065,21072,21079,21086,21093,21100,50309);
