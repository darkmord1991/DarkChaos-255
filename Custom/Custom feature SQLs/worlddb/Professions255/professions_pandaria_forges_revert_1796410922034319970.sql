-- Undo of rev_1796410922034319400.sql: removes the six forge and anvil spawns beside the Pandaria
-- trainers 65092, 65098 and 67024 (guids 3889900-3889905). Takes effect at the next server start.

DELETE FROM `gameobject` WHERE `guid` = 3889900 AND `id` = 211464;
DELETE FROM `gameobject` WHERE `guid` = 3889901 AND `id` = 209886;
DELETE FROM `gameobject` WHERE `guid` = 3889902 AND `id` = 211464;
DELETE FROM `gameobject` WHERE `guid` = 3889903 AND `id` = 209886;
DELETE FROM `gameobject` WHERE `guid` = 3889904 AND `id` = 211464;
DELETE FROM `gameobject` WHERE `guid` = 3889905 AND `id` = 209886;
