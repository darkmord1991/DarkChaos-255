-- 105056 Shy-Rotam (map 750): this row makes the core set the quest's event flag again at every start, so the kill
-- alone never finishes the quest. The row of the stock quest 5056 stays.
DELETE FROM `event_scripts` WHERE `id` = 4975 AND `command` = 7 AND `datalong` = 105056;
