-- Teleporter NPC (800002, 4500002): Gilneas City and the Scarlet Citadel, and the new entry levels of three dungeons of map 751.
-- For acore_world. Only table dc_teleporter. No build. Takes effect at the next start or with the command: .dc teleporter reload
-- All five stand in the menu 800 "Dark Chaos dungeons", which only game masters see. Way back: 06_fallen_kingdom_dungeons_undo.sql
DELETE FROM `dc_teleporter` WHERE `id` IN (812, 813);
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `faction`, `security_level`, `comment`, `icon`, `name`, `map`, `x`, `y`, `z`, `o`) VALUES
(812, 800, 2, -1, 0, 'same place as .tele dcgilneascity', 2, 'Gilneas City (130+)', 815, -1100, 2237.75, 182.86, 2.6),
(813, 800, 2, -1, 0, 'same place as .tele dcscarletcitadel', 2, 'Scarlet Citadel (132+)', 816, 66, 11, 18.78, 0);
UPDATE `dc_teleporter` SET `name` = 'Shadowfang Keep (Cataclysm) (132+)' WHERE `id` = 808 AND `map` = 825;
UPDATE `dc_teleporter` SET `name` = 'Stratholme (DC) (150+)' WHERE `id` = 809 AND `map` = 821;
UPDATE `dc_teleporter` SET `name` = 'Scholomance (DC) (146+)' WHERE `id` = 810 AND `map` = 822;
