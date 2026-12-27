-- The levels of the bond with a class pet (class pet expansion, stage 4).
-- Written by tools/pets/gen_pet_bond.py.
-- Database: acore_world. Run it while the server is stopped and BEFORE the new worldserver starts: a server that knows
-- this stage ends at startup when the table is missing.
-- The glow of level 7 is spell 970201 in the server's Spell.dbc. Without it a pet has no glow and nothing else changes.

CREATE TABLE IF NOT EXISTS `dc_pet_bond_levels` (
  `level` TINYINT UNSIGNED NOT NULL,
  `points` INT UNSIGNED NOT NULL COMMENT 'dc_pet_identity.bond from which on a pet has this level',
  `comment` VARCHAR(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '',
  PRIMARY KEY (`level`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: bond with a class pet';

DELETE FROM `dc_pet_bond_levels`;
INSERT INTO `dc_pet_bond_levels` (`level`, `points`, `comment`) VALUES
(1, 30, ''),
(2, 80, 'title'),
(3, 200, 'second quirk'),
(4, 450, ''),
(5, 850, 'hunter pets: a Temperament Tonic, others: a name of their own'),
(6, 1500, ''),
(7, 2400, 'glow'),
(8, 3600, 'second title'),
(9, 5000, ''),
(10, 7000, 'hunter pets: one talent point');
