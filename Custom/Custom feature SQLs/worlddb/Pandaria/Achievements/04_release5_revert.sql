-- Revert of 04_release5.sql: removes its rows, nothing else.

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (19248,20062,21053,21060,21067,21074,21081,21088,21095,21102,50000);

DELETE FROM `achievement_reward` WHERE `ID` IN (7284);
