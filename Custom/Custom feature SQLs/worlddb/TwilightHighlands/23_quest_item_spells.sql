-- DarkChaos: Twilight Highlands (map 753) quest-item spells, 2026-12-13. These quest items' use spells were not in
-- our Spell.dbc (the server zeroes an item spell it cannot resolve), so the items did nothing. Their Cata 4.3.4 rows
-- are appended to the staged Spell.dbc (_stage_questspells_20261213; effects with no 3.3.5 meaning dropped, visuals
-- this client lacks zeroed). This file adds the world side: target and cast conditions, the SmartAI answering each
-- hit (from Project-Neltharion where it had one) and the fire portal's teleport target.
--
-- APPLY ONLY AFTER that Spell.dbc is in this server's data/dbc, then restart (conditions, SmartAI and spell target
-- positions load at startup). Earlier, the conditions name unknown spells and are skipped.
-- Re-runnable. Re-apply after a regenerated 08_smartai.sql / 09_conditions.sql (they rewrite these creatures' rows).
-- Revert: 23_quest_item_spells_revert.sql.
--
-- Item -> spell -> effect here. The 19_ workarounds stay until the items are tested in game; marked [19_] where
-- the item now gives a second way to the same credit.
--   61385 Flashgrowth Mote      85551 at the Twilight Portal: Smothering Overgrowth + credit 45901 (27509) [19_]
--   62248 The Elementium Axe    86466 at Lirastrasza's chains: credit 46456 (27700/27701) [19_ walk-up]
--   62917 Gryphon Carcass Bait  88449 summons the bait 47427, which calls a black drake (28043)
--   62926 Twilight Caravan Key  88553 opens the Twilight caravan chests (28090/28104)
--   63139 Alexstrasza's Tear    89040 at the Obsidian Tree's hollow: credit 47876 (28175) [19_ walk-up]
--   65146 Blast Tape            92245 seals the nearest Oil Leak Bunny: its SmartAI credits (28584) [19_ walk-up]
--   65162 Emergency Pool Pony   92317 on a stranded Krazzworks Laborer: list 4954800 (28586) [19_ walk-up]
--   62508 Wildhammer Bucket     87250 douses Fire Bunnies in 8 yd: list 4684900 credits and despawns (27804, which
--                               had no way to finish); 87268 (on pick-up) shows "Has Water Bucket"
--   61323 Ruby Seeds            85389 on a Vermillion Sentinel corpse: its SmartAI credits 45503 (27506)
--                               [19_ KillCredit2]
--   61363 / 61367 Artillery Fl. 85478 / 85481 credit the building target within 12 yd (27496 / 27497) [their own
--                               5 s area credit]
--   61511 Attack Signal         85720 atop a Twilight Gate tower: credit 46000 (27588 / 27590, auto-complete)
--   62503 Water of Life         86499 at Finlay's corpse: credit 46819 (Cata summoned a credit controller)
--                               (27719 / 27798) [19_ walk-up]
--   62394 Fire Portal Control.  86873 within 15 yd of the portal marker 46677: credit + teleport to Initiate
--                               Goldmine (27745) [19_ walk-up does the same]
--   62775 Barbed Fleshhook      87937 on a Thundermar War Gryphon: ejects its rider (needs 22_vehicles live), the
--                               rider turns selectable, the gryphon leaves (27929 / 28874) [19_ Warbrand credit]
--   63126 Mother's Flame        89008 credits the nearest Obsidian Hatchling Controller (28176) [19_ walk-up]
--   63393 Drake-Dropper         89557 kills a Dragonmaw Black Drake (Cata: 200% max-health damage) (28280)
--   64669 Ticker's Explosives   91976 at a bomb site: bomb + credit (28592) [19_ walk-up]
--   Left out: 85784 Heth'Jatari Conch (event 26466 has no script in any source; Heth'Jatar is a permanent spawn
--   here), 88914 Wyrmhunter Hooks (rides an Obsidian Pyrewing as Cata vehicle 1285, not in our Vehicle.dbc),
--   88983 Light of Souls (needs the Cata Spirit Realm aura 88981: auras 254/260/261), 91787 Flintlocke's
--   Explosives (the Skyshredder is reached by a Cata cannon launch; focus 1705 missing; invisibility type 28).

