-- Stratholme (map 821): more health for six bosses. For acore_world. No build.
-- First bot run (2026-12-26, five bots of level 153 to 160): five of them lived 21 to 32 seconds. The aim is about 35 to 40.
-- Maleki was not reached, but has the least health of the three ziggurat bosses and would have been as short.
-- 1.7 to 2.5 million health becomes 3.0 million (Nerub'enkan 3.2). Baroness Anastari, Dathrohan and Rivendare stay as they are.
-- Works from the next server start. Safe to run twice. Way back: 10_boss_health_undo.sql
UPDATE `creature_template` SET `HealthModifier` = 70.8 WHERE `entry` IN
(5500048,  -- Archivist Galford
 5500053,  -- Malor the Zealous
 5500057); -- Balzaphon
UPDATE `creature_template` SET `HealthModifier` = 55.4 WHERE `entry` = 5500033; -- Magistrate Barthilas
UPDATE `creature_template` SET `HealthModifier` = 58 WHERE `entry` = 5500035; -- Nerub'enkan
UPDATE `creature_template` SET `HealthModifier` = 79.6 WHERE `entry` = 5500036; -- Maleki the Pallid
