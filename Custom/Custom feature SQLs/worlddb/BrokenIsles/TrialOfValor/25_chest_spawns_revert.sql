-- Broken Isles: Trial of Valor (map 1648): Odyn's chest, one spawn per difficulty
-- Undo: 25_chest_spawns.sql

DELETE FROM `gameobject` WHERE `guid` IN (6040001,6040002,6040003,6040004);
