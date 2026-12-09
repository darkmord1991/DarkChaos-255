-- DarkChaos: Deepholm - a way to finish the 30 quests that could not be finished on map 646
--
-- The playerbots' quest index (DCQuestSpawnIndex, "DC quest spawn index: map 646" in the log) found 32 quests given
-- on map 646 that cannot be finished there: a turn-in NPC that is not spawned, an objective creature without a spawn,
-- or a quest item that nothing drops. Bots skip such quests; players get stuck on them. Owner's choice 2026-12-06:
-- the simplified fix, SQL only. The Cata events behind them (item spells, vehicles, the Storm's Fury gunship on map
-- 747) are not rebuilt; each quest gets a plain way to finish.
--
-- TURN-INS
--   26247 Diplomacy First          Stormcaller Mylra 44010 at Twilight Overlook. The log text said "aboard the
--                                  Alliance Gunship" (map 747, not imported) and now names Twilight Overlook.
--   27040 / 27041 Decryption Made  Explorer Mowi 44799 / Examiner Rowe 44823, who give them and give the next
--         Easy                     quest (27058 / 27059).
--   27934 One With the Ground      Slate Quicksand 47195, who gives it.
--   26507 Petrified Delicacies,    Pebble 49956: a second Pebble in the Shuddering Spires (1897, 721), where the
--   28869 Pebble                   bats of 26507 are; its template npcflag goes 1 -> 3. Cata's Pebble 43116 was a
--                                  personal summon and has no template here.
-- NOT OFFERED ANY MORE
--   28292 / 28293 That's No Pyramid!  Breadcrumbs to Harrison Jones in Stormwind / Belloc Brightblade in Orgrimmar.
-- KILLS COUNT (the quest wanted a vehicle, a grappling line or a totem)
--   26314 On Even Ground           Servant of Therazane 42479                            KillCredit1 45083
--   27136 Elemental Energy         Energized Geode 43254, Lodestone Elemental 43258      KillCredit1 45091
--   26755 Keep Them off the Front  Fungal Terror 43954, Stone Trogg Reinforcement 43960  KillCredit1 43978
--   27050 Fungal Fury              Doomshroom 43388 (Crimson Expanse)                    KillCredit1 44900
--   26659 / 28391 Resonating Blow, Aeosera 43641: her kill counts for her and, through    KillCredit1 43640
--         The Restless Brood       KillCredit1, for "Pale Resonating Crystal struck".
--   26261 Question the Slaves      Enslaved Miner 44768: a player with the quest who comes within 8 yd frees the
--                                  miner (kill credit 44772, the miner says thanks and despawns, back after 60 s).
--                                  KillCredit1 44772 lets the bots' index find the miners.
-- QUEST ITEMS THAT DROP (quest-only drops)
--   26766  60297 Side of Basilisk Meat  Jadecrest Basilisk 43981               60 %
--   27135  60837 The Burning Heart      Living Blood 43123 (the Blood Trail)    25 %  Magmatooth 45099 has no template
--   28488  64404 Ruby Crystal Cluster   Gorged Gyreworm 44259 (Crumbling Depths) 25 % Enormous Gyreworm 48533 neither
-- BOSSES that only came as summons now stand in the world (respawn 120 s). Each spawn has a one-row guid script,
-- which replaces the summon script of its entry: that one starts a waypoint path, makes the boss immune to players,
-- and on evade despawns Terrath / kills itself.
--   9809000 Aeosera 43641               next to the Pale Resonating Crystal (Pale Roost). Spawn unit_flags 64: the
--                                       template's 320 includes IMMUNE_TO_PC.
--   9809001 Stonescale Matriarch 44148  where 26771 places the trap (-89, 435).
--   9809002 Abyssion 44289              in the middle of Abyssion's Lair (185, -503). Spawn unit_flags 32768: the
--                                       template's 33536 includes IMMUNE_TO_PC and IMMUNE_TO_NPC. Drops 60574 as
--                                       before.
-- CREDIT MARKERS: the credit creature itself, spawned where the objective is (guids 9809010-9809035, phase 1, so
-- every player sees them whatever extra phase bits the quest phase layer adds). Template: faction 35, flags_extra
-- TRIGGER (invisible to players, cannot be selected), SmartAI OOC_LOS -> kill credit to the player who comes within
-- range, limited by a condition to players with the quest taken. Conditions are checked before the event cooldown
-- is spent, so players and bots passing by without the quest do not block it.
--   26245 Gunship Down             43027 / 43028 / 43029 at the three sparkles of the Storm's Fury wreckage (the
--                                  third on the ground below the Captain's Sparkles, which sit on the wreck at z 60)
--   26377 Unsolid Ground           43038 in the middle of the Lorthuna's Gate camp
--   26413 Take Him to the          44207 at Earthcaller Yevaa (Temple of Earth)
--         Earthcaller
--   26426 Violent Gale             44281 at Felsen the Enduring, 44282 at the Crumbling Depths entrance
--   26501 Sealing the Way          43164-43167 at the four Earthen Geomancers (they are in phase 512)
--   26632 Close Escort             43649 in Needlerock Slag
--   26656 Don't. Stop. Moving.     46139 at Terrath the Steady; 43597 five times at the stone circle near
--                                  Therazane's Throne (arriving there gives all five)
--   26752 Audience with the        44051 at Therazane
--         Stonemother
--   26827 Rallying the Earthen     44133 at each of the five resting shaman (phase 4096), 10 s cooldown each
--         Ring
--   27010 Quicksilver Submersion   44938 at the Twilight's Hammer camp, Upper Silvermarsh
--   27934 One With the Ground      44290 near Avalanchion, 40 yd
-- The gossip credit some of these already had (Terrath, Felsen, the shaman) stays.
--
-- Left as they are: 28824 Wayward Child and 28866 Into the Stonecore belong to The Stonecore (map 725).
--
-- Checked 2026-12-06: guids 9809000-9809199 are free; no credit creature was spawned or had SmartAI rows or SmartAI
-- conditions; none of the loot rows exists; KillCredit1 was 0 on every creature above. Heights come from the
-- server's .map files (they match the existing spawns to 0.1 yd); spots under a cave roof or on a building use the
-- z of the NPC there.
-- Revert: questfix_revert_1796500000000000031.sql
-- Apply to acore_world, then restart the worldserver.

