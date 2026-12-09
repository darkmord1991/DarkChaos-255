-- DarkChaos: Deepholm (map 646) re-levelled into the 120-130 band - creatures (levels, health, damage, coin)
--
-- The owner chose the band on 2026-12-06 ("120-130"): Deepholm mobs 120-128, elites and rares up to 130, beside
-- Hyjal Frontier (113-128) and the Molten Front (124-130). Stock Deepholm sat at 80-84 (elites 83-85, rares 83-85,
-- Xariona 88), where nothing above level ~93 gets kill XP and every Cata template still carried its own HP/damage.
--
-- SCOPE (table dc_band120_entry, zone 'deepholm'):
--   * every creature template spawned on map 646 and on no other map (shared stock entries - Spirit Healer, ELM
--     bunnies, Generic Trigger LAB, ... - are spawned elsewhere too and stay as they are);
--   * plus the summon-only Deepholm templates (SmartAI/C++/spell summons, no spawn of their own), pinned below.
--   Credit dummies are left out of that list: their level means nothing.
--   Left alone inside the scope: critters (type 8) and anything whose stock level is below 80 (level-1 stalkers,
--   the pack mule / kodo).
--
-- LEVELS (from the snapshot, so a re-run lands on the same values): f(L) = 120 + 2 * (clamp(L, 80, 84) - 80),
-- i.e. 80 -> 120, 82 -> 124, 83 -> 126, 84 -> 128 - the same slope-2 remap HyjalCata/233_ uses for Hyjal.
--   normal (rank 0) and triggers (type 10)   f(level)
--   elite (rank 1)                           f(level) + 1, at most 129 (the 85 elites of Lorthuna's Gate -> 129)
--   rare elite / boss (rank 2, 3)            130 (Xariona)
--   rare (rank 4)                            129-130
--   service NPCs (npcflag <> 0)              128 flat; 130 where stock had them at 85+ (Therazane & co.)
-- Triggers are re-levelled too (233_ left them): a level-82 bunny casting at a level-126 player misses nearly
-- every spell. Their health modifiers are not touched.
--
-- HEALTH / DAMAGE: map 751's model (Plaguelands/rev_1794428063543550700, itself 332_'s), against the same-level
-- player curve P(L) = 13134 + (L - 80) * 515:
--   rank        HP x player   average swing (% of player HP)
--   0 normal        2.5            4.5%
--   4 rare          5              6%
--   1 elite         8              7.5%
--   2 rare elite   25             11%
--   3 boss         60             15%
--   * combat creatures go to the target, up or down;
--   * service NPCs are only raised;
--   * outliers - stock HP above 3x the target at the stock level - keep their stock ratio to a same-level player,
--     for HP and damage both (Xariona at 159x stays a group fight; she is not cut to 25x, nor inflated by the
--     level change);
--   * excluded as in 332_: critters/totems/pets (type 8, 11, 12), triggers (type 10, flags_extra 128),
--     friendly NPCs (unit_flags & 258), unselectable (unit_flags & 0x2000000).
--   Measured 12-06 at stock level: normals 1.04x / 5.2%, elites 9.7x / 2.2% - so normals get tougher and hit a
--   little softer, elites stay about as tough and hit three times harder, like Hyjal's.
--
-- COIN: no Deepholm creature has any (154 coin types sat at 0/0). 235_'s curve on the new level: mingold =
-- level * 100 * m, maxgold = level * 180 * m; m = 1 normal, 2.5 elite/boss, 5 rare. Hand-authored coin, if a
-- later import brings some, is scaled by new level / old level instead.
--
-- Snapshot dc_band120_snap is taken on the FIRST run only (INSERT IGNORE): every value below is computed from it,
-- so the file re-runs to the same result. The Stonecore file (rev ...020) uses the same tables.
-- Revert: band120_revert_1796500000000000029.sql. Apply to acore_world, then restart the worldserver.

