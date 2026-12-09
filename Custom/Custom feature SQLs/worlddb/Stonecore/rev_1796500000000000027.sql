-- DarkChaos: The Stonecore in the 120-130 band - trash drops from the band gear ladder
--
-- Before: the dungeon's trash drops only Cata's grey and white junk (3-5 rows per table, item level 30-83). The nine
-- trash types with a loot table are the eight elites (Rift Conjurer, Bruiser, Warbringer, Magmalord, Flayer,
-- Crystalspawn Giant, Berserker, Earthshaper) and the Stonecore Sentry. Their heroic entries (49647, 49660-49667)
-- had no loot table, so rev ...020 pointed them at the normal ones: one table for both difficulties.
-- After:
--   - each heroic trash type gets a table of its own (lootid = its entry): a copy of the normal table's rows;
--   - every one of the 18 tables gets one ladder row, as Deepholm's creatures in rev ...024:
--       normal trash (level 126-127) -> 752246 -> 752210 (band 121: green 408 / blue 416)
--       heroic trash (level 130)     -> 752247 -> 752211 (band 130: green 430 / blue 438)
--     at the chance by rank: elite 6 %, normal 1.2 % (the Stonecore Sentry). Boss loot is 434 (normal) and
--     447 (heroic), so trash stays below the bosses.
-- Own wrapper references 752246 / 752247 (free 2026-12-06): rev ...024 deletes every creature row that points at
-- 752244 / 752245 when it runs, and the 751 ladder file every row that points at 752210-752218.
-- Replay: rev ...020 points the heroic trash back at the normal tables when it is run again; run this file after it.
-- Needs rev ...020. Revert: Deepholm/band120_revert_1796500000000000029.sql. Apply to acore_world, then restart.

CREATE TABLE IF NOT EXISTS `dc_band120_sc_loot` (
    `lootid` INT UNSIGNED NOT NULL,
    `entry` INT UNSIGNED NOT NULL,
    `src` INT UNSIGNED NOT NULL,
    `heroic` TINYINT UNSIGNED NOT NULL,
    `rank` TINYINT UNSIGNED NOT NULL,
    PRIMARY KEY (`lootid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- 1. the trash tables: a normal type keeps its own, a heroic type gets its entry; src = the normal table
DELETE FROM `dc_band120_sc_loot`;
INSERT INTO `dc_band120_sc_loot` (`lootid`, `entry`, `src`, `heroic`, `rank`)
SELECT IF(`e`.`partner` = 0, `n`.`lootid`, `t`.`entry`), `t`.`entry`, `n`.`lootid`, IF(`e`.`partner` = 0, 0, 1),
    `t`.`rank`
FROM `dc_band120_entry` AS `e`
JOIN `creature_template` AS `t` ON `t`.`entry` = `e`.`entry`
JOIN `creature_template` AS `n` ON `n`.`entry` = IF(`e`.`partner` = 0, `e`.`entry`, `e`.`partner`)
WHERE `e`.`zone` = 'stonecore'
  AND `e`.`role` IN ('elite', 'add', 'elite_hc', 'add_hc')
  AND `n`.`lootid` <> 0;

-- 2. heroic trash on its own table
UPDATE `creature_template` AS `t`
JOIN `dc_band120_sc_loot` AS `l` ON `l`.`entry` = `t`.`entry` AND `l`.`heroic` = 1
SET `t`.`lootid` = `l`.`lootid`;

-- 3. the ladder rows out first, so that step 4 copies only the junk rows
DELETE FROM `creature_loot_template` WHERE `Reference` IN (752246, 752247);

-- 4. the heroic tables, copied from the normal ones
DELETE FROM `creature_loot_template` WHERE `Entry` IN (SELECT `lootid` FROM `dc_band120_sc_loot` WHERE `heroic` = 1);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`,
    `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `l`.`lootid`, `c`.`Item`, `c`.`Reference`, `c`.`Chance`, `c`.`QuestRequired`, `c`.`LootMode`,
    `c`.`GroupId`, `c`.`MinCount`, `c`.`MaxCount`, `c`.`Comment`
FROM `creature_loot_template` AS `c`
JOIN `dc_band120_sc_loot` AS `l` ON `l`.`src` = `c`.`Entry` AND `l`.`heroic` = 1;

-- 5. the two wrapper references
DELETE FROM `reference_loot_template` WHERE `Entry` IN (752246, 752247);
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`,
    `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(752246, 752210, 752210, 100, 0, 1, 0, 1, 1, 'Stonecore normal trash -> 751 gear ladder 752210 (band 121)'),
(752247, 752211, 752211, 100, 0, 1, 0, 1, 1, 'Stonecore heroic trash -> 751 gear ladder 752211 (band 130)');

-- 6. one ladder row per trash table, chance by rank
DELETE FROM `creature_loot_template` WHERE `Reference` IN (752246, 752247);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`,
    `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `l`.`lootid`, IF(`l`.`heroic` = 1, 752247, 752246), IF(`l`.`heroic` = 1, 752247, 752246),
    CASE `l`.`rank` WHEN 1 THEN 6 WHEN 2 THEN 35 WHEN 3 THEN 60 WHEN 4 THEN 20 ELSE 1.2 END,
    0, 1, 0, 1, 1, 'Stonecore band gear'
FROM `dc_band120_sc_loot` AS `l`;

-- Verify after apply (expect 9 normal + 9 heroic tables, 8 + 8 at 6 % and 1 + 1 at 1.2 %; the heroic trash on
-- its own tables):
--   SELECT c.Reference, c.Chance, COUNT(*) FROM creature_loot_template c WHERE c.Reference IN (752246, 752247)
--   GROUP BY c.Reference, c.Chance;
--   SELECT entry, lootid FROM creature_template WHERE entry IN (49647, 49660, 49661, 49662, 49663, 49664, 49665,
--   49666, 49667);
