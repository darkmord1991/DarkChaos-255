-- Maps 750 and 752: what stands twice, enemies that lost their fighting spells, three quest leftovers.
-- Found by the check of 2026-12-30 (live database compared with the Cataclysm sources).
-- Run once on acore_world, then restart the server. Undo: 08_doubles_and_lost_combat_spells_750_752_revert.sql
--
-- No removed spawn is used by a pool, event, formation, spawn group, script, linked respawn or C++ file.
-- Left alone on purpose: The Vortex (second one brings players out of the crater), Ringo and
-- Trenton Lighthammer (two places in one source), stacked clams, feathers and crystals (same in Cataclysm).

-- ---------------------------------------------------------------------------
-- 1. Creatures that stand twice (64)
-- ---------------------------------------------------------------------------
-- 1a. the same creature on the same spot, from two imports
--   750 Elder Shadowhorn Stag 3703818: 15700003 goes, 16368368 stays
--   750 Everlook Bruiser 3711190: 15801995 goes, 16377002 stays
--   750 Everlook Bruiser 3711190: 15801997 goes, 16377019 stays
--   750 Everlook Bruiser 3711190: 15801998 goes, 16377067 stays
--   750 Everlook Bruiser 3711190: 15801999 goes, 16377006 stays
--   750 Everlook Bruiser 3711190: 15802000 goes, 16377028 stays
--   750 Everlook Bruiser 3711190: 15802001 goes, 16377016 stays
--   750 Everlook Bruiser 3711190: 15802002 goes, 16377000 stays
--   750 Everlook Bruiser 3711190: 15802003 goes, 16377063 stays
--   750 Everlook Bruiser 3711190: 15802005 goes, 16377029 stays
--   750 Frostsaber Huntress 3707433: 15801282 goes, 16377973 stays
--   750 Ice Thistle Matriarch 3707459: 15801848 goes, 16376906 stays
--   750 Ice Thistle Patriarch 3707460: 15801857 goes, 16376905 stays
--   750 Ice Thistle Yeti 3707458: 15801810 goes, 16376787 stays
--   750 Ice Thistle Yeti 3707458: 15801824 goes, 16376886 stays
--   750 Ice Thistle Yeti 3707458: 15801825 goes, 16376884 stays
--   750 Ice Thistle Yeti 3707458: 15801826 goes, 16376885 stays
--   750 Ice Thistle Yeti 3707458: 15801830 goes, 16376944 stays
--   750 Ice Thistle Yeti 3707458: 15801831 goes, 16376943 stays
--   750 Kilram 3711192: 15802012 goes, 16377054 stays
--   750 Spirit Healer 6491: 9020407 goes, 9020424 stays
--   750 Spirit Healer 6491: 9020411 goes, 9020428 stays
--   750 Spirit Healer 6491: 9020426 goes, 9020409 stays
--   750 Spirit Healer 6491: 9020429 goes, 9020412 stays
--   750 Thistlefur Shaman 3703924: 15800043 goes, 16367921 stays
--   750 Thistlefur Ursa 3703921: 15800019 goes, 16367961 stays
--   750 Timbermaw Warder 3711516: 15800968 goes, 16460846 stays
--   750 Winterfall Den Watcher 3707440: 16378123 goes, 15801363 stays
--   750 Winterfall Den Watcher 3707440: 16378221 goes, 15801369 stays
--   750 Winterfall Den Watcher 3707440: 16378246 goes, 15801348 stays
--   750 Young Frostsaber 3707430: 15801205 goes, 16377756 stays
--
-- 1b. one person at the old-world place and at the Cataclysm place; the Cataclysm place stays
--   750 Karr'gonn 3640489: 12191032 goes, 15500592 stays
--   750 Lilith the Lithe 3711191: 15802011 goes, 16377051 stays
--   750 Meggi Peppinrocker 3711754: 15802025 goes, 16377014 stays
--   750 Seril Scourgebane 3711193: 15802013 goes, 16377055 stays
--   750 Umaron Stragarelm 3711757: 15802027 goes, 16377004 stays
--   750 Wynd Nightchaser 3711079: 15801872 goes, 16377237 stays
--   752 A-Me 01 4209623: 10067049 goes, 10067048 stays
--   752 Gibbert 4203000: 10025635 goes, 10025636 stays
--   752 Hol'anyee Marshal 4209271: 10066414 goes, 10066415 stays
--   752 J.D. Collie 4209117: 10065795 goes, 10065796 stays
--   752 Karna Remtravel 4209618: 10067043 goes, 10067042 stays
--   752 Krakle 4210302: 10068615 goes, 10068614 stays
--   752 Larion 4209118: 10065798 goes, 10065797 stays
--   752 Muigin 4209119: 10065799 goes, 10065800 stays
--   752 Narain Soothfancy 4211811: 10074170 goes, 10074169 stays
--   752 Nergal 4212959: 10076056 goes, 10076055 stays
--   752 O'Reily 4215520: 10081620 goes, 10081619 stays
--   752 Quixxil 4210977: 10070288 goes, 10070287 stays
--   752 Shizzle 4209998: 10067963 goes, 10067962 stays
--   752 Spark Nilminer 4209272: 10066417 goes, 10066416 stays
--   752 Spraggle Frock 4209997: 10067960 goes, 10067961 stays
--   752 Vizzklick 4206568: 10055472 goes, 10055473 stays
--   752 Williden Marshal 4209270: 10066413 goes, 10066412 stays
--
-- 1c. two spirit healers at one graveyard
--   750 Spirit Healer 6491: 9020418 goes, 9020405 stays
--   752 Spirit Healer 6491: 10054165 goes, 10054225 stays
--   752 Spirit Healer 6491: 10054248 goes, 10054162 stays
--   752 Spirit Healer 6491: 10054249 goes, 10054163 stays
--   752 Spirit Healer 6491: 10054334 goes, 10054159 stays
--
-- 1d. the same person under two numbers; the older copy without quests goes
--   750 Dendrite Starblaze 3711802: 16000016 goes, 16467189 stays
--   750 Kharedon 3712023: 16000020 goes, 16467183 stays
--   752 Dirge Quikcleave 4208125: 10061218 goes, 10196104 stays
--   752 Marvon Rivetseeker 4207771: 10060436 goes, 10217421 stays
--   752 Prospector Gunstan 4205389: 10047647 goes, 10194112 stays
DELETE FROM `creature_addon` WHERE `guid` IN (
  9020407, 9020411, 9020418, 9020426, 9020429, 10025635, 10047647, 10054165,
  10054248, 10054249, 10054334, 10055472, 10060436, 10061218, 10065795, 10065798,
  10065799, 10066413, 10066414, 10066417, 10067043, 10067049, 10067960, 10067963,
  10068615, 10070288, 10074170, 10076056, 10081620, 12191032, 15700003, 15800019,
  15800043, 15800968, 15801205, 15801282, 15801810, 15801824, 15801825, 15801826,
  15801830, 15801831, 15801848, 15801857, 15801872, 15801995, 15801997, 15801998,
  15801999, 15802000, 15802001, 15802002, 15802003, 15802005, 15802011, 15802012,
  15802013, 15802025, 15802027, 16000016, 16000020, 16378123, 16378221, 16378246);
