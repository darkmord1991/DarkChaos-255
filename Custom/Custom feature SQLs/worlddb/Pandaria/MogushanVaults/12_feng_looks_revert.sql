-- Undoes 12_feng_looks.sql
DELETE FROM `creature_template` WHERE `entry` IN (60016,60018,60019,60020);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (60016,60018,60019,60020);
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (41193,41194,41196);
