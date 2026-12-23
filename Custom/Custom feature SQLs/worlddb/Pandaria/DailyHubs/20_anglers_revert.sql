-- Revert of 20_anglers.sql: its new rows go, the changed live rows get their values of 2026-12-22 back.

DELETE FROM `creature_template` WHERE `entry` IN (59689, 59828);

DELETE FROM `creature_template_model` WHERE (`CreatureID`, `Idx`) IN ((59689, 0), (59828, 0));

DELETE FROM `creature_template_addon` WHERE `entry` IN (59689);

DELETE FROM `creature_questitem` WHERE (`CreatureEntry`, `Idx`) IN ((59689, 0));

DELETE FROM `pool_template` WHERE `entry` IN (81209);

DELETE FROM `quest_template` WHERE `ID` IN (30584, 30585, 30586, 30588, 30598, 30613, 30658, 30678, 30698, 30700, 30701, 30753, 30754, 30763, 31443, 31444, 31446);

DELETE FROM `quest_template_addon` WHERE `ID` IN (30584, 30585, 30586, 30588, 30598, 30613, 30658, 30678, 30698, 30700, 30701, 30753, 30754, 30763, 31443, 31444, 31446);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (30584, 30585, 30586, 30588, 30598, 30613, 30658, 30678, 30698, 30700, 30701, 30753, 30754, 30763, 31443, 31444, 31446);

DELETE FROM `quest_request_items` WHERE `ID` IN (30584, 30585, 30586, 30598, 30613, 30658, 30678, 30698, 30700, 30701, 30754, 30763, 31443, 31444, 31446);

DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN ((59584, 30584), (59584, 30586), (59586, 30588), (59586, 30700), (60135, 30613), (60135, 30658), (60136, 30678), (60136, 30698), (60673, 30585), (60673, 30598), (60674, 30753), (60674, 30754), (60675, 30701), (60675, 30763), (63721, 31443), (63721, 31444), (63721, 31446));

DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((59584, 30584), (59584, 30586), (59586, 30588), (59586, 30700), (60135, 30613), (60135, 30658), (60136, 30678), (60136, 30698), (60673, 30585), (60673, 30598), (60674, 30753), (60674, 30754), (60675, 30701), (60675, 30763));

DELETE FROM `quest_poi` WHERE (`QuestID`, `id`) IN ((30584, 0), (30584, 1), (30585, 0), (30585, 1), (30586, 0), (30586, 1), (30588, 0), (30588, 1), (30598, 0), (30598, 1), (30598, 2), (30598, 3), (30613, 0), (30613, 1), (30658, 0), (30658, 1), (30678, 0), (30678, 1), (30698, 0), (30698, 1), (30698, 2), (30700, 0), (30700, 1), (30701, 0), (30701, 1), (30701, 2), (30701, 3), (30701, 4), (30701, 5), (30701, 6), (30753, 0), (30753, 1), (30754, 0), (30754, 1), (30763, 0), (30763, 1), (31443, 0), (31444, 0), (31446, 0));

DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((30584, 0, 0), (30584, 0, 1), (30584, 0, 2), (30584, 0, 3), (30584, 0, 4), (30584, 0, 5), (30584, 0, 6), (30584, 0, 7), (30584, 0, 8), (30584, 0, 9), (30584, 0, 10), (30584, 0, 11), (30584, 1, 0), (30585, 0, 0), (30585, 1, 0), (30586, 0, 0), (30586, 0, 1), (30586, 0, 2), (30586, 0, 3), (30586, 0, 4), (30586, 0, 5), (30586, 0, 6), (30586, 0, 7), (30586, 0, 8), (30586, 0, 9), (30586, 0, 10), (30586, 0, 11), (30586, 1, 0), (30588, 0, 0), (30588, 0, 1), (30588, 0, 2), (30588, 0, 3), (30588, 0, 4), (30588, 0, 5), (30588, 0, 6), (30588, 0, 7), (30588, 0, 8), (30588, 0, 9), (30588, 0, 10), (30588, 0, 11), (30588, 1, 0), (30598, 0, 0), (30598, 1, 0), (30598, 1, 1), (30598, 1, 2), (30598, 1, 3), (30598, 1, 4), (30598, 1, 5), (30598, 1, 6), (30598, 1, 7), (30598, 1, 8), (30598, 1, 9), (30598, 1, 10), (30598, 1, 11), (30598, 2, 0), (30598, 2, 1), (30598, 2, 2), (30598, 2, 3), (30598, 2, 4), (30598, 2, 5), (30598, 2, 6), (30598, 2, 7), (30598, 2, 8), (30598, 2, 9), (30598, 2, 10), (30598, 2, 11), (30598, 3, 0), (30598, 3, 1), (30598, 3, 2), (30598, 3, 3), (30598, 3, 4), (30598, 3, 5), (30598, 3, 6), (30598, 3, 7), (30598, 3, 8), (30598, 3, 9), (30598, 3, 10), (30598, 3, 11), (30613, 0, 0), (30613, 1, 0), (30613, 1, 1), (30613, 1, 2), (30613, 1, 3), (30613, 1, 4), (30613, 1, 5), (30613, 1, 6), (30613, 1, 7), (30613, 1, 8), (30613, 1, 9), (30613, 1, 10), (30613, 1, 11), (30658, 0, 0), (30658, 1, 0), (30658, 1, 1), (30658, 1, 2), (30658, 1, 3), (30658, 1, 4), (30658, 1, 5), (30658, 1, 6), (30658, 1, 7), (30658, 1, 8), (30658, 1, 9), (30658, 1, 10), (30658, 1, 11), (30678, 0, 0), (30678, 1, 0), (30678, 1, 1), (30678, 1, 2), (30678, 1, 3), (30678, 1, 4), (30678, 1, 5), (30678, 1, 6), (30678, 1, 7), (30678, 1, 8), (30678, 1, 9), (30678, 1, 10), (30678, 1, 11), (30698, 0, 0), (30698, 1, 0), (30698, 1, 1), (30698, 1, 2), (30698, 1, 3), (30698, 1, 4), (30698, 1, 5), (30698, 1, 6), (30698, 1, 7), (30698, 1, 8), (30698, 1, 9), (30698, 1, 10), (30698, 1, 11), (30698, 2, 0), (30698, 2, 1), (30698, 2, 2), (30698, 2, 3), (30698, 2, 4), (30698, 2, 5), (30698, 2, 6), (30698, 2, 7), (30698, 2, 8), (30698, 2, 9), (30698, 2, 10), (30698, 2, 11), (30700, 0, 0), (30700, 1, 0), (30701, 0, 0), (30701, 1, 0), (30701, 1, 1), (30701, 1, 2), (30701, 1, 3), (30701, 1, 4), (30701, 1, 5), (30701, 1, 6), (30701, 1, 7), (30701, 1, 8), (30701, 1, 9), (30701, 1, 10), (30701, 1, 11), (30701, 2, 0), (30701, 2, 1), (30701, 2, 2), (30701, 2, 3), (30701, 2, 4), (30701, 2, 5), (30701, 2, 6), (30701, 2, 7), (30701, 2, 8), (30701, 2, 9), (30701, 2, 10), (30701, 2, 11), (30701, 3, 0), (30701, 3, 1), (30701, 3, 2), (30701, 3, 3), (30701, 3, 4), (30701, 3, 5), (30701, 3, 6), (30701, 3, 7), (30701, 3, 8), (30701, 3, 9), (30701, 3, 10), (30701, 3, 11), (30701, 4, 0), (30701, 4, 1), (30701, 4, 2), (30701, 4, 3), (30701, 4, 4), (30701, 4, 5), (30701, 4, 6), (30701, 4, 7), (30701, 4, 8), (30701, 4, 9), (30701, 4, 10), (30701, 4, 11), (30701, 5, 0), (30701, 5, 1), (30701, 5, 2), (30701, 5, 3), (30701, 5, 4), (30701, 5, 5), (30701, 5, 6), (30701, 5, 7), (30701, 5, 8), (30701, 5, 9), (30701, 5, 10), (30701, 5, 11), (30701, 6, 0), (30701, 6, 1), (30701, 6, 2), (30701, 6, 3), (30701, 6, 4), (30701, 6, 5), (30701, 6, 6), (30701, 6, 7), (30701, 6, 8), (30701, 6, 9), (30701, 6, 10), (30701, 6, 11), (30753, 0, 0), (30753, 1, 0), (30754, 0, 0), (30754, 1, 0), (30754, 1, 1), (30754, 1, 2), (30754, 1, 3), (30754, 1, 4), (30754, 1, 5), (30754, 1, 6), (30754, 1, 7), (30754, 1, 8), (30754, 1, 9), (30754, 1, 10), (30754, 1, 11), (30763, 0, 0), (30763, 0, 1), (30763, 0, 2), (30763, 0, 3), (30763, 0, 4), (30763, 0, 5), (30763, 0, 6), (30763, 0, 7), (30763, 0, 8), (30763, 0, 9), (30763, 0, 10), (30763, 0, 11), (30763, 1, 0), (31443, 0, 0), (31444, 0, 0), (31446, 0, 0));

