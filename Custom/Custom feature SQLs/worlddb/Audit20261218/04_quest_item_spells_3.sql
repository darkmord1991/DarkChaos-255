-- DarkChaos: quest item spells, round 3, 2026-12-19. The three stuck quests 01_ left out, because the item spells
-- were in neither our Spell.dbc nor the item rows:
--   25622 Burn, Baby, Burn! (map 750, bots 103 taken / 0 rewarded), 13849 Astranaar's Burning! (750, 1 / 0),
--   26922 The Endless Flow (751, 3 / 0).
-- Spell.dbc 353b0e2b -> 3167fe1c (repo + Windows server + test client patch-4, 2026-12-19) adds the Cata 4.3.4 rows
-- 65308 Flamethrower, 64558 Throw Bucket of Water, 83108 Hand Grenade and 82880 Shadowflame State. Changes there:
-- 65308 keeps only its dummy (the Incinerate pulse 76419 is dropped, its visual is not in this client) and borrows
-- the channel visual of stock 52609; 64558 borrows the bucket missile of stock 42340; 83108's 1,329 damage (a kill
-- on Cata's level 34 mobs) is an instakill now, as its tooltip says; 82880 is the bunny marker below.
--
-- APPLY ONLY AFTER that Spell.dbc is in this server's data/dbc, then restart: conditions naming unknown spells are
-- skipped at load, and spawns, SmartAI and templates load at startup.
-- Re-runnable: UPDATEs carry the old value in their WHERE, DELETEs are scoped to these rows.
-- Revert: 04_quest_item_spells_3.revert.sql (the Spell.dbc backups are *.pre-questspells3-20261219.bak).
--
-- What a player does now:
--   25622  Xakxak hands out the Warsong Flame Thrower on accept (its Krom'gar Incinerators and their camp lie south
--          of map 750's terrain, x < 1600). Ten Warsong Stockpiles stand on the road 90-250 yd west-southwest of
--          him. Use the thrower within 6 yd of one: a 4 s channel, the pile gives credit, catches fire and is gone
--          4 s later (back after 60 s). Players who already hold the quest must abandon and retake it.
--   13849  Bucket of Water: aim at a fire (35 yd range, 3 yd splash). Each fire hit counts, goes out and despawns
--          after 2 s (back after 5 min, 45 fires for 15 credits).
--   26922  Jearl's Hand Grenades (20 yd range, 5 yd blast): kills Stickbone Berserkers outright and destroys a
--          Scourge Bone Animus, which now shows its Shadowflame marker (back after 60 s instead of 5 min).
-- Clients with an old item cache may need Cache\WDB cleared to see the new Use: lines.

-- 1. Item use spells (Cata Item-sparse 15595 values; 55152's category cooldown 391 becomes its own 1.5 s cooldown,
--    so it shares nothing with unrelated stock spells of category 391).
UPDATE `item_template` SET `spellid_1` = 64558, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = 1000
    WHERE `entry` = 46094 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 83108, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = 1000
    WHERE `entry` = 60678 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 65308, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = 1500
    WHERE `entry` = 55152 AND `spellid_1` = 0;

-- 2. Spell targets: each item spell hits only its quest creatures (AC needs these for entry-type targets).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (64558, 65308, 83108) AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 64558, 0, 0, 31, 0, 3, 3634123, 0, 0, 0, 0, '', 'Audit 04: Throw Bucket of Water hits only Astranaar fires'),
(13, 1, 65308, 0, 0, 31, 0, 3, 3640957, 0, 0, 0, 0, '', 'Audit 04: Flamethrower hits only Warsong Stockpiles'),
(13, 1, 83108, 0, 0, 31, 0, 3, 3644329, 0, 0, 0, 0, '', 'Audit 04: Hand Grenade kill hits only Stickbone Berserkers'),
(13, 2, 83108, 0, 0, 31, 0, 3, 3644360, 0, 0, 0, 0, '', 'Audit 04: Hand Grenade dummy hits only Bone Animus bunnies');

-- 3. 25622: the Flame Thrower from the quest giver, an objective marker on the stockpile road, the log text.
UPDATE `quest_template` SET `StartItem` = 55152 WHERE `ID` = 25622 AND `StartItem` = 0;
UPDATE `quest_template_addon` SET `ProvidedItemCount` = 1 WHERE `ID` = 25622 AND `ProvidedItemCount` = 0;
UPDATE `quest_template` SET `LogDescription` = 'Use the Warsong Flame Thrower to destroy 8 Warsong Stockpiles.'
    WHERE `ID` = 25622 AND `LogDescription` LIKE 'Obtain a Warsong Flame Thrower from a Krom''gar Incinerator%';
DELETE FROM `quest_poi` WHERE `QuestID` = 25622 AND `id` = 0;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`,
    `VerifiedBuild`) VALUES
(25622, 0, 0, 750, 1261, 0, 0, 1, 0);
DELETE FROM `quest_poi_points` WHERE `QuestID` = 25622 AND `Idx1` = 0;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(25622, 0, 0, 1680, -440, 0),
(25622, 0, 1, 1680, -410, 0),
(25622, 0, 2, 1770, -405, 0),
(25622, 0, 3, 1860, -410, 0),
(25622, 0, 4, 1860, -440, 0),
(25622, 0, 5, 1770, -445, 0);

-- 4. 25622: ten Warsong Stockpiles (model 32209, a crate) on the road west-southwest of Professor Xakxak. Ground z from
--    the 750 .map terrain; all dry, no terrain holes, 14-16 yd apart, 70+ yd from every other spawn.
DELETE FROM `creature` WHERE `guid` IN (9039111, 9039112, 9039113, 9039114, 9039115, 9039116, 9039117, 9039118, 9039119, 9039120) AND `map` = 750;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`,
    `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`,
    `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`,
    `Comment`) VALUES
