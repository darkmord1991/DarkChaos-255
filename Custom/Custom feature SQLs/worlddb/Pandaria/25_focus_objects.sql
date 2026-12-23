-- Pandaria: five focus objects the 5.4.8 dump stores with a negative respawn time. The core does not spawn such an object
-- until a script asks for it, and nothing here asks: "Oil Stop" (30614, Kun-Lai) could not be finished, because the
-- Empty Oil Vial works only beside the Yaungol Oil 211168. Needs a restart. Undo: 25_focus_objects_revert.sql
UPDATE `gameobject` SET `spawntimesecs` = 180
WHERE `guid` IN (4442176,4442177,4442178,4442179,4442180) AND `id` IN (209893,209913,210918,211168) AND `spawntimesecs` = -180;
