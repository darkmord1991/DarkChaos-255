-- Throne of the Tides (map 643): stronger melee for all creatures, boss fights of 45 to 60 seconds, Mythic stays as it is
--
-- Measured in the bot runs of 2026-12-31: heroic Lady Naz'jar hit the tank for 3,000 to 4,000, 2 % of its health, elites for 2,700; the bolts of the
-- casters take 12 to 18 % and are right. The bosses hit with a damage factor of 2, those of our Stratholme and Scholomance with 6.4 to 10.
-- Bosses 6.5 / 8 (Erunak 5 / 6), elites 4.5 / 5 (those that join a boss fight or come in waves 3.5 / 4), Gilgoblins 1.5 / 1.8, murlocs and corruptions 0.8 to 1.2 (normal / heroic).
-- Heroic Lady Naz'jar took longest and gets less health.
--
-- For the database acore_world. Can be run again. Run it after 03_templates.sql if that file is ever run again. Takes effect at the next restart.

-- 1. Mythic so far used the heroic rows. It gets its own copies with the values of today, so that it stays as it is.
DROP TEMPORARY TABLE IF EXISTS `tott_mythic`;
CREATE TEMPORARY TABLE `tott_mythic` SELECT * FROM `creature_template` WHERE `entry` IN (49085, 49066, 49087, 49067, 49086, 49080, 49084, 49092, 49064, 49082, 49072, 49103, 49102, 49078, 49074, 49077, 49090, 49091, 49093, 49104, 49068, 49107, 49073, 49061);
UPDATE `tott_mythic` SET `entry` = `entry` + 7700000;
UPDATE `tott_mythic` SET `name` = REPLACE(`name`, '(1)', '(2)');
DELETE FROM `creature_template` WHERE `entry` IN (7749085, 7749066, 7749087, 7749067, 7749086, 7749080, 7749084, 7749092, 7749064, 7749082, 7749072, 7749103, 7749102, 7749078, 7749074, 7749077, 7749090, 7749091, 7749093, 7749104, 7749068, 7749107, 7749073, 7749061);
INSERT INTO `creature_template` SELECT * FROM `tott_mythic`;
DROP TEMPORARY TABLE IF EXISTS `tott_mythic`;
CREATE TEMPORARY TABLE `tott_mythic` SELECT * FROM `creature_template_addon` WHERE `entry` IN (49085, 49066, 49087, 49067, 49086, 49080, 49084, 49092, 49064, 49082, 49072, 49103, 49102, 49078, 49074, 49077, 49090, 49091, 49093, 49104, 49068, 49107, 49073, 49061);
UPDATE `tott_mythic` SET `entry` = `entry` + 7700000;
DELETE FROM `creature_template_addon` WHERE `entry` IN (7749085, 7749066, 7749087, 7749067, 7749086, 7749080, 7749084, 7749092, 7749064, 7749082, 7749072, 7749103, 7749102, 7749078, 7749074, 7749077, 7749090, 7749091, 7749093, 7749104, 7749068, 7749107, 7749073, 7749061);
INSERT INTO `creature_template_addon` SELECT * FROM `tott_mythic`;
DROP TEMPORARY TABLE IF EXISTS `tott_mythic`;
CREATE TEMPORARY TABLE `tott_mythic` SELECT * FROM `creature_template_movement` WHERE `CreatureId` IN (49085, 49066, 49087, 49067, 49086, 49080, 49084, 49092, 49064, 49082, 49072, 49103, 49102, 49078, 49074, 49077, 49090, 49091, 49093, 49104, 49068, 49107, 49073, 49061);
UPDATE `tott_mythic` SET `CreatureId` = `CreatureId` + 7700000;
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7749085, 7749066, 7749087, 7749067, 7749086, 7749080, 7749084, 7749092, 7749064, 7749082, 7749072, 7749103, 7749102, 7749078, 7749074, 7749077, 7749090, 7749091, 7749093, 7749104, 7749068, 7749107, 7749073, 7749061);
INSERT INTO `creature_template_movement` SELECT * FROM `tott_mythic`;
DROP TEMPORARY TABLE IF EXISTS `tott_mythic`;
CREATE TEMPORARY TABLE `tott_mythic` SELECT * FROM `creature_template_model` WHERE `CreatureID` IN (49085, 49066, 49087, 49067, 49086, 49080, 49084, 49092, 49064, 49082, 49072, 49103, 49102, 49078, 49074, 49077, 49090, 49091, 49093, 49104, 49068, 49107, 49073, 49061);
UPDATE `tott_mythic` SET `CreatureID` = `CreatureID` + 7700000;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7749085, 7749066, 7749087, 7749067, 7749086, 7749080, 7749084, 7749092, 7749064, 7749082, 7749072, 7749103, 7749102, 7749078, 7749074, 7749077, 7749090, 7749091, 7749093, 7749104, 7749068, 7749107, 7749073, 7749061);
INSERT INTO `creature_template_model` SELECT * FROM `tott_mythic`;
DROP TEMPORARY TABLE IF EXISTS `tott_mythic`;

