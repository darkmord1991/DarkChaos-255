-- DarkChaos: Twilight Highlands - revert of 24_morghor_yell.sql (the value from 08_smartai.sql, read from
-- acore_world on 2026-12-14). Takes effect after `.reload smart_scripts` or a worldserver restart.

UPDATE `smart_scripts` SET `target_type` = 7
WHERE `entryorguid` = 4318900 AND `source_type` = 9 AND `id` = 0 AND `action_type` = 1;
