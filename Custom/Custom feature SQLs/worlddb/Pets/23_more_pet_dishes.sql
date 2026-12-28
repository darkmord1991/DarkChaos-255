-- Ten more special dishes for hunter pets (class pet expansion).
-- Written by tools/pets/gen_pet_dishes.py.
-- Database: acore_world. Works from the next start of the server on, so it can be run while the server is up. That start
-- needs the new Spell.dbc and Item.dbc (spells 970231-970240, items 910011-910020). Can be run again.
-- The last result is a list; every line must say OK. The way back: 23_more_pet_dishes_undo.sql.

USE `acore_world`;

-- For hunters from level 10 on, 2 gold each, stack to 20, can be traded
DELETE FROM `item_template` WHERE `entry` BETWEEN 910011 AND 910020;
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`,
  `BuyCount`, `BuyPrice`, `SellPrice`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `stackable`,
  `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellcooldown_1`, `spellcategorycooldown_1`, `description`,
  `Material`, `RequiredDisenchantSkill`) VALUES
(910011, 0, 8, -1, 'Trapper''s Jerky', 15964, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970231, 0, -1, -1, -1, 'Chewed on the hunt, never before it.',
  4, -1),
(910012, 0, 8, -1, 'Bandit Bites', 39715, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970232, 0, -1, -1, -1, 'Small, crisp and wanted in three kingdoms.',
  4, -1),
(910013, 0, 8, -1, 'Gravedigger''s Loaf', 21203, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970233, 0, -1, -1, -1, 'Baked at midnight, six feet under.',
  4, -1),
(910014, 0, 8, -1, 'Deviled Eggs', 18046, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970234, 0, -1, -1, -1, 'The recipe came with a contract. Nobody signed it.',
  4, -1),
(910015, 0, 8, -1, 'Dragon Roast', 47915, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970235, 0, -1, -1, -1, 'It is pork. Do not tell the dragon.',
  4, -1),
(910016, 0, 8, -1, 'Rock Candy', 26732, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970236, 0, -1, -1, -1, 'Good teeth needed.',
  4, -1),
(910017, 0, 8, -1, 'Holy Mackerel', 18535, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970237, 0, -1, -1, -1, 'Blessed, salted and smoked.',
  4, -1),
(910018, 0, 8, -1, 'Lionheart Drops', 34654, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970238, 0, -1, -1, -1, 'One for the pet, one for its hunter''s nerves.',
  4, -1),
(910019, 0, 8, -1, 'Buttered Pretzel', 47114, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970239, 0, -1, -1, -1, 'Slips out of every knot, even its own.',
  4, -1),
(910020, 0, 8, -1, 'Fairy Cake', 34582, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970240, 0, -1, -1, -1, 'So light that whoever eats it shrinks a little.',
  4, -1);

-- Po Fullbasket in Thunderpaw Refuge, behind the usual food
DELETE FROM `npc_vendor` WHERE `entry` = 880002 AND `item` BETWEEN 910011 AND 910020;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(880002, 22, 910011, 0, 0, 0), -- Deals 8% more damage to beasts.
(880002, 23, 910012, 0, 0, 0), -- Deals 8% more damage to humanoids.
(880002, 24, 910013, 0, 0, 0), -- Deals 8% more damage to undead.
(880002, 25, 910014, 0, 0, 0), -- Deals 8% more damage to demons.
(880002, 26, 910015, 0, 0, 0), -- Deals 8% more damage to dragonkin and giants.
(880002, 27, 910016, 0, 0, 0), -- Deals 8% more damage to elementals and machines.
(880002, 28, 910017, 0, 0, 0), -- Enemies deal 20% less Nature and Holy damage to it.
(880002, 29, 910018, 0, 0, 0), -- Stuns and fear on it are 20% shorter.
(880002, 30, 910019, 0, 0, 0), -- Slows and roots on it are 25% shorter.
(880002, 31, 910020, 0, 0, 0); -- Is 20% smaller and dodges 2% more attacks.

DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970231 AND 970240;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(970231, 'spell_dc_pet_dish'),
(970232, 'spell_dc_pet_dish'),
(970233, 'spell_dc_pet_dish'),
(970234, 'spell_dc_pet_dish'),
(970235, 'spell_dc_pet_dish'),
(970236, 'spell_dc_pet_dish'),
(970237, 'spell_dc_pet_dish'),
(970238, 'spell_dc_pet_dish'),
(970239, 'spell_dc_pet_dish'),
(970240, 'spell_dc_pet_dish');

-- The last result: every line must say OK
SELECT `part`, `found`, `expected`, IF(`found` = `expected`, 'OK', 'MISSING') AS `result` FROM (
  SELECT 'items' AS `part`, (SELECT COUNT(*) FROM `item_template` WHERE `entry` BETWEEN 910011 AND 910020
    AND `spellid_1` BETWEEN 970231 AND 970240) AS `found`, 10 AS `expected`
  UNION ALL SELECT 'vendor' AS `part`, (SELECT COUNT(*) FROM `npc_vendor` WHERE `entry` = 880002
    AND `item` BETWEEN 910011 AND 910020) AS `found`, 10 AS `expected`
  UNION ALL SELECT 'scripts' AS `part`, (SELECT COUNT(*) FROM `spell_script_names`
    WHERE `spell_id` BETWEEN 970231 AND 970240 AND `ScriptName` = 'spell_dc_pet_dish') AS `found`, 10 AS `expected`
) AS `checked`;
