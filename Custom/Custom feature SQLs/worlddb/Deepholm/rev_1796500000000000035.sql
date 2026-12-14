-- DarkChaos: Deepholm - quest turn-in map points on the NPC that takes the quest
--
-- A bot hands a finished quest in at the quest's turn-in map point (quest_poi, ObjectiveIndex -1). It moves to the
-- turn-in NPC's own spawn only when one stands within 60 yd of that point (turnInSpawnRadius); otherwise it waits at
-- the point for five minutes and gives the quest up (cannot_turn_in). Three Deepholm quests keep Cata's turn-in point
-- although rev ...030 gave them another turn-in NPC. Log check 2026-12-12: 136 bots held Diplomacy First complete,
-- 74 had handed it in; Violent Gale 9 waiting. Four other quests have no turn-in point at all: bots fall back to the
-- spawn index, but players get no turn-in mark on their map. Players see the same points on their map.
--
--   quest  turn-in NPC                         point before          point now
--   26247  Diplomacy First, Mylra 44010        1110, -310            3, -236      (was 1,109 yd from her)
--   26426  Violent Gale, Diamant 42467         1927, 80              1345, 170    (589 yd)
--   27934  One With the Ground, Slate 47195    -234, 658             153, 1489    (916 yd)
--   27040  Decryption Made Easy, Mowi 44799    none                  1048, 640    (new POI 1)
--   27041  Decryption Made Easy, Rowe 44823    none                  1094, 437    (new POI 1)
--   26261  Question the Slaves, Maruut 43065   none                  996, 521     (new POI 2)
--   28869  Pebble, Pebble 49956                none                  1897, 721    (new POI 0; the Shuddering
--                                                                                  Spires Pebble of rev ...030)
--
-- Not changed: The Twilight Flight 26831 (its point stands on Terrath the Steady 42614, one of its two turn-in NPCs).
-- Undo: turnin_revert_1796500000000000035.sql puts the old points back and removes the four new POIs.
-- Apply to acore_world, then restart the worldserver. Not `.reload quest_poi`: it rebuilds the point lists while
-- bots read them on the map threads.

UPDATE `quest_poi_points` SET `X` = 3, `Y` = -236 WHERE `QuestID` = 26247 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 1345, `Y` = 170 WHERE `QuestID` = 26426 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 153, `Y` = 1489 WHERE `QuestID` = 27934 AND `Idx1` = 0 AND `Idx2` = 0;

DELETE FROM `quest_poi` WHERE (`QuestID`, `id`) IN ((27040, 1), (27041, 1), (26261, 2), (28869, 0));
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`,
    `VerifiedBuild`) VALUES
(27040, 1, -1, 646, 640, 0, 0, 3, 0),
(27041, 1, -1, 646, 640, 0, 0, 3, 0),
(26261, 2, -1, 646, 640, 0, 0, 3, 0),
(28869, 0, -1, 646, 640, 0, 0, 3, 0);

DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`) IN ((27040, 1), (27041, 1), (26261, 2), (28869, 0));
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(27040, 1, 0, 1048, 640, 0),
(27041, 1, 0, 1094, 437, 0),
(26261, 2, 0, 996, 521, 0),
(28869, 0, 0, 1897, 721, 0);
