-- Broken Isles items: spell power for the caster items, and a main stat with attack power or spell power for the necks and rings
-- For the database acore_world. Changes only stat_type1-10 and stat_value1-10 of item_template. Can be run again. Needs a restart, and players clear the client folder Cache/WDB.
-- Undo: 2026_12_24_03_item_spell_power_undo.sql
--
-- Why: 3.3.5 gives no spell power for intellect, and Legion necks and rings have no main stat.
-- Rule: the points of an item are split the way our own drops of the same slot (440000-446999) split theirs, so it ends as strong as such a drop.
--   Side stats keep their kinds and their relation to each other.
--   A neck or ring is for casters or for weapon users (even item id = caster, odd = weapon user).

SET NAMES utf8mb4 COLLATE utf8mb4_unicode_ci;
DROP TEMPORARY TABLE IF EXISTS `dc_stat_split`, `dc_stat_old`, `dc_stat_item`, `dc_stat_new`;

-- 1. Shares of the total: main stat, power (45 spell power, 38 attack power), stamina, side stats. C = caster, W = weapon user
CREATE TEMPORARY TABLE `dc_stat_split` (`InventoryType` INT NOT NULL, `kind` CHAR(1) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL, `main` DECIMAL(4,2) NOT NULL, `power` DECIMAL(4,2) NOT NULL, `stamina` DECIMAL(4,2) NOT NULL, `side` DECIMAL(4,2) NOT NULL, PRIMARY KEY (`InventoryType`, `kind`)) ENGINE=InnoDB;
INSERT INTO `dc_stat_split` (`InventoryType`, `kind`, `main`, `power`, `stamina`, `side`) VALUES
(1, 'C', 0.23, 0.32, 0.28, 0.20), -- head
(3, 'C', 0.23, 0.32, 0.28, 0.18), -- shoulder
(5, 'C', 0.23, 0.32, 0.28, 0.20), -- chest
(20, 'C', 0.23, 0.32, 0.28, 0.20), -- robe
(6, 'C', 0.23, 0.32, 0.28, 0.24), -- waist
(7, 'C', 0.23, 0.32, 0.28, 0.21), -- legs
(8, 'C', 0.23, 0.32, 0.28, 0.29), -- feet
(9, 'C', 0.23, 0.32, 0.28, 0.19), -- wrist
(10, 'C', 0.23, 0.32, 0.28, 0.22), -- hands
(13, 'C', 0.23, 0.32, 0.28, 0.17), -- one hand
(21, 'C', 0.23, 0.32, 0.28, 0.17), -- main hand
(17, 'C', 0.23, 0.32, 0.28, 0.27), -- two hands
(26, 'C', 0.23, 0.32, 0.28, 0.17), -- wand
(23, 'C', 0.23, 0.32, 0.28, 0.20), -- off-hand
(16, 'C', 0.28, 0.23, 0.32, 0.17), -- cloak
(14, 'C', 0.28, 0.23, 0.32, 0.37), -- shield
(2, 'C', 0.28, 0.23, 0.32, 0.20), -- neck, caster
(2, 'W', 0.28, 0.23, 0.32, 0.23), -- neck, weapon user
(11, 'C', 0.28, 0.23, 0.32, 0.21), -- ring, caster
(11, 'W', 0.28, 0.23, 0.32, 0.24), -- ring, weapon user
(12, 'C', 0.42, 0.58, 0.00, 0.00); -- trinket: only its intellect is split

-- 2. The stats of the items, one row each
CREATE TEMPORARY TABLE `dc_stat_old` (`entry` INT UNSIGNED NOT NULL, `InventoryType` INT NOT NULL, `pos` INT NOT NULL, `type` INT NOT NULL, `value` INT NOT NULL, PRIMARY KEY (`entry`, `pos`)) ENGINE=InnoDB;
INSERT INTO `dc_stat_old` (`entry`, `InventoryType`, `pos`, `type`, `value`)
SELECT t.`entry`, t.`InventoryType`, n.`pos`,
    ELT(n.`pos`, t.`stat_type1`, t.`stat_type2`, t.`stat_type3`, t.`stat_type4`, t.`stat_type5`, t.`stat_type6`, t.`stat_type7`, t.`stat_type8`, t.`stat_type9`, t.`stat_type10`) + 0,
    ELT(n.`pos`, t.`stat_value1`, t.`stat_value2`, t.`stat_value3`, t.`stat_value4`, t.`stat_value5`, t.`stat_value6`, t.`stat_value7`, t.`stat_value8`, t.`stat_value9`, t.`stat_value10`) + 0
