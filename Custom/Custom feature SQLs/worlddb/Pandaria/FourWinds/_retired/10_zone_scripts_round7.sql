-- DarkChaos: Pandaria zone scripts round 7, Valley of the Four Winds (map 870): the bindings, SmartAI rows and data that
-- the quest credit mechanics of src/server/scripts/DC/Pandaria/zone_four_winds_dc.cpp need.
-- Hand-written 2026-12-21 (CET) on top of FourWinds/02-09 as applied that day. The same changes are listed in
-- tools/data/ported_scripts.json (fields scripts, spell_script_names, smart_scripts_ac, template_fixes, new_spawns);
-- once the generator writes them itself, this file is redundant.
--
--   29947 Crouching Carrot, Hidden Turnip - spell_vfw_throw_orange_painted_turnip on 106266.
--   29950 Li Li's Day Off - spell_vfw_li_li_day_off on 106276.
--   29951 Muddy Water - spell_gen_gather_muddy_water on 106309.
--   29952 Broken Dreams - Chen credits 56680 when giving the quest (no source tells the story).
--   30077 Barrels, Man - spell_vfw_breaking_barrel on 108817 (the barrels' spellclick spell).
--   30078 Cleaning House, 30186 Parental Mastery - Eddy, the Fizzy Yellow Alemental and Torjar's Bane get the
--         hostile faction their combat SmartAI was written for (Jooga already has it).
--   30172 Barreling Along - 56474 npc_vfw_mudmug, 58341 npc_vfw_mudmug_follower.
--   30254 Learn and Grow II: Tilling and Planting - two Untilled Soil spawns at Sunsong Ranch: a click tills (59985),
--         the cabbage seeds (115347) plant (59990).
--   30623 The Mantidote - spell_vfw_apply_mask on 115092, 56723 npc_vfw_ik_thik_wing_commander, 59874
--         npc_vfw_manifestation_of_fear.
--   30624 It Does You No Good In The Keg - Lyalia credits the Alliance objective 59881 to players within 10 yards,
--         as the dump's row there credits the Horde one (59882).
--
-- Order: after FourWinds/02-09. Re-runnable. The ScriptNames need a worldserver built with the round-7 C++; before
-- that the core logs them as unknown and the NPCs and spells act as before. Restart the worldserver afterwards.
-- Revert: 10_zone_scripts_round7_revert.sql.

-- creature scripts
UPDATE `creature_template` SET `ScriptName` = 'npc_vfw_ik_thik_wing_commander' WHERE `entry` = 56723;
UPDATE `creature_template` SET `ScriptName` = 'npc_vfw_manifestation_of_fear' WHERE `entry` = 59874;
UPDATE `creature_template` SET `ScriptName` = 'npc_vfw_mudmug' WHERE `entry` = 56474;
UPDATE `creature_template` SET `ScriptName` = 'npc_vfw_mudmug_follower' WHERE `entry` = 58341;

-- spell scripts
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_vfw_throw_orange_painted_turnip', 'spell_vfw_li_li_day_off', 'spell_gen_gather_muddy_water', 'spell_vfw_breaking_barrel', 'spell_vfw_apply_mask');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(106266,'spell_vfw_throw_orange_painted_turnip'),
(106276,'spell_vfw_li_li_day_off'),
(106309,'spell_gen_gather_muddy_water'),
(108817,'spell_vfw_breaking_barrel'),
(115092,'spell_vfw_apply_mask');

-- 30078, 30186
UPDATE `creature_template` SET `faction` = 14 WHERE `entry` IN (58014, 58017, 58439);

-- 30254: the soil takes a click (UNIT_NPC_FLAG_SPELLCLICK; no npc_spellclick_spells row, SmartAI event 73)
UPDATE `creature_template` SET `npcflag` = 16777216, `AIName` = 'SmartAI' WHERE `entry` = 59985;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 56133 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 59985;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 59849 AND `id` = 4;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(56133,0,3,0,19,0,100,0,29952,0,0,0,0,0,33,56680,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Chen Stormstout - On quest 29952 accepted - Kill credit 56680 (DC round 7)'),
(59985,0,0,0,73,0,100,0,0,0,0,0,0,0,33,59985,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Untilled Soil - On spellclick - Kill credit 59985 (DC round 7)'),
(59985,0,1,0,8,0,100,0,115347,0,0,0,0,0,33,59990,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Untilled Soil - On spellhit Plant EZ-Gro Green Cabbage - Kill credit 59990 (DC round 7)'),
(59849,0,4,0,60,0,100,0,1000,1000,1000,1000,0,0,33,59881,0,0,0,0,0,18,10,0,0,0,0,0,0,0,'Lyalia - On update - Kill credit 59881 to players within 10 yards (DC round 7)');

-- 30254: Untilled Soil had no spawn; two by Yoon at Sunsong Ranch (hand-placed block 3870000+)
DELETE FROM `creature` WHERE `guid` IN (3871002, 3871003) AND `id` = 59985;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(3871002,59985,870,5805,11091,1,1,0,-185.0,635.0,165.41,1.85448,120,0,0,1,0,0,0,0,0,'',18414,0,'DC zone scripts round 7: 30254 Untilled Soil'),
(3871003,59985,870,5805,11091,1,1,0,-178.0,640.0,165.41,1.85448,120,0,0,1,0,0,0,0,0,'',18414,0,'DC zone scripts round 7: 30254 Untilled Soil');
