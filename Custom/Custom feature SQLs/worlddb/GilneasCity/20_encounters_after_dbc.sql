-- --------------------------------------------------------------------------
-- Gilneas City (map 815): boss credit for the group finder
--
-- Run this only when DungeonEncounter rows 3730-3737 and LFGDungeons row 1650 exist in the server DBC.
-- Before that the core logs one error per row and skips it.
-- Written by tools/gen_gilneas_city.py: change the script, not this file.
-- --------------------------------------------------------------------------

DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3730 AND 3737;
INSERT INTO `instance_encounters` (`entry`, `creditType`, `creditEntry`, `lastEncounterDungeon`, `comment`) VALUES
(3730, 0, 5840003, 0, 'Matthias Holtz'),
(3731, 0, 5840004, 0, 'Packmaster Ragetooth'),
(3732, 0, 5840005, 0, 'Judge Sutherland'),
(3733, 0, 5840006, 0, 'Dustivan Blackcowl'),
(3734, 0, 5840007, 0, 'Marshal Magnus Greystone'),
(3735, 0, 5840001, 0, 'Regent-Lady Celia Harlow'),
(3736, 0, 5840002, 0, 'Regent-Lord Mortimer Harlow'),
(3737, 0, 5840000, 1650, 'Genn Greymane');
