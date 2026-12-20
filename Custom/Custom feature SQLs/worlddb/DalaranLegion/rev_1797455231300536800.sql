-- Guild house (map 1409) copies of Olisarra the Kind (28706) and Josie Birch (29640).
-- Upstream 2026_12_13_02 (#28769) deletes waypoint scripts 1038/1079 and gives both entries SmartAI
-- First Aid casts keyed to their Dalaran paths 990290/1147810. The guild-house spawns 9267278 and
-- 9283030 walk their own paths 53708421/53865941, so they get the same casts keyed to those paths.
-- Apply AFTER 2026_12_13_02: that update deletes every source_type 0 row of both entries.
UPDATE `waypoint_data` SET `action` = 0 WHERE `id` = 53708421 AND `point` = 3;
UPDATE `waypoint_data` SET `action` = 0 WHERE `id` = 53865941 AND `point` = 8;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` = 28706 AND `id` = 1) OR (`entryorguid` = 29640 AND `id` = 2));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(28706, 0, 1, 0, 108, 0, 100, 0, 3, 53708421, 0, 0, 0, 0, 11, 746, 0, 0, 0, 0, 0, 19, 32652, 5, 0, 0, 0, 0, 0, 0, 'Olisarra the Kind - On Waypoint 3 Reached (guild house path) - Cast First Aid on Wounded Dalaran Watcher'),
(29640, 0, 2, 0, 108, 0, 100, 0, 8, 53865941, 0, 0, 0, 0, 11, 746, 0, 0, 0, 0, 0, 19, 32650, 5, 0, 0, 0, 0, 0, 0, 'Josie Birch - On Waypoint 8 Reached (guild house path) - Cast First Aid on Wounded Dalaran Protector');
