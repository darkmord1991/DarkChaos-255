-- Undo of 05_flight_master_zones.sql. Read at a server start.
UPDATE `creature` SET `zoneId` = 6138 WHERE `guid` = 3874002 AND `id` = 63497 AND `zoneId` = 5840;
UPDATE `creature` SET `zoneId` = 5840 WHERE `guid` = 4426804 AND `id` = 65865 AND `zoneId` = 6138;
UPDATE `gameobject` SET `zoneId` = 5840 WHERE `guid` = 4446576 AND `id` = 220068 AND `zoneId` = 6138;
