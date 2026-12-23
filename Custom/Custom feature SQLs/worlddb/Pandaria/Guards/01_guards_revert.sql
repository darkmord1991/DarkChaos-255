-- Undo of 01_guards.sql

UPDATE `creature_template` SET `faction` = 35 WHERE `entry` IN (58505, 59146, 63939, 65136, 65140, 67160, 67197);
