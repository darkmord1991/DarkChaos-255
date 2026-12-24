-- Pandaria: the bosses of the first three raids swing harder
--
-- Database: acore_world. Active after a restart of the worldserver.
--
-- Measured in the second run of ten bots through Mogu'shan Vaults on 2026-12-24 (level 230, item level 720): six bosses
-- in fights of two to six minutes, and nobody died. A boss swung for 8,000 to 11,500 damage a second before armor,
-- as hard as a boss of a five-man dungeon. The tanks (350,000 to 445,000 health) lost 0.3 to 1.5 % of it a second.
-- The healers did 1,000 to 5,600 a second each and can do more than 15,000.
--
-- Times 3 for a boss that fights alone, times 2.5 for the two of the Will of the Emperor, times 2 where three stand at
-- the same time (Stone Guard, Protectors of the Endless), times 1.5 for Qiang, who swings every 5 seconds for up to
-- 116,000 already. A tank then loses about 1 to 4 % of the health a second. All four modes change alike.
-- Only swings change, and the few abilities that are a share of a swing (at most 1.5 swings). Spells, health, the
-- soldiers in the emperor's hall, Garalon's legs and Mel'jarak's swarm stay as they are.
-- Way back: 55_raid_boss_swings_revert.sql. Safe to run twice: a row that has the new value already is left alone.

-- Terrace of Endless Spring
UPDATE `creature_template` SET `DamageModifier` = 4.1244 WHERE `entry` = 60585 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Elder Regail, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 4.1244 WHERE `entry` = 460585 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Elder Regail, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 4.9492 WHERE `entry` = 560585 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Elder Regail, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.9492 WHERE `entry` = 660585 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Elder Regail, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.1244 WHERE `entry` = 60586 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Elder Asani, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 4.1244 WHERE `entry` = 460586 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Elder Asani, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 4.9492 WHERE `entry` = 560586 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Elder Asani, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.9492 WHERE `entry` = 660586 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Elder Asani, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 60999 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Sha of Fear, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 460999 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Sha of Fear, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 560999 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Sha of Fear, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 660999 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Sha of Fear, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 62442 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Tsulong, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 462442 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Tsulong, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 562442 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Tsulong, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 662442 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Tsulong, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.0429 WHERE `entry` = 62983 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Lei Shi, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.0429 WHERE `entry` = 462983 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Lei Shi, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.2513 WHERE `entry` = 562983 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Lei Shi, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.2513 WHERE `entry` = 662983 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Lei Shi, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.1244 WHERE `entry` = 2360583 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Protector Kaolan, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 4.1244 WHERE `entry` = 460583 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Protector Kaolan, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 4.9492 WHERE `entry` = 560583 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Protector Kaolan, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.9492 WHERE `entry` = 660583 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Protector Kaolan, 25 heroic

