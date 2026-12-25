-- Undo of 03_orb_of_ascension.sql

DELETE FROM `overridespelldata_dbc` WHERE `ID` = 267;

UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcooldown_1` = -1, `Flags` = 0 WHERE `entry` = 52828;

UPDATE `version` SET `cache_id` = `cache_id` + 1;
