-- DarkChaos: undo cata_dungeon_teleporter.sql (removes the two Cata menus and their seven destinations).
-- Reload in game with `.dc teleporter reload`.
DELETE FROM `dc_teleporter` WHERE `parent` IN (170, 350);
DELETE FROM `dc_teleporter` WHERE `id` IN (170, 171, 172, 173, 174, 175, 350, 351, 352);
