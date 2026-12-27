-- Crescent Grove (map 823): two bosses and two rares stood under the floor (owner, 2026-12-26)
-- The old heights were those of the terrain, but these four stand in ruins with a floor of their own above it. The new places are
-- measured on the server's map files and connected to the entrance on the path mesh.
-- Order: any time, it does not depend on 18 and 19. Safe to run twice. A new run of 06 brings the old places back.
-- Needs a restart of the worldserver. Undo: 21_boss_positions_undo.sql

-- High Priestess A'lathea: 4.4 yd under the dais. The top of the dais is missing in the path mesh, she could not walk to anybody from
-- there. She stands in front of it now, on the terrace around the moonwell
UPDATE `creature` SET `position_x` = -291.7, `position_y` = -301.2, `position_z` = 292.85 WHERE `guid` = 16510004 AND `id` = 4020005;
-- Master Raxxieth: 1.8 yd under the floor of the ruin and half in a wall. 6 yd further into the room
UPDATE `creature` SET `position_x` = -710.3, `position_y` = -202.4, `position_z` = 336.83 WHERE `guid` = 16510006 AND `id` = 4020007;
-- Sister Nightbloom: inside a block of the ruin. 3 yd beside it
UPDATE `creature` SET `position_x` = -643, `position_y` = -225, `position_z` = 334.18 WHERE `guid` = 16510011 AND `id` = 4020152;
-- Xar'thek the Whisperer: same place, 1.7 yd higher
UPDATE `creature` SET `position_x` = 186.6, `position_y` = -6.4, `position_z` = 237.49 WHERE `guid` = 16510012 AND `id` = 4020153;
