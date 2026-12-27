-- Broken Isles: quest 41989 Blood of My Blood (world database). Takes effect at the next server start.
-- The fight for the second goal starts at the Lunastre Memorial. File 31 had moved the map marker to the Anarys who only talks to her sister.
UPDATE `quest_poi_points` SET `X` = 532, `Y` = 4321 WHERE `QuestID` = 41989 AND `Idx1` = 1 AND `Idx2` = 0;
