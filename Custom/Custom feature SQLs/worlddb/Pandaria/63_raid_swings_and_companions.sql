-- Bosses of Throne of Thunder hit harder, and five quest companions no longer fight players
--
-- The swings of these bosses were a third to a half of what the bosses of the first three Pandaria raids do. New value = value of
-- today x a factor from bot runs of 12-24 and 12-25: the more a boss already takes from the health of the raid, the smaller.
-- x 3: Horridon, Ji-Kun, Durumu
-- x 2: Jin'rokh, Iron Qon and his quilen, Twin Consorts, Lei Shen, Ra-den
-- x 1.5: Megaera, Primordius, Dark Animus
-- The 2 of the Twin Consorts (fight not recorded), Lei Shen (tank not recorded) and Ra-den (never fought) is a careful estimate.
-- The Council of Elders and Tortos stay as they are. Siege of Orgrimmar stays as it is: measured bosses hit hard enough there.
--
-- Database: acore_world. Can be run again. Active after a restart of the worldserver.
-- Way back: 63_raid_swings_and_companions_revert.sql

-- Throne of Thunder
UPDATE `creature_template` SET `DamageModifier` = 4.1244 WHERE `entry` = 69465 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Jin'rokh the Breaker, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 4.1244 WHERE `entry` = 469465 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Jin'rokh the Breaker, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 4.9492 WHERE `entry` = 569465 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Jin'rokh the Breaker, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.9492 WHERE `entry` = 669465 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Jin'rokh the Breaker, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 68476 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Horridon, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 468476 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Horridon, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 568476 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Horridon, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 668476 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Horridon, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5309 WHERE `entry` = 70212 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Flaming Head, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 2.5309 WHERE `entry` = 470212 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Flaming Head, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 3.037 WHERE `entry` = 570212 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Flaming Head, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.037 WHERE `entry` = 670212 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Flaming Head, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5309 WHERE `entry` = 70235 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Frozen Head, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 2.5309 WHERE `entry` = 470235 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Frozen Head, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 3.037 WHERE `entry` = 570235 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Frozen Head, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.037 WHERE `entry` = 670235 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Frozen Head, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5309 WHERE `entry` = 70247 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Venomous Head, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 2.5309 WHERE `entry` = 470247 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Venomous Head, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 3.037 WHERE `entry` = 570247 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Venomous Head, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.037 WHERE `entry` = 670247 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Venomous Head, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5309 WHERE `entry` = 70252 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Arcane Head, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 2.5309 WHERE `entry` = 470252 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Arcane Head, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 3.037 WHERE `entry` = 570252 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Arcane Head, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.037 WHERE `entry` = 670252 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Arcane Head, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 69712 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Ji-Kun, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 469712 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Ji-Kun, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 569712 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Ji-Kun, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 669712 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Ji-Kun, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 68036 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Durumu the Forgotten, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 468036 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Durumu the Forgotten, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 568036 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Durumu the Forgotten, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 668036 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Durumu the Forgotten, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.0215 WHERE `entry` = 69017 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Primordius, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 3.0215 WHERE `entry` = 469017 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Primordius, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 3.6256 WHERE `entry` = 569017 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Primordius, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.6256 WHERE `entry` = 669017 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Primordius, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.0933 WHERE `entry` = 69427 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Dark Animus, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 3.0933 WHERE `entry` = 469427 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Dark Animus, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 3.7119 WHERE `entry` = 569427 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Dark Animus, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.7119 WHERE `entry` = 669427 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Dark Animus, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.0286 WHERE `entry` = 68078 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Iron Qon, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 4.0286 WHERE `entry` = 468078 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Iron Qon, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 4.8342 WHERE `entry` = 568078 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Iron Qon, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.8342 WHERE `entry` = 668078 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Iron Qon, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.2962 WHERE `entry` = 68079 AND `DamageModifier` BETWEEN 1.6479 AND 1.6483; -- Ro'shak, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 3.2962 WHERE `entry` = 468079 AND `DamageModifier` BETWEEN 1.6479 AND 1.6483; -- Ro'shak, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 3.9554 WHERE `entry` = 568079 AND `DamageModifier` BETWEEN 1.9775 AND 1.9779; -- Ro'shak, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.9554 WHERE `entry` = 668079 AND `DamageModifier` BETWEEN 1.9775 AND 1.9779; -- Ro'shak, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 2.9298 WHERE `entry` = 68080 AND `DamageModifier` BETWEEN 1.4647 AND 1.4651; -- Quet'zal, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 2.9298 WHERE `entry` = 468080 AND `DamageModifier` BETWEEN 1.4647 AND 1.4651; -- Quet'zal, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 3.5158 WHERE `entry` = 568080 AND `DamageModifier` BETWEEN 1.7577 AND 1.7581; -- Quet'zal, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5158 WHERE `entry` = 668080 AND `DamageModifier` BETWEEN 1.7577 AND 1.7581; -- Quet'zal, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 2.9298 WHERE `entry` = 68081 AND `DamageModifier` BETWEEN 1.4647 AND 1.4651; -- Dam'ren, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 2.9298 WHERE `entry` = 468081 AND `DamageModifier` BETWEEN 1.4647 AND 1.4651; -- Dam'ren, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 3.5158 WHERE `entry` = 568081 AND `DamageModifier` BETWEEN 1.7577 AND 1.7581; -- Dam'ren, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5158 WHERE `entry` = 668081 AND `DamageModifier` BETWEEN 1.7577 AND 1.7581; -- Dam'ren, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.257 WHERE `entry` = 68905 AND `DamageModifier` BETWEEN 1.6283 AND 1.6287; -- Lu'lin, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 3.257 WHERE `entry` = 468905 AND `DamageModifier` BETWEEN 1.6283 AND 1.6287; -- Lu'lin, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 3.9082 WHERE `entry` = 568905 AND `DamageModifier` BETWEEN 1.9539 AND 1.9543; -- Lu'lin, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.9082 WHERE `entry` = 668905 AND `DamageModifier` BETWEEN 1.9539 AND 1.9543; -- Lu'lin, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.257 WHERE `entry` = 68904 AND `DamageModifier` BETWEEN 1.6283 AND 1.6287; -- Suen, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 3.257 WHERE `entry` = 468904 AND `DamageModifier` BETWEEN 1.6283 AND 1.6287; -- Suen, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 3.9082 WHERE `entry` = 568904 AND `DamageModifier` BETWEEN 1.9539 AND 1.9543; -- Suen, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.9082 WHERE `entry` = 668904 AND `DamageModifier` BETWEEN 1.9539 AND 1.9543; -- Suen, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.1244 WHERE `entry` = 68397 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Lei Shen, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 4.1244 WHERE `entry` = 468397 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Lei Shen, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 4.9492 WHERE `entry` = 568397 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Lei Shen, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.9492 WHERE `entry` = 668397 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Lei Shen, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.0286 WHERE `entry` = 69473 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Ra-den, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 4.0286 WHERE `entry` = 469473 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Ra-den, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 4.8342 WHERE `entry` = 569473 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Ra-den, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.8342 WHERE `entry` = 669473 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Ra-den, 25 heroic

-- companions of a quest walk with the faction of their player: they attacked everybody of the other faction who came near, and were attacked.
-- 256 = no fights with players, in both directions; they still fight monsters. Chen, Li Li (2), Mina Mudclaw, Anduin.
UPDATE `creature_template` SET `unit_flags` = `unit_flags` | 256 WHERE `entry` IN (56343, 56344, 56572, 57423, 59608);
