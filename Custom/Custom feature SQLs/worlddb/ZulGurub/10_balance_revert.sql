-- Undo of 10_balance.sql: the bosses of Zul'Gurub (map 859) get their old health back
-- For the database acore_world. Takes effect at the next restart.

-- 1. Normal
UPDATE `creature_template` SET `HealthModifier` = 23.5 WHERE `entry` = 52155 AND `HealthModifier` BETWEEN 32 - 0.005 AND 32 + 0.005; -- High Priest Venoxis, normal
UPDATE `creature_template` SET `HealthModifier` = 23.3 WHERE `entry` = 52151 AND `HealthModifier` BETWEEN 32 - 0.005 AND 32 + 0.005; -- Bloodlord Mandokir, normal
UPDATE `creature_template` SET `HealthModifier` = 23.1 WHERE `entry` = 52258 AND `HealthModifier` BETWEEN 32 - 0.005 AND 32 + 0.005; -- Gri'lek, normal
UPDATE `creature_template` SET `HealthModifier` = 23.1 WHERE `entry` = 52269 AND `HealthModifier` BETWEEN 32 - 0.005 AND 32 + 0.005; -- Renataki, normal
UPDATE `creature_template` SET `HealthModifier` = 23.1 WHERE `entry` = 52271 AND `HealthModifier` BETWEEN 32 - 0.005 AND 32 + 0.005; -- Hazza'rah, normal
UPDATE `creature_template` SET `HealthModifier` = 23.1 WHERE `entry` = 52286 AND `HealthModifier` BETWEEN 32 - 0.005 AND 32 + 0.005; -- Wushoolay, normal
UPDATE `creature_template` SET `HealthModifier` = 23.1 WHERE `entry` = 52059 AND `HealthModifier` BETWEEN 32 - 0.005 AND 32 + 0.005; -- High Priestess Kilnara, normal
UPDATE `creature_template` SET `HealthModifier` = 22.9 WHERE `entry` = 52053 AND `HealthModifier` BETWEEN 32 - 0.005 AND 32 + 0.005; -- Zanzil, normal
UPDATE `creature_template` SET `HealthModifier` = 33.8 WHERE `entry` = 52148 AND `HealthModifier` BETWEEN 72 - 0.005 AND 72 + 0.005; -- Jin'do the Godbreaker, normal

-- 2. Heroic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7652155 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- High Priest Venoxis, heroic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7652151 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- Bloodlord Mandokir, heroic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7652258 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- Gri'lek, heroic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7652269 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- Renataki, heroic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7652271 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- Hazza'rah, heroic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7652286 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- Wushoolay, heroic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7652059 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- High Priestess Kilnara, heroic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7652053 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- Zanzil, heroic
UPDATE `creature_template` SET `HealthModifier` = 47.9 WHERE `entry` = 7652148 AND `HealthModifier` BETWEEN 130 - 0.005 AND 130 + 0.005; -- Jin'do the Godbreaker, heroic

-- 3. Mythic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7752155 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- High Priest Venoxis, Mythic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7752151 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- Bloodlord Mandokir, Mythic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7752258 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- Gri'lek, Mythic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7752269 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- Renataki, Mythic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7752271 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- Hazza'rah, Mythic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7752286 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- Wushoolay, Mythic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7752059 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- High Priestess Kilnara, Mythic
UPDATE `creature_template` SET `HealthModifier` = 34.6 WHERE `entry` = 7752053 AND `HealthModifier` BETWEEN 68 - 0.005 AND 68 + 0.005; -- Zanzil, Mythic
UPDATE `creature_template` SET `HealthModifier` = 47.9 WHERE `entry` = 7752148 AND `HealthModifier` BETWEEN 130 - 0.005 AND 130 + 0.005; -- Jin'do the Godbreaker, Mythic
