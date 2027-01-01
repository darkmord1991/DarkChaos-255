-- Undo of 09_entrance_arch.sql: takes the stone arch around the entrance of Zul'Gurub (map 752) away again

DELETE FROM `gameobject` WHERE `guid` = 7230027;
DELETE FROM `gameobject_template` WHERE `entry` = 859002;
