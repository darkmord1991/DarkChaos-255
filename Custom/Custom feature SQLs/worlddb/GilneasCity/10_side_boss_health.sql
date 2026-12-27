-- Gilneas City (map 815): more health for the four side bosses. For acore_world. No build.
-- First bot run (2026-12-26, five bots of level 130 to 138): they lived 21 to 26 seconds. The aim is about 40.
-- 1.1 to 1.2 million health becomes about 2.0 million. Greystone (53 s) and Greymane (49 s) stay as they are.
-- Works from the next server start. Safe to run twice. Way back: 10_side_boss_health_undo.sql
UPDATE `creature_template` SET `HealthModifier` = 18 WHERE `entry` IN (5840003, 5840004, 5840005, 5840006);
