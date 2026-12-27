-- The Poisoned Mind in one flight, and four quests of Darkshore with old levels (2026-12-26)
--
-- 1. The Poisoned Mind (31211) and its daily Dark Skies (31216): one flight with Xaril's Klaxxi Flyer counted only about 190 of the 200 mantid,
--    so everybody had to fly twice. The counter now runs every 0.2 seconds instead of every 0.3.
-- 2. Four quests on map 750 still had their old levels 12 and 17 between 88 quests for level 78 and up: the three spirits of The Ritual Bond
--    (13569) and The Waking Nightmare. Because of that bots never took them, and none ever finished The Ritual Bond.
--
-- Run any time, works from the next server start. Can be run twice. Way back: 11_flight_and_spirits_revert.sql

-- The flight counter
UPDATE `smart_scripts` SET `action_param2` = 200, `action_param3` = 200, `action_param4` = 200, `action_param5` = 200
WHERE `entryorguid` = 6367500 AND `source_type` = 9 AND `id` = 3 AND `link` = 0 AND `action_type` = 67;

-- Spirit of the Stag, Spirit of the Moonstalker, Spirit of the Thistle Bear, The Waking Nightmare: levels like their neighbours
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78 WHERE `ID` IN (13567, 13568, 13587, 13597);

-- Quest levels are kept by the client, so it has to ask again
UPDATE `version` SET `cache_id` = `cache_id` + 1;
