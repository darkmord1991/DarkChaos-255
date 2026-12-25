-- Undo of 2026_12_25_28_short_heroic_bosses.sql: the health and the timers before it
-- For the database acore_world. Can be run again. Takes effect at the next restart.

UPDATE `creature_template` SET `HealthModifier` = 136.495 WHERE `entry` = 96028 AND `HealthModifier` BETWEEN 209.9923 - 0.01 AND 209.9923 + 0.01; -- Wrath of Azshara
UPDATE `creature_template` SET `HealthModifier` = 82.3975 WHERE `entry` = 98205 AND `HealthModifier` BETWEEN 102.9969 - 0.01 AND 102.9969 + 0.01; -- Corstilax
UPDATE `creature_template` SET `HealthModifier` = 98.7794 WHERE `entry` = 98203 AND `HealthModifier` BETWEEN 123.4742 - 0.01 AND 123.4742 + 0.01; -- Ivanyr
UPDATE `creature_template` SET `HealthModifier` = 70.1529 WHERE `entry` = 102446 AND `HealthModifier` BETWEEN 100.2184 - 0.01 AND 100.2184 + 0.01; -- Fel Lord Betrug
UPDATE `creature_template` SET `HealthModifier` = 43.5483 WHERE `entry` = 114262 AND `HealthModifier` BETWEEN 56.1914 - 0.01 AND 56.1914 + 0.01; -- Attumen the Huntsman
UPDATE `creature_template` SET `HealthModifier` = 17.4193 WHERE `entry` = 114264 AND `HealthModifier` BETWEEN 22.4765 - 0.01 AND 22.4765 + 0.01; -- Midnight
UPDATE `creature_template` SET `HealthModifier` = 88.1854 WHERE `entry` = 114252 AND `HealthModifier` BETWEEN 117.5805 - 0.01 AND 117.5805 + 0.01; -- Mana Devourer
UPDATE `creature_template` SET `HealthModifier` = 91.4514 WHERE `entry` = 124729 AND `HealthModifier` BETWEEN 114.3143 - 0.01 AND 114.3143 + 0.01; -- L'ura

UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 170 WHERE `map_id` = 1456 AND `boss_extra_seconds` = 190; -- Eye of Azshara
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 140 WHERE `map_id` = 1516 AND `boss_extra_seconds` = 160; -- The Arcway
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 120 WHERE `map_id` = 1544 AND `boss_extra_seconds` = 140; -- Violet Hold
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 250 WHERE `map_id` = 1651 AND `boss_extra_seconds` = 280; -- Return to Karazhan
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 110 WHERE `map_id` = 1753 AND `boss_extra_seconds` = 120; -- Seat of the Triumvirate
