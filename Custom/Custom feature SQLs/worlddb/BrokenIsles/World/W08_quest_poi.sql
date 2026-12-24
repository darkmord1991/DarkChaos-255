-- Broken Isles: quest areas on maps without a picture go to their zone's map, Dalaran's to floor 1. Built by w_poi.py.
-- After every zone's 05_quests.sql. Safe to run again.

UPDATE `quest_poi` SET `WorldMapAreaId` = 1231 WHERE `MapID` = 1220 AND `WorldMapAreaId` = 1233;

UPDATE `quest_poi` SET `WorldMapAreaId` = 1231 WHERE `MapID` = 1220 AND `WorldMapAreaId` = 1235;

UPDATE `quest_poi` SET `WorldMapAreaId` = 1229 WHERE `MapID` = 1220 AND `WorldMapAreaId` = 1234;

UPDATE `quest_poi` SET `Floor` = 1 WHERE `MapID` = 1220 AND `WorldMapAreaId` = 1226 AND `Floor` = 0;
