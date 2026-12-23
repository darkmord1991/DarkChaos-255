-- Revert of 17_dailies.sql: removes its rows, nothing else.

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (20440,20442,20443,20444,20445,20446,20447,20448,20449,20450,20451,20466);

DELETE FROM `achievement_reward` WHERE `ID` IN (7479, 8023);
