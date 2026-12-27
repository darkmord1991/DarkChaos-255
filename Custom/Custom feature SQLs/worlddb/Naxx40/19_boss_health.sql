-- Naxxramas of level 160 (map 2921): more health for eleven bosses, weaker cultists. For acore_world. No build.
-- Measured in the first bot raid (2026-12-26, ten bots of level 162 to 170, item level 519 to 550): eleven bosses fell in
-- 45 to 160 seconds. Health in the comments counts for ten players, it grows evenly with the raid.
-- Gothik and the Four Horsemen stay. Stalagg, Feugen, Thaddius and Kel'Thuzad were not beaten yet and stay as they are.
-- Works from the next server start. Safe to run twice. Needs 10 to 13. Way back: 19_boss_health_undo.sql
UPDATE `creature_template` SET `HealthModifier` = 522.2 WHERE `entry` = 351009; -- Anub'Rekhan: 12.5 to 20 million (124 s, expected about 200)
UPDATE `creature_template` SET `HealthModifier` = 783.3 WHERE `entry` = 351007; -- Faerlina: 10.0 to 30 million (45 s, expected about 135)
UPDATE `creature_template` SET `HealthModifier` = 809.4 WHERE `entry` = 351006; -- Maexxna: 11.2 to 31 million (45 s, expected about 125)
UPDATE `creature_template` SET `HealthModifier` = 783.3 WHERE `entry` = 351008; -- Noth: 12.5 to 30 million (62 s, expected about 150)
UPDATE `creature_template` SET `HealthModifier` = 678.9 WHERE `entry` = 351005; -- Heigan: 13.7 to 26 million (80 s, expected about 150)
UPDATE `creature_template` SET `HealthModifier` = 1305.5 WHERE `entry` = 351020; -- Loatheb: 40.0 to 50 million (159 s, expected about 200)
UPDATE `creature_template` SET `HealthModifier` = 678.9 WHERE `entry` = 351036; -- Razuvious: 15.0 to 26 million (103 s, expected about 180)
UPDATE `creature_template` SET `HealthModifier` = 1253.3 WHERE `entry` = 351028; -- Patchwerk: 30.0 to 48 million (123 s, expected about 195)
UPDATE `creature_template` SET `HealthModifier` = 783.3 WHERE `entry` = 351003; -- Grobbulus: 16.2 to 30 million (93 s, expected about 170)
UPDATE `creature_template` SET `HealthModifier` = 522.2 WHERE `entry` = 351004; -- Gluth: 12.5 to 20 million (137 s, expected about 220)
UPDATE `creature_template` SET `HealthModifier` = 940.0 WHERE `entry` = 351018; -- Sapphiron: 23.7 to 36 million (160 s, expected about 245)

-- Naxxramas Cultist: Shadow Burst hits everybody within 8 yards. 22,000 to 28,000 every 5 seconds from each cultist of a
-- group at the same moment becomes 14,000 to 20,000 every 6 to 9 seconds, not all at once.
UPDATE `smart_scripts` SET `event_param1` = 2000, `event_param2` = 5000, `event_param3` = 6000, `event_param4` = 9000,
  `action_type` = 218, `action_param2` = 0, `action_param3` = 14000
WHERE `entryorguid` = 351016 AND `source_type` = 0 AND `id` = 0 AND `action_param1` = 947059;
