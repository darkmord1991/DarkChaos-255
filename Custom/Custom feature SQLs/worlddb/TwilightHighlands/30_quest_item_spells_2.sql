-- DarkChaos: Twilight Highlands (map 753) quest-item spells, round 2, 2026-12-18. The four items 23_ left out: their
-- use spells were not in our Spell.dbc, so the items did nothing. The Cata 4.3.4 rows are appended to the staged
-- Spell.dbc (_stage_questspells2_20261218, base 0cc6028b; effects with no 3.3.5 meaning rewritten or dropped, visuals
-- this client lacks zeroed). This file adds the world side.
--
-- APPLY ONLY AFTER that Spell.dbc is in this server's data/dbc, then restart (conditions, SmartAI and event scripts
-- load at startup). Earlier, the conditions name unknown spells and are skipped.
-- Re-runnable. Revert: 30_quest_item_spells_2.revert.sql.
--
-- Item -> spell -> effect here. The 19_ workarounds stay; marked [19_] where the item now gives a second way to the
-- same credit.
--   61928 Heth'Jatari Conch     85784 within 8 yd of a Heth'Jatari Banner (spell focus 1689), while 27606 is in
--                               progress and no living Heth'Jatar is within 100 yd: event 26466 calls him at his
--                               spawn point for 5 min (Cata summoned him from the sea; here he is also a spawn
--                               with a 5 min respawn, so the conch covers the wait)
--   63092 Wyrmhunter Hooks      88914 on an Obsidian Pyrewing up to 80 yd away: pulls it down to you and it attacks
--                               you (28173). Cata let you ride it (vehicle 1285, not in our Vehicle.dbc).
--   67537 The Light of Souls    88983 destroys the Wailing and Tormented Dead within 25 yd and credits a Gullet
--                               shrine within 25 yd (28170) [19_ walk-up]. Cata needed the Spirit Realm aura first;
--                               no longer.
--   64660 Flintlocke's Expl.    91787 within 15 yd of Flintlocke's Cannon, 28598 taken: credit 49212 "Destroy the
--                               Skyshredder" (28598) [19_ walk-up]. Cata placed it aboard the Skyshredder (transport
--                               map 765, not here).

-- 1. SmartAI: the creatures that answer the spells (AIName first where they had none).
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (46141, 47823, 47824) AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46141 AND `source_type` = 0 AND `id` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47823 AND `source_type` = 0 AND `id` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47824 AND `source_type` = 0 AND `id` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47838 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47839 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47840 AND `source_type` = 0 AND `id` IN (1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(46141, 0, 0, 0, 8, 0, 100, 0, 88914, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Obsidian Pyrewing - pulled down by Wyrmhunter Hooks 88914 - attack the caster (TH fix 30)'),
(47823, 0, 0, 0, 8, 0, 100, 0, 88983, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Wailing Dead - hit by Purifying Light 88983 - die (TH fix 30)'),
(47824, 0, 0, 0, 8, 0, 100, 0, 88983, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Tormented Dead - hit by Purifying Light 88983 - die (TH fix 30)'),
(47838, 0, 1, 0, 8, 0, 100, 0, 88983, 0, 0, 0, 0, 0, 33, 47838, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Shrine 1 marker - hit by Purifying Light 88983 - credit 47838 (TH fix 30)'),
(47839, 0, 1, 0, 8, 0, 100, 0, 88983, 0, 0, 0, 0, 0, 33, 47839, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Shrine 2 marker - hit by Purifying Light 88983 - credit 47839 (TH fix 30)'),
(47840, 0, 1, 0, 8, 0, 100, 0, 88983, 0, 0, 0, 0, 0, 33, 47840, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Shrine 3 marker - hit by Purifying Light 88983 - credit 47840 (TH fix 30)');

-- 2. Target and cast conditions (13 = implicit target, group = effect mask; 17 = cast, target 1 = the spell target).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 85784;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 88914;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 88983;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 91787;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 85784, 0, 0, 47, 0, 27606, 8, 0, 0, 0, 0, '',
    'DC TH quest item spells 2: Summon Heth''Jatar: Blast Him! 27606 in progress'),
(17, 0, 85784, 0, 0, 29, 0, 46009, 100, 0, 1, 0, 0, '',
    'DC TH quest item spells 2: Summon Heth''Jatar: no living Heth''Jatar within 100 yd'),
(17, 0, 88914, 0, 0, 31, 1, 3, 46141, 0, 0, 0, 0, '',
    'DC TH quest item spells 2: Wyrmhunter Hooks: target is an Obsidian Pyrewing'),
(17, 0, 88914, 0, 0, 36, 1, 0, 0, 0, 0, 0, 0, '', 'DC TH quest item spells 2: Wyrmhunter Hooks: target alive'),
(13, 1, 88983, 0, 0, 31, 0, 3, 47823, 0, 0, 0, 0, '', 'DC TH quest item spells 2: Purifying Light: Wailing Dead'),
(13, 1, 88983, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, '', 'DC TH quest item spells 2: Purifying Light: Wailing Dead alive'),
(13, 1, 88983, 0, 1, 31, 0, 3, 47824, 0, 0, 0, 0, '', 'DC TH quest item spells 2: Purifying Light: Tormented Dead'),
(13, 1, 88983, 0, 1, 36, 0, 0, 0, 0, 0, 0, 0, '',
    'DC TH quest item spells 2: Purifying Light: Tormented Dead alive'),
(13, 1, 88983, 0, 2, 31, 0, 3, 47838, 0, 0, 0, 0, '', 'DC TH quest item spells 2: Purifying Light: Shrine 1 marker'),
(13, 1, 88983, 0, 3, 31, 0, 3, 47839, 0, 0, 0, 0, '', 'DC TH quest item spells 2: Purifying Light: Shrine 2 marker'),
(13, 1, 88983, 0, 4, 31, 0, 3, 47840, 0, 0, 0, 0, '', 'DC TH quest item spells 2: Purifying Light: Shrine 3 marker'),
(17, 0, 91787, 0, 0, 29, 0, 49180, 15, 0, 0, 0, 0, '',
    'DC TH quest item spells 2: Place Flintlocke''s Explosives: within 15 yd of Flintlocke''s Cannon'),
(17, 0, 91787, 0, 0, 9, 0, 28598, 0, 0, 0, 0, 0, '',
    'DC TH quest item spells 2: Place Flintlocke''s Explosives: Aiming High 28598 taken');

-- 3. Heth'Jatari Conch: event 26466 (no script in any source) calls Heth'Jatar at his spawn point for 5 min.
DELETE FROM `event_scripts` WHERE `id` = 26466;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`)
    VALUES
(26466, 0, 10, 46009, 300000, 0, -3642.16, -6243.53, 1.11903, 0.0326834);
