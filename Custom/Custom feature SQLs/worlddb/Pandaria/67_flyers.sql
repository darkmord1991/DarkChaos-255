-- Pandaria 67: five kinds of flyers get flight data
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 67_flyers_revert.sql
--
-- Why: the core takes the "no gravity" mark off a moving creature without flight data. Condors, moths, winged mantid and paratroopers
-- hang up to 200 yards above the ground here and lost it at their first step.

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (59782, 59832, 62758, 63725, 63782);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(59782, 1, 0, 1, 0, NULL, NULL, NULL),
(59832, 1, 0, 1, 0, NULL, NULL, NULL),
(62758, 1, 0, 1, 0, NULL, NULL, NULL),
(63725, 1, 0, 1, 0, NULL, NULL, NULL),
(63782, 1, 0, 1, 0, NULL, NULL, NULL);
