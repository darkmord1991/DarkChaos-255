-- Way back for 11_flight_and_spirits.sql

UPDATE `smart_scripts` SET `action_param2` = 300, `action_param3` = 300, `action_param4` = 300, `action_param5` = 300
WHERE `entryorguid` = 6367500 AND `source_type` = 9 AND `id` = 3 AND `link` = 0 AND `action_type` = 67;

UPDATE `quest_template` SET `QuestLevel` = 12, `MinLevel` = 10 WHERE `ID` IN (13567, 13568, 13597);

UPDATE `quest_template` SET `QuestLevel` = 17, `MinLevel` = 13 WHERE `ID` = 13587;

UPDATE `version` SET `cache_id` = `cache_id` + 1;
