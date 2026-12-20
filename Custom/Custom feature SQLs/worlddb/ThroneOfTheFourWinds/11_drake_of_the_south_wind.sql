-- Throne of the Four Winds (map 754): Al'Akir drops the Reins of the Drake of the South Wind
--
-- Cata's Heart of Wind chest (35876 / 36330 / 35880 / 36328) rolls 63041 Reins of the Drake of the South Wind in group 1
-- at 0.5 % (10 / 25 normal) and 0.7 % (10 / 25 heroic). 06_ moved the chest tables to Al'Akir's corpse and skipped
-- 63041, which this item_template does not have. The mount exists here as 300637 (spell 300967, creature 3461463, the
-- DC mount batch), so Al'Akir's corpse rolls that one at Cata's chances, in Cata's group.
-- The Heart of Wind chest itself stays unported: the loot is on the corpse, and the chest would need boss_alakir to
-- summon it (spell 95386). Needs 06_. Undo: 11_drake_of_the_south_wind_revert.sql.

DELETE FROM `creature_loot_template` WHERE `Entry` IN (46753, 50203, 50217, 50231) AND `Item` = 300637;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(46753, 300637, 0, 0.5, 0, 1, 1, 1, 1, 'Al''Akir (10) - Reins of the Drake of the South Wind'),
(50203, 300637, 0, 0.5, 0, 1, 1, 1, 1, 'Al''Akir (25) - Reins of the Drake of the South Wind'),
(50217, 300637, 0, 0.7, 0, 1, 1, 1, 1, 'Al''Akir (10 heroic) - Reins of the Drake of the South Wind'),
(50231, 300637, 0, 0.7, 0, 1, 1, 1, 1, 'Al''Akir (25 heroic) - Reins of the Drake of the South Wind');
