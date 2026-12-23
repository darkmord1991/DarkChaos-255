-- Pandaria, daily hubs of 230: Shado-Pan (Townlong Steppes): takes back 20_shadopan_templates.sql

DELETE FROM `creature_template_addon` WHERE `entry` IN (63711);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (62592,63040,63126,63127,63132,63133,63711,63911,64462,64463,64495,64496);

DELETE FROM `creature_template` WHERE `entry` IN (62592,63040,63126,63127,63132,63133,63711,63911,64462,64463,64495,64496);

UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 62311;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 62584;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 62585;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 62586;
UPDATE `creature_template` SET `minlevel` = 219, `maxlevel` = 221, `npcflag` = 0, `DamageModifier` = 0.838, `mingold` = 22100, `maxgold` = 39780, `AIName` = '', `HealthModifier` = 0.9163 WHERE `entry` = 62781;
UPDATE `creature_template` SET `minlevel` = 219, `maxlevel` = 221, `npcflag` = 0, `DamageModifier` = 0.838, `mingold` = 22100, `maxgold` = 39780, `AIName` = '', `HealthModifier` = 0.9163 WHERE `entry` = 62782;
UPDATE `creature_template` SET `minlevel` = 219, `maxlevel` = 221, `npcflag` = 0, `DamageModifier` = 0.838, `mingold` = 22100, `maxgold` = 39780, `AIName` = '', `HealthModifier` = 0.9163 WHERE `entry` = 62825;
UPDATE `creature_template` SET `minlevel` = 219, `maxlevel` = 221, `npcflag` = 0, `DamageModifier` = 0.838, `mingold` = 22100, `maxgold` = 39780, `AIName` = '', `HealthModifier` = 0.9163 WHERE `entry` = 62828;
UPDATE `creature_template` SET `minlevel` = 219, `maxlevel` = 221, `npcflag` = 0, `DamageModifier` = 0.838, `mingold` = 22100, `maxgold` = 39780, `AIName` = '', `HealthModifier` = 0.9163 WHERE `entry` = 63124;
UPDATE `creature_template` SET `minlevel` = 219, `maxlevel` = 221, `npcflag` = 0, `DamageModifier` = 0.838, `mingold` = 22100, `maxgold` = 39780, `AIName` = '', `HealthModifier` = 0.9163 WHERE `entry` = 63125;
UPDATE `creature_template` SET `minlevel` = 219, `maxlevel` = 221, `npcflag` = 0, `DamageModifier` = 0.838, `mingold` = 22100, `maxgold` = 39780, `AIName` = '', `HealthModifier` = 0.9163 WHERE `entry` = 63134;
UPDATE `creature_template` SET `minlevel` = 219, `maxlevel` = 221, `npcflag` = 0, `DamageModifier` = 0.838, `mingold` = 22100, `maxgold` = 39780, `AIName` = '', `HealthModifier` = 0.9163 WHERE `entry` = 63135;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 63706;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 63708;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 63713;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 63903;
UPDATE `creature_template` SET `KillCredit1` = 0, `minlevel` = 221, `maxlevel` = 221, `DamageModifier` = 1.3981, `HealthModifier` = 2.9325 WHERE `entry` = 63920;
UPDATE `creature_template` SET `minlevel` = 219, `maxlevel` = 221, `npcflag` = 0, `DamageModifier` = 0.838, `mingold` = 22100, `maxgold` = 39780, `AIName` = '', `HealthModifier` = 0.9163 WHERE `entry` = 64466;
UPDATE `creature_template` SET `minlevel` = 219, `maxlevel` = 221, `npcflag` = 0, `DamageModifier` = 0.838, `mingold` = 22100, `maxgold` = 39780, `AIName` = '', `HealthModifier` = 0.9163 WHERE `entry` = 64470;
UPDATE `creature_template` SET `minlevel` = 219, `maxlevel` = 221, `npcflag` = 0, `DamageModifier` = 0.838, `mingold` = 22100, `maxgold` = 39780, `AIName` = '', `HealthModifier` = 0.9163 WHERE `entry` = 64471;
UPDATE `creature_template` SET `minlevel` = 219, `maxlevel` = 221, `faction` = 2482, `npcflag` = 0, `DamageModifier` = 0.838, `mingold` = 22100, `maxgold` = 39780, `AIName` = '', `HealthModifier` = 0.9163 WHERE `entry` = 64472;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 65342;

UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 212779;