DELETE FROM `creature` WHERE `map` IN (750, 752) AND `guid` IN (
  9020407, 9020411, 9020418, 9020426, 9020429, 10025635, 10047647, 10054165,
  10054248, 10054249, 10054334, 10055472, 10060436, 10061218, 10065795, 10065798,
  10065799, 10066413, 10066414, 10066417, 10067043, 10067049, 10067960, 10067963,
  10068615, 10070288, 10074170, 10076056, 10081620, 12191032, 15700003, 15800019,
  15800043, 15800968, 15801205, 15801282, 15801810, 15801824, 15801825, 15801826,
  15801830, 15801831, 15801848, 15801857, 15801872, 15801995, 15801997, 15801998,
  15801999, 15802000, 15802001, 15802002, 15802003, 15802005, 15802011, 15802012,
  15802013, 15802025, 15802027, 16000016, 16000020, 16378123, 16378221, 16378246);

-- ---------------------------------------------------------------------------
-- 2. Objects that stand twice on map 750 (18): signs, fires, cauldron, moonwell, turtles, chests
-- ---------------------------------------------------------------------------
DELETE FROM `gameobject_addon` WHERE `guid` IN (
  15800420, 15800424, 15800432, 15800436, 15800512, 15800514, 15800529, 15800772,
  15850147, 15850185, 15850197, 15850198, 15850199, 15850231, 15850236, 15850239,
  15850263, 15850271);
DELETE FROM `gameobject` WHERE `map` = 750 AND `guid` IN (
  15800420, 15800424, 15800432, 15800436, 15800512, 15800514, 15800529, 15800772,
  15850147, 15850185, 15850197, 15850198, 15850199, 15850231, 15850236, 15850239,
  15850263, 15850271);

