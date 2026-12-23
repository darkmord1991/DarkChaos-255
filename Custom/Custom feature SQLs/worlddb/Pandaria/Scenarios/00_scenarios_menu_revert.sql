-- Undo 00_scenarios_menu.sql. Run the scenarios' 07_instance_revert.sql first: their lines stand below this menu.

DELETE FROM `dc_teleporter` WHERE `parent` = 0 AND `type` = 1 AND `name` = 'Scenarios';
