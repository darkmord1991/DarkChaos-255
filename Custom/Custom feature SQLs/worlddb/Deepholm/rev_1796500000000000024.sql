-- DarkChaos: Deepholm in the 120-130 band - band gear drops
--
-- Before: Deepholm's 79 combat creature types with a loot table drop shared Cata greens (RequiredLevel 115, kept)
-- and, on 15 of them, three stock WotLK references - 14002 / 14003 / 14004, greens of item level 118-132 for level
-- 71-77. After rev ...019 these creatures are 120-130, so:
--   - the WotLK references leave the Deepholm loot tables (the rows are copied to dc_band120_loot_removed first);
--   - every one of the 79 rolls map 751's gear ladder, as the creatures of 750 and 751 do (rev_1794428606734586200,
--     337_'s layout): band 121 (green 408 / blue 416) up to level 129, band 130 (green 430 / blue 438) from 130,
--     at 337_'s chance by rank - normal 1.2 %, elite 6 %, rare 20 %, rare elite 35 %, boss 60 %.
-- The 77 Deepholm combat types without a loot table stay without one: they are the Earthen Ring and Earthen allies,
-- Therazane's people and scripted event actors, not creatures players hunt.
--
-- Wrapper references: the creatures roll 752244 (-> 752210, band 121) or 752245 (-> 752211, band 130), not the
-- ladder references directly. The ladder file's step 5 deletes every creature row that points at 752210-752218
-- before it re-adds its own, so a re-run of it would silently strip Deepholm; rows pointing at 752244 / 752245 are
-- out of its reach.
--
-- Scope: the Deepholm combat creatures of rev ...019 (table dc_band120_stat), service NPCs left out, and only loot
-- tables no creature outside Deepholm uses (all 79 are lootid = entry; checked 2026-12-06). Needs rev ...019.
-- Revert: band120_revert_1796500000000000029.sql. Apply to acore_world, then restart the worldserver.

CREATE TABLE IF NOT EXISTS `dc_band120_loot_removed` LIKE `creature_loot_template`;

-- the Deepholm loot tables this file may touch
CREATE TABLE IF NOT EXISTS `dc_band120_lootid` (
    `lootid` INT UNSIGNED NOT NULL,
    `rank` TINYINT UNSIGNED NOT NULL,
    `maxlevel` SMALLINT NOT NULL,
    PRIMARY KEY (`lootid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

DELETE FROM `dc_band120_lootid`;
INSERT INTO `dc_band120_lootid` (`lootid`, `rank`, `maxlevel`)
SELECT `t`.`lootid`, MAX(`t`.`rank`), MAX(`t`.`maxlevel`)
FROM `creature_template` AS `t`
JOIN `dc_band120_entry` AS `e` ON `e`.`entry` = `t`.`entry` AND `e`.`zone` = 'deepholm'
JOIN `dc_band120_stat` AS `m` ON `m`.`entry` = `t`.`entry`
WHERE `t`.`lootid` <> 0
  AND `t`.`npcflag` = 0
  AND NOT EXISTS (
      SELECT 1 FROM `creature_template` AS `x`
      WHERE `x`.`lootid` = `t`.`lootid`
        AND `x`.`entry` NOT IN (SELECT `d`.`entry` FROM `dc_band120_entry` AS `d` WHERE `d`.`zone` = 'deepholm'))
GROUP BY `t`.`lootid`;

-- 1. the WotLK references out (copied first; INSERT IGNORE keeps the first copy on a re-run)
DELETE FROM `dc_band120_loot_removed` WHERE `Entry` = 0;
INSERT IGNORE INTO `dc_band120_loot_removed`
SELECT `c`.* FROM `creature_loot_template` AS `c`
JOIN `dc_band120_lootid` AS `l` ON `l`.`lootid` = `c`.`Entry`
WHERE `c`.`Reference` IN (14002, 14003, 14004);

DELETE `c` FROM `creature_loot_template` AS `c`
JOIN `dc_band120_lootid` AS `l` ON `l`.`lootid` = `c`.`Entry`
WHERE `c`.`Reference` IN (14002, 14003, 14004);

-- 2. the two wrapper references
DELETE FROM `reference_loot_template` WHERE `Entry` IN (752244, 752245);
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`,
    `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(752244, 752210, 752210, 100, 0, 1, 0, 1, 1, 'Deepholm band 121 -> 751 gear ladder 752210'),
(752245, 752211, 752211, 100, 0, 1, 0, 1, 1, 'Deepholm band 130 -> 751 gear ladder 752211');

-- 3. one ladder row per Deepholm loot table, chance by rank
DELETE FROM `creature_loot_template` WHERE `Reference` IN (752244, 752245);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`,
    `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `l`.`lootid`, IF(`l`.`maxlevel` >= 130, 752245, 752244), IF(`l`.`maxlevel` >= 130, 752245, 752244),
    CASE `l`.`rank` WHEN 1 THEN 6 WHEN 2 THEN 35 WHEN 3 THEN 60 WHEN 4 THEN 20 ELSE 1.2 END,
    0, 1, 0, 1, 1, 'Deepholm band gear'
FROM `dc_band120_lootid` AS `l`;

-- Verify after apply (expect 79 rows: band 121 for the 120-129 creatures, band 130 for the rares and Xariona;
-- and no 14002-14004 row left on them):
--   SELECT c.Reference, c.Chance, COUNT(*) FROM creature_loot_template c WHERE c.Reference IN (752244, 752245)
--   GROUP BY c.Reference, c.Chance;
--   SELECT COUNT(*) FROM creature_loot_template c JOIN dc_band120_lootid l ON l.lootid = c.Entry
--   WHERE c.Reference IN (14002, 14003, 14004);