(9039111, 3640957, 750, 4931, 4931, 1, 1, 0, 1685.00, -430.00, 89.33, 0.35, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-19: Warsong Stockpile 1, Burn, Baby, Burn! 25622'),
(9039112, 3640957, 750, 4931, 4931, 1, 1, 0, 1695.00, -420.00, 92.66, 2.90, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-19: Warsong Stockpile 2, Burn, Baby, Burn! 25622'),
(9039113, 3640957, 750, 4931, 4931, 1, 1, 0, 1710.00, -435.00, 99.33, 5.10, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-19: Warsong Stockpile 3, Burn, Baby, Burn! 25622'),
(9039114, 3640957, 750, 4931, 4931, 1, 1, 0, 1720.00, -425.00, 101.63, 1.60, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-19: Warsong Stockpile 4, Burn, Baby, Burn! 25622'),
(9039115, 3640957, 750, 4931, 4931, 1, 1, 0, 1785.00, -430.00, 125.15, 3.70, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-19: Warsong Stockpile 5, Burn, Baby, Burn! 25622'),
(9039116, 3640957, 750, 4931, 4931, 1, 1, 0, 1800.00, -425.00, 127.41, 0.80, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-19: Warsong Stockpile 6, Burn, Baby, Burn! 25622'),
(9039117, 3640957, 750, 4931, 4931, 1, 1, 0, 1815.00, -425.00, 127.46, 4.40, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-19: Warsong Stockpile 7, Burn, Baby, Burn! 25622'),
(9039118, 3640957, 750, 4931, 4931, 1, 1, 0, 1830.00, -415.00, 126.60, 2.20, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-19: Warsong Stockpile 8, Burn, Baby, Burn! 25622'),
(9039119, 3640957, 750, 4931, 4931, 1, 1, 0, 1840.00, -425.00, 124.56, 5.80, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-19: Warsong Stockpile 9, Burn, Baby, Burn! 25622'),
(9039120, 3640957, 750, 4931, 4931, 1, 1, 0, 1855.00, -425.00, 121.24, 1.10, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-19: Warsong Stockpile 10, Burn, Baby, Burn! 25622');

-- 5. Hit scripts. Each target answers its spell once (event flag 1, reset when it respawns): credit to the caster,
--    then a short visible end and a despawn.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3640957, 3634123, 3644360) AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (3640957, 3634123, 3644360) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_flags`, `event_param1`,
    `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `target_type`, `target_param1`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3640957, 0, 0, 1, 8, 1, 65308, 0, 0, 0, 33, 3640957, 0, 0, 7, 0, 0, 0, 0, 0,
    'Warsong Stockpile - On Flamethrower hit (once) - Quest credit 25622 to caster (audit 04)'),
(3640957, 0, 1, 2, 61, 0, 0, 0, 0, 0, 75, 52855, 0, 0, 1, 0, 0, 0, 0, 0,
    'Warsong Stockpile - Linked - Add aura Cosmetic Low Poly Fire'),
(3640957, 0, 2, 0, 61, 0, 0, 0, 0, 0, 41, 4000, 0, 0, 1, 0, 0, 0, 0, 0,
    'Warsong Stockpile - Linked - Despawn in 4 s'),
(3634123, 0, 0, 1, 8, 1, 64558, 0, 0, 0, 33, 3634123, 0, 0, 7, 0, 0, 0, 0, 0,
    'Astranaar Fire Bunny - On Throw Bucket of Water hit (once) - Quest credit 13849 to caster (audit 04)'),
(3634123, 0, 1, 2, 61, 0, 0, 0, 0, 0, 28, 52855, 0, 0, 1, 0, 0, 0, 0, 0,
    'Astranaar Fire Bunny - Linked - Remove aura Cosmetic Low Poly Fire'),
(3634123, 0, 2, 0, 61, 0, 0, 0, 0, 0, 41, 2000, 0, 0, 1, 0, 0, 0, 0, 0,
    'Astranaar Fire Bunny - Linked - Despawn in 2 s'),
(3644360, 0, 0, 1, 8, 1, 83108, 0, 0, 0, 33, 3644360, 0, 0, 7, 0, 0, 0, 0, 0,
    'Scourge Bone Animus Bunny - On Hand Grenade hit (once) - Quest credit 26922 to caster (audit 04)'),
(3644360, 0, 1, 0, 61, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 1, 0, 0, 0, 0, 0,
    'Scourge Bone Animus Bunny - Linked - Despawn in 1 s');

-- 6. 26922: the two Bone Animus bunnies come back after 60 s instead of 5 min.
UPDATE `creature` SET `spawntimesecs` = 60
    WHERE `guid` IN (13215167, 13215168) AND `id` = 3644360 AND `spawntimesecs` = 300;
