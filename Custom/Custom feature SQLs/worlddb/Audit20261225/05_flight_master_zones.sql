-- Three Pandaria spawns whose stored zone contradicts the terrain they stand on. The server uses the stored zone to
-- choose the map page of a flight master, inn or mailbox pin (dc_addon_mappois.cpp, 2026-12-25).
--   Mai of the Wall, Serpent's Spine: Vale of Eternal Blossoms (5840), not Dread Wastes.
--   Tiper Windman and the mailbox beside him, Terrace of Gurthan: Dread Wastes (6138), not Vale of Eternal Blossoms.
-- Can be run again. Read at a server start. Undo: 05_flight_master_zones_revert.sql

UPDATE `creature` SET `zoneId` = 5840 WHERE `guid` = 3874002 AND `id` = 63497 AND `zoneId` = 6138;
UPDATE `creature` SET `zoneId` = 6138 WHERE `guid` = 4426804 AND `id` = 65865 AND `zoneId` = 5840;
UPDATE `gameobject` SET `zoneId` = 6138 WHERE `guid` = 4446576 AND `id` = 220068 AND `zoneId` = 5840;
