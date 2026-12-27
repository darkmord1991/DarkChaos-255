-- Scarlet Citadel (map 816): more health for Darkcaller Rayn. For acore_world. No build.
-- First bot run (2026-12-26, five bots of level 133 to 142): this boss lived 28 seconds, the other four bosses 41 to 55.
-- 1.37 million health becomes 1.96 million, about 40 seconds. Works from the next server start.
-- Safe to run twice. Way back: 09_rayn_health_undo.sql
UPDATE `creature_template` SET `HealthModifier` = 65.6 WHERE `entry` = 5842001;
