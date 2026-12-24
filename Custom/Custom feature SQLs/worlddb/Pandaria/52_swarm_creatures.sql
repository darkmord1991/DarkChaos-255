-- Pandaria (870): two creatures that come in swarms no longer kill most who meet them
--
-- Database: acore_world. Active after a restart of the worldserver.
--
-- Lingering Doubt (57396, Jade Forest): up to 17 of them stand within 15 yards. In three days of fight records bots lost
-- 297 of 828 fights. Health and damage go down to about half. The lone ones for quest 30006 (57327) stay as they are.
-- Ashweb Hatchling (67087, Vale of Eternal Blossoms, quest 30204): eight hatch at once from one pod, bots lost 191 of 322
-- fights. Health goes down to half (a tenth of a normal creature, as in the original), damage to under half.
-- Way back: 52_swarm_creatures_revert.sql. Safe to run twice.

UPDATE `creature_template` SET `HealthModifier` = 0.45, `DamageModifier` = 0.45 WHERE `entry` = 57396;
UPDATE `creature_template` SET `HealthModifier` = 0.11, `DamageModifier` = 0.25 WHERE `entry` = 67087;
