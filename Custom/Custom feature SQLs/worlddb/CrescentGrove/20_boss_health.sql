-- Crescent Grove (map 823): less health for the bosses and rares (owner, 2026-12-26)
-- Five players do about 9,700 damage a second together at this level. With 4 to 5.4 million health for each boss, the five boss
-- fights took about 44 minutes. Now a boss lasts about 2 minutes, the furbolg camp with its two elders a bit over 3, all five
-- about 11. The rares go down with them, or they would have more health than the bosses. Damage stays as it was.
-- Order: any time, it does not depend on 18 and 19. Safe to run twice. A new run of 05 brings the old health back.
-- Undo: 20_boss_health_undo.sql

UPDATE `creature_template` SET `HealthModifier` = 40 WHERE `entry` = 4020001; -- Keeper Ranathos, was 150
UPDATE `creature_template` SET `HealthModifier` = 40 WHERE `entry` = 4020002; -- Grovetender Engryss, was 150
UPDATE `creature_template` SET `HealthModifier` = 15 WHERE `entry` = 4020003; -- Elder 'One Eye', was 75
UPDATE `creature_template` SET `HealthModifier` = 15 WHERE `entry` = 4020004; -- Elder Blackmaw, was 75
UPDATE `creature_template` SET `HealthModifier` = 40 WHERE `entry` = 4020005; -- High Priestess A'lathea, was 150
UPDATE `creature_template` SET `HealthModifier` = 40 WHERE `entry` = 4020006; -- Fenektis the Deceiver, was 150
UPDATE `creature_template` SET `HealthModifier` = 53 WHERE `entry` = 4020007; -- Master Raxxieth, was 200
UPDATE `creature_template` SET `HealthModifier` = 20 WHERE `entry` = 4020151; -- Thornmaw (rare), was 45
UPDATE `creature_template` SET `HealthModifier` = 20 WHERE `entry` = 4020152; -- Sister Nightbloom (rare), was 45
UPDATE `creature_template` SET `HealthModifier` = 20 WHERE `entry` = 4020153; -- Xar'thek the Whisperer (rare), was 45