UPDATE `creature_template` SET `HealthModifier` = 2.8, `DamageModifier` = 1.64 WHERE `entry` = 7749085; -- Naz'jar Invader, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749085 WHERE `entry` = 39616;
UPDATE `creature_template` SET `HealthModifier` = 0.35, `DamageModifier` = 0.36 WHERE `entry` = 7749066; -- Deep Murloc Drudge, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749066 WHERE `entry` = 39960;
UPDATE `creature_template` SET `HealthModifier` = 6.5, `DamageModifier` = 1.64 WHERE `entry` = 7749087; -- Naz'jar Sentinel, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749087 WHERE `entry` = 40577;
UPDATE `creature_template` SET `HealthModifier` = 0.65, `DamageModifier` = 0.36 WHERE `entry` = 7749067; -- Deep Murloc Hunter, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749067 WHERE `entry` = 40579;
UPDATE `creature_template` SET `HealthModifier` = 2.8, `DamageModifier` = 1.64 WHERE `entry` = 7749086; -- Naz'jar Invader, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749086 WHERE `entry` = 40584;
UPDATE `creature_template` SET `HealthModifier` = 52, `DamageModifier` = 2.41 WHERE `entry` = 7749080; -- Lady Naz'jar, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749080 WHERE `entry` = 40586;
UPDATE `creature_template` SET `HealthModifier` = 4.4, `DamageModifier` = 1.64 WHERE `entry` = 7749084; -- Naz'jar Honor Guard, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749084 WHERE `entry` = 40633;
UPDATE `creature_template` SET `HealthModifier` = 2.5, `DamageModifier` = 1.64 WHERE `entry` = 7749092; -- Naz'jar Tempest Witch, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749092 WHERE `entry` = 40634;
UPDATE `creature_template` SET `HealthModifier` = 78, `DamageModifier` = 2.41 WHERE `entry` = 7749064; -- Commander Ulthok, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749064 WHERE `entry` = 40765;
UPDATE `creature_template` SET `HealthModifier` = 46, `DamageModifier` = 2.41 WHERE `entry` = 7749082; -- Mindbender Ghur'sha, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749082 WHERE `entry` = 40788;
UPDATE `creature_template` SET `HealthModifier` = 68, `DamageModifier` = 2.41 WHERE `entry` = 7749072; -- Erunak Stonespeaker, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749072 WHERE `entry` = 40825;
UPDATE `creature_template` SET `HealthModifier` = 0.17, `DamageModifier` = 0.36 WHERE `entry` = 7749103; -- Unstable Corruption, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749103 WHERE `entry` = 40923;
UPDATE `creature_template` SET `HealthModifier` = 5.8, `DamageModifier` = 1.64 WHERE `entry` = 7749102; -- Tainted Sentry, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749102 WHERE `entry` = 40925;
UPDATE `creature_template` SET `HealthModifier` = 1.6, `DamageModifier` = 0.9 WHERE `entry` = 7749078; -- Gilgoblin Hunter, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749078 WHERE `entry` = 40935;
UPDATE `creature_template` SET `HealthModifier` = 5.8, `DamageModifier` = 1.64 WHERE `entry` = 7749074; -- Faceless Watcher, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749074 WHERE `entry` = 40936;
UPDATE `creature_template` SET `HealthModifier` = 1.5, `DamageModifier` = 0.9 WHERE `entry` = 7749077; -- Gilgoblin Aquamage, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749077 WHERE `entry` = 40943;
UPDATE `creature_template` SET `HealthModifier` = 2.5, `DamageModifier` = 1.64 WHERE `entry` = 7749090; -- Naz'jar Spiritmender, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749090 WHERE `entry` = 41096;
UPDATE `creature_template` SET `HealthModifier` = 2.5, `DamageModifier` = 1.64 WHERE `entry` = 7749091; -- Naz'jar Spiritmender, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749091 WHERE `entry` = 41139;
UPDATE `creature_template` SET `HealthModifier` = 2.4, `DamageModifier` = 1.64 WHERE `entry` = 7749093; -- Naz'jar Tempest Witch, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749093 WHERE `entry` = 44404;
UPDATE `creature_template` SET `HealthModifier` = 5.8, `DamageModifier` = 1.64 WHERE `entry` = 7749104; -- Unyielding Behemoth, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749104 WHERE `entry` = 44648;
UPDATE `creature_template` SET `HealthModifier` = 0.2, `DamageModifier` = 0.36 WHERE `entry` = 7749068; -- Deep Murloc Invader, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749068 WHERE `entry` = 44658;
UPDATE `creature_template` SET `HealthModifier` = 2.3, `DamageModifier` = 1.64 WHERE `entry` = 7749107; -- Vicious Mindlasher, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749107 WHERE `entry` = 44715;
UPDATE `creature_template` SET `HealthModifier` = 3.8, `DamageModifier` = 1.64 WHERE `entry` = 7749073; -- Faceless Sapper, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749073 WHERE `entry` = 44752;
UPDATE `creature_template` SET `HealthModifier` = 1.7, `DamageModifier` = 1.64 WHERE `entry` = 7749061; -- Blight Beast, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749061 WHERE `entry` = 44841;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 39616 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Naz'jar Invader, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49085 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Naz'jar Invader, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.8 WHERE `entry` = 39960 AND `DamageModifier` BETWEEN 0.3 - 0.005 AND 0.3 + 0.005; -- Deep Murloc Drudge, normal
UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 49066 AND `DamageModifier` BETWEEN 0.36 - 0.005 AND 0.36 + 0.005; -- Deep Murloc Drudge, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40577 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Naz'jar Sentinel, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49087 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Naz'jar Sentinel, heroic
UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 40579 AND `DamageModifier` BETWEEN 0.3 - 0.005 AND 0.3 + 0.005; -- Deep Murloc Hunter, normal
UPDATE `creature_template` SET `DamageModifier` = 1.2 WHERE `entry` = 49067 AND `DamageModifier` BETWEEN 0.36 - 0.005 AND 0.36 + 0.005; -- Deep Murloc Hunter, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 40584 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Naz'jar Invader, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 49086 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Naz'jar Invader, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 40586 AND `DamageModifier` BETWEEN 2 - 0.005 AND 2 + 0.005; -- Lady Naz'jar, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 49080 AND `DamageModifier` BETWEEN 2.41 - 0.005 AND 2.41 + 0.005; -- Lady Naz'jar, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40633 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Naz'jar Honor Guard, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49084 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Naz'jar Honor Guard, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40634 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Naz'jar Tempest Witch, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49092 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Naz'jar Tempest Witch, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 40765 AND `DamageModifier` BETWEEN 2 - 0.005 AND 2 + 0.005; -- Commander Ulthok, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 49064 AND `DamageModifier` BETWEEN 2.41 - 0.005 AND 2.41 + 0.005; -- Commander Ulthok, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 40788 AND `DamageModifier` BETWEEN 2 - 0.005 AND 2 + 0.005; -- Mindbender Ghur'sha, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 49082 AND `DamageModifier` BETWEEN 2.41 - 0.005 AND 2.41 + 0.005; -- Mindbender Ghur'sha, heroic
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 40825 AND `DamageModifier` BETWEEN 2 - 0.005 AND 2 + 0.005; -- Erunak Stonespeaker, normal
UPDATE `creature_template` SET `DamageModifier` = 6 WHERE `entry` = 49072 AND `DamageModifier` BETWEEN 2.41 - 0.005 AND 2.41 + 0.005; -- Erunak Stonespeaker, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.8 WHERE `entry` = 40923 AND `DamageModifier` BETWEEN 0.3 - 0.005 AND 0.3 + 0.005; -- Unstable Corruption, normal
UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 49103 AND `DamageModifier` BETWEEN 0.36 - 0.005 AND 0.36 + 0.005; -- Unstable Corruption, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40925 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Tainted Sentry, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49102 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Tainted Sentry, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 40935 AND `DamageModifier` BETWEEN 0.75 - 0.005 AND 0.75 + 0.005; -- Gilgoblin Hunter, normal
UPDATE `creature_template` SET `DamageModifier` = 1.8 WHERE `entry` = 49078 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Gilgoblin Hunter, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40936 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Faceless Watcher, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49074 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Faceless Watcher, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 40943 AND `DamageModifier` BETWEEN 0.75 - 0.005 AND 0.75 + 0.005; -- Gilgoblin Aquamage, normal
UPDATE `creature_template` SET `DamageModifier` = 1.8 WHERE `entry` = 49077 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Gilgoblin Aquamage, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 41096 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Naz'jar Spiritmender, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49090 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Naz'jar Spiritmender, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 41139 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Naz'jar Spiritmender, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 49091 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Naz'jar Spiritmender, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 44404 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Naz'jar Tempest Witch, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 49093 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Naz'jar Tempest Witch, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44648 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Unyielding Behemoth, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49104 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Unyielding Behemoth, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.8 WHERE `entry` = 44658 AND `DamageModifier` BETWEEN 0.3 - 0.005 AND 0.3 + 0.005; -- Deep Murloc Invader, normal
UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 49068 AND `DamageModifier` BETWEEN 0.36 - 0.005 AND 0.36 + 0.005; -- Deep Murloc Invader, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 44715 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Vicious Mindlasher, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 49107 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Vicious Mindlasher, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 44752 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Faceless Sapper, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 49073 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Faceless Sapper, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 44841 AND `DamageModifier` BETWEEN 1.36 - 0.005 AND 1.36 + 0.005; -- Blight Beast, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 49061 AND `DamageModifier` BETWEEN 1.64 - 0.005 AND 1.64 + 0.005; -- Blight Beast, heroic

-- 3. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 45 WHERE `entry` = 49080 AND `HealthModifier` BETWEEN 52 - 0.005 AND 52 + 0.005; -- Lady Naz'jar, heroic
