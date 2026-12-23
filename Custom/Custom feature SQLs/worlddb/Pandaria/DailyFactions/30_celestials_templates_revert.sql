-- Pandaria, daily hubs of 230: the August Celestials (four temples): takes back 30_celestials_templates.sql

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (61569,64781,66698);

DELETE FROM `creature_template` WHERE `entry` IN (61569,64781,66698);

UPDATE `creature_template` SET `minlevel` = 200, `maxlevel` = 200, `DamageModifier` = 1.3814, `mingold` = 50000, `maxgold` = 90000, `HealthModifier` = 12.1623 WHERE `entry` = 57389;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 60530;
UPDATE `creature_template` SET `minlevel` = 228, `npcflag` = 0, `DamageModifier` = 0.8417, `mingold` = 23000, `maxgold` = 41400, `HealthModifier` = 0.9167 WHERE `entry` = 60532;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 60533;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 60534;
UPDATE `creature_template` SET `minlevel` = 228, `npcflag` = 0, `DamageModifier` = 0.8417, `mingold` = 23000, `maxgold` = 41400, `HealthModifier` = 0.9167 WHERE `entry` = 60535;
UPDATE `creature_template` SET `minlevel` = 228, `npcflag` = 0, `DamageModifier` = 0.8417, `mingold` = 23000, `maxgold` = 41400, `AIName` = '', `HealthModifier` = 0.9167 WHERE `entry` = 60536;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 60537;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 60538;
UPDATE `creature_template` SET `minlevel` = 228, `npcflag` = 0, `DamageModifier` = 0.8417, `mingold` = 23000, `maxgold` = 41400, `AIName` = '', `HealthModifier` = 0.9167 WHERE `entry` = 60539;
UPDATE `creature_template` SET `minlevel` = 228, `npcflag` = 0, `DamageModifier` = 0.8417, `mingold` = 23000, `maxgold` = 41400, `AIName` = '', `HealthModifier` = 0.9167 WHERE `entry` = 60540;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 60541;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 60542;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 60543;
UPDATE `creature_template` SET `minlevel` = 228, `faction` = 11, `npcflag` = 0, `DamageModifier` = 0.8417, `mingold` = 23000, `maxgold` = 41400, `AIName` = '', `HealthModifier` = 0.9167 WHERE `entry` = 60544;
UPDATE `creature_template` SET `minlevel` = 209, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 1.3891, `mingold` = 52250, `maxgold` = 94050, `HealthModifier` = 2.9304 WHERE `entry` = 60545;
UPDATE `creature_template` SET `minlevel` = 209, `maxlevel` = 209, `DamageModifier` = 1.3891, `mingold` = 52250, `maxgold` = 94050, `HealthModifier` = 2.9304 WHERE `entry` = 60546;
UPDATE `creature_template` SET `minlevel` = 215, `maxlevel` = 215, `DamageModifier` = 0.8363, `HealthModifier` = 1.2174 WHERE `entry` = 60978;
UPDATE `creature_template` SET `minlevel` = 215, `maxlevel` = 215, `DamageModifier` = 0.8363, `HealthModifier` = 0.9161 WHERE `entry` = 60979;
UPDATE `creature_template` SET `minlevel` = 215, `maxlevel` = 215, `DamageModifier` = 0.8363, `HealthModifier` = 0.9161 WHERE `entry` = 60980;
UPDATE `creature_template` SET `minlevel` = 215, `maxlevel` = 215, `DamageModifier` = 0.8363, `HealthModifier` = 0.9161 WHERE `entry` = 60994;
UPDATE `creature_template` SET `minlevel` = 215, `maxlevel` = 215, `DamageModifier` = 0.8363, `HealthModifier` = 1.2174 WHERE `entry` = 60996;
UPDATE `creature_template` SET `minlevel` = 215, `maxlevel` = 215, `DamageModifier` = 1.3938, `HealthModifier` = 2.9314 WHERE `entry` = 60997;
UPDATE `creature_template` SET `minlevel` = 215, `maxlevel` = 215, `DamageModifier` = 0.8173, `HealthModifier` = 0.9161 WHERE `entry` = 61004;
UPDATE `creature_template` SET `minlevel` = 215, `maxlevel` = 215, `DamageModifier` = 0.8363, `HealthModifier` = 0.9161 WHERE `entry` = 61006;
UPDATE `creature_template` SET `minlevel` = 215, `maxlevel` = 215, `DamageModifier` = 0.8173, `HealthModifier` = 0.9161 WHERE `entry` = 61007;
UPDATE `creature_template` SET `minlevel` = 215, `maxlevel` = 215, `DamageModifier` = 1.3938, `HealthModifier` = 2.9314 WHERE `entry` = 61012;
UPDATE `creature_template` SET `minlevel` = 215, `maxlevel` = 215, `DamageModifier` = 0.8363, `HealthModifier` = 1.2174 WHERE `entry` = 61013;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 61211;
UPDATE `creature_template` SET `AIName` = '', `RegenHealth` = 1 WHERE `entry` = 61570;
UPDATE `creature_template` SET `minlevel` = 215, `maxlevel` = 215, `DamageModifier` = 1.3938, `mingold` = 53750, `maxgold` = 96750, `HealthModifier` = 2.9314 WHERE `entry` = 64757;
UPDATE `creature_template` SET `DamageModifier` = 1, `unit_flags` = 33587712, `HealthModifier` = 1 WHERE `entry` = 2260487;

UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 210116;
UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 211752;
UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 212131;
UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 214628;
