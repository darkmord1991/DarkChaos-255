-- Heroic five-man bosses that fell too fast: longer fights, about 40 seconds for five bots
-- Measured in the heroic runs of 12-25. Normal, heroic and Mythic use the same value and grow alike.
-- For the database acore_world. Can be run again. Takes effect at the next restart.

UPDATE `creature_template` SET `HealthModifier` = 209.9923 WHERE `entry` = 96028 AND `HealthModifier` BETWEEN 136.495 - 0.01 AND 136.495 + 0.01; -- Wrath of Azshara
UPDATE `creature_template` SET `HealthModifier` = 102.9969 WHERE `entry` = 98205 AND `HealthModifier` BETWEEN 82.3975 - 0.01 AND 82.3975 + 0.01; -- Corstilax
UPDATE `creature_template` SET `HealthModifier` = 123.4742 WHERE `entry` = 98203 AND `HealthModifier` BETWEEN 98.7794 - 0.01 AND 98.7794 + 0.01; -- Ivanyr
UPDATE `creature_template` SET `HealthModifier` = 100.2184 WHERE `entry` = 102446 AND `HealthModifier` BETWEEN 70.1529 - 0.01 AND 70.1529 + 0.01; -- Fel Lord Betrug
UPDATE `creature_template` SET `HealthModifier` = 56.1914 WHERE `entry` = 114262 AND `HealthModifier` BETWEEN 43.5483 - 0.01 AND 43.5483 + 0.01; -- Attumen the Huntsman
UPDATE `creature_template` SET `HealthModifier` = 22.4765 WHERE `entry` = 114264 AND `HealthModifier` BETWEEN 17.4193 - 0.01 AND 17.4193 + 0.01; -- Midnight
UPDATE `creature_template` SET `HealthModifier` = 117.5805 WHERE `entry` = 114252 AND `HealthModifier` BETWEEN 88.1854 - 0.01 AND 88.1854 + 0.01; -- Mana Devourer
UPDATE `creature_template` SET `HealthModifier` = 114.3143 WHERE `entry` = 124729 AND `HealthModifier` BETWEEN 91.4514 - 0.01 AND 91.4514 + 0.01; -- L'ura

-- Mythic+: seconds the timer gets for the longer fights in a key of level 2
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 190 WHERE `map_id` = 1456 AND `boss_extra_seconds` = 170; -- Eye of Azshara
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 160 WHERE `map_id` = 1516 AND `boss_extra_seconds` = 140; -- The Arcway
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 140 WHERE `map_id` = 1544 AND `boss_extra_seconds` = 120; -- Violet Hold
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 280 WHERE `map_id` = 1651 AND `boss_extra_seconds` = 250; -- Return to Karazhan
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 120 WHERE `map_id` = 1753 AND `boss_extra_seconds` = 110; -- Seat of the Triumvirate
