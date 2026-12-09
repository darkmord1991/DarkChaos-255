-- DarkChaos: REVERT of the Deepholm / Stonecore 120-130 band (rev ...019 - ...027, Stonecore 020 and 027)
--
-- Restores what those files changed from the copies they took on their first run:
--   creatures   levels, exp, health / damage modifiers, coin, lootid, skinloot   <- dc_band120_snap    (019, 020)
--   quests      QuestLevel, MinLevel                                             <- dc_band120_quest   (021)
--   items       every column rev ...023 sets                                     <- dc_band120_item_snap (023)
--   loot        the 14002-14004 rows rev ...024 removed come back, its ladder rows and wrappers go
--   gathering   the 679 restored node spawns and their 100 pools go again (they stay in the 11-14 backup)
--   exploration the areatable_dbc overlay rows of map 646 go (026). The same levels are also in AreaTable.csv
--               and the AreaTable.dbc of Custom/DBCs and K:/Dark-Chaos/Server/data/dbc: for those, run
--               tools/gen_band120_exploration.py --csv <AreaTable.csv> --restore-csv and put back the two
--               AreaTable.dbc.pre-band120-20261206.bak files
--   Stonecore   trash ladder rows, wrappers 752246 / 752247 and the heroic trash tables go (Stonecore 027); the
--   trash       heroic trash lootid comes back with the creatures (step 1)
-- Safe to run when only some of the files were applied: the CREATE TABLE IF NOT EXISTS below give a missing
-- snapshot an empty table, and an empty table restores nothing. The dc_band120_* tables are kept, so the band
-- can be applied again later; drop them by hand once you are sure (dc_band120_entry, _snap, _stat, _quest, _curve,
-- _item, _item_stat, _item_snap, _reward, _lootid, _loot_removed, _sc_loot).
-- Apply to acore_world, then restart the worldserver; players clear Cache/WDB for the item tooltips.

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

