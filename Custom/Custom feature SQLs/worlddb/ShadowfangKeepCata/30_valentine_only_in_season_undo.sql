-- Shadowfang Keep (map 825): takes 30_valentine_only_in_season.sql back. Before it the map had no event links at all.

DELETE FROM `game_event_creature` WHERE `eventEntry` = 8 AND `guid` IN (SELECT `guid` FROM `creature` WHERE `map` = 825);
DELETE FROM `game_event_gameobject` WHERE `eventEntry` = 8 AND `guid` IN (SELECT `guid` FROM `gameobject` WHERE `map` = 825);
