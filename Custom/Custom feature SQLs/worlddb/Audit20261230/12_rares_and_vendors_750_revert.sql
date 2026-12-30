-- Undo of 12_rares_and_vendors_750.sql (state of 2026-12-30). Restart the server after it.

DELETE FROM `npc_vendor` WHERE `entry` IN (
  3633209, 3633265, 3636365, 3643646, 3643711, 3643774, 3650092, 3650094, 3650126,
  3650129, 3743619);
DELETE FROM `pool_creature` WHERE `pool_entry` = 133000250;
DELETE FROM `pool_template` WHERE `entry` = 133000250;
DELETE FROM `creature` WHERE `guid` BETWEEN 16480000 AND 16480016;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (3710640, 3710642, 3710643, 3710647, 3610201);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (
  3633209, 3633265, 3643711, 3650094, 3650126, 3650129, 3710640, 3710647);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (
  3633209, 3633265, 3636365, 3643711, 3650092, 3650094, 3650126, 3650129, 3710640,
  3710642, 3710643, 3710647);
DELETE FROM `creature_template` WHERE `entry` IN (
  3633209, 3633265, 3636365, 3643711, 3650092, 3650094, 3650126, 3650129, 3710640,
  3710642, 3710643, 3710647);
UPDATE `creature_template` SET `minlevel` = 14, `maxlevel` = 14, `exp` = 0, `HealthModifier` = 1, `DamageModifier` = 1, `lootid` = 3702191, `mingold` = 15, `maxgold` = 24 WHERE `entry` = 3702191;
UPDATE `creature_template` SET `minlevel` = 22, `maxlevel` = 22, `exp` = 0, `HealthModifier` = 1.02, `DamageModifier` = 1, `lootid` = 3703735, `mingold` = 26, `maxgold` = 39 WHERE `entry` = 3703735;
UPDATE `creature_template` SET `minlevel` = 61, `maxlevel` = 61, `exp` = 0, `HealthModifier` = 11, `ManaModifier` = 4, `DamageModifier` = 4.6, `RangeAttackTime` = 0, `lootid` = 3610201, `mingold` = 1981, `maxgold` = 1981, `AIName` = '' WHERE `entry` = 3610201;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `HealthModifier` = 5.03978, `DamageModifier` = 3.80248, `lootid` = 3654319 WHERE `entry` = 3654319;
