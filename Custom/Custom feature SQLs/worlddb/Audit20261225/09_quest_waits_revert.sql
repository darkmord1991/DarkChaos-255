-- Undo of 09_quest_waits.sql (acore_world)

UPDATE `gameobject_template` SET `Data2` = 20000 WHERE `entry` = 3802731;
UPDATE `creature` SET `spawntimesecs` = 1800 WHERE `id` IN (58474, 58768, 58769, 58771, 58778, 58817, 58949, 62880, 62881, 63101, 63240, 63695, 63977, 63978) AND `guid` IN (4433854, 4434397, 4433446, 4432040, 4432745, 4433714, 4435108, 4433821, 4432759, 4435335, 4433453, 4432732, 4435083, 4434817);
UPDATE `creature` SET `spawntimesecs` = 3200 WHERE `id` IN (65612) AND `guid` IN (4404655);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
