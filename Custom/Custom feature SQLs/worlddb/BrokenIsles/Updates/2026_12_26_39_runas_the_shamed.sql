-- Broken Isles, Azsuna: quest 37957 Runas the Shamed (world database). Takes effect at the next server start.
-- Only the last attacker got a Runas to lead home, one for every enemy Runas had, and those never left. The credit for the fight reached 15 yards.

-- The credit for the fight reaches 40 yards.
UPDATE `smart_scripts` SET `target_param1` = 40 WHERE `entryorguid` = 9037200 AND `source_type` = 9 AND `id` = 2 AND `action_type` = 33;
-- Every player within 40 yards calls a Runas of their own.
UPDATE `smart_scripts` SET `action_type` = 85, `action_param2` = 2, `target_type` = 18, `target_param1` = 40 WHERE `entryorguid` = 9037200 AND `source_type` = 9 AND `id` = 3 AND `action_param1` = 180066;
-- He leaves at once when the player is not on the quest, and after ten minutes in any case.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 90476 AND `source_type` = 0 AND `id` IN (5, 6);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(90476, 0, 5, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 41, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Runas the Shamed - On Just Summoned - Despawn (No Quest \'Runas the Shamed\')'),
(90476, 0, 6, 0, 60, 0, 100, 0, 600000, 600000, 600000, 600000, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Runas the Shamed - After 10 Minutes - Despawn');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 6 AND `SourceEntry` = 90476 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 6, 90476, 0, 0, 9, 0, 37957, 0, 0, 1, 0, 0, '', 'Runas the Shamed - despawn when the summoner is not on quest Runas the Shamed');
