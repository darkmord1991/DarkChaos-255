-- Undo of 2026_12_25_30_cathedral_boss_health.sql: the health and the timers before it
-- For the database acore_world. Can be run again. Takes effect at the next restart.

UPDATE `creature_template` SET `HealthModifier` = 106.3584 WHERE `entry` = 117194 AND `HealthModifier` BETWEEN 132.948 - 0.01 AND 132.948 + 0.01; -- Thrashbite the Scornful
UPDATE `creature_template` SET `HealthModifier` = 99.658699 WHERE `entry` = 116944 AND `HealthModifier` BETWEEN 121.535 - 0.01 AND 121.535 + 0.01; -- Mephistroth

UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 230 WHERE `map_id` = 1677 AND `boss_extra_seconds` = 260; -- Cathedral of Eternal Night
