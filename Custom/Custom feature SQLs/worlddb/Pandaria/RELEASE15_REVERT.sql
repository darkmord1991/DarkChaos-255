-- Undo of RELEASE15_APPLY: Horde arrival first, then the quest item spells. Run alliance_ship_revert.sql before it, if the Alliance ship is in.

-- DarkChaos Pandaria: takes horde_ship.sql back. The rows are the live ones of 2026-12-23 (the ground arrival at Thunder Hold).
-- Written by arrival_ship/tools/gen_horde.py. Then restart the worldserver.
UPDATE `creature_template` SET `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` IN (870002);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 870002 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(870002, 0, 0, 0, 19, 0, 100, 0, 29690, 0, 0, 0, 0, 0, 62, 870, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 3155, -899.5, 325.28, 0.406, 'Horde Envoy - On Quest 29690 Accepted - Teleport Invoker to Thunder Hold (General Nazgrim)');
UPDATE `quest_poi_points` SET `X` = 3158, `Y` = -898 WHERE `QuestID` = 29690 AND `Idx1` = 0 AND `Idx2` IN (0);
UPDATE `quest_template` SET `RewardNextQuest` = 0, `LogDescription` = 'Speak to General Nazgrim atop Thunder Hold in the Jade Forest.', `QuestDescription` = 'Hellscream''s Fist has reached the lost continent of Pandaria, $n.$B$BGeneral Nazgrim has stormed Thunder Hold, the Alliance fortress in the Jade Forest, and the Warchief wants every able $c at his side before the Alliance regroups.$B$BSay the word and I will send you to him.', `QuestCompletionLog` = 'Speak to General Nazgrim atop Thunder Hold.' WHERE `ID` IN (29690);
DELETE FROM `creature_queststarter` WHERE `id` = 66190 AND `quest` IN (31767, 31768, 31769);
DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN ((55135, 29690), (66190, 31767), (66190, 31768));
DELETE FROM `disables` WHERE `sourceType` = 1 AND `entry` IN (31765, 31766, 31767, 31768, 31769, 31771);
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(1, 31765, 0, '', '', 'Pandaria arrival fallback (plan section 8): Horde ship quest off until both ships pass testing'),
(1, 31766, 0, '', '', 'Pandaria arrival fallback (plan section 8): Horde ship quest off until both ships pass testing'),
(1, 31767, 0, '', '', 'Pandaria arrival fallback (plan section 8): Horde ship quest off until both ships pass testing'),
(1, 31768, 0, '', '', 'Pandaria arrival fallback (plan section 8): Horde ship quest off until both ships pass testing'),
(1, 31769, 0, '', '', 'Pandaria arrival fallback (plan section 8): Horde ship quest off until both ships pass testing'),
(1, 31771, 0, '', '', 'Pandaria arrival fallback (plan section 8): Face to Face With Consequence needs the Sha phase (1 << 25) of the ship mode');
DELETE FROM `creature_text` WHERE `ID` = 0 AND (`CreatureID`, `GroupID`) IN ((55135, 0), (55135, 1), (66190, 0), (66667, 0));
DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((130960, 'spell_jade_forest_rappelling_rope'), (130970, 'spell_jade_forest_rappelling_rope_aura'), (130994, 'spell_gunship_turret_barrage'));
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (66556);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (66555);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (66554);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND (`entryorguid`, `id`, `link`) IN ((66554, 0, 1), (66554, 1, 2), (66554, 2, 0), (66555, 0, 1), (66555, 1, 2), (66555, 2, 0), (66556, 0, 1), (66556, 1, 2), (66556, 2, 0));
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceId` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue3` = 0 AND (`SourceEntry`, `ElseGroup`, `ConditionValue2`) IN ((130871, 0, 66554), (130871, 1, 66555), (130871, 2, 66556), (130970, 0, 67129));
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceEntry` = 57573 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 31765 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0 AND `SourceGroup` IN (66674, 66676, 66677);
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '', `VehicleId` = 2455 WHERE `entry` IN (66677);
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '', `VehicleId` = 2455 WHERE `entry` IN (66676);
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '', `VehicleId` = 2455 WHERE `entry` IN (66674);
DELETE FROM `creature_template_spell` WHERE `Index` = 0 AND `CreatureID` IN (66674, 66676, 66677);
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(66674, 0, 130973, 18414),
(66676, 0, 130973, 18414),
(66677, 0, 130973, 18414);
DELETE FROM `spell_dbc` WHERE `ID` IN (946500);
DELETE FROM `dc_quest_phase` WHERE `map` = 870 AND `team` = 2 AND (`phase_mask`, `quest`, `quest_status_mask`, `quest2`, `quest2_status_mask`) IN ((32768, 29690, 10, 0, 0), (32768, 29690, 64, 31769, 43), (65536, 31771, 10, 0, 0));
DELETE FROM `smart_scripts` WHERE `entryorguid` = 66928 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `gameobject` WHERE `guid` IN (4405565, 4405567, 4405571, 4405576, 4405582, 4405583, 4405562, 4405564, 4405570, 4405578, 4405579, 4405587) AND `id` IN (215859, 215860);
DELETE FROM `creature` WHERE `guid` IN (4405971, 4405994, 4406001, 4406005, 4406018, 4406043, 4406044, 4406045, 4406052, 4406053, 4406054, 4406075, 4406077, 4406084, 4406089, 4406091, 4406111, 4406112, 4406129, 4406131, 4406132, 4406133, 4406138, 4406144, 4406149, 4406152, 4406153, 4406159, 4406163, 4406166, 4406167, 4406173, 4406174, 4406186, 4406187, 4406214, 4406215, 4406234, 4406248, 4406252, 4406259, 4406260, 4406266, 4406267, 4406268, 4406273, 4406280, 4406285, 4406288, 4406292, 4406293, 4406294, 4406295, 4406301, 4406303, 4406304, 4406305, 4406308, 4406324, 4406337, 4406341, 4406346, 4406354, 4405977, 4406000, 4406030, 4406032, 4406087, 4406094, 4406126, 4406203, 4406247, 4406253, 4406264, 4406265, 4406276, 4406289, 4406302, 4406313, 4406340, 4405978, 4405980, 4405983, 4406006, 4406023, 4406055, 4406059, 4406068, 4406095, 4406097, 4406114, 4406127, 4406128, 4406134, 4406161, 4406165, 4406172, 4406191, 4406195, 4406205, 4406206, 4406311, 4406325, 4406344) AND `id` IN (66425, 66426, 66928);
DELETE FROM `gameobject` WHERE `guid` IN (4442227, 4442208, 4442217, 4442219, 4442220, 4442185, 4442188, 4442189, 4442193, 4442205, 4442207, 4442214, 4442215, 4442216, 4442218, 4442222, 4442226, 4442187, 4442190, 4442191, 4442192, 4442194, 4442195, 4442196, 4442197, 4442198, 4442199, 4442200, 4442201, 4442202, 4442203, 4442204, 4442206, 4442209, 4442210, 4442211, 4442212, 4442213, 4442221, 4442223, 4442224, 4442225, 4442228, 4442182) AND `id` IN (191640, 200296, 215711, 215718, 215766, 215767);
DELETE FROM `creature` WHERE `guid` IN (4470645, 4470688, 4470692, 4470729, 4470646, 4470672, 4470667, 4470649, 4470723, 4470696, 4405882, 4470670, 4470685, 4470657, 4470690, 4470691, 4470697, 4405839, 4470613, 4470614, 4470615, 4470616, 4470617, 4470618, 4470619, 4470620, 4470621, 4470622, 4470624, 4470625, 4470626, 4470629, 4470630, 4470631, 4470632, 4470633, 4470634, 4470635, 4470636, 4470637, 4470647, 4470654, 4470655, 4470656, 4470659, 4470661, 4470662, 4470669, 4470674, 4470675, 4470684, 4470694, 4470698, 4470700, 4470702, 4470703, 4470704, 4470705, 4470711, 4470725, 4470726, 4470727, 4470732, 4470736, 4470737, 4470738, 4470739, 4470740, 4470741, 4470742, 4470744, 4470638, 4470639, 4470640, 4470642, 4470643, 4470644, 4470648, 4470650, 4470651, 4470652, 4470653, 4470658, 4470660, 4470663, 4470664, 4470665, 4470666, 4470668, 4470671, 4470673, 4470676, 4470677, 4470678, 4470679, 4470680, 4470681, 4470682, 4470686, 4470687, 4470689, 4470695, 4470699, 4470701, 4470706, 4470709, 4470712, 4470714, 4470715, 4470716, 4470717, 4470718, 4470719, 4470720, 4470721, 4470722, 4470724, 4470728, 4470730, 4470731, 4470733, 4470734, 4470735, 4470683, 4470708, 4482672, 4470623, 4470627, 4470628, 4470693, 4470713, 4470743) AND `id` IN (40789, 55135, 64856, 64868, 64869, 64870, 64871, 64872, 64873, 64874, 65148, 66183, 66667, 66793, 66795, 67129, 67131);
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (215766, 215767);
DELETE FROM `gameobject_template` WHERE `entry` IN (215711, 215718, 215766, 215767, 215859, 215860);
DELETE FROM `creature_equip_template` WHERE `ID` = 1 AND `CreatureID` IN (64856, 64869, 64870, 64871, 64872, 64873, 64874, 66793);
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (64856, 64869, 64870, 64871, 64872, 64873, 64874, 65148, 66183, 66640, 66793, 66795, 66928, 67129, 67131);
DELETE FROM `creature_template_addon` WHERE `entry` IN (64856, 64869, 64870, 64871, 64872, 64873, 64874, 65148, 66183, 66640, 66793, 66795, 66928, 67129, 67131);
DELETE FROM `creature_template_model` WHERE (`CreatureID`, `Idx`) IN ((64856, 0), (64869, 0), (64870, 0), (64871, 0), (64872, 0), (64873, 0), (64874, 0), (65148, 0), (66183, 0), (66640, 0), (66793, 0), (66793, 1), (66793, 2), (66793, 3), (66795, 0), (66795, 1), (67129, 0), (67129, 1), (67131, 0), (66928, 0));
DELETE FROM `creature_template` WHERE `entry` IN (64856, 64869, 64870, 64871, 64872, 64873, 64874, 65148, 66183, 66640, 66793, 66795, 66928, 67129, 67131);

-- Undo of 10_quest_item_spells_2.sql; the spells may stay in the tables
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 58254;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 44967;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 60861;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 61038;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 61302;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 64301;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 63698;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 64300;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3733183, 3645475, 3645695, 3748317, 3748454);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `id` BETWEEN 40 AND 43 AND `entryorguid` IN (42900, 3645166, 3645475, 3645695, 3733183, 3748317, 3748454);
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (62506, 80351, 84973, 89892, 90114, 90156)) OR (`SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (84375, 85252));

