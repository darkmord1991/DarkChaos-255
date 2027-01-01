-- Zul'Gurub (map 859): boss fights of about 45 seconds on normal and 60 on heroic
--
-- Measured in the first bot run (2026-12-31, normal, bots of level 170-180): every boss fell after 29 to 36 seconds, and nobody died. The bosses have
-- 3.8 million health, those of Vortex Pinnacle (163) and Throne of the Tides (177) 3.8 to 8 million, and last 40 to 70 seconds.
-- On heroic they have 6.6 million; the bosses of Throne of the Tides, same level 190, have 8.6 to 14.9 million and last 60 to 80 seconds.
--   * Eight bosses: normal 5.2 to 5.4 million, heroic and Mythic 13 million.
--   * Jin'do gets more: at 70 % he goes to the spirit world, and from there on only the three chains count, not his health. With the old values the first
--     part was over after about 15 seconds, before his second attack (Shadows of Hakkar, after 21 seconds). Now it takes about 30 seconds.
--   * Mythic gets the health of heroic, as in Throne of the Tides, so that a keystone here is not shorter than there. Its melee stays.
-- The melee of all enemies already follows our rule (bosses 6.5 / 8) and stays.
--
-- For the database acore_world. Can be run again. Run it after 03_templates.sql if that file is ever run again. Takes effect at the next restart.
-- Undo: 10_balance_revert.sql

-- 1. Normal
UPDATE `creature_template` SET `HealthModifier` = 32 WHERE `entry` = 52155 AND `HealthModifier` BETWEEN 23.5 - 0.005 AND 23.5 + 0.005; -- High Priest Venoxis, normal
UPDATE `creature_template` SET `HealthModifier` = 32 WHERE `entry` = 52151 AND `HealthModifier` BETWEEN 23.3 - 0.005 AND 23.3 + 0.005; -- Bloodlord Mandokir, normal
UPDATE `creature_template` SET `HealthModifier` = 32 WHERE `entry` = 52258 AND `HealthModifier` BETWEEN 23.1 - 0.005 AND 23.1 + 0.005; -- Gri'lek, normal
UPDATE `creature_template` SET `HealthModifier` = 32 WHERE `entry` = 52269 AND `HealthModifier` BETWEEN 23.1 - 0.005 AND 23.1 + 0.005; -- Renataki, normal
UPDATE `creature_template` SET `HealthModifier` = 32 WHERE `entry` = 52271 AND `HealthModifier` BETWEEN 23.1 - 0.005 AND 23.1 + 0.005; -- Hazza'rah, normal
UPDATE `creature_template` SET `HealthModifier` = 32 WHERE `entry` = 52286 AND `HealthModifier` BETWEEN 23.1 - 0.005 AND 23.1 + 0.005; -- Wushoolay, normal
UPDATE `creature_template` SET `HealthModifier` = 32 WHERE `entry` = 52059 AND `HealthModifier` BETWEEN 23.1 - 0.005 AND 23.1 + 0.005; -- High Priestess Kilnara, normal
UPDATE `creature_template` SET `HealthModifier` = 32 WHERE `entry` = 52053 AND `HealthModifier` BETWEEN 22.9 - 0.005 AND 22.9 + 0.005; -- Zanzil, normal
UPDATE `creature_template` SET `HealthModifier` = 72 WHERE `entry` = 52148 AND `HealthModifier` BETWEEN 33.8 - 0.005 AND 33.8 + 0.005; -- Jin'do the Godbreaker, normal

-- 2. Heroic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7652155 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- High Priest Venoxis, heroic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7652151 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- Bloodlord Mandokir, heroic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7652258 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- Gri'lek, heroic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7652269 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- Renataki, heroic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7652271 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- Hazza'rah, heroic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7652286 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- Wushoolay, heroic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7652059 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- High Priestess Kilnara, heroic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7652053 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- Zanzil, heroic
UPDATE `creature_template` SET `HealthModifier` = 130 WHERE `entry` = 7652148 AND `HealthModifier` BETWEEN 47.9 - 0.005 AND 47.9 + 0.005; -- Jin'do the Godbreaker, heroic

-- 3. Mythic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7752155 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- High Priest Venoxis, Mythic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7752151 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- Bloodlord Mandokir, Mythic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7752258 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- Gri'lek, Mythic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7752269 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- Renataki, Mythic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7752271 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- Hazza'rah, Mythic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7752286 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- Wushoolay, Mythic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7752059 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- High Priestess Kilnara, Mythic
UPDATE `creature_template` SET `HealthModifier` = 68 WHERE `entry` = 7752053 AND `HealthModifier` BETWEEN 34.6 - 0.005 AND 34.6 + 0.005; -- Zanzil, Mythic
UPDATE `creature_template` SET `HealthModifier` = 130 WHERE `entry` = 7752148 AND `HealthModifier` BETWEEN 47.9 - 0.005 AND 47.9 + 0.005; -- Jin'do the Godbreaker, Mythic
