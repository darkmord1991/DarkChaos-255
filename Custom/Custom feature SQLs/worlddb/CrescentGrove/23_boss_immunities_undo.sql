-- Undo of 23_boss_immunities.sql (world database).
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` IN (4020001, 4020002) AND `CreatureImmunitiesId` = -361;
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` IN (4020005, 4020006, 4020007) AND `CreatureImmunitiesId` = -286;