CREATE TABLE IF NOT EXISTS `dc_band120_entry` (
    `entry` INT UNSIGNED NOT NULL,
    `zone` VARCHAR(16) NOT NULL,
    `role` VARCHAR(16) NOT NULL,
    `partner` INT UNSIGNED NOT NULL DEFAULT 0,
    PRIMARY KEY (`entry`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `dc_band120_snap` (
    `entry` INT UNSIGNED NOT NULL,
    `minlevel0` SMALLINT NOT NULL,
    `maxlevel0` SMALLINT NOT NULL,
    `exp0` SMALLINT NOT NULL,
    `HealthModifier0` FLOAT NOT NULL,
    `DamageModifier0` FLOAT NOT NULL,
    `mingold0` INT UNSIGNED NOT NULL,
    `maxgold0` INT UNSIGNED NOT NULL,
    `lootid0` INT UNSIGNED NOT NULL,
    `skinloot0` INT UNSIGNED NOT NULL,
    `captured_at` TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    PRIMARY KEY (`entry`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `dc_band120_stat` (
    `entry` INT UNSIGNED NOT NULL,
    `hp_ratio` DOUBLE NOT NULL,
    `dmg_ratio` DOUBLE NOT NULL,
    PRIMARY KEY (`entry`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- 1. scope: spawned on 646 only, plus the summon-only Deepholm templates
DELETE FROM `dc_band120_entry` WHERE `zone` = 'deepholm';
INSERT INTO `dc_band120_entry` (`entry`, `zone`, `role`, `partner`)
SELECT DISTINCT `c`.`id`, 'deepholm', 'spawn', 0
FROM `creature` AS `c`
WHERE `c`.`map` = 646
  AND `c`.`id` NOT IN (SELECT `o`.`id` FROM `creature` AS `o` WHERE `o`.`map` <> 646);

-- 42766 Gorged Gyreworm, 42781 Servant of Therazane, 43038 Agitated Tunneler Transform, 43356 Porecite the Silent,
-- 43641 Aeosera, 44135 Zoltrik Drakebane, 44148 Stonescale Matriarch, 44229 Sundered Emerald Colossus,
-- 44289 Abyssion, 44363 Greater Air Elemental, 44769 Twilight Desecrator, 44956 Stormcaller Mylra,
-- 44998 Earthen Ring Shaman, 45004 / 45024 Wyvern (Aggra's flight), 53738 Aggra, 53739 Element of Patience,
-- 53894 Corestone of Patience
DELETE FROM `dc_band120_entry` WHERE `zone` = 'deepholm' AND `role` = 'summon';
INSERT IGNORE INTO `dc_band120_entry` (`entry`, `zone`, `role`, `partner`)
SELECT `t`.`entry`, 'deepholm', 'summon', 0
FROM `creature_template` AS `t`
WHERE `t`.`entry` IN (42766, 42781, 43038, 43356, 43641, 44135, 44148, 44229, 44289, 44363, 44769, 44956, 44998,
    45004, 45024, 53738, 53739, 53894)
  AND `t`.`entry` NOT IN (SELECT `o`.`id` FROM `creature` AS `o` WHERE `o`.`map` <> 646);

-- 2. snapshot, first run only (the DELETE removes nothing; it satisfies the INSERT-after-DELETE style rule)
DELETE FROM `dc_band120_snap` WHERE `entry` = 0;
INSERT IGNORE INTO `dc_band120_snap` (`entry`, `minlevel0`, `maxlevel0`, `exp0`, `HealthModifier0`, `DamageModifier0`,
    `mingold0`, `maxgold0`, `lootid0`, `skinloot0`)
SELECT `t`.`entry`, `t`.`minlevel`, `t`.`maxlevel`, `t`.`exp`, `t`.`HealthModifier`, `t`.`DamageModifier`,
    `t`.`mingold`, `t`.`maxgold`, `t`.`lootid`, `t`.`skinloot`
FROM `creature_template` AS `t`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry`
WHERE `e`.`zone` = 'deepholm';

-- 3. levels
UPDATE `creature_template` AS `t`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry` AND `e`.`zone` = 'deepholm'
JOIN `dc_band120_snap` AS `s` ON `s`.`entry` = `t`.`entry`
SET `t`.`minlevel` = CASE
        WHEN `t`.`npcflag` <> 0 THEN IF(`s`.`minlevel0` >= 85, 130, 128)
        WHEN `t`.`type` = 10 THEN 120 + 2 * (LEAST(GREATEST(`s`.`minlevel0`, 80), 84) - 80)
        WHEN `t`.`rank` = 1 THEN LEAST(129, 121 + 2 * (LEAST(GREATEST(`s`.`minlevel0`, 80), 84) - 80))
        WHEN `t`.`rank` IN (2, 3) THEN 130
        WHEN `t`.`rank` = 4 THEN 129
        ELSE 120 + 2 * (LEAST(GREATEST(`s`.`minlevel0`, 80), 84) - 80)
    END,
    `t`.`maxlevel` = CASE
        WHEN `t`.`npcflag` <> 0 THEN IF(`s`.`minlevel0` >= 85, 130, 128)
        WHEN `t`.`type` = 10 THEN 120 + 2 * (LEAST(GREATEST(`s`.`maxlevel0`, 80), 84) - 80)
        WHEN `t`.`rank` = 1 THEN LEAST(129, 121 + 2 * (LEAST(GREATEST(`s`.`maxlevel0`, 80), 84) - 80))
        WHEN `t`.`rank` IN (2, 3, 4) THEN 130
        ELSE 120 + 2 * (LEAST(GREATEST(`s`.`maxlevel0`, 80), 84) - 80)
    END
WHERE `s`.`minlevel0` >= 80
  AND `t`.`type` <> 8;

-- 4. health and damage ratios, from the stock values at the stock level
SET @hp_normal := 2.5;
SET @dmg_normal := 0.045;
SET @hp_rare := 5.0;
SET @dmg_rare := 0.060;
SET @hp_elite := 8.0;
SET @dmg_elite := 0.075;
SET @hp_rareelite := 25.0;
SET @dmg_rareelite := 0.110;
SET @hp_boss := 60.0;
SET @dmg_boss := 0.150;
SET @swing_spread := 1.25;
SET @outlier := 3.0;

DELETE FROM `dc_band120_stat` WHERE `entry` IN (SELECT `entry` FROM `dc_band120_entry` WHERE `zone` = 'deepholm');
INSERT INTO `dc_band120_stat` (`entry`, `hp_ratio`, `dmg_ratio`)
SELECT `x`.`entry`,
    CASE WHEN `x`.`chp` > @outlier * `x`.`thp` THEN `x`.`chp`
         WHEN `x`.`svc` = 1 THEN GREATEST(`x`.`chp`, `x`.`thp`)
         ELSE `x`.`thp` END,
    CASE WHEN `x`.`chp` > @outlier * `x`.`thp` THEN `x`.`cdm`
         WHEN `x`.`svc` = 1 THEN GREATEST(`x`.`cdm`, `x`.`tdm`)
         ELSE `x`.`tdm` END
FROM (
    SELECT `t`.`entry`,
        IF(`t`.`npcflag` <> 0, 1, 0) AS `svc`,
        CASE `s`.`exp0` WHEN 0 THEN `c`.`basehp0` WHEN 1 THEN `c`.`basehp1` ELSE `c`.`basehp2` END
            * `s`.`HealthModifier0` / (13134 + (`s`.`minlevel0` - 80) * 515) AS `chp`,
        CASE `s`.`exp0` WHEN 0 THEN `c`.`damage_base` WHEN 1 THEN `c`.`damage_exp1` ELSE `c`.`damage_exp2` END
            * `s`.`DamageModifier0` * @swing_spread / (13134 + (`s`.`minlevel0` - 80) * 515) AS `cdm`,
        CASE `t`.`rank` WHEN 1 THEN @hp_elite WHEN 2 THEN @hp_rareelite WHEN 3 THEN @hp_boss WHEN 4 THEN @hp_rare
            ELSE @hp_normal END AS `thp`,
        CASE `t`.`rank` WHEN 1 THEN @dmg_elite WHEN 2 THEN @dmg_rareelite WHEN 3 THEN @dmg_boss WHEN 4 THEN @dmg_rare
            ELSE @dmg_normal END AS `tdm`
    FROM `creature_template` AS `t`
    JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry` AND `e`.`zone` = 'deepholm'
    JOIN `dc_band120_snap` AS `s` ON `s`.`entry` = `t`.`entry`
    JOIN `creature_classlevelstats` AS `c` ON `c`.`level` = `s`.`minlevel0` AND `c`.`class` = `t`.`unit_class`
    WHERE `s`.`minlevel0` >= 80
      AND `t`.`type` NOT IN (8, 10, 11, 12)
      AND (`t`.`unit_flags` & 258) = 0
      AND (`t`.`flags_extra` & 128) = 0
      AND (`t`.`unit_flags` & 33554432) = 0
) AS `x`;

-- 5. modifiers at the new level (exp 2: BaseHealth[2] / BaseDamage[2], as on 750 and 751)
UPDATE `creature_template` AS `t`
JOIN `dc_band120_stat` AS `m` ON `m`.`entry` = `t`.`entry`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry` AND `e`.`zone` = 'deepholm'
JOIN `creature_classlevelstats` AS `c` ON `c`.`level` = `t`.`minlevel` AND `c`.`class` = `t`.`unit_class`
SET `t`.`HealthModifier` = `m`.`hp_ratio` * (13134 + (`t`.`minlevel` - 80) * 515) / `c`.`basehp2`,
    `t`.`DamageModifier` = `m`.`dmg_ratio` * (13134 + (`t`.`minlevel` - 80) * 515)
        / (`c`.`damage_exp2` * @swing_spread),
    `t`.`exp` = 2
WHERE `c`.`basehp2` > 0
  AND `c`.`damage_exp2` > 0;

-- 6. coin
UPDATE `creature_template` AS `t`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry` AND `e`.`zone` = 'deepholm'
JOIN `dc_band120_snap` AS `s` ON `s`.`entry` = `t`.`entry`
SET `t`.`mingold` = IF(`s`.`mingold0` = 0 AND `s`.`maxgold0` = 0,
        ROUND(`t`.`maxlevel` * 100 * CASE `t`.`rank` WHEN 0 THEN 1.0 WHEN 4 THEN 5.0 ELSE 2.5 END),
        ROUND(`s`.`mingold0` * `t`.`maxlevel` / GREATEST(`s`.`maxlevel0`, 1))),
    `t`.`maxgold` = IF(`s`.`mingold0` = 0 AND `s`.`maxgold0` = 0,
        ROUND(`t`.`maxlevel` * 180 * CASE `t`.`rank` WHEN 0 THEN 1.0 WHEN 4 THEN 5.0 ELSE 2.5 END),
        ROUND(`s`.`maxgold0` * `t`.`maxlevel` / GREATEST(`s`.`maxlevel0`, 1)))
WHERE `s`.`minlevel0` >= 80
  AND `t`.`type` IN (2, 3, 4, 5, 6, 7, 9, 11)
  AND `t`.`npcflag` = 0
  AND (`t`.`unit_flags` & 258) = 0
  AND (`t`.`flags_extra` & 128) = 0;

-- Verify after apply:
--   level spread (expect normals 120-128, elites up to 129, rares 129-130, Xariona 130):
--     SELECT t.`rank`, t.minlevel, COUNT(*) FROM creature_template t JOIN dc_band120_entry e ON e.entry = t.entry
--     WHERE e.zone = 'deepholm' GROUP BY t.`rank`, t.minlevel ORDER BY 1, 2;
--   HP and swing against a same-level player (expect 2.5 / 4.5 normals, 8 / 7.5 elites, outliers above):
--     SELECT t.`rank`, COUNT(*), ROUND(AVG(c.basehp2 * t.HealthModifier / (13134 + (t.minlevel - 80) * 515)), 2),
--            ROUND(AVG(100 * c.damage_exp2 * t.DamageModifier * 1.25 / (13134 + (t.minlevel - 80) * 515)), 2)
--     FROM creature_template t JOIN dc_band120_stat m ON m.entry = t.entry
--     JOIN dc_band120_entry e ON e.entry = t.entry AND e.zone = 'deepholm'
--     JOIN creature_classlevelstats c ON c.level = t.minlevel AND c.class = t.unit_class GROUP BY t.`rank`;
