-- Undo of 2026_12_26_32_level255_rewards.sql: the 13 dungeons as they were (no rewards of their own, no keystones)
-- For the database acore_world. Can be run again. Takes effect at the next restart.

DELETE FROM `dc_vault_loot_table` WHERE `source` LIKE 'Level 255 %';
DELETE FROM `dc_heroic_loot_pool` WHERE `source` LIKE 'Level 255 %';
UPDATE `dc_dungeon_mythic_profile` SET `reward_band` = 0, `loot_ilvl` = 821 WHERE `map_id` IN (1456,1458,1466,1477,1492,1493,1501,1516,1544,1571,1651,1677,1753);
DELETE FROM `dc_mplus_reward_band` WHERE `band_id` IN (2,3);
DELETE FROM `dc_dungeon_setup` WHERE `map_id` IN (1456,1458,1466,1477,1492,1493,1501,1516,1544,1571,1651,1677,1753);
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` IN (1456,1458,1466,1477,1492,1493,1501,1516,1544,1571,1651,1677,1753);
UPDATE `dc_mplus_dungeons` SET `season_enabled` = 0 WHERE `dungeon_id` IN (1456,1458,1466,1477,1492,1493,1501,1516,1571,1677,1753);

DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1544,1651);
INSERT INTO `dc_mplus_dungeons` (`dungeon_id`, `dungeon_name`, `short_name`, `min_level`, `base_timer`, `trash_count`, `boss_count`, `difficulty_rating`, `season_enabled`, `teleport_x`, `teleport_y`, `teleport_z`, `teleport_o`, `icon_path`) VALUES
(1544,'Violet Hold','AVH',255,2100,0,8,2,0,4581.61,3993.07,83.4876,1.1311,NULL),
(1651,'Return to Karazhan','KARA',255,3600,0,9,3,0,-11049.8,-1980.71,101.89,2.1125,NULL);
DELETE FROM `gameobject` WHERE `id` = 700001 AND `guid` IN (6820314,6820316);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(6820314,700001,1544,4,1,4585.015,4000.309,83.419,1.1311,0,0,0.535880,0.844294,300,0,1,'Font of Power - Violet Hold (Legion)'),
(6820316,700001,1651,4,1,-11053.925,-1973.855,103.130,2.1125,0,0,0.870516,0.492140,300,0,1,'Font of Power - Return to Karazhan');
