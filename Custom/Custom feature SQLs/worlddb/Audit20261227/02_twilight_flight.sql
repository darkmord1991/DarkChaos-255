-- Deepholm: "The Twilight Flight" (26831) can be finished (2026-12-27).
--
-- Defeat Zoltrik Drakebane: the quest asks for the Zoltrik of the duel in the air (44135), and nothing ever brings him in. The
-- Zoltrik at the end of the Twilight Precipice (42918), where the marker is, gives up at 70 percent health and flees on his drake.
-- Beating him there now counts for every player within 50 yards. Terrath, who takes the quest, stands next to him.
--
UPDATE `smart_scripts` SET `link` = 21 WHERE (`entryorguid` = 42918) AND (`source_type` = 0) AND (`id` = 10);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 42918) AND (`source_type` = 0) AND (`id` = 21);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(42918, 0, 21, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 44135, 0, 0, 0, 0, 0, 18, 50, 0, 0, 0, 0, 0, 0, 0, 'Zoltrik Drakebane - Linked - Quest Credit The Twilight Flight for the Players around');
