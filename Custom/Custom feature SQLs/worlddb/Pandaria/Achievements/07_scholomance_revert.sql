-- Revert of 07_scholomance.sql: removes its rows, nothing else.

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (19263,50004);
