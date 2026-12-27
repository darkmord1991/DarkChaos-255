-- What a hunter's pet eats, and what a pet does for its hunter (class pet expansion, stage 3).
-- Written by tools/pets/gen_pet_feeding.py.
-- Database: acore_world. Run it while the server is stopped and BEFORE the new worldserver starts: a server that knows
-- this stage ends at startup when the two tables are missing.
-- The spells 970161-970166, 970171-970176 and 970181-970190 must be in the server's Spell.dbc. What is missing there is left out,
-- with a line in the log.

CREATE TABLE IF NOT EXISTS `dc_pet_food_buffs` (
  `food_type` TINYINT UNSIGNED NOT NULL COMMENT 'item_template.FoodType',
  `spell` INT UNSIGNED NOT NULL,
  `favourite_spell` INT UNSIGNED NOT NULL COMMENT 'when it is the favourite food of the pet',
  `comment` VARCHAR(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '',
  PRIMARY KEY (`food_type`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: bonus of a fed hunter pet';

CREATE TABLE IF NOT EXISTS `dc_pet_companion_auras` (
  `family` TINYINT UNSIGNED NOT NULL COMMENT 'CreatureFamily.dbc',
  `spell` INT UNSIGNED NOT NULL COMMENT 'passive of the pet with an effect for its owner',
  `comment` VARCHAR(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '',
  PRIMARY KEY (`family`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: what a pet does for its hunter';

DELETE FROM `dc_pet_food_buffs`;
INSERT INTO `dc_pet_food_buffs` (`food_type`, `spell`, `favourite_spell`, `comment`) VALUES
(1, 970161, 970171, 'Meat: Deals 6% more damage. Favourite: Deals 9% more damage.'),
(2, 970162, 970172, 'Fish: Critical chance increased by 6%. Favourite: Critical chance increased by 9%.'),
(3, 970163, 970173, 'Cheese: Has 6% more health. Favourite: Has 9% more health.'),
(4, 970164, 970174, 'Bread: Has 14% more armor. Favourite: Has 21% more armor.'),
(5, 970165, 970175, 'Fungus: Takes 10% less magic damage. Favourite: Takes 15% less magic damage.'),
(6, 970166, 970176, 'Fruit: Attacks and runs 8% faster. Favourite: Attacks and runs 12% faster.');

-- Wolves are not in here: Furious Howl is for their hunter already.
DELETE FROM `dc_pet_companion_auras`;
INSERT INTO `dc_pet_companion_auras` (`family`, `spell`, `comment`) VALUES
(2, 970182, 'Cat: Eye of the Predator. Deals 1% more damage.'),
(3, 970185, 'Spider: Loose Threads. Slows and roots are 10% shorter.'),
(4, 970188, 'Bear: In Good Paws. Has 5% more armor.'),
(5, 970187, 'Boar: Strength of the Herd. Has 2% more health.'),
(6, 970188, 'Crocolisk: In Good Paws. Has 5% more armor.'),
(7, 970183, 'Carrion Bird: Following the Wind. Runs 4% faster.'),
(8, 970184, 'Crab: Behind the Shell. Takes 2% less Physical damage.'),
(9, 970187, 'Gorilla: Strength of the Herd. Has 2% more health.'),
(11, 970182, 'Raptor: Eye of the Predator. Deals 1% more damage.'),
(12, 970187, 'Tallstrider: Strength of the Herd. Has 2% more health.'),
(20, 970186, 'Scorpid: Used to Venom. Takes 4% less Nature damage.'),
(21, 970184, 'Turtle: Behind the Shell. Takes 2% less Physical damage.'),
(24, 970183, 'Bat: Following the Wind. Runs 4% faster.'),
(25, 970181, 'Hyena: Pack Instinct. Critical chance increased by 1%.'),
(26, 970183, 'Bird of Prey: Following the Wind. Runs 4% faster.'),
(27, 970189, 'Wind Serpent: Elemental Kinship. Takes 3% less magic damage.'),
(30, 970189, 'Dragonhawk: Elemental Kinship. Takes 3% less magic damage.'),
(31, 970182, 'Ravager: Eye of the Predator. Deals 1% more damage.'),
(32, 970184, 'Warp Stalker: Behind the Shell. Takes 2% less Physical damage.'),
(33, 970190, 'Sporebat: Soothing Wings. Abilities cost 4% less mana.'),
(34, 970183, 'Nether Ray: Following the Wind. Runs 4% faster.'),
(35, 970186, 'Serpent: Used to Venom. Takes 4% less Nature damage.'),
(37, 970190, 'Moth: Soothing Wings. Abilities cost 4% less mana.'),
(38, 970189, 'Chimaera: Elemental Kinship. Takes 3% less magic damage.'),
(39, 970182, 'Devilsaur: Eye of the Predator. Deals 1% more damage.'),
(41, 970185, 'Silithid: Loose Threads. Slows and roots are 10% shorter.'),
(42, 970188, 'Worm: In Good Paws. Has 5% more armor.'),
(43, 970187, 'Rhino: Strength of the Herd. Has 2% more health.'),
(44, 970186, 'Wasp: Used to Venom. Takes 4% less Nature damage.'),
(45, 970189, 'Core Hound: Elemental Kinship. Takes 3% less magic damage.'),
(46, 970182, 'Spirit Beast: Eye of the Predator. Deals 1% more damage.'),
(50, 970181, 'Fox: Pack Instinct. Critical chance increased by 1%.'),
(52, 970181, 'Dog: Pack Instinct. Critical chance increased by 1%.'),
(55, 970185, 'Shale Spider: Loose Threads. Slows and roots are 10% shorter.'),
(56, 970187, 'Direhorn: Strength of the Herd. Has 2% more health.'),
(57, 970183, 'Feathermane: Following the Wind. Runs 4% faster.'),
(58, 970184, 'Mechanical: Behind the Shell. Takes 2% less Physical damage.'),
(59, 970184, 'Quilen: Behind the Shell. Takes 2% less Physical damage.'),
(60, 970188, 'Blood Beast: In Good Paws. Has 5% more armor.');

DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970181 AND 970190;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(970181, 'spell_dc_pet_companion_aura'),
(970182, 'spell_dc_pet_companion_aura'),
(970183, 'spell_dc_pet_companion_aura'),
(970184, 'spell_dc_pet_companion_aura'),
(970185, 'spell_dc_pet_companion_aura'),
(970186, 'spell_dc_pet_companion_aura'),
(970187, 'spell_dc_pet_companion_aura'),
(970188, 'spell_dc_pet_companion_aura'),
(970189, 'spell_dc_pet_companion_aura'),
(970190, 'spell_dc_pet_companion_aura');
