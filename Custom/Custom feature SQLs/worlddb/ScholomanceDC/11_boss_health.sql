-- Scholomance (map 822): more health for five bosses. For acore_world. No build.
-- First bot run (2026-12-26, five bots of level 147 to 157): they lived 22 to 32 seconds. The aim is about 35 to 40.
-- 2.0 to 2.3 million health becomes 3.0 million. The others took 40 seconds and more and stay as they are.
-- Works from the next server start. Safe to run twice. Way back: 11_boss_health_undo.sql
UPDATE `creature_template` SET `HealthModifier` = 57.6 WHERE `entry` IN
(5700027,  -- Lord Alexei Barov
 5700030,  -- The Ravenian
 5700033,  -- Lorekeeper Polkelt
 5700035); -- Doctor Theolen Krastinov
UPDATE `creature_template` SET `HealthModifier` = 74.9 WHERE `entry` = 5700025; -- Lady Illucia Barov
