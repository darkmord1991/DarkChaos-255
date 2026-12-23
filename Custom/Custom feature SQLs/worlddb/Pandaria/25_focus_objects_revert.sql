-- Undo of 25_focus_objects.sql
UPDATE `gameobject` SET `spawntimesecs` = -180
WHERE `guid` IN (4442176,4442177,4442178,4442179,4442180) AND `id` IN (209893,209913,210918,211168) AND `spawntimesecs` = 180;
