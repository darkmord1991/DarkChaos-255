-- DarkChaos audit 2026-12-18: quests the bots (and players) cannot finish on the downported maps.
-- Every block below was checked against the live acore_world on 2026-12-19; the UPDATEs carry the old value in
-- their WHERE, so a re-run changes nothing. Revert: 01_stuck_quests.revert.sql.
-- Not in this file (they need spells we do not have yet, a quest item spell round 3):
--   25622 Burn, Baby, Burn! (65308), 13849 Astranaar's Burning! (64558), 26922 The Endless Flow (83108).

-- A. 105056 Shy-Rotam (map 750 clone of 5056). Spell 16796 sends event 4975, which only names the stock quest.
DELETE FROM `event_scripts` WHERE `id` = 4975 AND `command` = 7 AND `datalong` = 105056;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(4975, 1, 7, 105056, 0, 0, 0, 0, 0, 0);

-- B. +100000 / +200000 clones whose credit still names the stock quest id.
-- 100975 Cache of Mau'ari: list 371030700 is only run by 3710307 on 750, the giver of 100975.
UPDATE `smart_scripts` SET `action_param1` = 100975
    WHERE `entryorguid` = 371030700 AND `source_type` = 9 AND `id` = 4 AND `action_type` = 15 AND `action_param1` = 975;
-- 108447 Waking Legends: list 371183202 is only run by 3711832 on 750, the giver of 108447.
UPDATE `smart_scripts` SET `action_param1` = 108447
    WHERE `entryorguid` = 371183202 AND `source_type` = 9 AND `id` = 14 AND `action_type` = 15
        AND `action_param1` = 8447;
-- 209446 Tomb of the Lightbringer: list 1723801 is shared by stock 17238 (map 0) and the 751 copy 3617238, so the
-- 751 copy gets its own list 361723801 (same 4 rows, credit 209446 instead of 9446).
DELETE FROM `smart_scripts` WHERE `entryorguid` = 361723801 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_flags`, `event_param1`,
    `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `target_type`, `target_param1`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(361723801, 9, 0, 0, 0, 0, 0, 0, 0, 0, 91, 8, 0, 0, 1, 0, 0, 0, 0, 0,
    'Anchorite Truuen (751) - Action list - Remove kneel'),
(361723801, 9, 1, 0, 0, 0, 10000, 10000, 0, 0, 1, 7, 0, 0, 21, 50, 0, 0, 0, 0,
    'Anchorite Truuen (751) - Action list - Say text'),
(361723801, 9, 2, 0, 0, 0, 0, 0, 0, 0, 26, 209446, 0, 0, 16, 0, 0, 0, 0, 0,
    'Anchorite Truuen (751) - Action list - Quest credit Tomb of the Lightbringer (209446)'),
(361723801, 9, 3, 0, 0, 0, 12000, 12000, 0, 0, 41, 0, 0, 0, 1, 0, 0, 0, 0, 0,
    'Anchorite Truuen (751) - Action list - Despawn');
UPDATE `smart_scripts` SET `action_param1` = 361723801
    WHERE `entryorguid` = 3617238 AND `source_type` = 0 AND `id` = 20 AND `action_type` = 80
        AND `action_param1` = 1723801;
-- 104842 Strange Sources / 105156 Verifying the Corruption: triggers 6826 and 6818 are the map 750 copies (map 1 keeps
-- 2327 and 2207 for the stock quests), and on 750 only the clones are given.
UPDATE `areatrigger_involvedrelation` SET `quest` = 104842 WHERE `id` = 6826 AND `quest` = 4842;
UPDATE `areatrigger_involvedrelation` SET `quest` = 105156 WHERE `id` = 6818 AND `quest` = 5156;

