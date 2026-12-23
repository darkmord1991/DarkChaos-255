-- Revert of 08_world_bosses.sql: removes its rows, nothing else.

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (19136,19215,50291,50292);
