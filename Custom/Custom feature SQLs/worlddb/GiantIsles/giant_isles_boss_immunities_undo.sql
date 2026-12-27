-- Undo of giant_isles_boss_immunities.sql (world database).
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` IN (400100, 400101) AND `CreatureImmunitiesId` = -361;
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` = 400102 AND `CreatureImmunitiesId` = -286;
