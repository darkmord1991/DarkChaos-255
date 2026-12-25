-- Quest targets that were gone for hours or half an hour (2026-12-25)
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 09_quest_waits_revert.sql
--
-- Lightning Channel (Lightning in a Bottle, 25353 Alliance, 25355 Horde, Hyjal on map 750): each of the eight gave its jar once and then stayed
-- empty for 5.5 hours. The Cataclysm data says 20000, which this server reads as seconds; 20 seconds are meant.
-- Fifteen single creatures in Pandaria, asked for by quests from level 230 on (most of them dailies of the Golden Lotus), came back after 30
-- minutes, the Windward Saber after 53. They now need 2 or 5 minutes, as in the Battle for Azeroth data (Baolai and Vyraxxis as their neighbours).
-- The last line makes the clients read the channel again.

UPDATE `gameobject_template` SET `Data2` = 20 WHERE `entry` = 3802731;

UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` IN (58474, 58771, 58778, 62881, 63101, 63240, 63695, 63977, 63978, 65612) AND `guid` IN (4433854, 4432040, 4432745, 4432759, 4435335, 4433453, 4432732, 4435083, 4434817, 4404655);
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` IN (58768, 58769, 58817, 58949, 62880) AND `guid` IN (4434397, 4433446, 4433714, 4435108, 4433821);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