-- ---------------------------------------------------------------------------
-- 3. Enemies whose copy lost the fighting spells of the original
-- ---------------------------------------------------------------------------
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (
  3709877, 4205469, 4205490, 4206513, 4206514, 4206521, 4206560, 4207856,
  4207883, 4208202, 4208203, 4209165, 4209396, 4214460);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`,
  `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`,
  `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`,
  `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`,
  `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`,
  `comment`)
SELECT m.`new_entry`, 0, s.`id`, s.`link`, s.`event_type`, s.`event_phase_mask`,
  s.`event_chance`, s.`event_flags`, s.`event_param1`, s.`event_param2`, s.`event_param3`, s.`event_param4`,
  s.`event_param5`, s.`event_param6`, s.`action_type`, s.`action_param1`, s.`action_param2`,
  s.`action_param3`, s.`action_param4`, s.`action_param5`, s.`action_param6`, s.`target_type`,
  s.`target_param1`, s.`target_param2`, s.`target_param3`, s.`target_param4`, s.`target_x`, s.`target_y`,
  s.`target_z`, s.`target_o`, s.`comment`
FROM (
  SELECT 4207856 AS `new_entry`, 7856 AS `old_entry`  -- Southsea Freebooter, 27 on the map
  UNION ALL SELECT 4206521, 6521  -- Living Blaze, 25 on the map
  UNION ALL SELECT 4214460, 14460  -- Blazing Invader, 20 on the map
  UNION ALL SELECT 4209165, 9165  -- Fledgling Pterrordax, 16 on the map
  UNION ALL SELECT 4206514, 6514  -- Un'Goro Gorilla, 13 on the map
  UNION ALL SELECT 4206513, 6513  -- Un'Goro Stomper, 12 on the map
  UNION ALL SELECT 4206560, 6560  -- Stone Guardian, 12 on the map
  UNION ALL SELECT 4205490, 5490  -- Gnarled Thistleshrub, 5 on the map
  UNION ALL SELECT 4205469, 5469  -- Dune Smasher, 4 on the map
  UNION ALL SELECT 4208203, 8203  -- Kregg Keelhaul, 2 on the map
  UNION ALL SELECT 4207883, 7883  -- Andre Firebeard, 1 on the map
  UNION ALL SELECT 4208202, 8202  -- Cyclok the Mad, 1 on the map
  UNION ALL SELECT 4209396, 9396  -- Ground Pounder, 1 on the map
  UNION ALL SELECT 3709877, 9877  -- Prince Xavalis, 1 on the map
) m
JOIN `smart_scripts` s ON s.`source_type` = 0 AND s.`entryorguid` = m.`old_entry`
-- the two rows of 14460 for its summoned form are not wanted here
WHERE m.`new_entry` <> 4214460 OR s.`event_type` = 106;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `AIName` = '' AND `ScriptName` = '' AND `entry` IN (
  3709877, 4205469, 4205490, 4206513, 4206514, 4206521, 4206560, 4207856,
  4207883, 4208202, 4208203, 4209165, 4209396, 4214460);

-- the shout of the Un'Goro Stomper
DELETE FROM `creature_text` WHERE `CreatureID` = 4206513;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`,
  `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`)
SELECT 4206513, t.`GroupID`, t.`ID`, t.`Text`, t.`Type`, t.`Language`, t.`Probability`,
  t.`Emote`, t.`Duration`, t.`Sound`, t.`BroadcastTextId`, t.`TextRange`, t.`comment`
FROM `creature_text` t WHERE t.`CreatureID` = 6513;

-- ---------------------------------------------------------------------------
-- 4. Quests on map 750
-- ---------------------------------------------------------------------------
-- 29234 Delegation needs item 69646 from the legendary staff chain, which is not on this server.
DELETE FROM `creature_queststarter` WHERE `id` = 3652995 AND `quest` = 29234;
-- 9521 is the old level 25 version of 26456, which has the same name, the same goal and is offered as well.
DELETE FROM `creature_queststarter` WHERE `id` = 3617287 AND `quest` = 9521;
-- 13981 and 14310 kept the minimum level of the old world (23 and 11); same as their neighbours now.
UPDATE `quest_template` SET `MinLevel` = 85 WHERE `ID` = 13981 AND `MinLevel` = 23;
UPDATE `quest_template` SET `MinLevel` = 78 WHERE `ID` = 14310 AND `MinLevel` = 11;
