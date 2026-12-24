-- Undo of 41_vehicle_riders.sql: these vehicles stand and fly empty again.

DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (60027, 66339, 69142, 69148, 69306, 69411, 69772, 71297);
DELETE FROM `vehicle_accessory` WHERE `guid` IN (4467368, 4467682, 4467685, 4467839, 4467941, 4468191, 4468248, 4468280);
