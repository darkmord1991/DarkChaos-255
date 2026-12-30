-- Blackfathom Deeps, Ashenvale copy (map 820): takes 10_creature_strength.sql back.

UPDATE `creature_template` SET `HealthModifier` = 10, `DamageModifier` = 1.7 WHERE `entry` = 3904829; -- Aku'mai
UPDATE `creature_template` SET `HealthModifier` = 8, `DamageModifier` = 1.7 WHERE `entry` = 3904832; -- Twilight Lord Kelris
UPDATE `creature_template` SET `HealthModifier` = 8, `DamageModifier` = 1.7 WHERE `entry` = 3904831; -- Lady Sarevess
UPDATE `creature_template` SET `HealthModifier` = 5, `DamageModifier` = 1.7 WHERE `entry` = 3904830; -- Old Serra'kis
UPDATE `creature_template` SET `HealthModifier` = 6, `DamageModifier` = 1.7 WHERE `entry` = 3906243; -- Gelihast
UPDATE `creature_template` SET `HealthModifier` = 6, `DamageModifier` = 1.7 WHERE `entry` = 3904887; -- Ghamoo-ra
UPDATE `creature_template` SET `HealthModifier` = 3, `DamageModifier` = 1.7 WHERE `entry` = 3912902; -- Lorgus Jett

UPDATE `creature_template` SET `HealthModifier` = 3, `DamageModifier` = 1.7 WHERE
  `entry` IN (3904798, 3904799, 3904805, 3904809, 3904810, 3904811, 3904812, 3904813, 3904814, 3904815, 3904818,
  3904819, 3904820, 3904821, 3904822, 3904824, 3904825, 3904827, 3904978);
UPDATE `creature_template` SET `HealthModifier` = 4.5, `DamageModifier` = 1.7 WHERE `entry` IN (3904807);
UPDATE `creature_template` SET `HealthModifier` = 2.3, `DamageModifier` = 1.7 WHERE `entry` IN (3904823);

UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` = 3904887;
