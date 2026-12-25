-- Broken Isles: quest credit at once instead of at the end of a scene (2026-12-25).
--
-- In 20 places the credit for talking to somebody, or for using a quest item on them, stood at the end of a timed
-- list, 2 to 67 seconds later. A creature plays one list at a time: whoever came while it ran got nothing, and the
-- credit went to the last person who had set off anything. Now the click itself gives it, the scene still plays.
-- Seen with "Oculeth's Workshop" (40011): 49 bots held it, 11 of them stood next to him, nobody had finished it.
--
-- Run any time, works from the next server start. Can be run twice. Way back: 2026_12_25_24_credit_at_once_undo.sql

-- Prince Farondis: Trailing the Tidestone (37497), 2 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 88115 AND `source_type` = 0 AND `id` IN (1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(88115, 0, 1, 0, 61, 100, 33, 90077, 7, 'Prince Farondis - Linked to event 0 - Quest credit 90077 at once (DC)');
UPDATE `smart_scripts` SET `link` = 1 WHERE `entryorguid` = 88115 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 8811500;

-- First Arcanist Thalyssra: Scenes from a Memory (40325, 40830, 42487, 43568, 44742), 5 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97140 AND `source_type` = 0 AND `id` IN (17);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(97140, 0, 17, 0, 61, 100, 33, 97140, 7, 'First Arcanist Thalyssra - Linked to event 9 - Quest credit 97140 at once (DC)');
UPDATE `smart_scripts` SET `link` = 17 WHERE `entryorguid` = 97140 AND `source_type` = 0 AND `id` = 9 AND `action_type` = 80 AND `action_param1` = 9714004;

-- Fjolrik: Band of Blood Brothers (40320), 5 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99563 AND `source_type` = 0 AND `id` IN (2);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(99563, 0, 2, 0, 61, 100, 33, 99621, 7, 'Fjolrik - Linked to event 0 - Quest credit 99621 at once (DC)');
UPDATE `smart_scripts` SET `link` = 2 WHERE `entryorguid` = 99563 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 9956300;

-- Stokalfr: Band of Blood Brothers (40320), 5 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99564 AND `source_type` = 0 AND `id` IN (2);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(99564, 0, 2, 0, 61, 100, 33, 99622, 7, 'Stokalfr - Linked to event 0 - Quest credit 99622 at once (DC)');
UPDATE `smart_scripts` SET `link` = 2 WHERE `entryorguid` = 99564 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 9956400;

-- Chief Telemancer Oculeth: Oculeth's Workshop (40011), 25 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101499 AND `source_type` = 0 AND `id` IN (6);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(101499, 0, 6, 0, 61, 100, 33, 101499, 7, 'Chief Telemancer Oculeth - Linked to event 1 - Quest credit 101499 at once (DC)');
UPDATE `smart_scripts` SET `link` = 6 WHERE `entryorguid` = 101499 AND `source_type` = 0 AND `id` = 1 AND `action_type` = 80 AND `action_param1` = 10149901;

-- Ly'leth Lunastre: Lady Lunastre (41877, 43309, 43317, 43318), 5 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107632 AND `source_type` = 0 AND `id` IN (12);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(107632, 0, 12, 0, 61, 100, 33, 107632, 7, 'Ly''leth Lunastre - Linked to event 6 - Quest credit 107632 at once (DC)');
UPDATE `smart_scripts` SET `link` = 12 WHERE `entryorguid` = 107632 AND `source_type` = 0 AND `id` = 6 AND `action_type` = 80 AND `action_param1` = 10763204;

-- Emmigosa: On the Brink (38015), 5 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107961 AND `source_type` = 0 AND `id` IN (1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(107961, 0, 1, 0, 61, 100, 33, 107961, 7, 'Emmigosa - Linked to event 0 - Quest credit 107961 at once (DC)');
UPDATE `smart_scripts` SET `link` = 1 WHERE `entryorguid` = 107961 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 10796100;

-- Cedonu: On the Brink (38015), 5 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107962 AND `source_type` = 0 AND `id` IN (1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(107962, 0, 1, 0, 61, 100, 33, 107962, 7, 'Cedonu - Linked to event 0 - Quest credit 107962 at once (DC)');
UPDATE `smart_scripts` SET `link` = 1 WHERE `entryorguid` = 107962 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 10796200;

-- Berazus: On the Brink (38015), 5 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107964 AND `source_type` = 0 AND `id` IN (1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(107964, 0, 1, 0, 61, 100, 33, 107964, 7, 'Berazus - Linked to event 0 - Quest credit 107964 at once (DC)');
UPDATE `smart_scripts` SET `link` = 1 WHERE `entryorguid` = 107964 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 10796400;

-- Donatien: Dispensing Compassion (41148), 5 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108344 AND `source_type` = 0 AND `id` IN (3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(108344, 0, 3, 0, 61, 100, 33, 107636, 7, 'Donatien - Linked to event 0 - Quest credit 107636 at once (DC)');
UPDATE `smart_scripts` SET `link` = 3 WHERE `entryorguid` = 108344 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 10834400;

-- Clotaire: Dispensing Compassion (41148), 5 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108345 AND `source_type` = 0 AND `id` IN (3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(108345, 0, 3, 0, 61, 100, 33, 107636, 7, 'Clotaire - Linked to event 0 - Quest credit 107636 at once (DC)');
UPDATE `smart_scripts` SET `link` = 3 WHERE `entryorguid` = 108345 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 10834500;

-- Lunette: Dispensing Compassion (41148), 5 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108346 AND `source_type` = 0 AND `id` IN (3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(108346, 0, 3, 0, 61, 100, 33, 107636, 7, 'Lunette - Linked to event 0 - Quest credit 107636 at once (DC)');
UPDATE `smart_scripts` SET `link` = 3 WHERE `entryorguid` = 108346 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 10834600;

-- Ambrena: Dispensing Compassion (41148), 5 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108347 AND `source_type` = 0 AND `id` IN (3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(108347, 0, 3, 0, 61, 100, 33, 107636, 7, 'Ambrena - Linked to event 0 - Quest credit 107636 at once (DC)');
UPDATE `smart_scripts` SET `link` = 3 WHERE `entryorguid` = 108347 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 10834700;

-- Ailen Astravar: Thinly Veiled Threats (43312), 3 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 110680 AND `source_type` = 0 AND `id` IN (1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(110680, 0, 1, 0, 61, 100, 33, 110680, 7, 'Ailen Astravar - Linked to event 0 - Quest credit 110680 at once (DC)');
UPDATE `smart_scripts` SET `link` = 1 WHERE `entryorguid` = 110680 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 11068000;

-- Arluelle: Arluin's Request (43569), 4 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 110698 AND `source_type` = 0 AND `id` IN (3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(110698, 0, 3, 0, 61, 100, 33, 112173, 7, 'Arluelle - Linked to event 0 - Quest credit 112173 at once (DC)');
UPDATE `smart_scripts` SET `link` = 3 WHERE `entryorguid` = 110698 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 11069800;

-- Arluelle: Arluin's Request (43569), 2 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 110698 AND `source_type` = 0 AND `id` IN (4);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(110698, 0, 4, 0, 61, 100, 33, 110698, 7, 'Arluelle - Linked to event 1 - Quest credit 110698 at once (DC)');
UPDATE `smart_scripts` SET `link` = 4 WHERE `entryorguid` = 110698 AND `source_type` = 0 AND `id` = 1 AND `action_type` = 80 AND `action_param1` = 11069801;

-- Margaux: The Old Fashioned Way (42835), 10 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112055 AND `source_type` = 0 AND `id` IN (4);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(112055, 0, 4, 0, 61, 100, 33, 109204, 7, 'Margaux - Linked to event 0 - Quest credit 109204 at once (DC)');
UPDATE `smart_scripts` SET `link` = 4 WHERE `entryorguid` = 112055 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 11205500;

-- First Arcanist Thalyssra: On Public Display (44753), 67 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115557 AND `source_type` = 0 AND `id` IN (3, 4);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(115557, 0, 3, 4, 61, 100, 33, 115557, 7, 'First Arcanist Thalyssra - Linked to event 0 - Quest credit 115557 at once (DC)'),
(115557, 0, 4, 0, 61, 100, 33, 115552, 7, 'First Arcanist Thalyssra - Linked to event 0 - Quest credit 115552 at once (DC)');
UPDATE `smart_scripts` SET `link` = 3 WHERE `entryorguid` = 115557 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 11555700;

-- Chief Telemancer Oculeth: Crackdown (38695), 8 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115710 AND `source_type` = 0 AND `id` IN (14);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(115710, 0, 14, 0, 61, 100, 33, 115754, 7, 'Chief Telemancer Oculeth - Linked to event 0 - Quest credit 115754 at once (DC)');
UPDATE `smart_scripts` SET `link` = 14 WHERE `entryorguid` = 115710 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 11571000;

-- Arluelle: Visitor in Shal'Aran (44955), 10 s before
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116085 AND `source_type` = 0 AND `id` IN (5);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(116085, 0, 5, 0, 61, 100, 33, 116085, 7, 'Arluelle - Linked to event 0 - Quest credit 116085 at once (DC)');
UPDATE `smart_scripts` SET `link` = 5 WHERE `entryorguid` = 116085 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 80 AND `action_param1` = 11608500;

-- "Dispensing Compassion" counts four talks: the late credit goes, or each talk would count twice.
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (10834400, 10834500, 10834600, 10834700) AND `source_type` = 9 AND `id` = 3 AND `action_type` = 33 AND `action_param1` = 107636;
