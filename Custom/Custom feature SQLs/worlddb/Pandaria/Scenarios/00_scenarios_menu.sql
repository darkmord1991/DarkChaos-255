-- Scenarios of Mists of Pandaria: the teleporter menu "Scenarios" all of them share. Run it before the scenarios' 07_instance.sql,
-- which read its id. A first run takes the id after the highest one, a re-run keeps it. Undo: 00_scenarios_menu_revert.sql
-- (after the scenarios' reverts).

SET @TP_MENU := (SELECT `id` FROM `dc_teleporter` WHERE `parent` = 0 AND `type` = 1 AND `name` = 'Scenarios' ORDER BY `id` LIMIT 1);
SET @TP_MENU := CASE WHEN @TP_MENU IS NULL THEN (SELECT `id` + 1 FROM `dc_teleporter` ORDER BY `id` DESC LIMIT 1) ELSE @TP_MENU END;
DELETE FROM `dc_teleporter` WHERE `parent` = 0 AND `type` = 1 AND `name` = 'Scenarios';
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `faction`, `security_level`, `comment`, `icon`, `name`, `map`, `x`, `y`, `z`, `o`) VALUES
(@TP_MENU,0,1,-1,0,'Pandaria scenarios, 1 to 3 players: the quest givers who lead the way in',2,'Scenarios',NULL,NULL,NULL,NULL,NULL);
