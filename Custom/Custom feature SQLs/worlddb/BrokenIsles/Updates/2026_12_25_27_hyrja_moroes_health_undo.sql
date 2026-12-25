-- Undo of 2026_12_25_27_hyrja_moroes_health.sql: the health and the timers before it
-- For the database acore_world. Can be run again. Takes effect at the next restart.

UPDATE `creature_template` SET `HealthModifier` = 63.6192 WHERE `entry` = 95833 AND `HealthModifier` BETWEEN 94.1564 - 0.01 AND 94.1564 + 0.01; -- Hyrja
UPDATE `creature_template` SET `HealthModifier` = 56.5383 WHERE `entry` = 114312 AND `HealthModifier` BETWEEN 83.6767 - 0.01 AND 83.6767 + 0.01; -- Moroes

UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 190 WHERE `map_id` = 1477 AND `boss_extra_seconds` = 210; -- Halls of Valor
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 230 WHERE `map_id` = 1651 AND `boss_extra_seconds` = 250; -- Return to Karazhan
