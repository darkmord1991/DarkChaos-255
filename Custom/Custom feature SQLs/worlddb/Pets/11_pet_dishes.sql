-- Special dishes for hunter pets, and clearer notes for six quirks (class pet expansion).
-- Written by tools/pets/gen_pet_dishes.py.
-- Database: acore_world. Works from the next start of the server on, so it can be run while the server is up. That start
-- needs the new Spell.dbc and Item.dbc (spells 970221-970230, items 910001-910010). Can be run again.
-- The last result is a list; every line must say OK. The way back: 11_pet_dishes_undo.sql.

USE `acore_world`;

-- For hunters from level 10 on, 2 gold each, stack to 20, can be traded
DELETE FROM `item_template` WHERE `entry` BETWEEN 910001 AND 910010;
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`,
  `BuyCount`, `BuyPrice`, `SellPrice`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `stackable`,
  `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellcooldown_1`, `spellcategorycooldown_1`, `description`,
  `Material`, `RequiredDisenchantSkill`) VALUES
(910001, 0, 8, -1, 'Peppered Haunch', 39720, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970221, 0, -1, -1, -1, 'Best before the first sneeze.',
  4, -1),
(910002, 0, 8, -1, 'Honey Cakes', 35639, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970222, 0, -1, -1, -1, 'Sticky paws, clear head.',
  4, -1),
(910003, 0, 8, -1, 'Roadrunner Skewer', 25473, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970223, 0, -1, -1, -1, 'It was very fast. Once.',
  4, -1),
(910004, 0, 8, -1, 'Greased Eel', 28622, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970224, 0, -1, -1, -1, 'Hard to hold, harder to hit.',
  4, -1),
(910005, 0, 8, -1, 'Herbal Broth', 21473, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970225, 0, -1, -1, -1, 'Grandmother swears by it. So does her bear.',
  4, -1),
(910006, 0, 8, -1, 'Emberfrost Stew', 53863, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970226, 0, -1, -1, -1, 'Too hot and too cold, both at once.',
  4, -1),
(910007, 0, 8, -1, 'Moonlight Stew', 53135, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970227, 0, -1, -1, -1, 'Stir it only at night.',
  4, -1),
(910008, 0, 8, -1, 'Drumbeat Ribs', 25481, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970228, 0, -1, -1, -1, 'Everybody will hear it coming.',
  4, -1),
(910009, 0, 8, -1, 'Hush Pie', 59857, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970229, 0, -1, -1, -1, 'Not a word about the filling.',
  4, -1),
(910010, 0, 8, -1, 'Giant''s Breakfast', 60172, 2,
  1, 20000, 2000, 4, -1, 1, 10, 20,
  970230, 0, -1, -1, -1, 'Serves one.',
  4, -1);

-- Po Fullbasket in Thunderpaw Refuge, behind the usual food
DELETE FROM `npc_vendor` WHERE `entry` = 880002 AND `item` BETWEEN 910001 AND 910010;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(880002, 12, 910001, 0, 0, 0), -- Critical hits deal 15% more damage.
(880002, 13, 910002, 0, 0, 0), -- Regains focus 20% faster.
(880002, 14, 910003, 0, 0, 0), -- Runs 25% faster.
(880002, 15, 910004, 0, 0, 0), -- Dodges 4% more attacks.
(880002, 16, 910005, 0, 0, 0), -- Healing on it is 20% stronger.
(880002, 17, 910006, 0, 0, 0), -- Enemies deal 20% less Fire and Frost damage to it.
(880002, 18, 910007, 0, 0, 0), -- Enemies deal 20% less Shadow and Arcane damage to it.
(880002, 19, 910008, 0, 0, 0), -- Causes 15% more threat.
(880002, 20, 910009, 0, 0, 0), -- Causes 15% less threat.
(880002, 21, 910010, 0, 0, 0); -- Is 20% bigger and has 5% more health.

DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970221 AND 970230;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(970221, 'spell_dc_pet_dish'),
(970222, 'spell_dc_pet_dish'),
(970223, 'spell_dc_pet_dish'),
(970224, 'spell_dc_pet_dish'),
(970225, 'spell_dc_pet_dish'),
(970226, 'spell_dc_pet_dish'),
(970227, 'spell_dc_pet_dish'),
(970228, 'spell_dc_pet_dish'),
(970229, 'spell_dc_pet_dish'),
(970230, 'spell_dc_pet_dish');

-- Only notes for whoever reads the table. What these quirks do is in Spell.dbc (970121-970126).
UPDATE `dc_pet_quirks` SET `comment` = 'Warm-Blooded: Takes 6% less Frost damage.' WHERE `id` = 1;
UPDATE `dc_pet_quirks` SET `comment` = 'Cold-Blooded: Takes 6% less Fire damage.' WHERE `id` = 2;
UPDATE `dc_pet_quirks` SET `comment` = 'Down-to-Earth: Takes 6% less Nature damage.' WHERE `id` = 3;
UPDATE `dc_pet_quirks` SET `comment` = 'Dreamy: Takes 6% less Arcane damage.' WHERE `id` = 4;
UPDATE `dc_pet_quirks` SET `comment` = 'Dusk-Born: Takes 6% less Shadow damage.' WHERE `id` = 5;
UPDATE `dc_pet_quirks` SET `comment` = 'Dawn-Born: Takes 6% less Holy damage.' WHERE `id` = 6;

-- The last result: every line must say OK
SELECT `part`, `found`, `expected`, IF(`found` = `expected`, 'OK', 'MISSING') AS `result` FROM (
  SELECT 'items' AS `part`, (SELECT COUNT(*) FROM `item_template` WHERE `entry` BETWEEN 910001 AND 910010
    AND `spellid_1` BETWEEN 970221 AND 970230) AS `found`, 10 AS `expected`
  UNION ALL SELECT 'vendor' AS `part`, (SELECT COUNT(*) FROM `npc_vendor` WHERE `entry` = 880002
    AND `item` BETWEEN 910001 AND 910010) AS `found`, 10 AS `expected`
  UNION ALL SELECT 'scripts' AS `part`, (SELECT COUNT(*) FROM `spell_script_names`
    WHERE `spell_id` BETWEEN 970221 AND 970230 AND `ScriptName` = 'spell_dc_pet_dish') AS `found`, 10 AS `expected`
) AS `checked`;
