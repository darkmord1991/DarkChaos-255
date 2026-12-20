-- Throne of the Four Winds (map 754): undo 11_drake_of_the_south_wind.sql

DELETE FROM `creature_loot_template` WHERE `Entry` IN (46753, 50203, 50217, 50231) AND `Item` = 300637;
