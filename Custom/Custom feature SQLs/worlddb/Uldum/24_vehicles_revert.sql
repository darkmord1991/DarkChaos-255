-- DarkChaos: revert of 24_vehicles.sql (Uldum rider vehicles, 2026-12-13), back to the state before any
-- version of 24_: no VehicleId, click flag back on the 8 the import had flagged, AIName empty.

UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 45716 AND `VehicleId` = 1135;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 46024 AND `VehicleId` = 1163;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 46087 AND `VehicleId` = 1163;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 47221 AND `VehicleId` = 1252;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 47452 AND `VehicleId` = 1265;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 48040 AND `VehicleId` = 1297;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 48041 AND `VehicleId` = 1298;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 48644 AND `VehicleId` = 1344;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 48699 AND `VehicleId` = 1345;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 49499 AND `VehicleId` = 1398;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 50470 AND `VehicleId` = 1527;
UPDATE `creature_template` SET `npcflag` = `npcflag` | 16777216 WHERE `entry` IN (47221, 47452, 48040, 48041, 48644,
    48699, 49499, 50470);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (47221, 48040, 48041) AND `AIName` = 'AggressorAI';
