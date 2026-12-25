-- Cathedral of Eternal Night: the two shortest boss fights longer, about 50 seconds for five bots like the other two
-- Measured in the heroic run of 12-25. Normal, heroic and Mythic use the same value and grow alike.
-- For the database acore_world. Can be run again. Takes effect at the next restart.

UPDATE `creature_template` SET `HealthModifier` = 132.948 WHERE `entry` = 117194 AND `HealthModifier` BETWEEN 106.3584 - 0.01 AND 106.3584 + 0.01; -- Thrashbite the Scornful
UPDATE `creature_template` SET `HealthModifier` = 121.535 WHERE `entry` = 116944 AND `HealthModifier` BETWEEN 99.658699 - 0.01 AND 99.658699 + 0.01; -- Mephistroth

-- Mythic+: seconds the timer gets for the longer fights in a key of level 2
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 260 WHERE `map_id` = 1677 AND `boss_extra_seconds` = 230; -- Cathedral of Eternal Night
