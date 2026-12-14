-- DarkChaos: revert of 22_vehicles.sql (Twilight Highlands rider vehicles, 2026-12-13), back to the state
-- before any version of 22_; the rows 22_ inserted did not exist before it.

UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 45526 AND `VehicleId` = 528;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 46088 AND `VehicleId` = 1166;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 46107 AND `VehicleId` = 1168;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 47186 AND `VehicleId` = 1250;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 47482 AND `VehicleId` = 613;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 48197 AND `VehicleId` = 1310;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 48256 AND `VehicleId` = 1312;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 48476 AND `VehicleId` = 1330;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 48739 AND `VehicleId` = 1347;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 48790 AND `VehicleId` = 1352;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 48794 AND `VehicleId` = 1353;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 49683 AND `VehicleId` = 1404;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 49848 AND `VehicleId` = 1408;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 50612 AND `VehicleId` = 1517;
UPDATE `creature_template` SET `npcflag` = `npcflag` | 16777216 WHERE `entry` IN (45526, 47186);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (47186) AND `AIName` = 'AggressorAI';
DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (46088, 46107, 47482, 48197, 48256, 48476);
DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (48739, 48790, 48794, 49683, 49848, 50612);
DELETE FROM `creature_template` WHERE `entry` = 37977;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 37977;
DELETE FROM `creature_template_addon` WHERE `entry` = 37977;
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 37977;
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (30870, 30871, 30872, 30873);
