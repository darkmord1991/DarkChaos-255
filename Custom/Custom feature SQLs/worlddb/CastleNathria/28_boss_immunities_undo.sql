-- Undo of 28_boss_immunities.sql (world database).
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` IN (164261, 164406, 164407, 165066, 165521, 165759, 166644, 166970, 166971, 167406, 168112, 168113) AND `CreatureImmunitiesId` = -361;
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` = 166969 AND `CreatureImmunitiesId` = -286;
