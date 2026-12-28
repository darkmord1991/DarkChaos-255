-- Winged enemies that stayed in the air after their first cast (2026-12-28)
-- RUN AGAINST: the world database (acore_world)
--
-- These kinds can fly, but their spell had the flag 64 ("stop moving while in range"): after the first cast they stopped coming
-- closer and went on casting from up to 300 yards above the ground, where nobody on foot reaches them. Two of them stood in the
-- list of endless fights today (Twilight Rider 14 times, Twilight Stormwaker 4 times in 4.5 hours). Now they come down.
--   62563 Shek'zeer Bladesworn, 4 of 62 (870) hang more than 6 yards up
--   66349 Gurubashi Bat Rider, 2 of 2 (870) hang more than 6 yards up
--   66368 Carrion Vulture, 20 of 46 (870) hang more than 6 yards up
--   3616378 Argent Sentry, 9 of 30 (751) hang more than 6 yards up
--   3640573 Twilight Stormwaker, 9 of 9 (750) hang more than 6 yards up
--   3641027 Wormwing Screecher, 24 of 46 (750) hang more than 6 yards up
--   3734282 Twilight Rider, 15 of 15 (750) hang more than 6 yards up
-- Active from the next server start. Undo: 13_flying_casters_revert.sql

UPDATE `smart_scripts` SET `action_param2` = 0 WHERE `entryorguid` = 62563 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 11 AND `action_param1` = 120442 AND `action_param2` = 64;
UPDATE `smart_scripts` SET `action_param2` = 0 WHERE `entryorguid` = 66349 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 11 AND `action_param1` = 24024 AND `action_param2` = 64;
UPDATE `smart_scripts` SET `action_param2` = 0 WHERE `entryorguid` = 66368 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 11 AND `action_param1` = 117516 AND `action_param2` = 64;
UPDATE `smart_scripts` SET `action_param2` = 0 WHERE `entryorguid` = 3616378 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 11 AND `action_param1` = 6660 AND `action_param2` = 64;
UPDATE `smart_scripts` SET `action_param2` = 0 WHERE `entryorguid` = 3640573 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 11 AND `action_param1` = 65060 AND `action_param2` = 64;
UPDATE `smart_scripts` SET `action_param2` = 0 WHERE `entryorguid` = 3641027 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 11 AND `action_param1` = 77160 AND `action_param2` = 64;
UPDATE `smart_scripts` SET `action_param2` = 0 WHERE `entryorguid` = 3734282 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 11 AND `action_param1` = 65060 AND `action_param2` = 64;
