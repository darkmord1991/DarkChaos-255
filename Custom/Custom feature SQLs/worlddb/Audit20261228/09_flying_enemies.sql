-- Winged enemies that could not fly (12-28)
--
-- These ten kinds hang in the air at some of their places, up to 120 yards above the ground, but were not allowed to fly. They
-- attacked everybody who came near and could not come down, and nobody could reach them: a fight without an end. Three bots
-- stood under the Obsidian Hatchlings for more than two hours. Nine kinds have the flight mark in the 5.4.8 data, or hover far
-- above any floor like the hatchlings; where they stand on the ground nothing changes.
--   50540 Obsidian Hatchling, 72 in Obsidia's cave (753)
--   50600 Dragonmaw Skyclaw, 6 at the Bastion of Twilight (753)
--   52026 Dragonmaw Skyclaw, 4 (753)
--   4302726 Scorched Guardian, 11 in the Badlands (753)
--   4302931 Zaricotl, 2 in the Badlands (753)
--   3641027 Wormwing Screecher, 46 in Hyjal (750)
--   3641028 Wormwing Swifttalon, 45 in Hyjal (750)
--   3606377 Thunderhead Stagwing, 11 in Azshara (750)
--   4149251 Wild Gryphon, 16 in Hillsbrad (751)
--   4205430 Searing Roc, 33 in Tanaris (752)
-- Active from the next server start. Undo: 09_flying_enemies_revert.sql

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (50540, 50600, 52026, 4302726, 4302931, 3641027, 3641028, 3606377, 4149251, 4205430);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(50540, 1, 1, 1, 0, 0, 0, 0),
(50600, 1, 1, 1, 0, 0, 0, 0),
(52026, 1, 1, 1, 0, 0, 0, 0),
(4302726, 1, 1, 1, 0, 0, 0, 0),
(4302931, 1, 1, 1, 0, 0, 0, 0),
(3641027, 1, 1, 1, 0, 0, 0, 0),
(3641028, 1, 1, 1, 0, 0, 0, 0),
(3606377, 1, 1, 1, 0, 0, 0, 0),
(4149251, 1, 1, 1, 0, 0, 0, 0),
(4205430, 1, 1, 1, 0, 0, 0, 0);