CREATE TABLE IF NOT EXISTS `dc_band120_quest` (
    `quest` INT UNSIGNED NOT NULL,
    `QuestLevel0` SMALLINT NOT NULL,
    `MinLevel0` SMALLINT NOT NULL,
    `captured_at` TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    PRIMARY KEY (`quest`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `dc_band120_item_snap` LIKE `item_template`;
CREATE TABLE IF NOT EXISTS `dc_band120_loot_removed` LIKE `creature_loot_template`;

CREATE TABLE IF NOT EXISTS `dc_band120_sc_loot` (
    `lootid` INT UNSIGNED NOT NULL,
    `entry` INT UNSIGNED NOT NULL,
    `src` INT UNSIGNED NOT NULL,
    `heroic` TINYINT UNSIGNED NOT NULL,
    `rank` TINYINT UNSIGNED NOT NULL,
    PRIMARY KEY (`lootid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- 1. creatures (Deepholm and The Stonecore)
UPDATE `creature_template` AS `t`
JOIN `dc_band120_snap` AS `s` ON `s`.`entry` = `t`.`entry`
SET `t`.`minlevel` = `s`.`minlevel0`,
    `t`.`maxlevel` = `s`.`maxlevel0`,
    `t`.`exp` = `s`.`exp0`,
    `t`.`HealthModifier` = `s`.`HealthModifier0`,
    `t`.`DamageModifier` = `s`.`DamageModifier0`,
    `t`.`mingold` = `s`.`mingold0`,
    `t`.`maxgold` = `s`.`maxgold0`,
    `t`.`lootid` = `s`.`lootid0`,
    `t`.`skinloot` = `s`.`skinloot0`;

-- 2. quests
UPDATE `quest_template` AS `q`
JOIN `dc_band120_quest` AS `s` ON `s`.`quest` = `q`.`ID`
SET `q`.`QuestLevel` = `s`.`QuestLevel0`,
    `q`.`MinLevel` = `s`.`MinLevel0`;

-- 3. items
UPDATE `item_template` AS `it`
JOIN `dc_band120_item_snap` AS `s` ON `s`.`entry` = `it`.`entry`
SET `it`.`Quality` = `s`.`Quality`, `it`.`ItemLevel` = `s`.`ItemLevel`, `it`.`RequiredLevel` = `s`.`RequiredLevel`,
    `it`.`bonding` = `s`.`bonding`, `it`.`BuyPrice` = `s`.`BuyPrice`, `it`.`SellPrice` = `s`.`SellPrice`,
    `it`.`delay` = `s`.`delay`, `it`.`dmg_type1` = `s`.`dmg_type1`, `it`.`dmg_min1` = `s`.`dmg_min1`,
    `it`.`dmg_max1` = `s`.`dmg_max1`, `it`.`armor` = `s`.`armor`,
    `it`.`stat_type1` = `s`.`stat_type1`, `it`.`stat_value1` = `s`.`stat_value1`,
    `it`.`stat_type2` = `s`.`stat_type2`, `it`.`stat_value2` = `s`.`stat_value2`,
    `it`.`stat_type3` = `s`.`stat_type3`, `it`.`stat_value3` = `s`.`stat_value3`,
    `it`.`stat_type4` = `s`.`stat_type4`, `it`.`stat_value4` = `s`.`stat_value4`,
    `it`.`stat_type5` = `s`.`stat_type5`, `it`.`stat_value5` = `s`.`stat_value5`,
    `it`.`stat_type6` = `s`.`stat_type6`, `it`.`stat_value6` = `s`.`stat_value6`,
    `it`.`stat_type7` = `s`.`stat_type7`, `it`.`stat_value7` = `s`.`stat_value7`,
    `it`.`stat_type8` = `s`.`stat_type8`, `it`.`stat_value8` = `s`.`stat_value8`,
    `it`.`stat_type9` = `s`.`stat_type9`, `it`.`stat_value9` = `s`.`stat_value9`,
    `it`.`stat_type10` = `s`.`stat_type10`, `it`.`stat_value10` = `s`.`stat_value10`,
    `it`.`spellid_1` = `s`.`spellid_1`, `it`.`spelltrigger_1` = `s`.`spelltrigger_1`,
    `it`.`spellcooldown_1` = `s`.`spellcooldown_1`, `it`.`spellcategory_1` = `s`.`spellcategory_1`,
    `it`.`spellcategorycooldown_1` = `s`.`spellcategorycooldown_1`,
    `it`.`DisenchantID` = `s`.`DisenchantID`, `it`.`RequiredDisenchantSkill` = `s`.`RequiredDisenchantSkill`;

-- 4. loot: the band ladder rows and their wrappers out, the heroic Stonecore trash tables out, the WotLK
--    references back
DELETE FROM `creature_loot_template` WHERE `Reference` IN (752244, 752245, 752246, 752247);
DELETE FROM `reference_loot_template` WHERE `Entry` IN (752244, 752245, 752246, 752247);
DELETE FROM `creature_loot_template` WHERE `Entry` IN (SELECT `lootid` FROM `dc_band120_sc_loot` WHERE `heroic` = 1);
INSERT IGNORE INTO `creature_loot_template` SELECT * FROM `dc_band120_loot_removed`;

-- 5. gathering: the restored nodes and their pools go again
DELETE FROM `gameobject` WHERE `guid` BETWEEN 9708380 AND 9711583 AND `id` IN (3802737, 3802740, 3802741);
DELETE FROM `gameobject` WHERE `guid` BETWEEN 9708380 AND 9711583 AND `id` IN (3802750, 3802751);
DELETE FROM `pool_gameobject` WHERE `pool_entry` IN (9450006, 9450020) OR `pool_entry` BETWEEN 9450026 AND 9450123;
DELETE FROM `pool_template` WHERE `entry` IN (9450006, 9450020) OR `entry` BETWEEN 9450026 AND 9450123;

-- 6. exploration levels: the overlay rows of map 646 go (the DBC files and the CSV: see the header)
DELETE FROM `areatable_dbc` WHERE `ContinentID` = 646;
