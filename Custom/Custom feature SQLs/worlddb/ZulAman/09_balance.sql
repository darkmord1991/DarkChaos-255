-- Zul'Aman (map 826): stronger melee for all creatures, boss fights of 45 to 60 seconds
--
-- Measured in the bot runs of 2026-12-31: a boss took 0.5 % (normal) and 0.9 % (heroic) of the tank's health a second, nobody ever died. The bosses hit
-- with a damage factor of 2, those of our Stratholme and Scholomance (same levels) with 6.4 to 10. The spells were set for our players from the start and stay.
-- Bosses 6.5 / 9, elites 4.5 / 5, helpers of the Hex Lord 3 / 3.5, small ones 2.5 / 2.8, those that come in swarms or endless waves 1.5 / 1.7 (normal / heroic).
-- Akil'zon, Nalorakk and Daakara fell too fast and get more health, Halazzi took longest and gets less.
--
-- For the database acore_world. Can be run again. Run it after 03_templates.sql if that file is ever run again. Takes effect at the next restart.

-- 1. Melee
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423542 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Axe Thrower, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523542 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Axe Thrower, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 7423574 AND `DamageModifier` BETWEEN 1.99 - 0.005 AND 1.99 + 0.005; -- Akil'zon, normal
UPDATE `creature_template` SET `DamageModifier` = 9 WHERE `entry` = 7523574 AND `DamageModifier` BETWEEN 2.24 - 0.005 AND 2.24 + 0.005; -- Akil'zon, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 7423576 AND `DamageModifier` BETWEEN 1.99 - 0.005 AND 1.99 + 0.005; -- Nalorakk, normal
UPDATE `creature_template` SET `DamageModifier` = 9 WHERE `entry` = 7523576 AND `DamageModifier` BETWEEN 2.24 - 0.005 AND 2.24 + 0.005; -- Nalorakk, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 7423577 AND `DamageModifier` BETWEEN 1.99 - 0.005 AND 1.99 + 0.005; -- Halazzi, normal
UPDATE `creature_template` SET `DamageModifier` = 9 WHERE `entry` = 7523577 AND `DamageModifier` BETWEEN 2.24 - 0.005 AND 2.24 + 0.005; -- Halazzi, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 7423578 AND `DamageModifier` BETWEEN 1.99 - 0.005 AND 1.99 + 0.005; -- Jan'alai, normal
UPDATE `creature_template` SET `DamageModifier` = 9 WHERE `entry` = 7523578 AND `DamageModifier` BETWEEN 2.24 - 0.005 AND 2.24 + 0.005; -- Jan'alai, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423580 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Warbringer, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523580 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Warbringer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423581 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Medicine Man, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523581 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Medicine Man, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423582 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Tribesman, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523582 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Tribesman, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423584 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani Bear, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523584 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani Bear, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 7423586 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Amani'shi Scout, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 7523586 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Amani'shi Scout, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423587 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Reinforcement, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523587 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Reinforcement, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423596 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Flame Caster, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523596 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Flame Caster, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423597 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Guardian, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523597 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Guardian, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 7423598 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Amani Dragonhawk Hatchling, normal
UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 7523598 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Amani Dragonhawk Hatchling, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423774 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Trainer, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523774 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Trainer, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 7423818 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Amani'shi Hatcher, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 7523818 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Amani'shi Hatcher, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 7423834 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani Dragonhawk, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 7523834 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani Dragonhawk, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 7423863 AND `DamageModifier` BETWEEN 1.99 - 0.005 AND 1.99 + 0.005; -- Daakara, normal
UPDATE `creature_template` SET `DamageModifier` = 9 WHERE `entry` = 7523863 AND `DamageModifier` BETWEEN 2.24 - 0.005 AND 2.24 + 0.005; -- Daakara, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423877 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani Lynx Spirit, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523877 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani Lynx Spirit, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423878 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani Bear Spirit, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523878 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani Bear Spirit, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423879 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani Dragonhawk Spirit, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523879 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani Dragonhawk Spirit, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7423880 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani Eagle Spirit, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7523880 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani Eagle Spirit, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 7423889 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Amani'shi Savage, normal
UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 7523889 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Amani'shi Savage, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7424043 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani Lynx, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7524043 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani Lynx, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 7424047 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Amani Crocolisk, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 7524047 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Amani Crocolisk, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7424059 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Beast Tamer, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7524059 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Beast Tamer, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 7424064 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Amani Lynx Cub, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 7524064 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Amani Lynx Cub, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7424065 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Handler, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7524065 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Handler, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7424138 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Tamed Amani Crocolisk, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7524138 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Tamed Amani Crocolisk, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7424143 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Spirit of the Lynx, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7524143 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Spirit of the Lynx, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 7424159 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Amani Eagle, normal
UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 7524159 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Amani Eagle, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7424175 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Lookout, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7524175 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Lookout, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7424179 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Wind Walker, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7524179 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Wind Walker, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7424180 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Protector, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7524180 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Protector, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7424217 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani Bear Mount, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7524217 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani Bear Mount, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 7424225 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Amani'shi Warrior, normal
UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 7524225 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Amani'shi Warrior, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 7424239 AND `DamageModifier` BETWEEN 1.99 - 0.005 AND 1.99 + 0.005; -- Hex Lord Malacrass, normal
UPDATE `creature_template` SET `DamageModifier` = 9 WHERE `entry` = 7524239 AND `DamageModifier` BETWEEN 2.24 - 0.005 AND 2.24 + 0.005; -- Hex Lord Malacrass, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 7424240 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Alyson Antille, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 7524240 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Alyson Antille, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 7424241 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Thurg, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 7524241 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Thurg, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 7424242 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Slither, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 7524242 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Slither, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 7424243 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Lord Raadan, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 7524243 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Lord Raadan, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 7424244 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Gazakroth, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 7524244 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Gazakroth, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 7424245 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Fenstalker, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 7524245 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Fenstalker, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 7424246 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Darkheart, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 7524246 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Darkheart, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 7424247 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Koragg, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 7524247 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Koragg, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7424374 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Berserker, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7524374 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Berserker, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 7424504 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Amani'shi Hatcher, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 7524504 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Amani'shi Hatcher, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7424530 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani Elder Lynx, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7524530 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani Elder Lynx, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7424549 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani'shi Tempest, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7524549 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani'shi Tempest, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 7424858 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Soaring Eagle, normal
UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 7524858 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Soaring Eagle, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 7452638 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Amani Kidnapper, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 7552638 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Amani Kidnapper, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 7452827 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Blood Worm, normal
UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 7552827 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Blood Worm, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7452839 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Amani Lynx, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7552839 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Amani Lynx, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7452956 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Zandalari Juggernaut, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7552956 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Zandalari Juggernaut, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7452958 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Zandalari Hierophant, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7552958 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Zandalari Hierophant, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 7452962 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Zandalari Archon, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 7552962 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Zandalari Archon, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 7453021 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Amani'shi Peon, normal
UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 7553021 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Amani'shi Peon, heroic

