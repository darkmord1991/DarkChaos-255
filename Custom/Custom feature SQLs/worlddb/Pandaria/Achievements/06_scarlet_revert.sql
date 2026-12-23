-- Revert of 06_scarlet.sql: removes its rows, nothing else.

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (19269,20063,50002,50003,50311);
