-- 25 quests of the maps 750 and 751 can be finished: their items had no source (2026-12-23)
--
-- The creatures stand on our maps, but their drop or click was not copied; a few quest objects and two creatures were missing. Drop rates, clicks and places come from the
-- 5.4.8, Neltharion and BfA databases; the coordinates of map 750 are those of Kalimdor. Simplified: a click on a Creeper Egg gives 3 of the 60 eggs, on a snail 2; the Darkshore
-- wisps give each seed with 50 %; Blaithe sits at his nest and need not be called.
-- Quests: 13587, 13626, 13640, 13651, 13796, 13797, 13882, 13920, 14249, 14250, 14370, 14469, 25664, 26310, 26363, 26517, 26523, 26934, 26999, 27450, 27539, 28114, 28364, 28632, 29333.
-- Works after a restart. Undo: 03_quest_items.revert.sql

-- drops
DELETE FROM `creature_loot_template` WHERE (`Item` = 45071 AND `Entry` IN (3603928)) OR (`Item` = 46392 AND `Entry` IN (3703816, 3603816)) OR (`Item` = 46695 AND `Entry` IN (3734398)) OR (`Item` = 49068 AND `Entry` IN (3606375, 3606377)) OR (`Item` = 55210 AND `Entry` IN (3641084)) OR (`Item` = 58120 AND `Entry` IN (4142689)) OR (`Item` = 60760 AND `Entry` IN (3601824)) OR (`Item` = 60761 AND `Entry` IN (3601822)) OR (`Item` = 60763 AND `Entry` IN (3601817)) OR (`Item` = 61372 AND `Entry` IN (3608524, 3608523)) OR (`Item` = 63695 AND `Entry` IN (3709462)) OR (`Item` = 64662 AND `Entry` IN (3649233, 3749233));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(3603928, 45071, 0, 31, 1, 1, 0, 1, 1, 'Rotting Slime - Natural Oil'),
(3703816, 46392, 0, 31, 1, 1, 0, 1, 1, 'Wild Buck - Venison Steak'),
(3603816, 46392, 0, 31, 1, 1, 0, 1, 1, 'Wild Buck - Venison Steak'),
(3606375, 49068, 0, 80, 1, 1, 0, 5, 12, 'Thunderhead Hippogryph - Pristine Thunderhead Feather'),
(3606377, 49068, 0, 67, 1, 1, 0, 5, 12, 'Thunderhead Stagwing - Pristine Thunderhead Feather'),
(3601824, 60760, 0, 76, 1, 1, 0, 1, 1, 'Plague Lurker - Plague Lurker Sample'),
(3601822, 60761, 0, 77, 1, 1, 0, 1, 1, 'Venom Mist Lurker - Venom Mist Lurker Sample'),
(3601817, 60763, 0, 54, 1, 1, 0, 1, 1, 'Diseased Wolf - Diseased Wolf Sample'),
(3608524, 61372, 0, 84, 1, 1, 0, 1, 1, 'Cursed Mage - Stinking Skull'),
(3608523, 61372, 0, 84, 1, 1, 0, 1, 1, 'Scourge Soldier - Stinking Skull'),
(3709462, 63695, 0, 100, 1, 1, 0, 1, 1, 'Chieftain Bloodmaw - Drizle\'s Key'),
(3649233, 64662, 0, 100, 1, 1, 0, 1, 1, 'Solid Ice - Pure Glacier Ice'),
(3749233, 64662, 0, 100, 1, 1, 0, 1, 1, 'Solid Ice - Pure Glacier Ice'),
(4142689, 58120, 0, 100, 1, 1, 0, 1, 1, 'Skittering Spiderling - Skittering Spiderling'),
(3734398, 46695, 0, 100, 1, 1, 0, 1, 1, 'Nightmare Guardian - Emerald Scroll'),
(3641084, 55210, 0, 100, 1, 1, 0, 1, 1, 'Blaithe - Ancient Feather');
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` IN (3649233, 3749233);

-- clicks
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (3633347, 3633348, 3636756, 3734306, 4142689, 4142857, 3645650, 3645655, 3645657, 4147203, 4153526);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(3633347, 56685, 1, 0),
(3633348, 56685, 1, 0),
(3636756, 56685, 1, 0),
(3734306, 56685, 1, 0),
(4142689, 56685, 1, 0),
(4142857, 56685, 1, 0),
(3645650, 56685, 1, 0),
(3645655, 56685, 1, 0),
(3645657, 56685, 1, 0),
(4147203, 56685, 1, 0),
(4153526, 56685, 1, 0);
UPDATE `creature_template` SET `npcflag` = `npcflag` | 16777216 WHERE `entry` IN (3633347, 3633348, 3636756, 3734306, 4142689, 4142857, 3645650, 3645655, 3645657, 4147203, 4153526);
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3633347, 3633348, 3636756, 4142689, 4142857, 3645650, 3645655, 3645657, 4147203);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` IN (3633347, 3633348, 3636756, 3734306, 4142689, 4142857, 3645650, 3645655, 3645657, 4147203, 4153526);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 3633347, 56685, 0, 0, 9, 0, 13626, 0, 0, 0, 0, 0, '', 'Delgren the Purifier - click only with quest 13626'),
(18, 3633348, 56685, 0, 0, 9, 0, 13626, 0, 0, 0, 0, 0, '', 'Feero Ironhand - click only with quest 13626'),
(18, 3636756, 56685, 0, 0, 9, 0, 14469, 0, 0, 0, 0, 0, '', 'Dead Soldier - click only with quest 14469'),
(18, 3734306, 56685, 0, 0, 9, 0, 13882, 0, 0, 0, 0, 0, '', 'Darkshore Wisp - click only with quest 13882'),
(18, 4142689, 56685, 0, 0, 9, 0, 26310, 0, 0, 0, 0, 0, '', 'Skittering Spiderling - click only with quest 26310'),
(18, 4142689, 56685, 0, 1, 9, 0, 26523, 0, 0, 0, 0, 0, '', 'Skittering Spiderling - click only with quest 26523'),
(18, 4142857, 56685, 0, 0, 9, 0, 26363, 0, 0, 0, 0, 0, '', 'Sacrificed Vilebranch - click only with quest 26363'),
(18, 4142857, 56685, 0, 1, 9, 0, 26517, 0, 0, 0, 0, 0, '', 'Sacrificed Vilebranch - click only with quest 26517'),
(18, 3645650, 56685, 0, 0, 9, 0, 27450, 0, 0, 0, 0, 0, '', 'Plague Puffer - click only with quest 27450'),
(18, 3645655, 56685, 0, 0, 9, 0, 27450, 0, 0, 0, 0, 0, '', 'Infectis Incher - click only with quest 27450'),
(18, 3645657, 56685, 0, 0, 9, 0, 27450, 0, 0, 0, 0, 0, '', 'Infectis Scuttler - click only with quest 27450'),
(18, 4147203, 56685, 0, 0, 9, 0, 28114, 0, 0, 0, 0, 0, '', 'Creeper Egg - click only with quest 28114'),
(18, 4153526, 56685, 0, 0, 9, 0, 29333, 0, 0, 0, 0, 0, '', 'Brightwater Snail - click only with quest 29333');
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` = 3633347 AND `id` IN (0)) OR (`entryorguid` = 3633348 AND `id` IN (0)) OR (`entryorguid` = 3636756 AND `id` IN (0, 1)) OR (`entryorguid` = 3734306 AND `id` IN (2, 3, 4)) OR (`entryorguid` = 4142689 AND `id` IN (0, 1)) OR (`entryorguid` = 4142857 AND `id` IN (0, 1)) OR (`entryorguid` = 3645650 AND `id` IN (0, 1)) OR (`entryorguid` = 3645655 AND `id` IN (0, 1)) OR (`entryorguid` = 3645657 AND `id` IN (0, 1)) OR (`entryorguid` = 4147203 AND `id` IN (0, 1)) OR (`entryorguid` = 4153526 AND `id` IN (1, 2)) OR (`entryorguid` = 3601815 AND `id` IN (2)));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3633347, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 45043, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Delgren the Purifier - On Spellclick - Add Item The Purifier\'s Prayer Book'),
(3633348, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 45042, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Feero Ironhand - On Spellclick - Add Item Feero\'s Holy Hammer'),
(3636756, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 49599, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dead Soldier - On Spellclick - Add Item Military Supplies'),
(3636756, 0, 1, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Dead Soldier - On Spellclick - Despawn'),
(3734306, 0, 2, 0, 73, 0, 50, 0, 0, 0, 0, 0, 0, 0, 56, 46354, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkshore Wisp - On Spellclick - Add Item Seed of the Earth'),
(3734306, 0, 3, 0, 73, 0, 50, 0, 0, 0, 0, 0, 0, 0, 56, 46355, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkshore Wisp - On Spellclick - Add Item Seed of the Sky'),
(3734306, 0, 4, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkshore Wisp - On Spellclick - Despawn'),
(4142689, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 58120, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Skittering Spiderling - On Spellclick - Add Item Skittering Spiderling'),
(4142689, 0, 1, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Skittering Spiderling - On Spellclick - Despawn'),
(4142857, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 58228, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Sacrificed Vilebranch - On Spellclick - Add Item Spider Idol'),
(4142857, 0, 1, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sacrificed Vilebranch - On Spellclick - Despawn'),
(3645650, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 61292, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Plague Puffer - On Spellclick - Add Item Plague Puffer'),
(3645650, 0, 1, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Plague Puffer - On Spellclick - Despawn'),
(3645655, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 61293, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Infectis Incher - On Spellclick - Add Item Infectis Incher'),
(3645655, 0, 1, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infectis Incher - On Spellclick - Despawn'),
(3645657, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 61294, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Infectis Scuttler - On Spellclick - Add Item Infectis Scuttler'),
(3645657, 0, 1, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Infectis Scuttler - On Spellclick - Despawn'),
(4147203, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 63029, 3, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Creeper Egg - On Spellclick - Add Item Creeper Egg'),
(4147203, 0, 1, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Creeper Egg - On Spellclick - Despawn'),
(4153526, 0, 1, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 69918, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Brightwater Snail - On Spellclick - Add Item Brightwater Snail'),
(4153526, 0, 2, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Brightwater Snail - On Spellclick - Despawn'),
(3601815, 0, 2, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 50, 205060, 60, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Diseased Black Bear - On Death - Summon Plague Tangle');

-- quest objects
DELETE FROM `gameobject_template` WHERE `entry` IN (194349, 194549, 194566, 195602, 205060);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(194349, 3, 289, 'Freshly Cut Wood', '', '', '', 1, 1691, 194349, 30, 1, '', '', 0),
(194549, 3, 7918, 'The Forest Heart', '', '', '', 2, 43, 194549, 0, 0, '', '', 0),
(194566, 3, 6926, 'Fresh Rubble', '', '', '', 0.5, 1691, 194566, 0, 1, '', '', 0),
(195602, 3, 312, 'Animate Basalt Chunk', '', '', '', 0.25, 43, 195602, 0, 1, '', '', 0),
(205060, 3, 7845, 'Plague Tangle', '', '', '', 1, 1702, 205060, 0, 1, '', '', 0);
DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (194349, 194549, 194566, 195602, 205060) OR (`Item` = 49207 AND `Entry` IN (9819, 9820, 9676));
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(194349, 45069, 0, 100, 1, 1, 0, 1, 1, 'Freshly Cut Wood'),
(194549, 45573, 0, 100, 1, 1, 0, 1, 1, 'The Forest Heart'),
(194566, 45576, 0, 100, 1, 1, 0, 1, 1, 'Fresh Rubble'),
(195602, 49036, 0, 100, 1, 1, 0, 1, 1, 'Animate Basalt Chunk'),
(205060, 60679, 0, 100, 1, 1, 0, 1, 1, 'Plague Tangle'),
(9819, 49207, 0, 100, 1, 1, 0, 1, 1, 'Azsharite Formation - Azsharite Sample'),
(9820, 49207, 0, 100, 1, 1, 0, 1, 1, 'Azsharite Formation - Azsharite Sample'),
(9676, 49207, 0, 100, 1, 1, 0, 1, 1, 'Azsharite Formation - Azsharite Sample');
DELETE FROM `gameobject` WHERE `guid` BETWEEN 16575601 AND 16575623 AND `id` IN (194349, 194549, 194566, 195602, 205060);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `Comment`) VALUES
(16575601, 194349, 750, 0, 0, 1, 1, 1533.03, -2383.4, 98.0893, 1.95702, 0, 0, 0.829666, 0.558259, 120, 100, 1, 'Freshly Cut Wood - quest 13640'),
(16575602, 194349, 750, 0, 0, 1, 1, 1499.85, -2453.96, 112.486, 2.16907, 0, 0, 0.884086, 0.467324, 120, 100, 1, 'Freshly Cut Wood - quest 13640'),
(16575603, 194349, 750, 0, 0, 1, 1, 1509.17, -2423.6, 105.798, 3.98335, 0, 0, 0.912730, -0.408563, 120, 100, 1, 'Freshly Cut Wood - quest 13640'),
(16575604, 194349, 750, 0, 0, 1, 1, 1541.54, -2382.84, 99.1246, 1.38367, 0, 0, 0.637951, 0.770077, 120, 100, 1, 'Freshly Cut Wood - quest 13640'),
(16575605, 194349, 750, 0, 0, 1, 1, 1585.87, -2402.23, 104.44, 0.358728, 0, 0, 0.178404, 0.983957, 120, 100, 1, 'Freshly Cut Wood - quest 13640'),
(16575606, 194549, 750, 0, 0, 1, 1, 1820.61, -2654.7, 55.1313, 3.59538, 0, 0, 0.974370, -0.224952, 120, 100, 1, 'The Forest Heart - quest 13796'),
(16575607, 194566, 750, 0, 0, 1, 1, 2432.79, -2513.61, 110.148, 2.93214, 0, 0, 0.994521, 0.104535, 120, 100, 1, 'Fresh Rubble - quest 13797'),
(16575608, 194566, 750, 0, 0, 1, 1, 2500.64, -2462.57, 107.06, 2.93214, 0, 0, 0.994521, 0.104535, 120, 100, 1, 'Fresh Rubble - quest 13797'),
(16575609, 194566, 750, 0, 0, 1, 1, 2527.73, -2521.62, 108.553, 2.93214, 0, 0, 0.994521, 0.104535, 120, 100, 1, 'Fresh Rubble - quest 13797'),
(16575610, 194566, 750, 0, 0, 1, 1, 2512.68, -2525.1, 109.381, 2.93214, 0, 0, 0.994521, 0.104535, 120, 100, 1, 'Fresh Rubble - quest 13797'),
(16575611, 194566, 750, 0, 0, 1, 1, 2487.65, -2500.39, 110.933, 2.93214, 0, 0, 0.994521, 0.104535, 120, 100, 1, 'Fresh Rubble - quest 13797'),
(16575612, 194566, 750, 0, 0, 1, 1, 2443.11, -2511.7, 110.527, 2.93214, 0, 0, 0.994521, 0.104535, 120, 100, 1, 'Fresh Rubble - quest 13797'),
(16575613, 194566, 750, 0, 0, 1, 1, 2459.34, -2505.05, 110.602, 2.93214, 0, 0, 0.994521, 0.104535, 120, 100, 1, 'Fresh Rubble - quest 13797'),
(16575614, 194566, 750, 0, 0, 1, 1, 2413.81, -2490.83, 110.106, 2.93214, 0, 0, 0.994521, 0.104535, 120, 100, 1, 'Fresh Rubble - quest 13797'),
(16575615, 194566, 750, 0, 0, 1, 1, 2432.67, -2504.88, 110.087, 2.93214, 0, 0, 0.994521, 0.104535, 120, 100, 1, 'Fresh Rubble - quest 13797'),
(16575616, 194566, 750, 0, 0, 1, 1, 2442.82, -2498.27, 109.341, 2.93214, 0, 0, 0.994521, 0.104535, 120, 100, 1, 'Fresh Rubble - quest 13797'),
(16575617, 194566, 750, 0, 0, 1, 1, 2430.36, -2489.51, 110.085, 2.93214, 0, 0, 0.994521, 0.104535, 120, 100, 1, 'Fresh Rubble - quest 13797'),
(16575618, 194566, 750, 0, 0, 1, 1, 2410.71, -2519.18, 110.838, 2.93214, 0, 0, 0.994521, 0.104535, 120, 100, 1, 'Fresh Rubble - quest 13797'),
(16575619, 195602, 750, 0, 0, 1, 1, 4664.73, -6156.47, 103.56, 4.88693, 0, 0, 0.642785, -0.766047, 120, 100, 1, 'Animate Basalt Chunk - quest 14250'),
(16575620, 195602, 750, 0, 0, 1, 1, 4654.2, -6159.17, 105.185, 0, 0, 0, 0.000000, 1.000000, 120, 100, 1, 'Animate Basalt Chunk - quest 14250'),
(16575621, 195602, 750, 0, 0, 1, 1, 4649.98, -6140.24, 102.685, 0.523599, 0, 0, 0.258819, 0.965926, 120, 100, 1, 'Animate Basalt Chunk - quest 14250'),
(16575622, 195602, 750, 0, 0, 1, 1, 4656.46, -6161.66, 105.185, 0.523599, 0, 0, 0.258819, 0.965926, 120, 100, 1, 'Animate Basalt Chunk - quest 14250'),
(16575623, 195602, 750, 0, 0, 1, 1, 4658.87, -6164.62, 105.185, 4.36333, 0, 0, 0.819150, -0.573579, 120, 100, 1, 'Animate Basalt Chunk - quest 14250');

-- two creatures
DELETE FROM `creature_template` WHERE `entry` IN (3734398, 3641084);
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `family`, `type`, `lootid`, `HealthModifier`, `RegenHealth`) VALUES
(3734398, 'Nightmare Guardian', 83, 83, 2, 14, 0, 1, 1.14286, 20, 0, 3.5, 2000, 2000, 2, 0, 7, 3734398, 7, 1),
(3641084, 'Blaithe', 114, 114, 2, 14, 0, 1, 1.14286, 20, 0, 1.8, 2000, 2000, 1, 26, 1, 3641084, 4, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3734398, 3641084);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(3734398, 0, 18083, 1, 1, 0),
(3641084, 0, 21492, 1, 1, 0);
DELETE FROM `creature` WHERE `guid` IN (16751401, 16751402) AND `id` IN (3734398, 3641084);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(16751401, 3734398, 750, 0, 0, 1, 1, 0, 5821.96, -172.007, -3.14974, 2.28414, 300, 0, 0, 'Nightmare Guardian'),
(16751402, 3641084, 750, 0, 0, 1, 1, 0, 5145.13, -2592.35, 1648.04, 4.2783, 300, 0, 0, 'Blaithe');
