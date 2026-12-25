-- Quest targets with a level far above their quest (2026-12-25)
--
-- 1. Dragonmaw Black Drake 48197 (Tear Them From the Sky! 28280, Twilight Highlands): level 188 in the middle of level 171-173
--    creatures, and the quest starts at 168. It gets the level, health and damage of the other Black Drakes there (52025).
-- 2. Fourteen helper creatures that only count for a quest and never stand in the world (kegs, tanks, caravan, naga, camels) are
--    6 to 13 levels above their quests. A player notices nothing, but a bot takes a quest only if its target is at most 3 levels
--    above itself, so bots start these quests much too late. They get the level at which their quest starts.
--
-- Run any time, works from the next server start. Can be run twice. Way back: 20_quest_target_levels_revert.sql

UPDATE `creature_template` SET `minlevel` = 171, `maxlevel` = 173, `HealthModifier` = 0.9128, `DamageModifier` = 0.8098 WHERE `entry` = 48197;

UPDATE `creature_template` SET `minlevel` = 168, `maxlevel` = 168 WHERE `entry` IN (43654, 45192, 45580, 45581, 45767, 45998, 46108, 46109, 46551, 47416, 48762); -- Twilight Highlands: 26621, 27178, 27468, 27516, 27584, 27622, 27747, 28043, 28409
UPDATE `creature_template` SET `minlevel` = 173, `maxlevel` = 173 WHERE `entry` = 48712; -- Words and Music By... 28413
UPDATE `creature_template` SET `minlevel` = 158, `maxlevel` = 158 WHERE `entry` IN (48757, 51199); -- Uldum: Punish the Trespassers 28499, Camel Tow 28352
