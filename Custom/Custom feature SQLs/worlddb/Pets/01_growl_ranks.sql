-- Growl of the hunter pets: seven ranks above level 80 (class pet expansion, stage 0c).
-- Written by tools/pets/gen_growl_ranks.py.
-- Database: acore_world. Run it only while the server is stopped AND the new Spell.dbc and SkillLineAbility.dbc
-- (spells 970001-970007) lie in the server's dbc folder. Without them the server drops all ranks of Growl.

DELETE FROM `spell_ranks` WHERE `spell_id` BETWEEN 970001 AND 970007;
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
(2649, 970001, 10),
(2649, 970002, 11),
(2649, 970003, 12),
(2649, 970004, 13),
(2649, 970005, 14),
(2649, 970006, 15),
(2649, 970007, 16);
