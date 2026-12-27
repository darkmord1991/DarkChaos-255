-- Undo of 2026_12_26_40_boss_immunities.sql (world database).
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` IN (41270, 41376, 41442, 41570, 42178, 42179, 42180, 43296, 47774, 47775, 47776, 49047, 49048, 49049, 49050, 49051, 49052, 49053, 49054, 49055, 49583, 49584, 49585, 51101, 51102, 51103, 51104, 51105, 51106, 51116, 51117, 51118) AND `CreatureImmunitiesId` = -361;
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` IN (41378, 42166, 49056, 49057, 49058, 49974, 49980, 49986) AND `CreatureImmunitiesId` = -286;
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` IN (109038, 109040, 109041, 1509038, 1509040, 1509041, 1609038, 1609040, 1609041, 1709038, 1709040, 1709041) AND `CreatureImmunitiesId` = -361;
