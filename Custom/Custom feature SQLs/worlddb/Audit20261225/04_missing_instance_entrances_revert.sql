-- Undo of 04_missing_instance_entrances.sql. Needs a restart.
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (70821, 70822, 71001, 71004, 71007, 72296, 72921);
DELETE FROM `areatrigger` WHERE `entry` IN (70821, 70822, 71001, 71004, 71007, 72296, 72921);
