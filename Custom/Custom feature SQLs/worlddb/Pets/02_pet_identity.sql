-- Temperaments and quirks of class pets (class pet expansion, stage 2).
-- Written by tools/pets/gen_pet_identity.py.
-- Database: acore_world. Run it while the server is stopped and BEFORE the new worldserver starts: a server that knows
-- this stage ends at startup when the two tables are missing.
-- The spells 970101-970146, 970151 and 970152 must be in the server's Spell.dbc, item 910000 in its Item.dbc and the
-- achievements 11000, 11001, 11002 in its Achievement.dbc. What is missing there is left out, with a line in the log.
-- The Beast Handler gets no place in the world here. He comes with the Menagerie.
--
-- weight: how many of 100 pets get a quirk of this rarity (60 common, 30 uncommon, 10 rare).

CREATE TABLE IF NOT EXISTS `dc_pet_natures` (
  `id` TINYINT UNSIGNED NOT NULL COMMENT 'dc_pet_identity.nature, never change its meaning',
  `spell` INT UNSIGNED NOT NULL,
  `comment` VARCHAR(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '',
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: temperaments of class pets';

CREATE TABLE IF NOT EXISTS `dc_pet_quirks` (
  `id` TINYINT UNSIGNED NOT NULL COMMENT 'dc_pet_identity.quirk1 and quirk2, never change its meaning',
  `spell` INT UNSIGNED NOT NULL,
  `weight` TINYINT UNSIGNED NOT NULL DEFAULT 60 COMMENT '60 common, 30 uncommon, 10 rare',
  `comment` VARCHAR(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '',
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: quirks of class pets';

DELETE FROM `dc_pet_natures`;
INSERT INTO `dc_pet_natures` (`id`, `spell`, `comment`) VALUES
(1, 970101, 'Fierce: Deals 4% more damage.'),
(2, 970102, 'Restless: Attacks 7% and casts 4% faster.'),
(3, 970103, 'Keen: Critical chance increased by 4%.'),
(4, 970104, 'Steady: Deals 2% more damage, attacks 4% and casts 2% faster.'),
(5, 970105, 'Eager: Critical chance increased by 2%, attacks 4% and casts 2% faster.'),
(6, 970106, 'Patient: Critical chance increased by 2%, and deals 2% more damage.'),
(7, 970107, 'Hardy: Has 4% more health.'),
(8, 970108, 'Tough: Has 10% more armor.'),
(9, 970109, 'Stoic: Takes 4% less damage.'),
(10, 970110, 'Burly: Has 2% more health and 5% more armor.'),
(11, 970111, 'Wary: Takes 2% less damage and has 5% more armor.'),
(12, 970112, 'Rugged: Has 2% more health and takes 2% less damage.');

DELETE FROM `dc_pet_quirks`;
INSERT INTO `dc_pet_quirks` (`id`, `spell`, `weight`, `comment`) VALUES
(1, 970121, 60, 'Warm-Blooded: Takes 6% less Frost damage.'),
(2, 970122, 60, 'Cold-Blooded: Takes 6% less Fire damage.'),
(3, 970123, 60, 'Down-to-Earth: Takes 6% less Nature damage.'),
(4, 970124, 60, 'Dreamy: Takes 6% less Arcane damage.'),
(5, 970125, 60, 'Dusk-Born: Takes 6% less Shadow damage.'),
(6, 970126, 60, 'Dawn-Born: Takes 6% less Holy damage.'),
(7, 970127, 60, 'Soft-Footed: Runs 5% faster.'),
(8, 970128, 60, 'Loud: Causes 8% more threat.'),
(9, 970129, 60, 'Splasher: Swims 25% faster.'),
(10, 970130, 60, 'Quick Healer: Regenerates health 25% faster.'),
(11, 970131, 60, 'Cuddly: Healing on it is 6% stronger.'),
(12, 970132, 60, 'Stubborn: Stuns on it are 12% shorter.'),
(13, 970133, 60, 'Brave: Fear on it is 12% shorter.'),
(14, 970134, 30, 'Pack Rival: Deals 4% more damage to beasts.'),
(15, 970135, 30, 'Thug: Deals 4% more damage to humanoids.'),
(16, 970136, 30, 'Grave Digger: Deals 5% more damage to undead.'),
(17, 970137, 30, 'Demon Hater: Deals 5% more damage to demons.'),
(18, 970138, 30, 'Giant Slayer: Deals 5% more damage to dragonkin and giants.'),
(19, 970139, 30, 'Stone Biter: Deals 5% more damage to elementals and machines.'),
(20, 970140, 30, 'Nimble: Dodges 2% more attacks.'),
(21, 970141, 30, 'Slippery: Slows and roots on it are 15% shorter.'),
(22, 970142, 10, 'Daredevil: Critical hits deal 8% more damage.'),
(23, 970143, 10, 'Night Hunter: Deals 3% more damage at night.'),
(24, 970144, 10, 'Sun Basker: Deals 3% more damage by day.'),
(25, 970145, 10, 'Loner: Deals 3% more damage while its owner is alone.'),
(26, 970146, 10, 'Pack Animal: Deals 3% more damage while its owner is in a group.');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (970143, 970144, 970145, 970146, 970151, 970152);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(970143, 'spell_dc_pet_quirk_conditional'),
(970144, 'spell_dc_pet_quirk_conditional'),
(970145, 'spell_dc_pet_quirk_conditional'),
(970146, 'spell_dc_pet_quirk_conditional'),
(970151, 'spell_dc_pet_temperament_tonic'),
(970152, 'spell_dc_pet_move_to');

-- Temperament Tonic. Sold for 500000 copper, stacks to 20, can be traded.
DELETE FROM `item_template` WHERE `entry` = 910000;
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`,
  `BuyCount`, `BuyPrice`, `SellPrice`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `stackable`,
  `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellcooldown_1`, `spellcategorycooldown_1`, `description`,
  `Material`, `RequiredDisenchantSkill`) VALUES
(910000, 0, 8, -1, 'Temperament Tonic', 24211, 3,
  1, 500000, 50000, -1, -1, 1, 0, 20,
  970151, 0, -1, -1, -1, 'It smells of wet fur and second thoughts.',
  3, -1);

-- Beast Handler: explains, looks at pets, sells the tonic
DELETE FROM `creature_template` WHERE `entry` = 880000;
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
  `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `type`, `HealthModifier`, `flags_extra`,
  `ScriptName`) VALUES
(880000, 'Haro Softpaw', 'Beast Handler', 80, 80, 2, 35, 131, 2000, 2000, 1, 2, 7, 5, 2, 'npc_dc_beast_handler');

DELETE FROM `creature_template_model` WHERE `CreatureID` = 880000;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(880000, 0, 44906, 1, 1);

-- At Thunderpaw Refuge (Jade Forest hub), beside the steps of the pagoda. The rest of the place is 01_pet_area.sql.
DELETE FROM `creature` WHERE `id` = 880000 OR `guid` = 9050000;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `curhealth`, `Comment`) VALUES
(9050000, 880000, 745, 5019, 5060, 1, 1, 2213.5, -999.5, 450.771, 3.84, 60, 1, 'Thunderpaw Refuge: Beast Handler');

DELETE FROM `npc_vendor` WHERE `entry` = 880000;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(880000, 0, 910000, 0, 0, 0);

DELETE FROM `npc_text` WHERE `ID` IN (880000, 880001);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(880000, 'Every beast is somebody, $n. Two wolves of one litter, and one of them bites harder while the other never tires.$B$BBring me yours and I tell you who it is.', '', 1),
(880001, 'Each pet has a temperament from the first day. It is what your pet is good at: some bite harder, others are hard to bring down. None of them is a bad one.$B$BThen there are quirks, small gifts of its own. One at first, and a second one when the two of you know each other well.$B$BIf you would like others, I have a tonic. It changes the temperament and all quirks at once, and nobody can say into what.', '', 1);

-- A tonic by mail for each achievement
DELETE FROM `achievement_reward` WHERE `ID` IN (11000, 11001, 11002);
INSERT INTO `achievement_reward` (`ID`, `ItemID`, `Sender`, `Subject`, `Body`) VALUES
(11000, 910000, 880000, 'For somebody who cares', '10 beasts, and every one of them came home with you. Take this, on the house. One drink of it and a pet wakes up as somebody else, so think twice before you open it.'),
(11001, 910000, 880000, 'For somebody who cares', '25 beasts, and every one of them came home with you. Take this, on the house. One drink of it and a pet wakes up as somebody else, so think twice before you open it.'),
(11002, 910000, 880000, 'For somebody who cares', '50 beasts, and every one of them came home with you. Take this, on the house. One drink of it and a pet wakes up as somebody else, so think twice before you open it.');
