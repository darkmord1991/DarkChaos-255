-- Undo of 38_arrival_quests.sql: only the two envoys on map 753 give the arrival quests again.

DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((54616, 29548), (66656, 29690));
