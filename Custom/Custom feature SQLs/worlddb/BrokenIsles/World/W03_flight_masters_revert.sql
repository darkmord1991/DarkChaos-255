-- Takes back W03_flight_masters.sql.
DELETE FROM `creature` WHERE `guid` IN (5716180, 5716181, 5716182, 5716183, 5716184, 5716185, 5716186, 5716187);
DELETE FROM `creature_template_model` WHERE (`CreatureID`, `Idx`) IN ((90639, 0), (100559, 0), (111314, 0), (111418, 0), (110971, 0), (111420, 0));
DELETE FROM `creature_template` WHERE `entry` IN (90639, 100559, 111314, 111418, 110971, 111420);
