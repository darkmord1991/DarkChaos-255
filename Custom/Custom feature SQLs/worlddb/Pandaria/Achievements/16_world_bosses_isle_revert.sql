-- Revert of 16_world_bosses_isle.sql: removes its rows, nothing else.

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (23742,23743,23744,23745,23746,50293,50294,50295,50296,50297);