FROM `item_template` t
JOIN (SELECT 1 AS `pos` UNION ALL SELECT 2 UNION ALL SELECT 3 UNION ALL SELECT 4 UNION ALL SELECT 5 UNION ALL SELECT 6 UNION ALL SELECT 7 UNION ALL SELECT 8 UNION ALL SELECT 9 UNION ALL SELECT 10) n
WHERE t.`class` IN (2, 4) AND ((t.`entry` BETWEEN 120000 AND 160000 AND t.`RequiredLevel` >= 230) OR t.`entry` BETWEEN 447200 AND 449999 OR t.`entry` BETWEEN 452000 AND 462999)
    AND ELT(n.`pos`, t.`stat_value1`, t.`stat_value2`, t.`stat_value3`, t.`stat_value4`, t.`stat_value5`, t.`stat_value6`, t.`stat_value7`, t.`stat_value8`, t.`stat_value9`, t.`stat_value10`) <> 0;

-- 3. The items to change: intellect without power, or a neck or ring without main stat and power
--    points = what is split, side = side stats so far, keep = 1: only the intellect is replaced
CREATE TEMPORARY TABLE `dc_stat_item` (`entry` INT UNSIGNED NOT NULL PRIMARY KEY, `InventoryType` INT NOT NULL, `kind` CHAR(1) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL, `points` INT NOT NULL, `side` INT NOT NULL, `keep` INT NOT NULL) ENGINE=InnoDB;
INSERT INTO `dc_stat_item` (`entry`, `InventoryType`, `kind`, `points`, `side`, `keep`)
SELECT `entry`, `InventoryType`,
    IF(SUM(`type` = 5) > 0 OR MOD(`entry`, 2) = 0, 'C', 'W'),
    SUM(IF(`type` = 5 OR (`InventoryType` <> 12 AND `type` NOT IN (3, 4)), `value`, 0)),
    SUM(IF(`type` IN (3, 4, 5, 7), 0, `value`)),
    IF(`InventoryType` = 12 OR SUM(`type` IN (3, 4)) > 0, 1, 0)
FROM `dc_stat_old`
GROUP BY `entry`, `InventoryType`
HAVING SUM(`type` IN (38, 45)) = 0 AND (SUM(`type` = 5) > 0 OR (`InventoryType` IN (2, 11) AND SUM(`type` IN (3, 4)) = 0));

-- 4. Their new stats
CREATE TEMPORARY TABLE `dc_stat_new` (`entry` INT UNSIGNED NOT NULL, `pos` INT NOT NULL, `type` INT NOT NULL, `value` INT NOT NULL, PRIMARY KEY (`entry`, `pos`)) ENGINE=InnoDB;
-- main stat: 5 intellect, 3 agility
INSERT INTO `dc_stat_new` (`entry`, `pos`, `type`, `value`)
SELECT i.`entry`, 20, IF(i.`kind` = 'C', 5, 3), ROUND(i.`points` * s.`main`) FROM `dc_stat_item` i JOIN `dc_stat_split` s ON s.`InventoryType` = i.`InventoryType` AND s.`kind` = i.`kind`;
-- spell power or attack power
INSERT INTO `dc_stat_new` (`entry`, `pos`, `type`, `value`)
SELECT i.`entry`, 60, IF(i.`kind` = 'C', 45, 38), ROUND(i.`points` * s.`power`) FROM `dc_stat_item` i JOIN `dc_stat_split` s ON s.`InventoryType` = i.`InventoryType` AND s.`kind` = i.`kind`;
-- stamina
INSERT INTO `dc_stat_new` (`entry`, `pos`, `type`, `value`)
SELECT i.`entry`, 30, 7, ROUND(i.`points` * s.`stamina`) FROM `dc_stat_item` i JOIN `dc_stat_split` s ON s.`InventoryType` = i.`InventoryType` AND s.`kind` = i.`kind` WHERE i.`keep` = 0;
-- side stats
INSERT INTO `dc_stat_new` (`entry`, `pos`, `type`, `value`)
SELECT i.`entry`, 40 + o.`pos`, o.`type`, ROUND(i.`points` * s.`side` * o.`value` / i.`side`) FROM `dc_stat_item` i JOIN `dc_stat_split` s ON s.`InventoryType` = i.`InventoryType` AND s.`kind` = i.`kind` JOIN `dc_stat_old` o ON o.`entry` = i.`entry`
WHERE i.`keep` = 0 AND i.`side` > 0 AND o.`type` NOT IN (3, 4, 5, 7);
-- a few items have no side stats at all: two of critical strike (32), haste (36) and hit (31) by the item id, 60 to 40
INSERT INTO `dc_stat_new` (`entry`, `pos`, `type`, `value`)
SELECT i.`entry`, 40 + n.`pos`, IF(n.`pos` = 1, ELT(MOD(i.`entry` DIV 2, 3) + 1, 32, 36, 31), ELT(MOD(i.`entry` DIV 2, 3) + 1, 36, 31, 32)) + 0, ROUND(i.`points` * s.`side` * IF(n.`pos` = 1, 0.6, 0.4)) FROM `dc_stat_item` i JOIN `dc_stat_split` s ON s.`InventoryType` = i.`InventoryType` AND s.`kind` = i.`kind` JOIN (SELECT 1 AS `pos` UNION ALL SELECT 2) n
WHERE i.`keep` = 0 AND i.`side` = 0;
-- everything else of an item that keeps its stats: strength and agility first
INSERT INTO `dc_stat_new` (`entry`, `pos`, `type`, `value`)
SELECT i.`entry`, IF(o.`type` IN (3, 4), 0, 40) + o.`pos`, o.`type`, o.`value` FROM `dc_stat_item` i JOIN `dc_stat_old` o ON o.`entry` = i.`entry` WHERE i.`keep` = 1 AND o.`type` <> 5;

