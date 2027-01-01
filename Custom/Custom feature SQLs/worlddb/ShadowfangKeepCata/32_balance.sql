-- Shadowfang Keep of Cataclysm (map 825): stronger melee for all creatures, heroic boss fights of about 60 seconds
--
-- Same rule as in Zul'Aman and the Throne of the Tides (measured in the bot runs of 2026-12-31): the creatures hit with a third of the damage of those in our
-- Stratholme and Scholomance, nobody was in danger. The spells were set for our players from the start and stay.
-- Bosses 6.5 / 8, elites 4.5 / 5, those in packs 3.5 to 4 / 4 to 4.5, helpers of Baron Silverlaine 3.5 / 4, geists and creepers 2 / 2.3 (normal / heroic).
-- The casters, Prelate Ironmane and the clerics already have the right strength and stay. The heroic bosses fell in 28 to 32 seconds and get more health.
-- This dungeon has no Mythic mode.
--
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- 1. Melee
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5003864 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Fel Steed, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 5048968 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Fel Steed, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5003865 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Shadow Charger, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 5048967 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Shadow Charger, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 5003869 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Lesser Gargoyle, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5049155 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Lesser Gargoyle, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 5003870 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Stone Sleeper, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5049160 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Stone Sleeper, heroic
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 5003872 AND `DamageModifier` BETWEEN 1.6 - 0.005 AND 1.6 + 0.005; -- Deathsworn Captain, every mode
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5003873 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Tormented Officer, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 5049059 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Tormented Officer, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 5003875 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Haunted Servitor, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 5048942 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Haunted Servitor, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 5003877 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Wailing Guardsman, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 5048985 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Wailing Guardsman, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 5003887 AND `DamageModifier` BETWEEN 1.99 - 0.005 AND 1.99 + 0.005; -- Baron Silverlaine, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 5049709 AND `DamageModifier` BETWEEN 2.24 - 0.005 AND 2.24 + 0.005; -- Baron Silverlaine, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 5004278 AND `DamageModifier` BETWEEN 1.99 - 0.005 AND 1.99 + 0.005; -- Commander Springvale, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 5049710 AND `DamageModifier` BETWEEN 2.24 - 0.005 AND 2.24 + 0.005; -- Commander Springvale, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 5046962 AND `DamageModifier` BETWEEN 1.99 - 0.005 AND 1.99 + 0.005; -- Baron Ashbury, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 5049708 AND `DamageModifier` BETWEEN 2.24 - 0.005 AND 2.24 + 0.005; -- Baron Ashbury, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 5046963 AND `DamageModifier` BETWEEN 1.99 - 0.005 AND 1.99 + 0.005; -- Lord Walden, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 5049711 AND `DamageModifier` BETWEEN 2.24 - 0.005 AND 2.24 + 0.005; -- Lord Walden, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 5046964 AND `DamageModifier` BETWEEN 1.99 - 0.005 AND 1.99 + 0.005; -- Lord Godfrey, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 5049712 AND `DamageModifier` BETWEEN 2.24 - 0.005 AND 2.24 + 0.005; -- Lord Godfrey, heroic
UPDATE `creature_template` SET `DamageModifier` = 2 WHERE `entry` = 5047131 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Frantic Geist, normal
UPDATE `creature_template` SET `DamageModifier` = 2.3 WHERE `entry` = 5048842 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Frantic Geist, heroic
UPDATE `creature_template` SET `DamageModifier` = 2 WHERE `entry` = 5047132 AND `DamageModifier` BETWEEN 0.9 - 0.005 AND 0.9 + 0.005; -- Dark Creeper, normal
UPDATE `creature_template` SET `DamageModifier` = 2.3 WHERE `entry` = 5049125 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Dark Creeper, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 5047134 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Corpse Eater, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5048851 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Corpse Eater, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5047135 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Fetid Ghoul, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 5049126 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Fetid Ghoul, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5047136 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Unstable Ravager, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 5049184 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Unstable Ravager, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5047137 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Mindless Horror, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 5048919 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Mindless Horror, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5047138 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Pustulant Monstrosity, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 5049187 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Pustulant Monstrosity, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5047143 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Spitebone Skeleton, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 5048988 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Spitebone Skeleton, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5047145 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Spitebone Guardian, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 5049174 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Spitebone Guardian, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5047146 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Spitebone Flayer, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 5049186 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Spitebone Flayer, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 5047232 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Ghostly Cook, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 5048981 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Ghostly Cook, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 5050613 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Wailing Guardsman (summoned), normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5050614 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Wailing Guardsman (summoned), heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 5050615 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Tormented Officer (summoned), normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 5050616 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Tormented Officer (summoned), heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 5050834 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Rethilgore, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 5050835 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Rethilgore, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 5050851 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Wolf Master Nandos, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 5050852 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Wolf Master Nandos, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 5050857 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Odo the Blindwatcher, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 5051086 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Odo the Blindwatcher, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 5050869 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Razorclaw the Butcher, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 5051034 AND `DamageModifier` BETWEEN 1.52 - 0.005 AND 1.52 + 0.005; -- Razorclaw the Butcher, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.2 WHERE `entry` = 5050923 AND `DamageModifier` BETWEEN 0.7 - 0.005 AND 0.7 + 0.005; -- Lupine Spectre, normal
UPDATE `creature_template` SET `DamageModifier` = 1.4 WHERE `entry` = 5050924 AND `DamageModifier` BETWEEN 0.8 - 0.005 AND 0.8 + 0.005; -- Lupine Spectre, heroic

-- 2. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 36 WHERE `entry` = 5049709 AND `HealthModifier` BETWEEN 21 - 0.005 AND 21 + 0.005; -- Baron Silverlaine, heroic
UPDATE `creature_template` SET `HealthModifier` = 36 WHERE `entry` = 5049710 AND `HealthModifier` BETWEEN 21 - 0.005 AND 21 + 0.005; -- Commander Springvale, heroic
UPDATE `creature_template` SET `HealthModifier` = 36 WHERE `entry` = 5049708 AND `HealthModifier` BETWEEN 21 - 0.005 AND 21 + 0.005; -- Baron Ashbury, heroic
UPDATE `creature_template` SET `HealthModifier` = 36 WHERE `entry` = 5049711 AND `HealthModifier` BETWEEN 21 - 0.005 AND 21 + 0.005; -- Lord Walden, heroic
UPDATE `creature_template` SET `HealthModifier` = 46 WHERE `entry` = 5049712 AND `HealthModifier` BETWEEN 25 - 0.005 AND 25 + 0.005; -- Lord Godfrey, heroic
