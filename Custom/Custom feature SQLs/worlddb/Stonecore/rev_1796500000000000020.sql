-- DarkChaos: The Stonecore (map 725) in the 120-130 band - creatures (levels, health, damage, coin, heroic trash loot)
--
-- Owner's choice 2026-12-06: Deepholm 120-130, its dungeon at the top of it - normal 126-128 (bosses on top), heroic
-- 130 - set on the templates themselves. Dungeon finder, access requirements (still 82/85), LFGDungeons and the
-- DC dungeon/mythic profile tables were NOT part of the choice and are not touched here.
--
-- Roles are pinned (the import's ranks say nothing: all four bosses are rank 1, and Devout Follower carries
-- npcflag 2). Heroic entries are found through difficulty_entry_1 of the normal ones.
--   role       normal entries                                                            level   heroic
--   boss       43438 Corborus, 43214 Slabhide, 42188 Ozruk, 42333 High Priestess Azil    128     130
--   elite      42691 Rift Conjurer, 42692 Bruiser, 42696 Warbringer, 42789 Magmalord,     127     130
--              42808 Flayer, 42810 Crystalspawn Giant, 43430 Berserker, 43537 Earthshaper,
--              43391 Millhouse Manastorm
--   add        42428 Devout Follower, 42695 Sentry, 42845 / 43917 Rock Borer,              126     130
--              43662 Unbound Earth Rager, 43014 Imp, 49267 Crystal Shard
--   mechanic   42189 Bouncer Spike, 42355 Seismic Shard, 42499 Gravity Well, 43159 / 43357 128     -
--              Stalactite Trigger, 43242 Lava Fissure, 43743 Thrashing Charge, 49576 Rupture,
--              49597 Rupture Controller - level only: their spells must hit a level-128 player
--   service    50048 Earthwarden Yrsa                                                     128     -
-- Untouched: the teleporters 51396 / 51397, the shared triggers (22515, 40350, 53488) and the Shale Hatchlings.
--
-- HEALTH: a 5-player dungeon is tuned by its encounters, so each creature keeps its stock HP as a multiple of a
-- same-level player (P(L) = 13134 + (L - 80) * 515), carried to the new level: bosses 24-37x, trash elites 5-10x,
-- adds 0.1-0.3x. Heroic: its own stock ratio or the normal one x 1.35 (the DC heroic profile multiplier), whichever
-- is higher - the import left several heroic trash entries weaker than their normal ones.
-- DAMAGE: the import gave everything DamageModifier 1, i.e. 1.5% of a player's HP per swing - no design to keep.
-- Bosses get 11% (map 750/751's rare-elite tier), trash elites 7.5% (their elite tier), adds keep their 1.5%
-- (swarms: Rock Borers, Devout Followers). Heroic x 1.2 (the profile's damage multiplier).
-- Spell damage comes from the Cata spells themselves and is not changed here - check the boss abilities in game.
--
-- COIN: stock coin x new level / stock level (bosses 1.7-2.3 g -> 2.6-3.5 g). LOOT: the heroic trash entries had
-- lootid 0 and dropped nothing; they now use their normal entry's loot table.
--
-- Uses rev ...019's tables (dc_band120_entry / _snap / _stat; created here too, so the order of the two does not
-- matter). Snapshot on the first run only; every value is computed from it. Revert:
-- Deepholm/band120_revert_1796500000000000029.sql. Apply to acore_world, then restart the worldserver.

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

-- 1. scope: the pinned normal entries, then their heroic entries
DELETE FROM `dc_band120_entry` WHERE `zone` = 'stonecore';
INSERT INTO `dc_band120_entry` (`entry`, `zone`, `role`, `partner`)
SELECT `t`.`entry`, 'stonecore',
    CASE
        WHEN `t`.`entry` IN (43438, 43214, 42188, 42333) THEN 'boss'
        WHEN `t`.`entry` IN (42691, 42692, 42696, 42789, 42808, 42810, 43430, 43537, 43391) THEN 'elite'
        WHEN `t`.`entry` IN (42428, 42695, 42845, 43917, 43662, 43014, 49267) THEN 'add'
        WHEN `t`.`entry` = 50048 THEN 'service'
        ELSE 'mechanic'
    END, 0
FROM `creature_template` AS `t`
WHERE `t`.`entry` IN (43438, 43214, 42188, 42333, 42691, 42692, 42696, 42789, 42808, 42810, 43430, 43537, 43391,
    42428, 42695, 42845, 43917, 43662, 43014, 49267, 42189, 42355, 42499, 43159, 43357, 43242, 43743, 49576, 49597,
    50048);

-- the heroic entries (none is deleted: the zone's rows went just above)
DELETE FROM `dc_band120_entry` WHERE `zone` = 'stonecore' AND `role` IN ('boss_hc', 'elite_hc', 'add_hc');
INSERT IGNORE INTO `dc_band120_entry` (`entry`, `zone`, `role`, `partner`)
SELECT `n`.`difficulty_entry_1`, 'stonecore', CONCAT(`e`.`role`, '_hc'), `n`.`entry`
FROM `creature_template` AS `n`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `n`.`entry` AND `e`.`zone` = 'stonecore'
WHERE `n`.`difficulty_entry_1` <> 0
  AND `e`.`role` IN ('boss', 'elite', 'add');

-- 2. snapshot, first run only (the DELETE removes nothing; it satisfies the INSERT-after-DELETE style rule)
DELETE FROM `dc_band120_snap` WHERE `entry` = 0;
INSERT IGNORE INTO `dc_band120_snap` (`entry`, `minlevel0`, `maxlevel0`, `exp0`, `HealthModifier0`, `DamageModifier0`,
    `mingold0`, `maxgold0`, `lootid0`, `skinloot0`)
SELECT `t`.`entry`, `t`.`minlevel`, `t`.`maxlevel`, `t`.`exp`, `t`.`HealthModifier`, `t`.`DamageModifier`,
    `t`.`mingold`, `t`.`maxgold`, `t`.`lootid`, `t`.`skinloot`
FROM `creature_template` AS `t`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry`
WHERE `e`.`zone` = 'stonecore';

-- 3. levels
UPDATE `creature_template` AS `t`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry` AND `e`.`zone` = 'stonecore'
SET `t`.`minlevel` = CASE `e`.`role` WHEN 'elite' THEN 127 WHEN 'add' THEN 126
        WHEN 'boss_hc' THEN 130 WHEN 'elite_hc' THEN 130 WHEN 'add_hc' THEN 130 ELSE 128 END,
    `t`.`maxlevel` = CASE `e`.`role` WHEN 'elite' THEN 127 WHEN 'add' THEN 126
        WHEN 'boss_hc' THEN 130 WHEN 'elite_hc' THEN 130 WHEN 'add_hc' THEN 130 ELSE 128 END;

-- 4. health / damage ratios against a same-level player, from the stock values at the stock level
SET @swing_spread := 1.25;
SET @dmg_boss := 0.110;
SET @dmg_elite := 0.075;
SET @heroic_hp := 1.35;
SET @heroic_dmg := 1.2;

DELETE FROM `dc_band120_stat` WHERE `entry` IN (SELECT `entry` FROM `dc_band120_entry` WHERE `zone` = 'stonecore');
INSERT INTO `dc_band120_stat` (`entry`, `hp_ratio`, `dmg_ratio`)
SELECT `t`.`entry`,
    `c`.`basehp2` * `s`.`HealthModifier0` / (13134 + (`s`.`minlevel0` - 80) * 515),
    CASE `e`.`role` WHEN 'boss' THEN @dmg_boss WHEN 'elite' THEN @dmg_elite
        ELSE `c`.`damage_exp2` * `s`.`DamageModifier0` * @swing_spread / (13134 + (`s`.`minlevel0` - 80) * 515) END
FROM `creature_template` AS `t`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry` AND `e`.`zone` = 'stonecore'
JOIN `dc_band120_snap` AS `s` ON `s`.`entry` = `t`.`entry`
JOIN `creature_classlevelstats` AS `c` ON `c`.`level` = `s`.`minlevel0` AND `c`.`class` = `t`.`unit_class`
WHERE `e`.`role` IN ('boss', 'elite', 'add')
  AND `s`.`exp0` = 2;

-- heroic: own stock ratio or normal x 1.35 for health; normal x 1.2 for damage (the DELETE above cleared them)
DELETE FROM `dc_band120_stat` WHERE `entry` = 0;
INSERT INTO `dc_band120_stat` (`entry`, `hp_ratio`, `dmg_ratio`)
SELECT `t`.`entry`,
    GREATEST(`c`.`basehp2` * `s`.`HealthModifier0` / (13134 + (`s`.`minlevel0` - 80) * 515),
        `n`.`hp_ratio` * @heroic_hp),
    `n`.`dmg_ratio` * @heroic_dmg
FROM `creature_template` AS `t`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry` AND `e`.`zone` = 'stonecore'
JOIN `dc_band120_snap` AS `s` ON `s`.`entry` = `t`.`entry`
JOIN `creature_classlevelstats` AS `c` ON `c`.`level` = `s`.`minlevel0` AND `c`.`class` = `t`.`unit_class`
JOIN (SELECT `entry`, `hp_ratio`, `dmg_ratio` FROM `dc_band120_stat`) AS `n` ON `n`.`entry` = `e`.`partner`
WHERE `e`.`role` IN ('boss_hc', 'elite_hc', 'add_hc')
  AND `s`.`exp0` = 2;

-- 5. modifiers at the new level
UPDATE `creature_template` AS `t`
JOIN `dc_band120_stat` AS `m` ON `m`.`entry` = `t`.`entry`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry` AND `e`.`zone` = 'stonecore'
JOIN `creature_classlevelstats` AS `c` ON `c`.`level` = `t`.`minlevel` AND `c`.`class` = `t`.`unit_class`
SET `t`.`HealthModifier` = `m`.`hp_ratio` * (13134 + (`t`.`minlevel` - 80) * 515) / `c`.`basehp2`,
    `t`.`DamageModifier` = `m`.`dmg_ratio` * (13134 + (`t`.`minlevel` - 80) * 515)
        / (`c`.`damage_exp2` * @swing_spread),
    `t`.`exp` = 2
WHERE `c`.`basehp2` > 0
  AND `c`.`damage_exp2` > 0;

-- 6. coin, scaled with the level
UPDATE `creature_template` AS `t`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry` AND `e`.`zone` = 'stonecore'
JOIN `dc_band120_snap` AS `s` ON `s`.`entry` = `t`.`entry`
SET `t`.`mingold` = ROUND(`s`.`mingold0` * `t`.`maxlevel` / GREATEST(`s`.`maxlevel0`, 1)),
    `t`.`maxgold` = ROUND(`s`.`maxgold0` * `t`.`maxlevel` / GREATEST(`s`.`maxlevel0`, 1))
WHERE `s`.`maxgold0` > 0;

-- 7. heroic trash without loot uses its normal entry's table
UPDATE `creature_template` AS `t`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry` AND `e`.`zone` = 'stonecore'
JOIN `dc_band120_snap` AS `s` ON `s`.`entry` = `t`.`entry`
JOIN `dc_band120_snap` AS `ns` ON `ns`.`entry` = `e`.`partner`
SET `t`.`lootid` = `ns`.`lootid0`
WHERE `e`.`role` IN ('elite_hc', 'add_hc')
  AND `s`.`lootid0` = 0
  AND `ns`.`lootid0` <> 0;

-- Verify after apply:
--   SELECT e.role, t.entry, t.name, t.minlevel, ROUND(c.basehp2 * t.HealthModifier) AS hp,
--          ROUND(c.basehp2 * t.HealthModifier / (13134 + (t.minlevel - 80) * 515), 1) AS x_player,
--          ROUND(100 * c.damage_exp2 * t.DamageModifier * 1.25 / (13134 + (t.minlevel - 80) * 515), 1) AS pct_swing
--   FROM creature_template t JOIN dc_band120_entry e ON e.entry = t.entry AND e.zone = 'stonecore'
--   JOIN creature_classlevelstats c ON c.level = t.minlevel AND c.class = t.unit_class ORDER BY e.role, t.entry;
