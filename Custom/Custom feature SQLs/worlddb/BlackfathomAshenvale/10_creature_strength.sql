-- Blackfathom Deeps, Ashenvale copy (map 820): bosses and trash with the strength of a level 90-96 dungeon (balance change)
--
-- The creatures got their new level but kept the classic strength: Aku'mai (level 96) had 108,560 health, about 11 seconds for a group, and
-- hit for 575-883. Crescent Grove (823) at the same level has trash with 57,000-95,000 health that hits for 2,000-2,900.
-- New: bosses about 40-50 seconds, trash twice the health and three times the swing. Heroic and Mythic scale from these values.
-- The column `exp` stays 0: stock spells take their strength from it.
-- Computed, not played: do one bot run afterwards.
-- Can be run again. Works from the next server start. Undo: 10_creature_strength_undo.sql.

UPDATE `creature_template` SET `HealthModifier` = 40, `DamageModifier` = 9 WHERE `entry` = 3904829; -- Aku'mai
UPDATE `creature_template` SET `HealthModifier` = 50, `DamageModifier` = 9 WHERE `entry` = 3904832; -- Twilight Lord Kelris
UPDATE `creature_template` SET `HealthModifier` = 45, `DamageModifier` = 9 WHERE `entry` = 3904831; -- Lady Sarevess
UPDATE `creature_template` SET `HealthModifier` = 35, `DamageModifier` = 9 WHERE `entry` = 3904830; -- Old Serra'kis
UPDATE `creature_template` SET `HealthModifier` = 35, `DamageModifier` = 9 WHERE `entry` = 3906243; -- Gelihast
UPDATE `creature_template` SET `HealthModifier` = 35, `DamageModifier` = 9 WHERE `entry` = 3904887; -- Ghamoo-ra
UPDATE `creature_template` SET `HealthModifier` = 25, `DamageModifier` = 9 WHERE `entry` = 3912902; -- Lorgus Jett

UPDATE `creature_template` SET `HealthModifier` = 6, `DamageModifier` = 5 WHERE
  `entry` IN (3904798, 3904799, 3904805, 3904809, 3904810, 3904811, 3904812, 3904813, 3904814, 3904815, 3904818,
  3904819, 3904820, 3904821, 3904822, 3904824, 3904825, 3904827, 3904978);
UPDATE `creature_template` SET `HealthModifier` = 9, `DamageModifier` = 5 WHERE `entry` IN (3904807);
UPDATE `creature_template` SET `HealthModifier` = 4.6, `DamageModifier` = 5 WHERE `entry` IN (3904823);

-- Ghamoo-ra was the only boss without the immunities of the others.
UPDATE `creature_template` SET `CreatureImmunitiesId` = -229 WHERE `entry` = 3904887;
