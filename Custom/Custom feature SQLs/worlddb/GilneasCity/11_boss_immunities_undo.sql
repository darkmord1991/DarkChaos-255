-- Gilneas City (map 815): takes 11_boss_immunities.sql back. For acore_world.
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` IN (5840003, 5840004, 5840005, 5840006, 5840007);
