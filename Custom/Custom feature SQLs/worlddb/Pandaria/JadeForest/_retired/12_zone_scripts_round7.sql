-- DarkChaos: Pandaria zone scripts round 7, The Jade Forest (map 870): the bindings, SmartAI rows and data that the
-- quest credit mechanics of src/server/scripts/DC/Pandaria/zone_jade_forest_dc.cpp need.
-- Hand-written 2026-12-21 (CET) on top of JadeForest/02-11 as applied that day. The same changes are listed in
-- tools/data/ported_scripts.json (fields scripts, spell_script_names, smart_scripts_ac, template_fixes, new_spawns,
-- loot); once the generator writes them itself, this file is redundant.
--
--   29726 SI:7 Report: Hostile Natives - the sign opens on foot (its lock 1818 wanted a vehicle); both jade statues
--         take a click: 55378 already has the dump's gossip-hello credit, 55380 gets one and its first spawn.
--   29727 SI:7 Report: Take No Prisoners - Amber Kearnen credits 55408 when giving the quest (no escort source).
--   29753 Back to Nature - spell_jade_forest_throw_spirit_bottle on 104737.
--   29889 Borrowed Brew - spell_jade_forest_mouthwatering_brew_launcher on 105583.
--   29894 Spirits of the Water - 54894 npc_jade_forest_rassharom; the ceremony itself is in
--         npc_the_pearlfin_situation_q, already bound to 54960.
--   29898 Sacred Waters - each Restorative pool credits its own objective when used; their spells 106063-106066
--         exist nowhere and are cleared.
--   29900 An Ancient Legend - the Shade of Ling Heartfist drops the Song of the Vale (79875) for the quest.
--   29901 Anduin's Decision - 56434 npc_prince_anduin_decision_questgiver, 56485 npc_prince_anduin_decision.
--   29930 What's Mined Is Yours - 56467 npc_jade_forest_hao_mann.
--   29999 The Rider's Bind - each Playful Serpent credits its objective when clicked.
--   31152 Peering Into the Past - 63217 npc_lorewalker_cho_stones_could_speak, 63307
--         npc_lorewalker_cho_peering_into_past.
--
-- Order: after JadeForest/02-11. Re-runnable. The ScriptNames need a worldserver built with the round-7 C++; before
-- that the core logs them as unknown and the NPCs and spells act as before. Restart the worldserver afterwards.
-- Revert: 12_zone_scripts_round7_revert.sql.

-- creature scripts
UPDATE `creature_template` SET `ScriptName` = 'npc_jade_forest_rassharom' WHERE `entry` = 54894;
UPDATE `creature_template` SET `ScriptName` = 'npc_prince_anduin_decision_questgiver' WHERE `entry` = 56434;
UPDATE `creature_template` SET `ScriptName` = 'npc_prince_anduin_decision' WHERE `entry` = 56485;
UPDATE `creature_template` SET `ScriptName` = 'npc_jade_forest_hao_mann' WHERE `entry` = 56467;
UPDATE `creature_template` SET `ScriptName` = 'npc_lorewalker_cho_stones_could_speak' WHERE `entry` = 63217;
UPDATE `creature_template` SET `ScriptName` = 'npc_lorewalker_cho_peering_into_past' WHERE `entry` = 63307;

-- spell scripts
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_jade_forest_throw_spirit_bottle', 'spell_jade_forest_mouthwatering_brew_launcher');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(104737,'spell_jade_forest_throw_spirit_bottle'),
(105583,'spell_jade_forest_mouthwatering_brew_launcher');

-- 29726: the sign is a plain goober; both statues answer a click
UPDATE `gameobject_template` SET `Data0` = 0 WHERE `entry` = 209615;
UPDATE `creature_template` SET `npcflag` = 1 WHERE `entry` = 55378;
UPDATE `creature_template` SET `npcflag` = 1, `AIName` = 'SmartAI' WHERE `entry` = 55380;

-- 29727
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 55283;

-- 29898: the pools run SmartAI and cast nothing
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI', `Data10` = 0
WHERE `entry` IN (209885, 209888, 209889, 209890);

-- 29999: the serpents take a click (UNIT_NPC_FLAG_SPELLCLICK; no npc_spellclick_spells row, SmartAI event 73)
UPDATE `creature_template` SET `npcflag` = 16777216, `AIName` = 'SmartAI' WHERE `entry` IN (56850, 56851, 56852, 56853);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (55283, 55380, 56850, 56851, 56852, 56853);
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND `entryorguid` IN (209885, 209888, 209889, 209890);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(55283,0,0,0,19,0,100,0,29727,0,0,0,0,0,33,55408,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Amber Kearnen - On quest 29727 accepted - Kill credit 55408 (DC round 7)'),
(55380,0,0,0,64,0,100,0,0,0,0,0,0,0,33,55380,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Suspicious Jade Statue - On gossip hello - Kill credit 55380 (DC round 7)'),
(56850,0,0,0,73,0,100,0,0,0,0,0,0,0,33,56860,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Playful Gold Serpent - On spellclick - Kill credit 56860 (DC round 7)'),
(56851,0,0,0,73,0,100,0,0,0,0,0,0,0,33,56859,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Playful Emerald Serpent - On spellclick - Kill credit 56859 (DC round 7)'),
(56852,0,0,0,73,0,100,0,0,0,0,0,0,0,33,56858,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Playful Crimson Serpent - On spellclick - Kill credit 56858 (DC round 7)'),
(56853,0,0,0,73,0,100,0,0,0,0,0,0,0,33,56856,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Playful Azure Serpent - On spellclick - Kill credit 56856 (DC round 7)'),
(209885,1,0,0,64,0,100,0,1,0,0,0,0,0,33,56457,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Restorative Body - On use - Kill credit 56457 (DC round 7)'),
(209888,1,0,0,64,0,100,0,1,0,0,0,0,0,33,56458,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Restorative Mind - On use - Kill credit 56458 (DC round 7)'),
(209889,1,0,0,64,0,100,0,1,0,0,0,0,0,33,56459,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Restorative Spirit - On use - Kill credit 56459 (DC round 7)'),
(209890,1,0,0,64,0,100,0,1,0,0,0,0,0,33,56460,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Restorative Heart - On use - Kill credit 56460 (DC round 7)');

-- 29726: the Suspicious Jade Statue had no spawn; it stands beside the Lifelike one (hand-placed block 3870000+)
DELETE FROM `creature` WHERE `guid` = 3871001 AND `id` = 55380;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(3871001,55380,870,5785,5875,1,1,0,1508.0,-1268.0,244.4,5.34208,301,0,0,1,0,0,0,262144,0,'',18414,0,'DC zone scripts round 7: 29726 Suspicious Jade Statue');

-- 29900
DELETE FROM `creature_loot_template` WHERE `Entry` = 56441 AND `Item` = 79875;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(56441,79875,0,100,1,1,0,1,1,'Shade of Ling Heartfist - Song of the Vale (29900, DC round 7)');
