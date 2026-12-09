-- DarkChaos: Deepholm - quest map points on the credit markers of rev 030
--
-- A bot works an objective at the quest's map point (quest_poi): it counts 10 yd as arrived and looks around there
-- for five minutes. A credit marker of rev ...030 farther away than its sight range is never seen, and the bot drops
-- the quest. Bot stats of the first night after 030 (2026-12-07): Gunship Down taken 93 times, finished 0. The
-- points of seven quests are off: two have the points of their two objectives swapped (Violent Gale, Don't. Stop.
-- Moving.), the rest stand 20-155 yd from the marker. Each objective's point now stands on its marker; Rallying the
-- Earthen Ring gets one point per marker in place of the area outline. Players see the same points on their map.
--
--   quest  objective (marker)           point before                         point now
--   26245  First Clue 43027             220, 170                             274, 192
--          Second Clue 43028            248, 210                             196, 160
--          Third Clue 43029             253, 169                             287, 320
--   26426  Felsen 44281                 1927, 84 (Crumbling Depths)          1721, 413
--          Crumbling Depths 44282       1763, 427 (Felsen)                   1927, 84
--   26501  Sealing the Way 01-04        483,1585 390,1652 457,1736 533,1657  411,1659 421,1718 457,1727 491,1660
--   26656  Terrath 46139                2293, 448 (Rockcandy)                2137, 1015
--          Rockcandy 43597              2140, 1019 (Terrath)                 2293, 448
--   26752  Therazane 44051              2357, 147                            2386, 177
--   26827  Earthen Ring Rally 44133     outline of 12 points                 970,605 1091,578 1021,431 1067,635
--                                                                            1073,609
--   27010  Eavesdropping 44938          546, -762                            563, -748
--
-- Undo: questfix_revert_1796500000000000031.sql puts the old points back.
-- Apply to acore_world, then restart the worldserver. Not `.reload quest_poi`: it rebuilds the point lists while
-- bots read them on the map threads.

UPDATE `quest_poi_points` SET `X` = 274, `Y` = 192 WHERE `QuestID` = 26245 AND `Idx1` = 3 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 196, `Y` = 160 WHERE `QuestID` = 26245 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 287, `Y` = 320 WHERE `QuestID` = 26245 AND `Idx1` = 2 AND `Idx2` = 0;

UPDATE `quest_poi_points` SET `X` = 1721, `Y` = 413 WHERE `QuestID` = 26426 AND `Idx1` = 2 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 1927, `Y` = 84 WHERE `QuestID` = 26426 AND `Idx1` = 1 AND `Idx2` = 0;

UPDATE `quest_poi_points` SET `X` = 411, `Y` = 1659 WHERE `QuestID` = 26501 AND `Idx1` = 4 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 421, `Y` = 1718 WHERE `QuestID` = 26501 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 457, `Y` = 1727 WHERE `QuestID` = 26501 AND `Idx1` = 2 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 491, `Y` = 1660 WHERE `QuestID` = 26501 AND `Idx1` = 3 AND `Idx2` = 0;

UPDATE `quest_poi_points` SET `X` = 2137, `Y` = 1015 WHERE `QuestID` = 26656 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 2293, `Y` = 448 WHERE `QuestID` = 26656 AND `Idx1` = 1 AND `Idx2` = 0;

UPDATE `quest_poi_points` SET `X` = 2386, `Y` = 177 WHERE `QuestID` = 26752 AND `Idx1` = 1 AND `Idx2` = 0;

-- 26827: POI 1 keeps the first marker, POIs 2-5 are new, one per further marker (same objective 0).
DELETE FROM `quest_poi` WHERE `QuestID` = 26827 AND `id` BETWEEN 2 AND 5;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`,
    `VerifiedBuild`) VALUES
(26827, 2, 0, 646, 640, 0, 0, 1, 0),
(26827, 3, 0, 646, 640, 0, 0, 1, 0),
(26827, 4, 0, 646, 640, 0, 0, 1, 0),
(26827, 5, 0, 646, 640, 0, 0, 1, 0);
DELETE FROM `quest_poi_points` WHERE `QuestID` = 26827 AND `Idx1` BETWEEN 1 AND 5;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(26827, 1, 0, 970, 605, 0),
(26827, 2, 0, 1091, 578, 0),
(26827, 3, 0, 1021, 431, 0),
(26827, 4, 0, 1067, 635, 0),
(26827, 5, 0, 1073, 609, 0);

UPDATE `quest_poi_points` SET `X` = 563, `Y` = -748 WHERE `QuestID` = 27010 AND `Idx1` = 2 AND `Idx2` = 0;