-- 5. Write them
UPDATE `item_template` t
JOIN (
    SELECT `entry`,
        MAX(IF(`n` = 1, `type`, 0)) AS `t1`, MAX(IF(`n` = 1, `value`, 0)) AS `v1`,
        MAX(IF(`n` = 2, `type`, 0)) AS `t2`, MAX(IF(`n` = 2, `value`, 0)) AS `v2`,
        MAX(IF(`n` = 3, `type`, 0)) AS `t3`, MAX(IF(`n` = 3, `value`, 0)) AS `v3`,
        MAX(IF(`n` = 4, `type`, 0)) AS `t4`, MAX(IF(`n` = 4, `value`, 0)) AS `v4`,
        MAX(IF(`n` = 5, `type`, 0)) AS `t5`, MAX(IF(`n` = 5, `value`, 0)) AS `v5`,
        MAX(IF(`n` = 6, `type`, 0)) AS `t6`, MAX(IF(`n` = 6, `value`, 0)) AS `v6`,
        MAX(IF(`n` = 7, `type`, 0)) AS `t7`, MAX(IF(`n` = 7, `value`, 0)) AS `v7`,
        MAX(IF(`n` = 8, `type`, 0)) AS `t8`, MAX(IF(`n` = 8, `value`, 0)) AS `v8`,
        MAX(IF(`n` = 9, `type`, 0)) AS `t9`, MAX(IF(`n` = 9, `value`, 0)) AS `v9`,
        MAX(IF(`n` = 10, `type`, 0)) AS `t10`, MAX(IF(`n` = 10, `value`, 0)) AS `v10`
    FROM (SELECT `entry`, `type`, `value`, ROW_NUMBER() OVER (PARTITION BY `entry` ORDER BY `pos`) AS `n` FROM `dc_stat_new`) x
    GROUP BY `entry`
) s ON s.`entry` = t.`entry`
SET
    t.`stat_type1` = s.`t1`, t.`stat_value1` = s.`v1`,
    t.`stat_type2` = s.`t2`, t.`stat_value2` = s.`v2`,
    t.`stat_type3` = s.`t3`, t.`stat_value3` = s.`v3`,
    t.`stat_type4` = s.`t4`, t.`stat_value4` = s.`v4`,
    t.`stat_type5` = s.`t5`, t.`stat_value5` = s.`v5`,
    t.`stat_type6` = s.`t6`, t.`stat_value6` = s.`v6`,
    t.`stat_type7` = s.`t7`, t.`stat_value7` = s.`v7`,
    t.`stat_type8` = s.`t8`, t.`stat_value8` = s.`v8`,
    t.`stat_type9` = s.`t9`, t.`stat_value9` = s.`v9`,
    t.`stat_type10` = s.`t10`, t.`stat_value10` = s.`v10`;

DROP TEMPORARY TABLE IF EXISTS `dc_stat_split`, `dc_stat_old`, `dc_stat_item`, `dc_stat_new`;
