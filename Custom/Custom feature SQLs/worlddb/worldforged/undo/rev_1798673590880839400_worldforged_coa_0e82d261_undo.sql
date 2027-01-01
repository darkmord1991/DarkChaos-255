-- Undo of rev_1798673590880839400_worldforged_coa_0e82d261.sql: the 21 spawns and 2 templates as they were before.
-- It lies in its own folder because the generator replays every .sql file of the folder above as shipped.

REPLACE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(5000082, 3, 200103, 'Heavy Fur', '', '', '', 1, 1689, 5000082, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 'go_dc_worldforged_pickup', 0),
(5000562, 3, 63519, 'Elven Necklace', '', '', '', 1, 1689, 5000562, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 'go_dc_worldforged_pickup', 0);

DELETE FROM `gameobject` WHERE `guid` IN (6900011, 6900017, 6900022, 6900026, 6900031, 6900033, 6900035, 6900036, 6900048, 6900193, 6900242, 6900308, 6900330, 6900384, 6900394, 6900538, 6900618, 6900643, 6900671, 6900672, 6900694) AND `id` BETWEEN 5000001 AND 5000999;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(6900011, 5000078, 750, 4926, 16552, 1, 1, 6175.95, -4091.93, 758.743, 4.30611, 0, 0, 0.835223, -0.549912, 0, 0, 1, '', 0, 'Worldforged: Climbing Pick (Winterspring, CoA guid 6941419)'),
(6900017, 5000096, 750, 4926, 16565, 1, 1, 5693.2, -4505, 764.689, 2.65947, 0, 0, 0.971085, 0.238733, 0, 0, 1, '', 0, 'Worldforged: Dun Mandarr Crate (Winterspring, CoA guid 6941706)'),
(6900022, 5000087, 750, 4926, 16542, 1, 1, 8064, -3866, 689.001, 2.91212, 0, 0, 0.993425, 0.114485, 0, 0, 1, '', 0, 'Worldforged: Frostsaber Halberd (Winterspring, CoA guid 6941756)'),
(6900026, 5000089, 750, 4926, 4926, 1, 1, 7117.63, -4666.49, 640.851, 4.97386, 0, 0, 0.608892, -0.793253, 0, 0, 1, '', 0, 'Worldforged: Owlbeast Corpse (Winterspring, CoA guid 6941842)'),
(6900031, 5000085, 750, 4926, 16550, 1, 1, 7097.17, -3817.95, 735.169, 3.72139, 0, 0, 0.958273, -0.285855, 0, 0, 1, '', 0, 'Worldforged: Night Elf Crate (Winterspring, CoA guid 6941919)'),
(6900033, 5000069, 750, 4926, 4926, 1, 1, 7491.7, -4434, 671.091, 5.30997, 0, 0, 0.46763, -0.883924, 0, 0, 1, '', 0, 'Worldforged: Gnomish Chest (Winterspring, CoA guid 6941992)'),
(6900035, 5000080, 750, 4926, 4926, 1, 1, 6309.9, -2440.3, 556.042, 2.96322, 0, 0, 0.996026, 0.089068, 0, 0, 1, '', 0, 'Worldforged: Expedition Satchel (Winterspring, CoA guid 6942077)'),
(6900036, 5000086, 750, 4926, 16542, 1, 1, 7691, -3920.7, 696.614, 0.1665, 0, 0, 0.083154, 0.996537, 0, 0, 1, '', 0, 'Worldforged: Dwarven Rifle (Winterspring, CoA guid 6942209)'),
(6900048, 5000082, 750, 4926, 16550, 1, 1, 7247.735, -4054.9, 715.237, 1.26048, 0, 0, 0.589339, 0.807886, 0, 0, 1, '', 0, 'Worldforged: Heavy Fur (Winterspring, CoA guid 6942437)'),
(6900193, 5000262, 750, 4931, 16469, 1, 1, 2558.3, -1240.7, 124.981, 3.63383, 0, 0, 0.969865, -0.243641, 0, 0, 1, '', 0, 'Worldforged: Gift of Malorne (Ashenvale, CoA guid 6941946)'),
(6900242, 5000028, 751, 4924, 16737, 1, 1, 2521.3, -4786.2, 107.874, 4.70677, 0, 0, 0.709091, -0.705117, 0, 0, 1, '', 0, 'Worldforged: Broken Box of War Supplies (Eastern Plaguelands, CoA guid 6940324)'),
(6900308, 5000323, 751, 4932, 4932, 1, 1, 2305.6, -2077.4, 229.015, 2.48656, 0, 0, 0.946844, 0.321692, 0, 0, 1, '', 0, 'Worldforged: Maddening Satchel (Western Plaguelands, CoA guid 6940729)'),
(6900330, 5000293, 751, 4932, 16629, 1, 1, 1793.7, -1233.1, 60.256, 5.09998, 0, 0, 0.557692, -0.830048, 0, 0, 1, '', 0, 'Worldforged: Sticky Sabatons (Western Plaguelands, CoA guid 6941145)'),
(6900384, 5000399, 751, 4935, 16699, 1, 1, 1185.97, 1050.44, 34.46, 4.78907, 0.67851, -0.732641, 0.03635, -0.03925, 0, 0, 1, '', 0, 'Worldforged: Old Crossbow (Silverpine Forest, CoA guid 6940542)'),
(6900394, 5000385, 751, 4935, 16639, 1, 1, 147.15, 1519.89, 115.292, 1.46367, 0, 0, 0.668236, 0.743949, 0, 0, 1, '', 0, 'Worldforged: Ravenclaw Bone Necklace (Silverpine Forest, CoA guid 6940933)'),
(6900538, 5000562, 751, 4937, 16684, 1, 1, 234.3, -2864.8, 111.738, 0, 0, 0, 0, 1, 0, 0, 1, '', 0, 'Worldforged: Elven Necklace (The Hinterlands, CoA guid 6940422)'),
(6900618, 5000598, 751, 4938, 16675, 1, 1, -1573.5, -1911.8, 47.338, 2.19928, 0, 0, 0.891044, 0.453917, 0, 0, 1, '', 0, 'Worldforged: Caretaker''s Burden (Arathi Highlands, CoA guid 6940218)'),
(6900643, 5000601, 751, 4938, 16675, 1, 1, -1693, -1838, 81.879, 4.23686, 0, 0, 0.853759, -0.520668, 0, 0, 1, '', 0, 'Worldforged: Thief''s Stash (Arathi Highlands, CoA guid 6940779)'),
(6900671, 5000597, 751, 4938, 16675, 1, 1, -1548.8, -1661.2, 75.404, 1.24076, 0, 0, 0.581344, 0.813658, 0, 0, 1, '', 0, 'Worldforged: Stormguard (Arathi Highlands, CoA guid 6941170)'),
(6900672, 5000596, 751, 4938, 16675, 1, 1, -1596.5, -1833.7, 69.347, 0.89954, 0, 0, 0.434758, 0.900547, 0, 0, 1, '', 0, 'Worldforged: Syndicate Spell Tome (Arathi Highlands, CoA guid 6941171)'),
(6900694, 5000684, 751, 4932, 16744, 1, 1, 1245.3, -3030.72, 58.852, 0, 0, 0, 0, 1, 0, 0, 1, '', 0, 'Worldforged: Brambleblade Blade (Western Plaguelands, CoA guid 6970047)');