-- 1. SmartAI: the creatures that answer the spells (AIName first where they had none).
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (46849, 47186) AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45862 AND `source_type` = 0 AND `id` IN (1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45863 AND `source_type` = 0 AND `id` IN (1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45864 AND `source_type` = 0 AND `id` IN (1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45865 AND `source_type` = 0 AND `id` IN (1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46321 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46849 AND `source_type` = 0 AND `id` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47186 AND `source_type` = 0 AND `id` IN (0, 1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47855 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49144 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49380 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49381 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49548 AND `source_type` = 0 AND `id` IN (1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(46849, 0, 0, 0, 8, 0, 100, 0, 87250, 0, 0, 0, 0, 0, 80, 4684900, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Firebeard''s Patrol Fire Bunny - doused by Douse Fire 87250 - list 4684900 (credit, despawn) (TH fix 23)'),
(49548, 0, 1, 0, 8, 0, 100, 0, 92317, 0, 0, 0, 0, 0, 80, 4954800, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Krazzworks Laborer - hit by Emergency Pool Pony 92317 - list 4954800 (credit, swims off) (TH fix 23)'),
(45865, 0, 1, 0, 8, 0, 100, 0, 85478, 0, 0, 0, 0, 0, 33, 45865, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Artillery target (Northern building) - hit by Artillery Flare 85478 - kill credit (TH fix 23)'),
(45865, 0, 2, 0, 8, 0, 100, 0, 85481, 0, 0, 0, 0, 0, 33, 45865, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Artillery target (Northern building) - hit by Artillery Flare 85481 - kill credit (TH fix 23)'),
(45864, 0, 1, 0, 8, 0, 100, 0, 85478, 0, 0, 0, 0, 0, 33, 45864, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Artillery target (Northeastern building) - hit by Artillery Flare 85478 - kill credit (TH fix 23)'),
(45864, 0, 2, 0, 8, 0, 100, 0, 85481, 0, 0, 0, 0, 0, 33, 45864, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Artillery target (Northeastern building) - hit by Artillery Flare 85481 - kill credit (TH fix 23)'),
(45863, 0, 1, 0, 8, 0, 100, 0, 85478, 0, 0, 0, 0, 0, 33, 45863, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Artillery target (Southwestern building) - hit by Artillery Flare 85478 - kill credit (TH fix 23)'),
(45863, 0, 2, 0, 8, 0, 100, 0, 85481, 0, 0, 0, 0, 0, 33, 45863, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Artillery target (Southwestern building) - hit by Artillery Flare 85481 - kill credit (TH fix 23)'),
(45862, 0, 1, 0, 8, 0, 100, 0, 85478, 0, 0, 0, 0, 0, 33, 45862, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Artillery target (Southern building) - hit by Artillery Flare 85478 - kill credit (TH fix 23)'),
(45862, 0, 2, 0, 8, 0, 100, 0, 85481, 0, 0, 0, 0, 0, 33, 45862, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Artillery target (Southern building) - hit by Artillery Flare 85481 - kill credit (TH fix 23)'),
(47186, 0, 0, 1, 8, 0, 100, 0, 87937, 0, 0, 0, 0, 0, 11, 60603, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thundermar War Gryphon - hit by Hook Shot 87937 - Eject Passenger 1 (60603) (TH fix 23)'),
(47186, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 46321, 30, 0, 0, 0, 0, 0, 0,
    'Thundermar War Gryphon - linked - set data 1 1 on the nearest Thundermar Gryphon Rider (TH fix 23)'),
(47186, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thundermar War Gryphon - linked - despawn in 1 s (TH fix 23)'),
(46321, 0, 1, 0, 38, 0, 100, 0, 1, 1, 0, 0, 0, 0, 19, 33554432, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thundermar Gryphon Rider - data 1 1 (hooked down) - selectable (TH fix 23)'),
(47855, 0, 1, 0, 8, 0, 100, 0, 89008, 0, 0, 0, 0, 0, 33, 47855, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Obsidian Hatchling Controller - hit by Mother''s Flame 89008 - kill credit (whelps hatched) (TH fix 23)'),
(49144, 0, 1, 0, 8, 0, 100, 0, 91976, 0, 0, 0, 0, 0, 33, 49144, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Highbank Tower Bomb Controller - Ticker''s Explosives 91976 placed - kill credit (TH fix 23)'),
(49380, 0, 1, 0, 8, 0, 100, 0, 91976, 0, 0, 0, 0, 0, 33, 49380, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Highbank Keep Bomb Controller - Ticker''s Explosives 91976 placed - kill credit (TH fix 23)'),
(49381, 0, 1, 0, 8, 0, 100, 0, 91976, 0, 0, 0, 0, 0, 33, 49381, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Highbank Boat Bomb Controller - Ticker''s Explosives 91976 placed - kill credit (TH fix 23)');

-- 2. Target and cast conditions (13 = implicit target, group = effect mask; 17 = cast, target 1 = the spell target).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 85389;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 85478;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 85481;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 86873;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87250;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87937;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 89008;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 89557;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 91976;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 92245;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 92317;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 92245, 0, 0, 31, 0, 3, 49451, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Blast Tape: seals an Oil Leak Bunny'),
(13, 1, 87250, 0, 0, 31, 0, 3, 46849, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Douse Fire: hits Firebeard''s Patrol Fire Bunnies'),
(17, 0, 92317, 0, 0, 31, 1, 3, 49548, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Emergency Pool Pony: target is a Krazzworks Laborer'),
(17, 0, 85389, 0, 0, 31, 1, 3, 45503, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Planting Ruby Seed: target is a Vermillion Sentinel'),
(17, 0, 85389, 0, 0, 36, 1, 0, 0, 0, 1, 0, 0, '',
    'DC Highlands quest item spells: Planting Ruby Seed: target is a corpse'),
(13, 1, 85478, 0, 0, 31, 0, 3, 45862, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Artillery Flare: Southern building target'),
(13, 1, 85478, 0, 1, 31, 0, 3, 45863, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Artillery Flare: Southwestern building target'),
(13, 1, 85478, 0, 2, 31, 0, 3, 45864, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Artillery Flare: Northeastern building target'),
(13, 1, 85478, 0, 3, 31, 0, 3, 45865, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Artillery Flare: Northern building target'),
(13, 1, 85481, 0, 0, 31, 0, 3, 45862, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Artillery Flare: Southern building target'),
(13, 1, 85481, 0, 1, 31, 0, 3, 45863, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Artillery Flare: Southwestern building target'),
(13, 1, 85481, 0, 2, 31, 0, 3, 45864, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Artillery Flare: Northeastern building target'),
(13, 1, 85481, 0, 3, 31, 0, 3, 45865, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Artillery Flare: Northern building target'),
(17, 0, 86873, 0, 0, 29, 0, 46677, 15, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Fire Portal Controller: at the fire portal (marker 46677, 15 yd)'),
(17, 0, 87937, 0, 0, 31, 1, 3, 47186, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Hook Shot: target is a Thundermar War Gryphon'),
(13, 2, 89008, 0, 0, 31, 0, 3, 47855, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Mother''s Flame: hits an Obsidian Hatchling Controller'),
(17, 0, 89557, 0, 0, 31, 1, 3, 48197, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Drake-Dropper: target is a Dragonmaw Black Drake'),
(13, 4, 91976, 0, 0, 31, 0, 3, 49144, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Ticker''s Explosives: tower bomb site'),
(13, 4, 91976, 0, 1, 31, 0, 3, 49380, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Ticker''s Explosives: keep bomb site'),
(13, 4, 91976, 0, 2, 31, 0, 3, 49381, 0, 0, 0, 0, '',
    'DC Highlands quest item spells: Ticker''s Explosives: boat bomb site');

-- 3. Fire Portal Controller teleport target: the 19_ walk-up's spot beside Initiate Goldmine.
DELETE FROM `spell_target_position` WHERE `ID` = 86873 AND `EffectIndex` = 0;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`,
    `Orientation`, `VerifiedBuild`) VALUES
(86873, 0, 753, -5274.3, -4421.3, 402.7, 0, 0);
