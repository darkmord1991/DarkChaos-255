-- DarkChaos: Deepholm in the 120-130 band - mining and herb nodes, skinning
--
-- GATHERING. Deepholm has had no gathering node since 2026-11-14: Plaguelands rev_1794644409048187800 removed the
-- stock Cata node spawns server-wide and kept them in dc_backup_20261114_cata_node_{gameobject,pool_gameobject,
-- pool_template}. Deepholm's 679 spawns are still there (map 646). They come back on their own spots, guids and
-- pools, with the server's band node templates in place of the Cata ones:
--   ore spots   98 pools of 4 alternatives, 1 up at a time (guids 9708380-9709634, pools 9450026-9450123)
--               Obsidium 202736 (45 %)        -> 3802737 Pyrite Deposit         lock 2103
--               Rich Obsidium 202739 (20 %)   -> 3802740 Rich Pyrite Deposit    lock 2104
--               Elementium 202738 (28 %),
--               Rich Elementium 202741 (7 %)  -> 3802741 Rich Elementium Vein   lock 2102
--   herbs       Heartblossom 202750: 217 spots, pool 9450006, 54 up - even guids 3802750 Heartblossom,
--               odd guids 3802751 Twilight Jasmine
--               Cinderbloom 202747: 70 spots, pool 9450020, 17 up -> 3802751 Twilight Jasmine
-- zoneId is written as 4922 (Deepholm): the playerbots' gather routes (GatherNodeMgr::Load) skip a node on a
-- non-continent map whose spawn row has no zoneId, and the backup rows carry 0.
-- Position, rotation, respawn (900 s), phase and spawn mask are the backup's. These are the nodes map 750's
-- 113-130 zones already use (Hyjal, the Molten Front), so loot and skill come from there. Checked 2026-12-06: none
-- of the guids or pool entries is in use, and no pool_pool row links them.
--
-- SKINNING. Ten Deepholm creature types were skinnable in Cata and have no skinloot here (Neltharion has it, the
-- other dumps do not). They get the band's skinning tables of map 750:
--   beasts     42543 Crystal Gorged Basilisk, 43181 Shalehide Basilisk, 43339 Gorgonite,
--              43981 Jadecrest Basilisk                                                         -> 360002
--   dragonkin  42522 Stone Drake, 42824 / 44189 Twilight Pyremaw, 43966 Twilight Dragonspawn,
--              43967 Twilight Scalesister, 43971 Stonescale Drake                               -> 360003
-- At their new levels (rev ...019) they need skinning 525-555.
--
-- Revert: band120_revert_1796500000000000029.sql (the old skinloot is in rev ...019's dc_band120_snap).
-- Apply to acore_world, then restart the worldserver. Pools are read at startup.

-- 1. pools
DELETE FROM `pool_template` WHERE `entry` IN (9450006, 9450020) OR `entry` BETWEEN 9450026 AND 9450123;
INSERT INTO `pool_template` (`entry`, `max_limit`, `description`)
SELECT `b`.`entry`, `b`.`max_limit`, `b`.`description`
FROM `dc_backup_20261114_cata_node_pool_template` AS `b`
WHERE `b`.`entry` IN (SELECT `p`.`pool_entry` FROM `dc_backup_20261114_cata_node_pool_gameobject` AS `p`
    JOIN `dc_backup_20261114_cata_node_gameobject` AS `g` ON `g`.`guid` = `p`.`guid` WHERE `g`.`map` = 646);

-- 2. the node spawns, on the band templates
-- (every band node template, guids of the restored range only)
DELETE FROM `gameobject` WHERE `guid` BETWEEN 9708380 AND 9711583 AND `id` IN (3802737, 3802740, 3802741);
DELETE FROM `gameobject` WHERE `guid` BETWEEN 9708380 AND 9711583 AND `id` IN (3802750, 3802751);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`,
    `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`,
    `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`)
SELECT `b`.`guid`,
    CASE `b`.`id`
        WHEN 202736 THEN 3802737
        WHEN 202739 THEN 3802740
        WHEN 202738 THEN 3802741
        WHEN 202741 THEN 3802741
        WHEN 202747 THEN 3802751
        ELSE IF(`b`.`guid` % 2 = 0, 3802750, 3802751)
    END,
    `b`.`map`, 4922, `b`.`areaId`, `b`.`spawnMask`, `b`.`phaseMask`, `b`.`position_x`, `b`.`position_y`,
    `b`.`position_z`, `b`.`orientation`, `b`.`rotation0`, `b`.`rotation1`, `b`.`rotation2`, `b`.`rotation3`,
    `b`.`spawntimesecs`, `b`.`animprogress`, `b`.`state`, '', `b`.`VerifiedBuild`,
    CONCAT('Deepholm band node, Cata spot of ', `b`.`id`)
FROM `dc_backup_20261114_cata_node_gameobject` AS `b`
WHERE `b`.`map` = 646
  AND `b`.`id` IN (202736, 202738, 202739, 202741, 202747, 202750);

-- 3. pool membership
DELETE FROM `pool_gameobject` WHERE `pool_entry` IN (9450006, 9450020) OR `pool_entry` BETWEEN 9450026 AND 9450123;
INSERT INTO `pool_gameobject` (`guid`, `pool_entry`, `chance`, `description`)
SELECT `p`.`guid`, `p`.`pool_entry`, `p`.`chance`, `p`.`description`
FROM `dc_backup_20261114_cata_node_pool_gameobject` AS `p`
JOIN `dc_backup_20261114_cata_node_gameobject` AS `b` ON `b`.`guid` = `p`.`guid`
WHERE `b`.`map` = 646
  AND `b`.`id` IN (202736, 202738, 202739, 202741, 202747, 202750);

-- 4. skinning
UPDATE `creature_template` SET `skinloot` = 360002 WHERE `entry` IN (42543, 43181, 43339, 43981);
UPDATE `creature_template` SET `skinloot` = 360003 WHERE `entry` IN (42522, 42824, 43966, 43967, 43971, 44189);

-- Verify after apply (expect 98 Pyrite, 98 Rich Pyrite, 196 Rich Elementium, 108 Heartblossom, 179 Twilight
-- Jasmine; 679 pool members in 100 pools):
--   SELECT id, COUNT(*) FROM gameobject WHERE map = 646 AND guid BETWEEN 9708380 AND 9711583 GROUP BY id;
--   SELECT COUNT(*) FROM pool_gameobject p JOIN gameobject g ON g.guid = p.guid WHERE g.map = 646;
