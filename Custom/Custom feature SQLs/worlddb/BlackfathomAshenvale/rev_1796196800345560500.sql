-- Keystones could never start in the custom dungeons 820 (Blackfathom Deeps (Ashenvale)) and 823 (Crescent Grove):
-- both are dc_mplus_dungeons rows, but neither had a Font of Power (700001). One each, beside the entrance on the
-- navmesh and facing the arriving group; Mythic only (spawnMask 4), like the other sixteen.
DELETE FROM `gameobject` WHERE `guid` IN (16530113, 16530114) AND `id` = 700001;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(16530113, 700001, 820, 0, 0, 4, 1, -153.4, 99.1, -40.9, 1.38841, 0, 0, 0.63977, 0.76856, 300, 0, 1, '', NULL, 'Font of Power - Blackfathom Deeps (Ashenvale)'),
(16530114, 700001, 823, 0, 0, 4, 1, 588.9, 92.8, 277.3, 2.35841, 0, 0, 0.9243, 0.38166, 300, 0, 1, '', NULL, 'Font of Power - Crescent Grove');
