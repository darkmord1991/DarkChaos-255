-- Takes back 32_balance.sql
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- 1. Melee
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5003864 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Fel Steed, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5048968 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Fel Steed, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5003865 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Shadow Charger, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5048967 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Shadow Charger, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5003869 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Lesser Gargoyle, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5049155 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Lesser Gargoyle, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5003870 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Stone Sleeper, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5049160 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Stone Sleeper, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.60000002 WHERE `entry` = 5003872 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Deathsworn Captain, every mode
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5003873 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Tormented Officer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5049059 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Tormented Officer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5003875 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Haunted Servitor, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5048942 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Haunted Servitor, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5003877 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Wailing Guardsman, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5048985 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Wailing Guardsman, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.99000001 WHERE `entry` = 5003887 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Baron Silverlaine, normal
UPDATE `creature_template` SET `DamageModifier` = 2.24000001 WHERE `entry` = 5049709 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Baron Silverlaine, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.99000001 WHERE `entry` = 5004278 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Commander Springvale, normal
UPDATE `creature_template` SET `DamageModifier` = 2.24000001 WHERE `entry` = 5049710 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Commander Springvale, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.99000001 WHERE `entry` = 5046962 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Baron Ashbury, normal
UPDATE `creature_template` SET `DamageModifier` = 2.24000001 WHERE `entry` = 5049708 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Baron Ashbury, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.99000001 WHERE `entry` = 5046963 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Lord Walden, normal
UPDATE `creature_template` SET `DamageModifier` = 2.24000001 WHERE `entry` = 5049711 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Lord Walden, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.99000001 WHERE `entry` = 5046964 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Lord Godfrey, normal
UPDATE `creature_template` SET `DamageModifier` = 2.24000001 WHERE `entry` = 5049712 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Lord Godfrey, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.899999976 WHERE `entry` = 5047131 AND `DamageModifier` BETWEEN 2 - 0.005 AND 2 + 0.005; -- Frantic Geist, normal
UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 5048842 AND `DamageModifier` BETWEEN 2.3 - 0.005 AND 2.3 + 0.005; -- Frantic Geist, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.899999976 WHERE `entry` = 5047132 AND `DamageModifier` BETWEEN 2 - 0.005 AND 2 + 0.005; -- Dark Creeper, normal
UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 5049125 AND `DamageModifier` BETWEEN 2.3 - 0.005 AND 2.3 + 0.005; -- Dark Creeper, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5047134 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Corpse Eater, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5048851 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Corpse Eater, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5047135 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Fetid Ghoul, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5049126 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Fetid Ghoul, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5047136 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Unstable Ravager, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5049184 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Unstable Ravager, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5047137 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Mindless Horror, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5048919 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Mindless Horror, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5047138 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Pustulant Monstrosity, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5049187 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Pustulant Monstrosity, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5047143 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Spitebone Skeleton, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5048988 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Spitebone Skeleton, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5047145 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Spitebone Guardian, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5049174 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Spitebone Guardian, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5047146 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Spitebone Flayer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5049186 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Spitebone Flayer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5047232 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Ghostly Cook, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5048981 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Ghostly Cook, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5050613 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Wailing Guardsman (summoned), normal
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5050614 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Wailing Guardsman (summoned), heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5050615 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Tormented Officer (summoned), normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5050616 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Tormented Officer (summoned), heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5050834 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Rethilgore, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5050835 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Rethilgore, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5050851 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Wolf Master Nandos, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5050852 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Wolf Master Nandos, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5050857 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Odo the Blindwatcher, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5051086 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Odo the Blindwatcher, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39999998 WHERE `entry` = 5050869 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Razorclaw the Butcher, normal
UPDATE `creature_template` SET `DamageModifier` = 1.51999998 WHERE `entry` = 5051034 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Razorclaw the Butcher, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.699999988 WHERE `entry` = 5050923 AND `DamageModifier` BETWEEN 1.2 - 0.005 AND 1.2 + 0.005; -- Lupine Spectre, normal
UPDATE `creature_template` SET `DamageModifier` = 0.800000012 WHERE `entry` = 5050924 AND `DamageModifier` BETWEEN 1.4 - 0.005 AND 1.4 + 0.005; -- Lupine Spectre, heroic

-- 2. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 21 WHERE `entry` = 5049709 AND `HealthModifier` BETWEEN 36 - 0.005 AND 36 + 0.005; -- Baron Silverlaine, heroic
UPDATE `creature_template` SET `HealthModifier` = 21 WHERE `entry` = 5049710 AND `HealthModifier` BETWEEN 36 - 0.005 AND 36 + 0.005; -- Commander Springvale, heroic
UPDATE `creature_template` SET `HealthModifier` = 21 WHERE `entry` = 5049708 AND `HealthModifier` BETWEEN 36 - 0.005 AND 36 + 0.005; -- Baron Ashbury, heroic
UPDATE `creature_template` SET `HealthModifier` = 21 WHERE `entry` = 5049711 AND `HealthModifier` BETWEEN 36 - 0.005 AND 36 + 0.005; -- Lord Walden, heroic
UPDATE `creature_template` SET `HealthModifier` = 25 WHERE `entry` = 5049712 AND `HealthModifier` BETWEEN 46 - 0.005 AND 46 + 0.005; -- Lord Godfrey, heroic
