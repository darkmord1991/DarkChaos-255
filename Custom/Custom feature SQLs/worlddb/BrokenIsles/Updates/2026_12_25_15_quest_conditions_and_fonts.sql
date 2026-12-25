-- Three creatures handed out their quest again to players who already had it (this crashed the server on 2026-12-25 at 01:01); Mythic+ keys can be used in the 13 dungeons of the Broken Isles
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- A quest given by a creature's death goes only to those who do not have it and never handed it in (condition type 14)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 91202 AND `SourceId` = 0 AND `ConditionTypeOrReference` = 14 AND `ConditionValue1` = 38337;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 108327 AND `SourceId` = 0 AND `ConditionTypeOrReference` = 14 AND `ConditionValue1` = 42786;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 62767 AND `SourceId` = 0 AND `ConditionTypeOrReference` = 14 AND `ConditionValue1` = 31083;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 2, 91202, 0, 0, 14, 0, 38337, 0, 0, 0, 0, 0, '', 'Stormwing Drake: gives the quest Built to Scale only to those who never had it'),
(22, 1, 108327, 0, 0, 14, 0, 42786, 0, 0, 0, 0, 0, '', 'Undulating Boneslime: gives the quest Grotesque Remains only to those who never had it'),
(22, 1, 62767, 0, 0, 14, 0, 31083, 0, 0, 0, 0, 0, '', 'Gokk''lok: gives the quest Promises of Gold only to those who never had it');

-- The Font of Power, where a Mythic+ key is used: some yards inside each entrance, only in the Mythic version. Without it every key ended after five seconds
DELETE FROM `gameobject` WHERE `guid` BETWEEN 6820306 AND 6820318 AND `id` = 700001;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(6820306, 700001, 1456, 0, 0, 4, 1, -3907.358, 4536.715, 85.209, 5.7732, 0, 0, 0.252238, -0.967665, 300, 0, 1, 'Font of Power - Eye of Azshara'),
(6820307, 700001, 1458, 0, 0, 4, 1, 2967.797, 993.813, 370.657, 2.6760, 0, 0, 0.973025, 0.230699, 300, 0, 1, 'Font of Power - Neltharion''s Lair'),
(6820308, 700001, 1466, 0, 0, 4, 1, 3239.984, 1828.442, 235.249, 3.1738, 0, 0, 0.999870, -0.016103, 300, 0, 1, 'Font of Power - Darkheart Thicket'),
(6820309, 700001, 1477, 0, 0, 4, 1, 3793.210, 529.162, 603.279, 3.1311, 0, 0, 0.999986, 0.005246, 300, 0, 1, 'Font of Power - Halls of Valor'),
(6820310, 700001, 1492, 0, 0, 4, 1, 7192.081, 7317.153, 23.487, 6.0540, 0, 0, 0.114342, -0.993441, 300, 0, 1, 'Font of Power - Maw of Souls'),
(6820311, 700001, 1493, 0, 0, 4, 1, 4181.669, -754.914, 269.621, 1.5798, 0, 0, 0.710283, 0.703916, 300, 0, 1, 'Font of Power - Vault of the Wardens'),
(6820312, 700001, 1501, 0, 0, 4, 1, 3476.427, 7644.084, -9.476, 3.3462, 0, 0, 0.994772, -0.102125, 300, 0, 1, 'Font of Power - Black Rook Hold'),
(6820313, 700001, 1516, 0, 0, 4, 1, 3507.749, 4805.751, 590.128, 3.0951, 0, 0, 0.999730, 0.023244, 300, 0, 1, 'Font of Power - The Arcway'),
(6820314, 700001, 1544, 0, 0, 4, 1, 4585.015, 4000.309, 83.419, 1.1311, 0, 0, 0.535880, 0.844294, 300, 0, 1, 'Font of Power - Violet Hold (Legion)'),
(6820315, 700001, 1571, 0, 0, 4, 1, 1014.446, 3811.687, 3.053, 4.5080, 0, 0, 0.775554, -0.631281, 300, 0, 1, 'Font of Power - Court of Stars'),
(6820316, 700001, 1651, 0, 0, 4, 1, -11053.925, -1973.855, 103.130, 2.1125, 0, 0, 0.870516, 0.492140, 300, 0, 1, 'Font of Power - Return to Karazhan'),
(6820317, 700001, 1677, 0, 0, 4, 1, -676.247, 2527.804, 332.343, 6.2700, 0, 0, 0.006593, -0.999978, 300, 0, 1, 'Font of Power - Cathedral of Eternal Night'),
(6820318, 700001, 1753, 0, 0, 4, 1, 5432.371, 10816.514, 20.424, 6.0836, 0, 0, 0.099627, -0.995025, 300, 0, 1, 'Font of Power - Seat of the Triumvirate');
