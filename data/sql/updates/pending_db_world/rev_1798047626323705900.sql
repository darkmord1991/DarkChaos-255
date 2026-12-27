-- Two animals in Teldrassil have a broken wander distance (1,734,830 and 23,494 yards). Every point that they pick is
-- off the map, so they never move. The new values are the usual ones of the same creatures in this zone.
UPDATE `creature` SET `wander_distance` = 20 WHERE `guid` = 49572 AND `id` = 2031 AND `wander_distance` > 1000; -- Young Nightsaber
UPDATE `creature` SET `wander_distance` = 5 WHERE `guid` = 47928 AND `id` = 721 AND `wander_distance` > 1000; -- Rabbit