-- C. 27042 / 27043 Fight Fire and Water and Air with... (Deepholm 646). The wards come from spells 83744-83746,
-- which we do not have; killing the bound elemental now gives its ward. One spawn each, so respawn 300 s -> 60 s.
UPDATE `creature_template` SET `KillCredit1` = 44889 WHERE `entry` = 44887 AND `KillCredit1` = 0; -- Fire
UPDATE `creature_template` SET `KillCredit1` = 44888 WHERE `entry` = 44886 AND `KillCredit1` = 0; -- Water
UPDATE `creature_template` SET `KillCredit1` = 44890 WHERE `entry` = 44885 AND `KillCredit1` = 0; -- Air
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` IN (9717673, 9717674, 9717675) AND `spawntimesecs` = 300;

-- D. 24960 The Wakening (map 751). Lilian Voss, Marshal Redpath and Valdred Moray had templates and gossip-select
-- SAI, but no spawns, menus, options, conditions or action lists. Positions: map 0 Deathknell from the MoP world DB
-- (751 uses Cata map 0 coordinates). Menus, options, conditions and action lists: cata_world.
DELETE FROM `creature` WHERE `guid` IN (9039101, 9039102, 9039103);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`,
    `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`,
    `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`,
    `Comment`) VALUES
(9039101, 38895, 751, 4933, 4933, 1, 1, 0, 1757.35, 1665.95, 121.21, 5.157, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-18: Lilian Voss, The Wakening'),
(9039102, 49230, 751, 4933, 4933, 1, 1, 0, 1756.63, 1641.85, 117.204, 5.8555, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-18: Marshal Redpath, The Wakening'),
(9039103, 49231, 751, 4933, 4933, 1, 1, 0, 1740.28, 1704.4, 128.785, 1.50333, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Audit 2026-12-18: Valdred Moray, The Wakening');
DELETE FROM `gossip_menu` WHERE `MenuID` BETWEEN 12483 AND 12489;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(12483, 17564), (12484, 17565), (12485, 17566), (12486, 17567), (12487, 17569), (12488, 17570), (12489, 17571);
DELETE FROM `gossip_menu_option` WHERE `MenuID` BETWEEN 12483 AND 12489;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionType`, `OptionNpcFlag`,
    `ActionMenuID`) VALUES
(12483, 0, 0, 'I''m not an abomination, I''m simply undead.  I just want to speak with you.', 1, 1, 12484),
(12484, 0, 0, 'Lilian, do you realize that you are undead yourself?', 1, 1, 0),
(12485, 0, 0, 'I''m not here to fight.  I''ve only been asked to speak with you.', 1, 1, 12486),
(12486, 0, 0, 'You are free to do whatever you like.', 1, 1, 0),
(12487, 0, 0, 'Don''t you remember?  You died.', 1, 1, 12488),
(12488, 0, 0, 'Calm down, Valdred.  Undertaker Mordo probably sewed some new ones on for you.', 1, 1, 12489),
(12489, 0, 0, 'You talk to Undertaker Mordo.  He''ll tell you what to do.  That''s all I know.', 1, 1, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (12483, 12485, 12487) AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 12483, 0, 0, 0, 9, 0, 24960, 0, 0, 0, 0, 0, '', 'Lilian Voss - Show option if The Wakening is taken'),
(15, 12485, 0, 0, 0, 9, 0, 24960, 0, 0, 0, 0, 0, '', 'Marshal Redpath - Show option if The Wakening is taken'),
(15, 12487, 0, 0, 0, 9, 0, 24960, 0, 0, 0, 0, 0, '', 'Valdred Moray - Show option if The Wakening is taken');
-- Action lists 3889500 / 4923000 / 4923100 (called by the existing gossip-select rows on 38895 / 49230 / 49231).
-- Each: close gossip, credit, talk, walk off, despawn (respawns after 60 s for the next player).
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (3889500, 4923000, 4923100) AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_flags`, `event_param1`,
    `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `target_type`, `target_param1`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3889500, 9, 0, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 7, 0, 0, 0, 0, 0, 'Lilian Voss - Action list - Close gossip'),
(3889500, 9, 1, 0, 0, 0, 0, 0, 0, 0, 33, 38895, 0, 0, 7, 0, 0, 0, 0, 0, 'Lilian Voss - Action list - Quest credit'),
(3889500, 9, 2, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 'Lilian Voss - Action list - Say line 0'),
(3889500, 9, 3, 0, 0, 0, 1000, 1000, 0, 0, 69, 1, 0, 0, 8, 0, 1727.87, 1629.11, 118.862, 5.49784,
    'Lilian Voss - Action list - Move away'),
(3889500, 9, 4, 0, 0, 0, 6000, 6000, 0, 0, 41, 0, 0, 0, 1, 0, 0, 0, 0, 0, 'Lilian Voss - Action list - Despawn'),
(4923000, 9, 0, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 7, 0, 0, 0, 0, 0, 'Marshal Redpath - Action list - Close gossip'),
(4923000, 9, 1, 0, 0, 0, 0, 0, 0, 0, 33, 49230, 0, 0, 7, 0, 0, 0, 0, 0, 'Marshal Redpath - Action list - Quest credit'),
(4923000, 9, 2, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 'Marshal Redpath - Action list - Say line 0'),
(4923000, 9, 3, 0, 0, 0, 3000, 3000, 0, 0, 69, 1, 0, 0, 8, 0, 1753.04, 1613.1, 113.051, 2.0146,
    'Marshal Redpath - Action list - Move away'),
(4923000, 9, 4, 0, 0, 0, 4000, 4000, 0, 0, 41, 0, 0, 0, 1, 0, 0, 0, 0, 0, 'Marshal Redpath - Action list - Despawn'),
(4923100, 9, 0, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 7, 0, 0, 0, 0, 0, 'Valdred Moray - Action list - Close gossip'),
(4923100, 9, 1, 0, 0, 0, 0, 0, 0, 0, 33, 49231, 0, 0, 7, 0, 0, 0, 0, 0, 'Valdred Moray - Action list - Quest credit'),
(4923100, 9, 2, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 'Valdred Moray - Action list - Say line 0'),
(4923100, 9, 3, 0, 0, 0, 0, 0, 0, 0, 28, 68442, 0, 0, 1, 0, 0, 0, 0, 0,
    'Valdred Moray - Action list - Remove aura 68442'),
(4923100, 9, 4, 0, 0, 0, 3000, 3000, 0, 0, 69, 1, 0, 0, 8, 0, 1689.71, 1674.79, 135.675, 0.349066,
    'Valdred Moray - Action list - Move away'),
(4923100, 9, 5, 0, 0, 0, 1000, 1000, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 'Valdred Moray - Action list - Say line 1'),
(4923100, 9, 6, 0, 0, 0, 5000, 5000, 0, 0, 41, 0, 0, 0, 1, 0, 0, 0, 0, 0, 'Valdred Moray - Action list - Despawn');

-- E. 27693 / 27885 The Warden's Game (map 753, Badlands). The pawn puzzle has no script in any source and its pawns
-- (46344) are spawned nowhere. Simplified: accepting the quest at the Stone Slab gives the "Warden's Game Completed"
-- credit (46339), and the slab takes the quest back (the MoP world DB has it as the ender; we had no ender at all).
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` = 206335 AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 206335 AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_flags`, `event_param1`,
    `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `target_type`, `target_param1`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(206335, 1, 0, 0, 19, 0, 27693, 0, 0, 0, 33, 46339, 0, 0, 7, 0, 0, 0, 0, 0,
    'Stone Slab - On quest The Warden''s Game (27693) accepted - Credit Warden''s Game Controller'),
(206335, 1, 1, 0, 19, 0, 27885, 0, 0, 0, 33, 46339, 0, 0, 7, 0, 0, 0, 0, 0,
    'Stone Slab - On quest The Warden''s Game (27885) accepted - Credit Warden''s Game Controller');
DELETE FROM `gameobject_questender` WHERE `id` = 206335 AND `quest` IN (27693, 27885);
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(206335, 27693), (206335, 27885);
-- 27793 / 27887 Ancient Protectors: "investigate" The Warden and The Sentinel. The Sentinel (46769) already gives its
-- credit 1 s after gossip hello; The Warden (46768) had no script. Same route for The Warden.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 46768 AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46768 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_flags`, `event_param1`,
    `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `target_type`, `target_param1`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(46768, 0, 0, 0, 64, 0, 0, 0, 0, 0, 80, 4676800, 0, 0, 1, 0, 0, 0, 0, 0,
    'The Warden - On gossip hello - Run action list');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4676800 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_flags`, `event_param1`,
    `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `target_type`, `target_param1`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4676800, 9, 0, 0, 0, 0, 1000, 1000, 0, 0, 33, 46768, 0, 0, 7, 0, 0, 0, 0, 0,
    'The Warden - Action list - Quest credit');

-- F. 28217 Wanted: The Demon Hunter (map 750). Feronas Sindweller (3747923) had no script and his only gossip option
-- was a hidden Cata 0/0 option. Ported from the MoP world DB (47923): talk, turn hostile, fight down to 1 HP, then
-- credit, evade and back to friendly. Faction 91 = hostile to players (checked in the server FactionTemplate.dbc).
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3747923 AND `AIName` = '';
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1
    WHERE `MenuID` = 12353 AND `OptionID` = 0 AND `OptionType` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12353 AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 12353, 0, 0, 0, 9, 0, 28217, 0, 0, 0, 0, 0, '',
    'Feronas Sindweller - Show option if Wanted: The Demon Hunter is taken');
DELETE FROM `creature_text` WHERE `CreatureID` = 3747923;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`,
    `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3747923, 0, 0, 'Blind fool! You have no idea what you are doing!', 14, 0, 100, 0, 0, 0, 0, 0, 'Feronas Sindweller'),
