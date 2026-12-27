-- Naxxramas of level 160 (map 2921): less health for the eight shades of Kel'Thuzad's last phase. For acore_world. No build.
-- In the first bot raid (2026-12-27) ten bots needed 47 seconds for one shade, and the next one comes after 40.
-- 2.0 million health becomes 1.2 million for ten players, 8.0 becomes 4.9 million for forty.
-- Works from the next server start. Safe to run twice. Way back: 20_kelthuzad_shades_undo.sql
UPDATE `creature_template` SET `HealthModifier` = 16 WHERE `entry` IN (351110, 351111, 351112, 351113, 351114, 351115, 351116, 351117);
