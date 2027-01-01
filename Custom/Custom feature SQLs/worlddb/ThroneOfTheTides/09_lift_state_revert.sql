-- Throne of the Tides (map 643): takes back 09_lift_state.sql (the server then leaves the lift out again)
--
-- Needs a restart.

UPDATE `gameobject` SET `state` = 24 WHERE `guid` = 7220010 AND `id` = 207209 AND `map` = 643;
