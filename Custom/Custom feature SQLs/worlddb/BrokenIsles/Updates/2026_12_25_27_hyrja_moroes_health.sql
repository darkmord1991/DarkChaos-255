-- Hyrja (Halls of Valor) and Moroes (Return to Karazhan): longer boss fights, about 40 seconds for five bots
-- Measured in the heroic runs of 12-25: 27 and 29 seconds. Normal, heroic and Mythic use the same value and grow alike.
-- For the database acore_world. Can be run again. Takes effect at the next restart.

UPDATE `creature_template` SET `HealthModifier` = 94.1564 WHERE `entry` = 95833 AND `HealthModifier` BETWEEN 63.6192 - 0.01 AND 63.6192 + 0.01; -- Hyrja
UPDATE `creature_template` SET `HealthModifier` = 83.6767 WHERE `entry` = 114312 AND `HealthModifier` BETWEEN 56.5383 - 0.01 AND 56.5383 + 0.01; -- Moroes

-- Mythic+: seconds the timer gets for the longer fights in a key of level 2
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 210 WHERE `map_id` = 1477 AND `boss_extra_seconds` = 190; -- Halls of Valor
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 250 WHERE `map_id` = 1651 AND `boss_extra_seconds` = 230; -- Return to Karazhan
