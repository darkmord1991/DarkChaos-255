-- Takes 01_pet_area.sql out again. Database: acore_world, works from the next server start on.
DELETE FROM `creature` WHERE `guid` BETWEEN 9050001 AND 9050016 AND `id` IN (880001, 880002, 880003, 880010, 880021, 880022, 880023, 880024, 880025);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (880001, 880002, 880003, 880010, 880021, 880022, 880023, 880024, 880025);
DELETE FROM `npc_vendor` WHERE `entry` = 880002;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 880010;
DELETE FROM `creature_template` WHERE `entry` IN (880001, 880002, 880003, 880010, 880021, 880022, 880023, 880024, 880025);
DELETE FROM `dc_teleporter` WHERE `id` = 2190;
