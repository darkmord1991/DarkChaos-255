-- Shadowfang Keep (map 825): takes 28_boss_immunities.sql back. For acore_world.
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` IN (5003887, 5004278, 5036272, 5036296, 5036565, 5046962, 5046963, 5046964, 5049708, 5049709, 5049710, 5049711, 5049712, 5061969, 5061971);
