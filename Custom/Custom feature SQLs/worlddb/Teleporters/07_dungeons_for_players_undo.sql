-- Way back of 07_dungeons_for_players.sql: the menu for game masters only.
UPDATE `dc_teleporter` SET `security_level` = 1 WHERE `id` = 800 AND `type` = 1;
UPDATE `dc_teleporter` SET `security_level` = 0 WHERE `id` = 811 AND `map` = 2875;
