-- Emerald Sanctum (map 824): the rare Vethiss the Unwaking comes back (owner, 2026-12-26)
-- File 06 has this spawn, but it was missing in the live database, so the rare pool 300040 always gave Mother Rootwither. Now each raid
-- rolls one of the two again. Template, spells, texts and loot of Vethiss are all still there.
-- Order: after 19_trash_spawns.sql, which keeps the place free. Safe to run twice. Needs a restart of the worldserver.
-- Undo: 21_rare_vethiss_undo.sql

DELETE FROM `creature` WHERE `guid` = 16520010 AND `id` = 4030151;
INSERT INTO `creature`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
     `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`,
     `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`,
     `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
    (16520010, 4030151, 824, 0, 0, 7, 1, 0, 3146.000, 2967.000, 24.634, 2.2000, 604800, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'rare elite (pooled) - glade A');

DELETE FROM `pool_creature` WHERE `guid` = 16520010;
INSERT INTO `pool_creature` (`guid`, `pool_entry`, `chance`, `description`) VALUES
    (16520010, 300040, 0, 'Emerald Sanctum rare 1');