-- Undo of 08_quest_item_spells.sql; the spells may stay in the tables
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 45545;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 53120;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 54463;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 56016;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 60501;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 61036;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 61369;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 61375;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 63513;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 63514;
UPDATE `item_template` SET `spellid_1` = 0, `spellcharges_1` = 0 WHERE `entry` = 63515;
UPDATE `spell_dbc` SET `ImplicitTargetA_1` = 25 WHERE `ID` = 75192;
UPDATE `spell_dbc` SET `Effect_1` = 0, `ImplicitTargetA_1` = 0, `RangeIndex` = 1 WHERE `ID` = 75193;
DELETE FROM `creature_template` WHERE `entry` = 3645921;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 3645921;
UPDATE `creature_template` SET `minlevel` = 48, `maxlevel` = 49, `exp` = 0, `HealthModifier` = 1, `DamageModifier` = 1 WHERE `entry` = 3748311;
DELETE FROM `creature` WHERE `id` = 3748311 AND `guid` BETWEEN 3886001 AND 3886008;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3633767, 3641300, 3645486, 3645487, 3645488, 3645886, 3645893, 3645895);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `id` BETWEEN 20 AND 22 AND `entryorguid` IN (44930, 44931, 3633767, 3639974, 3640147, 3641300, 3645486, 3645487, 3645488, 3645851, 3645886, 3645893, 3645895, 3645921, 3748259, 4148319);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (63578, 74763, 75192, 77394, 83883, 84964, 85555, 85593, 89822, 89828);
UPDATE `quest_template_addon` SET `PrevQuestID` = 28251 WHERE `ID` = 28324;
