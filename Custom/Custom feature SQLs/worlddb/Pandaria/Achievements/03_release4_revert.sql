-- Revert of 03_release4.sql: removes its rows, nothing else.

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (19252,21052,21059,21066,21073,21080,21087,21094,21101,50001);
