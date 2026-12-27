-- The round of Bile-O-Tron 800 (2026-12-26)
--
-- Blackwing Descent, fight against Chimaeron: Bile-O-Tron should walk its round through the room, but the path was missing. It stood still,
-- and the server wrote an error into the log at every try. Points from the database of the old game.
--
-- Run any time, works from the next server start. Can be run twice. Way back: 09_bile_o_tron_path_revert.sql

DELETE FROM `waypoint_data` WHERE `id` = 4441800;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`, `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(4441800, 1, -135.795, 15.569, 73.165, NULL, 0, 0, 0, 0, 0, 100, 0),
(4441800, 2, -129.176, -10.488, 73.079, NULL, 0, 0, 0, 0, 0, 100, 0),
(4441800, 3, -106.186, -18.533, 72.798, NULL, 0, 0, 0, 0, 0, 100, 0),
(4441800, 4, -77.951, 0.702, 73.093, NULL, 0, 0, 0, 0, 0, 100, 0),
(4441800, 5, -77.466, 31.038, 73.177, NULL, 0, 0, 0, 0, 0, 100, 0),
(4441800, 6, -120.426, 34.491, 72.057, NULL, 0, 0, 0, 0, 0, 100, 0);
