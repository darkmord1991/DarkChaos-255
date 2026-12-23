-- Pandaria: recipe items that teach nothing usable here go out of the loot (278 rows, creature_loot_template) and off
-- the Tillers' quartermaster 58706 (two cooking recipes). Their recipes or products are not ported.
-- 83859 Fleet Primal Diamond, 95470 Serpent's Heart, 95471 Primal Diamond, 102534 Malevolent Medallion of Tenacity,
-- 104212 Glyph of Divine Shield, 104221 Glyph of Sprouting Mushroom; 74657 Spicy Salmon, 74658 Spicy Vegetable Chips.
-- None of the rows is in a loot group or a reference, so no other drop chance changes. Found by the merge session
-- (tools/professions/check_professions.py, 2026-12-23). Run it after the zone, dungeon and raid files: those bring the rows.
-- Also: three creatures of the Siege of Orgrimmar listed the aura 146045 twice (a line in Errors.log for each).
-- Works from the next start. Undo: 26_unusable_recipes_revert.sql

DELETE FROM `creature_loot_template` WHERE `Item` IN (83859, 95470, 95471, 102534, 104212, 104221) AND `Entry` IN (
  56862, 56876, 57109, 58108, 58555, 58569, 58590, 58605, 58676, 58683, 58684, 58685, 58756, 58757, 58783, 58807, 58810, 58823, 58898, 59175,
  59193, 59240, 59241, 59368, 59372, 59373, 59467, 59519, 59521, 59522, 59544, 59547, 59552, 59614, 59705, 59746, 59751, 59800, 59801, 59808,
  61216, 61239, 61240, 61242, 61341, 61387, 61389, 61392, 61434, 61436, 61928, 61929, 61946, 61947, 62348, 62358, 62632, 62633, 63031, 63032,
  63570, 63592, 63593, 63853, 64353, 64358, 65317, 65402, 65414, 67093, 67991, 68313, 69235, 69352, 69906, 69909, 69944, 70202, 70209, 70224,
  70240, 70448, 70557, 70586, 70587, 70589, 71770, 71771, 71772, 71773, 72150, 72350, 72354, 72365, 72412, 72421, 72451, 72655, 72658, 72728,
  72744, 72762, 72764, 72766, 72771, 72777, 72784, 72791, 72805, 72807, 72843, 72844, 72877, 72892, 72894, 72895, 72896, 72897, 72898, 72929,
  72954, 73012, 73162, 73188, 73349, 73414, 73452, 461341, 469906, 469909, 469944, 470202, 470209, 470224, 470240, 470557, 470586, 470587, 470589, 471770,
  471771, 471772, 471773, 472150, 472350, 472354, 472365, 472421, 472451, 472655, 472658, 472728, 472784, 472791, 472929, 472954, 473349, 473414, 473452, 572150,
  572350, 572354, 572365, 572421, 572451, 572655, 572658, 572728, 572784, 572791, 573349, 669906, 669909, 669944, 670202, 670209, 670224, 670240, 670557, 670586,
  670587, 670589, 671770, 671771, 671772, 671773, 672150, 672350, 672354, 672365, 672421, 672451, 672655, 672658, 672728, 672784, 672791, 672929, 672954, 673349,
  673414, 673452, 2360576);

DELETE FROM `npc_vendor` WHERE `entry` = 58706 AND `item` IN (74657, 74658);

UPDATE `creature_template_addon` SET `auras` = '146045 146094 146100' WHERE `entry` = 72787 AND `auras` = '146045 146045 146094 146100';
UPDATE `creature_template_addon` SET `auras` = '146045 146094 146100' WHERE `entry` = 72810 AND `auras` = '146045 146045 146094 146100';
UPDATE `creature_template_addon` SET `auras` = '146045 146094 146100' WHERE `entry` = 72828 AND `auras` = '146045 146045 146094 146100';