-- 2. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 33 WHERE `entry` = 7423574 AND `HealthModifier` BETWEEN 23 - 0.005 AND 23 + 0.005; -- Akil'zon, normal
UPDATE `creature_template` SET `HealthModifier` = 46 WHERE `entry` = 7523574 AND `HealthModifier` BETWEEN 30 - 0.005 AND 30 + 0.005; -- Akil'zon, heroic
UPDATE `creature_template` SET `HealthModifier` = 31 WHERE `entry` = 7423576 AND `HealthModifier` BETWEEN 24 - 0.005 AND 24 + 0.005; -- Nalorakk, normal
UPDATE `creature_template` SET `HealthModifier` = 43 WHERE `entry` = 7523576 AND `HealthModifier` BETWEEN 31 - 0.005 AND 31 + 0.005; -- Nalorakk, heroic
UPDATE `creature_template` SET `HealthModifier` = 21 WHERE `entry` = 7423577 AND `HealthModifier` BETWEEN 24 - 0.005 AND 24 + 0.005; -- Halazzi, normal
UPDATE `creature_template` SET `HealthModifier` = 27 WHERE `entry` = 7523577 AND `HealthModifier` BETWEEN 31 - 0.005 AND 31 + 0.005; -- Halazzi, heroic
UPDATE `creature_template` SET `HealthModifier` = 40 WHERE `entry` = 7423863 AND `HealthModifier` BETWEEN 33 - 0.005 AND 33 + 0.005; -- Daakara, normal
UPDATE `creature_template` SET `HealthModifier` = 51 WHERE `entry` = 7523863 AND `HealthModifier` BETWEEN 38 - 0.005 AND 38 + 0.005; -- Daakara, heroic
UPDATE `creature_template` SET `HealthModifier` = 38 WHERE `entry` = 7524239 AND `HealthModifier` BETWEEN 33 - 0.005 AND 33 + 0.005; -- Hex Lord Malacrass, heroic
