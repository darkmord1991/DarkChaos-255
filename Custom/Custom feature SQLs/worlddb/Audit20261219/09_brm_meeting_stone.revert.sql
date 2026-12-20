-- Audit20261219 09 revert: puts the Blackrock Caverns meeting stone 310009 back next to the LBRS stone (map 753).
DELETE FROM `gameobject` WHERE `guid` = 14124607;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`,
    `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`,
    `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(14124607,310009,753,16926,16926,1,1,-7626.45,-1226.38,231.997,1.45029,0,0,0.663244,0.748403,120,0,1,'',0,
    'SGBS-Nel 124607 phase 1');
