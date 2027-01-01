-- Scarlet Commander Mograine (3976): every aggro set his health floor of 1 again. The floor belongs to his first death
-- only, and he loses it when he is back on his feet. An aggro after that left him unkillable. Now it is set once per
-- fight: a reset of the encounter arms it again.
-- From Conquest of Azeroth a713df62ae (issue #16543). Undo: 01_mograine_dies_after_resurrection_undo.sql
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3976 AND `source_type` = 0 AND `id` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3976, 0, 9, 10, 4, 0, 100, 1, 0, 0, 0, 0, 0, 0, 42, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Scarlet Commander Mograine - On Aggro - Set Invincibility Hp 1 (No Repeat)');
