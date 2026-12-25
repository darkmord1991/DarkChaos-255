-- Undo of 67_flyers.sql

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (59782, 59832, 62758, 63725, 63782);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(59832, 1, 0, 0, 0, NULL, NULL, NULL),
(62758, 1, 0, 0, 0, NULL, NULL, NULL),
(63725, 1, 0, 0, 0, NULL, NULL, NULL),
(63782, 1, 0, 0, 0, NULL, NULL, NULL);
