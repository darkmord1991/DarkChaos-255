-- Gilneas City (map 815): takes 10_side_boss_health.sql back. For acore_world.
UPDATE `creature_template` SET `HealthModifier` = 10 WHERE `entry` = 5840003;
UPDATE `creature_template` SET `HealthModifier` = 11 WHERE `entry` IN (5840004, 5840005, 5840006);