-- Mogu'shan Vaults
UPDATE `creature_template` SET `DamageModifier` = 3.3746 WHERE `entry` = 59915 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Jasper Guardian, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 3.3746 WHERE `entry` = 459915 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Jasper Guardian, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 4.0494 WHERE `entry` = 559915 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Jasper Guardian, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.0494 WHERE `entry` = 659915 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Jasper Guardian, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.3746 WHERE `entry` = 60043 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Jade Guardian, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 3.3746 WHERE `entry` = 460043 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Jade Guardian, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 4.0494 WHERE `entry` = 560043 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Jade Guardian, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.0494 WHERE `entry` = 660043 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Jade Guardian, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.3746 WHERE `entry` = 60047 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Amethyst Guardian, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 3.3746 WHERE `entry` = 460047 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Amethyst Guardian, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 4.0494 WHERE `entry` = 560047 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Amethyst Guardian, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.0494 WHERE `entry` = 660047 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Amethyst Guardian, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 3.3746 WHERE `entry` = 60051 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Cobalt Guardian, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 3.3746 WHERE `entry` = 460051 AND `DamageModifier` BETWEEN 1.6871 AND 1.6875; -- Cobalt Guardian, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 4.0494 WHERE `entry` = 560051 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Cobalt Guardian, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.0494 WHERE `entry` = 660051 AND `DamageModifier` BETWEEN 2.0245 AND 2.0249; -- Cobalt Guardian, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.6401 WHERE `entry` = 60143 AND `DamageModifier` BETWEEN 1.5465 AND 1.5469; -- Gara'jal the Spiritbinder, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 4.6401 WHERE `entry` = 460143 AND `DamageModifier` BETWEEN 1.5465 AND 1.5469; -- Gara'jal the Spiritbinder, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 5.568 WHERE `entry` = 560143 AND `DamageModifier` BETWEEN 1.8558 AND 1.8562; -- Gara'jal the Spiritbinder, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 5.568 WHERE `entry` = 660143 AND `DamageModifier` BETWEEN 1.8558 AND 1.8562; -- Gara'jal the Spiritbinder, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 5.0358 WHERE `entry` = 60399 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Qin-xi, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 5.0358 WHERE `entry` = 460399 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Qin-xi, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 6.0427 WHERE `entry` = 560399 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Qin-xi, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.0427 WHERE `entry` = 660399 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Qin-xi, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 5.0358 WHERE `entry` = 60400 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Jan-xi, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 5.0358 WHERE `entry` = 460400 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Jan-xi, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 6.0427 WHERE `entry` = 560400 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Jan-xi, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.0427 WHERE `entry` = 660400 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Jan-xi, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.6401 WHERE `entry` = 60410 AND `DamageModifier` BETWEEN 1.5465 AND 1.5469; -- Elegon, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 4.6401 WHERE `entry` = 460410 AND `DamageModifier` BETWEEN 1.5465 AND 1.5469; -- Elegon, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 5.568 WHERE `entry` = 560410 AND `DamageModifier` BETWEEN 1.8558 AND 1.8562; -- Elegon, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 5.568 WHERE `entry` = 660410 AND `DamageModifier` BETWEEN 1.8558 AND 1.8562; -- Elegon, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5321 WHERE `entry` = 60701 AND `DamageModifier` BETWEEN 1.5105 AND 1.5109; -- Zian of the Endless Shadow, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 4.5321 WHERE `entry` = 460701 AND `DamageModifier` BETWEEN 1.5105 AND 1.5109; -- Zian of the Endless Shadow, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 5.4387 WHERE `entry` = 560701 AND `DamageModifier` BETWEEN 1.8127 AND 1.8131; -- Zian of the Endless Shadow, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 5.4387 WHERE `entry` = 660701 AND `DamageModifier` BETWEEN 1.8127 AND 1.8131; -- Zian of the Endless Shadow, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.6401 WHERE `entry` = 60708 AND `DamageModifier` BETWEEN 1.5465 AND 1.5469; -- Meng the Demented, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 4.6401 WHERE `entry` = 460708 AND `DamageModifier` BETWEEN 1.5465 AND 1.5469; -- Meng the Demented, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 5.568 WHERE `entry` = 560708 AND `DamageModifier` BETWEEN 1.8558 AND 1.8562; -- Meng the Demented, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 5.568 WHERE `entry` = 660708 AND `DamageModifier` BETWEEN 1.8558 AND 1.8562; -- Meng the Demented, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 5.6242 WHERE `entry` = 60709 AND `DamageModifier` BETWEEN 3.7493 AND 3.7497; -- Qiang the Merciless, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 5.6242 WHERE `entry` = 460709 AND `DamageModifier` BETWEEN 3.7493 AND 3.7497; -- Qiang the Merciless, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 6.7491 WHERE `entry` = 560709 AND `DamageModifier` BETWEEN 4.4992 AND 4.4996; -- Qiang the Merciless, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.7491 WHERE `entry` = 660709 AND `DamageModifier` BETWEEN 4.4992 AND 4.4996; -- Qiang the Merciless, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 4.6401 WHERE `entry` = 60710 AND `DamageModifier` BETWEEN 1.5465 AND 1.5469; -- Subetai the Swift, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 4.6401 WHERE `entry` = 460710 AND `DamageModifier` BETWEEN 1.5465 AND 1.5469; -- Subetai the Swift, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 5.568 WHERE `entry` = 560710 AND `DamageModifier` BETWEEN 1.8558 AND 1.8562; -- Subetai the Swift, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 5.568 WHERE `entry` = 660710 AND `DamageModifier` BETWEEN 1.8558 AND 1.8562; -- Subetai the Swift, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.0429 WHERE `entry` = 2360009 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Feng the Accursed, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.0429 WHERE `entry` = 460009 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Feng the Accursed, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.2513 WHERE `entry` = 560009 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Feng the Accursed, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.2513 WHERE `entry` = 660009 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Feng the Accursed, 25 heroic

-- Heart of Fear
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 62164 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Garalon, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 462164 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Garalon, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 562164 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Garalon, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 662164 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Garalon, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 62397 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Wind Lord Mel'jarak, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 462397 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Wind Lord Mel'jarak, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 562397 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Wind Lord Mel'jarak, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 662397 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Wind Lord Mel'jarak, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.0429 WHERE `entry` = 62511 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Amber-Shaper Un'sok, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.0429 WHERE `entry` = 462511 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Amber-Shaper Un'sok, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.2513 WHERE `entry` = 562511 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Amber-Shaper Un'sok, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.2513 WHERE `entry` = 662511 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Amber-Shaper Un'sok, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 62543 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Blade Lord Ta'yak, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 462543 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Blade Lord Ta'yak, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 562543 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Blade Lord Ta'yak, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 662543 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Blade Lord Ta'yak, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 62711 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Amber Monstrosity, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 462711 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Amber Monstrosity, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 562711 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Amber Monstrosity, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 662711 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Amber Monstrosity, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.0429 WHERE `entry` = 62837 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Grand Empress Shek'zeer, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.0429 WHERE `entry` = 462837 AND `DamageModifier` BETWEEN 2.0141 AND 2.0145; -- Grand Empress Shek'zeer, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.2513 WHERE `entry` = 562837 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Grand Empress Shek'zeer, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.2513 WHERE `entry` = 662837 AND `DamageModifier` BETWEEN 2.4169 AND 2.4173; -- Grand Empress Shek'zeer, 25 heroic
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 62980 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Imperial Vizier Zor'lok, 10 normal
UPDATE `creature_template` SET `DamageModifier` = 6.1866 WHERE `entry` = 462980 AND `DamageModifier` BETWEEN 2.062 AND 2.0624; -- Imperial Vizier Zor'lok, 25 normal
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 562980 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Imperial Vizier Zor'lok, 10 heroic
UPDATE `creature_template` SET `DamageModifier` = 7.4238 WHERE `entry` = 662980 AND `DamageModifier` BETWEEN 2.4744 AND 2.4748; -- Imperial Vizier Zor'lok, 25 heroic