-- Turn-ins
DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN ((44010, 26247), (44799, 27040), (44823, 27041));
DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN ((47195, 27934), (49956, 26507), (49956, 28869));
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(44010, 26247),
(44799, 27040),
(44823, 27041),
(47195, 27934),
(49956, 26507),
(49956, 28869);

UPDATE `quest_template` SET `LogDescription` = 'Meet Stormcaller Mylra at Twilight Overlook in Deepholm.'
WHERE `ID` = 26247;

UPDATE `creature_template` SET `npcflag` = 3 WHERE `entry` = 49956;

-- Not offered any more
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((44799, 28292), (44823, 28293));

-- Kills count
UPDATE `creature_template` SET `KillCredit1` = 45083 WHERE `entry` = 42479;
UPDATE `creature_template` SET `KillCredit1` = 45091 WHERE `entry` IN (43254, 43258);
UPDATE `creature_template` SET `KillCredit1` = 43978 WHERE `entry` IN (43954, 43960);
UPDATE `creature_template` SET `KillCredit1` = 44900 WHERE `entry` = 43388;
UPDATE `creature_template` SET `KillCredit1` = 43640 WHERE `entry` = 43641;
UPDATE `creature_template` SET `KillCredit1` = 44772 WHERE `entry` = 44768;

-- Enslaved Miner: freed by walking up to it (its rows 0-5 stay)
DELETE FROM `smart_scripts` WHERE `entryorguid` = 44768 AND `source_type` = 0 AND `id` IN (6, 7, 8);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(44768, 0, 6, 7, 10, 0, 100, 0, 2, 8, 10000, 10000, 1, 0, 33, 44772, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Enslaved Miner - player with quest 26261 within 8 yd - kill credit 44772 (Deepholm quest fix 030)'),
(44768, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Enslaved Miner - linked - say line 0 to the player'),
(44768, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 2000, 60, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Enslaved Miner - linked - despawn after 2 s, back after 60 s');

-- Quest items that drop
DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`) IN ((43981, 60297), (43123, 60837), (44259, 64404));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(43981, 60297, 0, 60, 1, 1, 0, 1, 1, 'Jadecrest Basilisk - Side of Basilisk Meat (quest 26766, Deepholm fix 030)'),
(43123, 60837, 0, 25, 1, 1, 0, 1, 1, 'Living Blood - The Burning Heart (quest 27135, Deepholm quest fix 030)'),
(44259, 64404, 0, 25, 1, 1, 0, 1, 1, 'Gorged Gyreworm - Ruby Crystal Cluster (quest 28488, Deepholm quest fix 030)');

-- Credit marker templates
UPDATE `creature_template` SET `faction` = 35, `flags_extra` = `flags_extra` | 128, `AIName` = 'SmartAI',
    `ScriptName` = ''
WHERE `entry` IN (43027, 43028, 43029, 43038, 43164, 43165, 43166, 43167, 43597, 43649, 44051, 44133, 44207, 44281,
    44282, 44290, 44938, 46139);

-- Spawns: bosses and Pebble (9809000-9809003), credit markers (9809010-9809035)
DELETE FROM `creature` WHERE `guid` BETWEEN 9809000 AND 9809003 AND `id` IN (43641, 44148, 44289, 49956);
DELETE FROM `creature` WHERE `guid` BETWEEN 9809010 AND 9809013 AND `id` IN (43027, 43028, 43029, 43038);
DELETE FROM `creature` WHERE `guid` BETWEEN 9809014 AND 9809016 AND `id` IN (44207, 44281, 44282);
DELETE FROM `creature` WHERE `guid` BETWEEN 9809017 AND 9809020 AND `id` IN (43164, 43165, 43166, 43167);
DELETE FROM `creature` WHERE `guid` BETWEEN 9809021 AND 9809028 AND `id` IN (43649, 46139, 43597, 44051);
DELETE FROM `creature` WHERE `guid` BETWEEN 9809029 AND 9809035 AND `id` IN (44133, 44938, 44290);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`,
    `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`,
    `CreateObject`, `Comment`) VALUES
(9809000, 43641, 646, 0, 0, 1, 1, 0, 1982, 1380, 179.6, 2.52, 120, 0, 0, 1, 0, 0, 0, 64, 0, '', 0, 0,
    'Deepholm quest fix 030: Aeosera (26659, 28391)'),
(9809001, 44148, 646, 0, 0, 1, 1, 0, -89, 435, 167.8, 0, 120, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: Stonescale Matriarch (26771)'),
(9809002, 44289, 646, 0, 0, 1, 1, 0, 185, -503, 171.75, 0, 120, 0, 0, 1, 0, 0, 0, 32768, 0, '', 0, 0,
    'Deepholm quest fix 030: Abyssion (26876)'),
(9809003, 49956, 646, 0, 0, 1, 1, 0, 1897, 721, 79.35, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: Pebble, Shuddering Spires (26507, 28869)'),
(9809010, 43027, 646, 0, 0, 1, 1, 0, 274.06, 192.34, 44.49, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26245 First Clue (Cannoneer Sparkles)'),
(9809011, 43028, 646, 0, 0, 1, 1, 0, 196.36, 159.86, 42.18, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26245 Second Clue (Shell Casing Sparkles)'),
(9809012, 43029, 646, 0, 0, 1, 1, 0, 286.89, 320.07, 34.71, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26245 Third Clue (below the Captain''s Sparkles)'),
(9809013, 43038, 646, 0, 0, 1, 1, 0, 1410.48, 20.98, -88.6, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26377 Lorthuna''s Gate camp'),
(9809014, 44207, 646, 0, 0, 1, 1, 0, 981.94, 528.03, -49.25, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26413 Earthcaller Yevaa'),
(9809015, 44281, 646, 0, 0, 1, 1, 0, 1721.23, 413.28, -84.7, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26426 Felsen the Enduring'),
(9809016, 44282, 646, 0, 0, 1, 1, 0, 1927, 84, -165.6, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26426 Crumbling Depths entrance'),
(9809017, 43164, 646, 0, 0, 1, 1, 0, 411.33, 1659.2, 348.97, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26501 Armory'),
(9809018, 43165, 646, 0, 0, 1, 1, 0, 420.79, 1718.1, 349.58, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26501 Inn'),
(9809019, 43166, 646, 0, 0, 1, 1, 0, 457.47, 1727.42, 348.6, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26501 Barracks'),
(9809020, 43167, 646, 0, 0, 1, 1, 0, 491.01, 1659.59, 348.37, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26501 Shrine'),
(9809021, 43649, 646, 0, 0, 1, 1, 0, 1013.75, 1983.23, 308.1, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26632 Needlerock Slag'),
(9809022, 46139, 646, 0, 0, 1, 1, 0, 2136.55, 1015.07, 133.37, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26656 Terrath the Steady'),
(9809023, 43597, 646, 0, 0, 1, 1, 0, 2293, 448, 166.85, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26656 stone circle 1'),
(9809024, 43597, 646, 0, 0, 1, 1, 0, 2287, 453, 167.07, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26656 stone circle 2'),
(9809025, 43597, 646, 0, 0, 1, 1, 0, 2299, 453, 167.11, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26656 stone circle 3'),
(9809026, 43597, 646, 0, 0, 1, 1, 0, 2287, 443, 166.91, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26656 stone circle 4'),
(9809027, 43597, 646, 0, 0, 1, 1, 0, 2299, 443, 167.03, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26656 stone circle 5'),
(9809028, 44051, 646, 0, 0, 1, 1, 0, 2386.21, 176.9, 182.37, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26752 Therazane'),
(9809029, 44133, 646, 0, 0, 1, 1, 0, 969.91, 605.31, -36.33, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26827 shaman 43836'),
(9809030, 44133, 646, 0, 0, 1, 1, 0, 1091.14, 577.77, -45.01, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26827 shaman 44631'),
(9809031, 44133, 646, 0, 0, 1, 1, 0, 1020.69, 431.09, -37.52, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26827 shaman 44633'),
(9809032, 44133, 646, 0, 0, 1, 1, 0, 1066.51, 635.14, -45.54, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26827 shaman 44634'),
(9809033, 44133, 646, 0, 0, 1, 1, 0, 1072.9, 609.27, -44.07, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 26827 shaman 45034'),
(9809034, 44938, 646, 0, 0, 1, 1, 0, 562.57, -747.74, 148.71, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 27010 Twilight''s Hammer camp'),
(9809035, 44290, 646, 0, 0, 1, 1, 0, -239.6, 654, 141.7, 0, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0,
    'Deepholm quest fix 030: marker 27934 Avalanchion');

-- SmartAI: the three boss spawns (guid scripts) and the credit markers
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (43027, 43028, 43029, 43038, 43164, 43165,
    43166, 43167, 43597, 43649, 44051, 44133, 44207, 44281, 44282, 44290, 44938, 46139);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (-9809000, -9809001, -9809002);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-9809000, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 20, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Aeosera (standing spawn) - on reset - auto attack on; replaces the summon script (Deepholm quest fix 030)'),
(-9809001, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 20, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Stonescale Matriarch (standing spawn) - on reset - auto attack on; replaces the summon script (fix 030)'),
(-9809002, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 20, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Abyssion (standing spawn) - on reset - auto attack on; replaces the summon script (Deepholm quest fix 030)'),
(43027, 0, 0, 0, 10, 0, 100, 0, 2, 10, 1000, 1000, 1, 0, 33, 43027, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'First Clue - player with quest 26245 within 10 yd - kill credit (Deepholm quest fix 030)'),
(43028, 0, 0, 0, 10, 0, 100, 0, 2, 10, 1000, 1000, 1, 0, 33, 43028, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Second Clue - player with quest 26245 within 10 yd - kill credit (Deepholm quest fix 030)'),
(43029, 0, 0, 0, 10, 0, 100, 0, 2, 30, 1000, 1000, 1, 0, 33, 43029, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Third Clue - player with quest 26245 within 30 yd - kill credit (Deepholm quest fix 030)'),
(43038, 0, 0, 0, 10, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 43038, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Agitated Tunneler Transform - player with quest 26377 within 15 yd - kill credit (Deepholm quest fix 030)'),
(43164, 0, 0, 0, 10, 0, 100, 0, 2, 10, 1000, 1000, 1, 0, 33, 43164, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Sealing the Way 01 - player with quest 26501 within 10 yd - kill credit (Deepholm quest fix 030)'),
(43165, 0, 0, 0, 10, 0, 100, 0, 2, 10, 1000, 1000, 1, 0, 33, 43165, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Sealing the Way 02 - player with quest 26501 within 10 yd - kill credit (Deepholm quest fix 030)'),
(43166, 0, 0, 0, 10, 0, 100, 0, 2, 10, 1000, 1000, 1, 0, 33, 43166, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Sealing the Way 03 - player with quest 26501 within 10 yd - kill credit (Deepholm quest fix 030)'),
(43167, 0, 0, 0, 10, 0, 100, 0, 2, 10, 1000, 1000, 1, 0, 33, 43167, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Sealing the Way 04 - player with quest 26501 within 10 yd - kill credit (Deepholm quest fix 030)'),
(43597, 0, 0, 0, 10, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 43597, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Rockcandy Credit - player with quest 26656 within 15 yd - kill credit (Deepholm quest fix 030)'),
(43649, 0, 0, 0, 10, 0, 100, 0, 2, 25, 1000, 1000, 1, 0, 33, 43649, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Close Escort Kill Credit - player with quest 26632 within 25 yd - kill credit (Deepholm quest fix 030)'),
(44051, 0, 0, 0, 10, 0, 100, 0, 2, 30, 1000, 1000, 1, 0, 33, 44051, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Therazane Audience Credit - player with quest 26752 within 30 yd - kill credit (Deepholm quest fix 030)'),
(44133, 0, 0, 0, 10, 0, 100, 0, 2, 8, 10000, 10000, 1, 0, 33, 44133, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Earthen Ring Rally Credit - player with quest 26827 within 8 yd - kill credit (Deepholm quest fix 030)'),
(44207, 0, 0, 0, 10, 0, 100, 0, 2, 10, 1000, 1000, 1, 0, 33, 44207, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Take Him to the Earthcaller Kill Credit - player with quest 26413 within 10 yd - kill credit (fix 030)'),
(44281, 0, 0, 0, 10, 0, 100, 0, 2, 10, 1000, 1000, 1, 0, 33, 44281, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Felsen the Enduring Speak Credit - player with quest 26426 within 10 yd - kill credit (Deepholm quest fix 030)'),
(44282, 0, 0, 0, 10, 0, 100, 0, 2, 20, 1000, 1000, 1, 0, 33, 44282, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Crumbling Depths Entrance Credit - player with quest 26426 within 20 yd - kill credit (Deepholm quest fix 030)'),
(44290, 0, 0, 0, 10, 0, 100, 0, 2, 40, 1000, 1000, 1, 0, 33, 44290, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'One With the Ground Kill Credit - player with quest 27934 within 40 yd - kill credit (Deepholm quest fix 030)'),
(44938, 0, 0, 0, 10, 0, 100, 0, 2, 20, 1000, 1000, 1, 0, 33, 44938, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Eavesdropping Credit - player with quest 27010 within 20 yd - kill credit (Deepholm quest fix 030)'),
(46139, 0, 0, 0, 10, 0, 100, 0, 2, 10, 1000, 1000, 1, 0, 33, 46139, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Speak to Terrath Credit - player with quest 26656 within 10 yd - kill credit (Deepholm quest fix 030)');

-- Conditions: markers and the miners only answer players with the quest taken (CONDITION_QUESTTAKEN = 9)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceGroup` = 1
    AND `SourceEntry` IN (43027, 43028, 43029, 43038, 43164, 43165, 43166, 43167, 43597, 43649, 44051, 44133, 44207,
    44281, 44282, 44290, 44938, 46139);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 44768 AND `SourceGroup` = 7;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 43027, 0, 0, 9, 0, 26245, 0, 0, 0, 0, 0, '', 'First Clue marker: quest 26245 taken'),
(22, 1, 43028, 0, 0, 9, 0, 26245, 0, 0, 0, 0, 0, '', 'Second Clue marker: quest 26245 taken'),
(22, 1, 43029, 0, 0, 9, 0, 26245, 0, 0, 0, 0, 0, '', 'Third Clue marker: quest 26245 taken'),
(22, 1, 43038, 0, 0, 9, 0, 26377, 0, 0, 0, 0, 0, '', 'Unsolid Ground marker: quest 26377 taken'),
(22, 1, 43164, 0, 0, 9, 0, 26501, 0, 0, 0, 0, 0, '', 'Sealing the Way 01 marker: quest 26501 taken'),
(22, 1, 43165, 0, 0, 9, 0, 26501, 0, 0, 0, 0, 0, '', 'Sealing the Way 02 marker: quest 26501 taken'),
(22, 1, 43166, 0, 0, 9, 0, 26501, 0, 0, 0, 0, 0, '', 'Sealing the Way 03 marker: quest 26501 taken'),
(22, 1, 43167, 0, 0, 9, 0, 26501, 0, 0, 0, 0, 0, '', 'Sealing the Way 04 marker: quest 26501 taken'),
(22, 1, 43597, 0, 0, 9, 0, 26656, 0, 0, 0, 0, 0, '', 'Rockcandy marker: quest 26656 taken'),
(22, 1, 43649, 0, 0, 9, 0, 26632, 0, 0, 0, 0, 0, '', 'Close Escort marker: quest 26632 taken'),
(22, 1, 44051, 0, 0, 9, 0, 26752, 0, 0, 0, 0, 0, '', 'Therazane Audience marker: quest 26752 taken'),
(22, 1, 44133, 0, 0, 9, 0, 26827, 0, 0, 0, 0, 0, '', 'Earthen Ring Rally marker: quest 26827 taken'),
(22, 1, 44207, 0, 0, 9, 0, 26413, 0, 0, 0, 0, 0, '', 'Take Him to the Earthcaller marker: quest 26413 taken'),
(22, 1, 44281, 0, 0, 9, 0, 26426, 0, 0, 0, 0, 0, '', 'Felsen Speak marker: quest 26426 taken'),
(22, 1, 44282, 0, 0, 9, 0, 26426, 0, 0, 0, 0, 0, '', 'Crumbling Depths Entrance marker: quest 26426 taken'),
(22, 1, 44290, 0, 0, 9, 0, 27934, 0, 0, 0, 0, 0, '', 'One With the Ground marker: quest 27934 taken'),
(22, 1, 44938, 0, 0, 9, 0, 27010, 0, 0, 0, 0, 0, '', 'Eavesdropping marker: quest 27010 taken'),
(22, 1, 46139, 0, 0, 9, 0, 26656, 0, 0, 0, 0, 0, '', 'Speak to Terrath marker: quest 26656 taken'),
(22, 7, 44768, 0, 0, 9, 0, 26261, 0, 0, 0, 0, 0, '', 'Enslaved Miner walk-up credit: quest 26261 taken');
