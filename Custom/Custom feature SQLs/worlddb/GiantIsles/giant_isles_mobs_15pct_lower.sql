-- DarkChaos: Isle of Giants (map 1405) mobs 15% weaker: DamageModifier and HealthModifier x 0.85
--
-- Why (damage meter, solo bots, 2026-12-18..20 CET): the island killed level 80-83 bots in 567 of 1,000 fights
-- (12-16: 295). Zandalari Dinomancer 400580 (normal, damage x5, health x16) won 68% of 705 fights, Deep Lurker 400549
-- (elite, x10 / x30) 79%, Zandalari Blood Guard 400332 91%, even the trash Chaos Pterrordax 400012 59%. Owner decision
-- 2026-12-20: lower it slightly. 15% off both damage and health means about 28% less damage taken per kill.
--
-- Scope: every hostile creature template of the island (entries 400000-401999, factions 14/15/16/37/50), rank 0-2
-- (normal, elite, rare), no npcflag, DamageModifier above 1: 121 templates, spawned and summoned. Rank 3 (Oondasta,
-- Thok, Nalak, General Rak'zor, War-God Dokah) and the invasion objectives (DamageModifier 1) keep their values.
--
-- Re-runnable: the factor applies to the values a mob had before this file first ran, kept in
-- dc_balance_mob_tune_backup (the table of tools/balance/gen_zone_tuning.py). Re-running an older GiantIsles file
-- that rewrites these templates resets them; run this file again afterwards. Revert:
-- giant_isles_mobs_15pct_lower.revert.sql. Apply to acore_world, then restart the worldserver.

CREATE TABLE IF NOT EXISTS `dc_balance_mob_tune_backup` (`entry` INT UNSIGNED NOT NULL PRIMARY KEY,
`HealthModifier` FLOAT NOT NULL, `DamageModifier` FLOAT NOT NULL) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4
COLLATE=utf8mb4_unicode_ci;

DROP TEMPORARY TABLE IF EXISTS `dc_tmp_giant_isles_mobs`;
CREATE TEMPORARY TABLE `dc_tmp_giant_isles_mobs` (`entry` INT UNSIGNED NOT NULL PRIMARY KEY) ENGINE=InnoDB;
DELETE FROM `dc_tmp_giant_isles_mobs`;
INSERT INTO `dc_tmp_giant_isles_mobs` (`entry`) SELECT `entry` FROM `creature_template` WHERE `entry` BETWEEN 400000
AND 401999 AND `faction` IN (14, 15, 16, 37, 50) AND `rank` <= 2 AND `npcflag` = 0 AND `DamageModifier` > 1;

-- Keep each mob's modifiers from before the first run (INSERT IGNORE keeps the first copy; the DELETE removes nothing
-- and only satisfies the rule that every INSERT follows a DELETE).
DELETE FROM `dc_balance_mob_tune_backup` WHERE `entry` = 0;
INSERT IGNORE INTO `dc_balance_mob_tune_backup` (`entry`, `HealthModifier`, `DamageModifier`) SELECT `ct`.`entry`,
`ct`.`HealthModifier`, `ct`.`DamageModifier` FROM `creature_template` AS `ct` JOIN `dc_tmp_giant_isles_mobs` AS `e`
ON `e`.`entry` = `ct`.`entry`;

UPDATE `creature_template` AS `ct` JOIN `dc_tmp_giant_isles_mobs` AS `e` ON `e`.`entry` = `ct`.`entry`
JOIN `dc_balance_mob_tune_backup` AS `b` ON `b`.`entry` = `ct`.`entry`
SET `ct`.`HealthModifier` = ROUND(`b`.`HealthModifier` * 0.85, 3),
`ct`.`DamageModifier` = ROUND(`b`.`DamageModifier` * 0.85, 3);

DROP TEMPORARY TABLE `dc_tmp_giant_isles_mobs`;