DELETE FROM `pool_quest` WHERE `entry` IN (30584, 30585, 30586, 30588, 30598, 30613, 30658, 30678, 30698, 30700, 30701, 30753, 30754, 30763);

DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`, `Reference`, `GroupId`) IN ((59689, 80262, 0, 0), (59689, 870230, 870230, 0), (59689, 870730, 870730, 0));

DELETE FROM `creature_text` WHERE (`CreatureID`, `GroupID`, `ID`) IN ((59689, 0, 0));

DELETE FROM `smart_scripts` WHERE (`entryorguid`, `source_type`, `id`, `link`) IN ((59689, 0, 0, 0), (211160, 1, 0, 0));

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`) IN ((13, 1, 115369, 0, 0, 31, 0, 3, 59936, 0), (13, 1, 115369, 0, 1, 31, 0, 3, 60037, 0), (13, 1, 116113, 0, 0, 31, 0, 3, 60278, 0), (17, 0, 115027, 0, 0, 9, 0, 30598, 0, 0), (18, 60408, 46598, 0, 0, 9, 0, 30753, 0, 0));

DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry`, `spell_id`) IN ((60408, 46598));

DELETE FROM `gossip_menu_option` WHERE (`MenuID`, `OptionID`) IN ((60674, 0));

DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((115369, 'spell_anglers_spear_fish'), (116533, 'spell_anglers_shark_ride'), (116543, 'spell_anglers_shark_ride'), (116671, 'spell_anglers_shark_ride'));

DELETE FROM `gameobject_template` WHERE `entry` IN (211169);

DELETE FROM `gameobject_loot_template` WHERE (`Entry`, `Item`) IN ((41495, 80310));

DELETE FROM `gameobject_loot_template` WHERE (`Entry`, `Item`) IN ((41485, 80310));
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(41485,80310,0,100.0,1,1,0,1,1,NULL);

DELETE FROM `npc_vendor` WHERE (`entry`, `item`, `ExtendedCost`) IN ((63721, 93225, 0));
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(63721,0,93225,0,0,0,18414);

UPDATE `creature_template` SET `minlevel` = 209, `maxlevel` = 209, `DamageModifier` = 1.3891, `HealthModifier` = 2.9304, `ScriptName` = '', `npcflag` = 0 WHERE `entry` = 60408;
UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` = 60674;

UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` = 211112;
UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` = 211160;

UPDATE `fishing_loot_template` SET `Chance` = 4.0, `Comment` = 'Krasarang Wilds: MoP catch' WHERE `Entry` = 6134 AND `Item` = 80260;
UPDATE `fishing_loot_template` SET `Chance` = 2.0, `Comment` = 'Krasarang Wilds: MoP catch' WHERE `Entry` = 6134 AND `Item` = 81122;
UPDATE `fishing_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 5805 AND `Item` = 86542;
UPDATE `fishing_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 5805 AND `Item` = 86545;
UPDATE `fishing_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 6134 AND `Item` = 86542;
UPDATE `fishing_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 6134 AND `Item` = 86545;
UPDATE `fishing_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 5841 AND `Item` = 86542;
UPDATE `fishing_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 5841 AND `Item` = 86544;
UPDATE `fishing_loot_template` SET `QuestRequired` = 1 WHERE `Entry` = 5841 AND `Item` = 86545;

UPDATE `item_template` SET `startquest` = 0 WHERE `entry` = 86542;
UPDATE `item_template` SET `startquest` = 0 WHERE `entry` = 86544;
UPDATE `item_template` SET `startquest` = 0 WHERE `entry` = 86545;

UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416336 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416348 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416446 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416447 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416449 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416450 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416452 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416460 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416463 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416464 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416465 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416466 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416478 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416998 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4416999 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417000 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417001 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417003 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417004 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417005 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417006 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417007 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417008 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417009 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417011 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417012 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417014 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417015 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417016 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `guid` = 4417017 AND `id` = 211160;