(3747923, 1, 0, 'Enough! Stay your hand!', 14, 0, 100, 0, 0, 0, 0, 0, 'Feronas Sindweller');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3747923 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_flags`, `event_param1`,
    `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `target_type`, `target_param1`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3747923, 0, 0, 1, 62, 0, 12353, 0, 0, 0, 64, 1, 0, 0, 7, 0, 0, 0, 0, 0,
    'Feronas Sindweller - On gossip option 0 selected - Store invoker'),
(3747923, 0, 1, 2, 61, 0, 0, 0, 0, 0, 72, 0, 0, 0, 7, 0, 0, 0, 0, 0, 'Feronas Sindweller - Linked - Close gossip'),
(3747923, 0, 2, 3, 61, 0, 0, 0, 0, 0, 19, 768, 0, 0, 1, 0, 0, 0, 0, 0,
    'Feronas Sindweller - Linked - Remove immune flags'),
(3747923, 0, 3, 4, 61, 0, 0, 0, 0, 0, 42, 1, 0, 0, 1, 0, 0, 0, 0, 0,
    'Feronas Sindweller - Linked - Do not drop below 1 HP'),
(3747923, 0, 4, 0, 61, 0, 0, 0, 0, 0, 1, 0, 1000, 0, 1, 0, 0, 0, 0, 0, 'Feronas Sindweller - Linked - Say line 0'),
(3747923, 0, 5, 6, 52, 0, 0, 3747923, 0, 0, 2, 91, 0, 0, 1, 0, 0, 0, 0, 0,
    'Feronas Sindweller - On line 0 over - Set faction hostile'),
(3747923, 0, 6, 0, 61, 0, 0, 0, 0, 0, 49, 0, 0, 0, 12, 1, 0, 0, 0, 0,
    'Feronas Sindweller - Linked - Attack stored invoker'),
(3747923, 0, 7, 8, 2, 1, 0, 1, 0, 0, 33, 3747923, 0, 0, 12, 1, 0, 0, 0, 0,
    'Feronas Sindweller - At 0-1% HP - Quest credit to stored invoker'),
(3747923, 0, 8, 9, 61, 0, 0, 0, 0, 0, 24, 0, 0, 0, 1, 0, 0, 0, 0, 0, 'Feronas Sindweller - Linked - Evade'),
(3747923, 0, 9, 10, 61, 0, 0, 0, 0, 0, 2, 35, 0, 0, 1, 0, 0, 0, 0, 0,
    'Feronas Sindweller - Linked - Set faction friendly'),
(3747923, 0, 10, 11, 61, 0, 0, 0, 0, 0, 18, 768, 0, 0, 1, 0, 0, 0, 0, 0,
    'Feronas Sindweller - Linked - Set immune flags'),
(3747923, 0, 11, 0, 61, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 'Feronas Sindweller - Linked - Say line 1'),
(3747923, 0, 12, 13, 7, 0, 0, 0, 0, 0, 2, 35, 0, 0, 1, 0, 0, 0, 0, 0,
    'Feronas Sindweller - On evade - Set faction friendly'),
(3747923, 0, 13, 0, 61, 0, 0, 0, 0, 0, 18, 768, 0, 0, 1, 0, 0, 0, 0, 0,
    'Feronas Sindweller - Linked - Set immune flags');
