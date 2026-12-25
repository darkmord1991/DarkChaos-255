-- Two quests of the Broken Isles; the three Cataclysm raids: size of the bosses, spells that hit too many players or could not be interrupted, the creatures in Maloriak's chambers
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- 39775 Stormforged Grapple Launcher: the core sets the event flag again at every start (spell 191831 names the quest), so the launcher itself now gives the credit when the quest is taken
UPDATE `quest_template_addon` SET `SpecialFlags` = 2 WHERE `ID` = 39775 AND `SpecialFlags` = 0;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 107840 AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107840 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(107840, 0, 0, 0, 19, 0, 100, 0, 39775, 0, 0, 0, 0, 0, 15, 39775, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Stormforged Grapple Launcher - On Quest ''Stormforged Grapple Launcher'' Taken - Quest Credit ''Stormforged Grapple Launcher''');

-- Thrymjaris, Stormheim: her words after Azariah's death came out of Azariah's mouth, who has no such text. Now she speaks herself
UPDATE `smart_scripts` SET `target_type` = 1 WHERE `entryorguid` = 91570 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 1 AND `target_type` = 7;

-- Blackwing Descent: every boss had the combat reach of a player (1.5 yd), so melee stood inside the models and Magmaw could hardly be reached. Values of the original Cataclysm data
UPDATE `creature_model_info` SET `BoundingRadius` = 0.558, `CombatReach` = 18 WHERE `DisplayID` = 32569 AND `CombatReach` = 1.5; -- Onyxia
UPDATE `creature_model_info` SET `BoundingRadius` = 7.5, `CombatReach` = 15 WHERE `DisplayID` = 32679 AND `CombatReach` = 1.5; -- Magmaw
UPDATE `creature_model_info` SET `BoundingRadius` = 3.56457, `CombatReach` = 3.45 WHERE `DisplayID` IN (32684, 32685, 32687, 32688) AND `CombatReach` = 1.5; -- the four golems of the Omnotron Defense System
UPDATE `creature_model_info` SET `BoundingRadius` = 0.62, `CombatReach` = 20 WHERE `DisplayID` = 32716 AND `CombatReach` = 1.5; -- Nefarian
UPDATE `creature_model_info` SET `BoundingRadius` = 1.5, `CombatReach` = 5 WHERE `DisplayID` = 33186 AND `CombatReach` = 1.5; -- Maloriak
UPDATE `creature_model_info` SET `BoundingRadius` = 4, `CombatReach` = 20 WHERE `DisplayID` = 33308 AND `CombatReach` = 1.5; -- Chimaeron
UPDATE `creature_model_info` SET `BoundingRadius` = 2, `CombatReach` = 20 WHERE `DisplayID` = 34547 AND `CombatReach` = 1.5; -- Atramedes

-- Bastion of Twilight: the same for three creatures
UPDATE `creature_model_info` SET `BoundingRadius` = 1.5, `CombatReach` = 12.5 WHERE `DisplayID` = 34825 AND `CombatReach` < 3.5; -- Elementium Monstrosity
UPDATE `creature_model_info` SET `BoundingRadius` = 20.3979, `CombatReach` = 10 WHERE `DisplayID` = 28949 AND `CombatReach` < 1.5; -- Proto-Behemoth
UPDATE `creature_model_info` SET `BoundingRadius` = 0.6324, `CombatReach` = 2.55 WHERE `DisplayID` = 34627 AND `CombatReach` < 1.5; -- Twilight-Shifter

-- Throne of the Four Winds. Lightning Rod (Al'Akir, third phase): one player; now all ten get it, 50,000 a second.
UPDATE `spell_dbc` SET `MaxTargets` = 1 WHERE `ID` = 89668;

-- Bastion of Twilight, trash. Phased Burn: one player; now 125,000 for everybody within 38 yd every 8 s.
UPDATE `spell_dbc` SET `MaxTargets` = 1 WHERE `ID` = 85799;
-- Hungering Shadows: three players; now a stun of 2 s and 25,000 for everybody within 30 yd.
UPDATE `spell_dbc` SET `MaxTargets` = 3 WHERE `ID` = 84856;

-- Blackwing Descent, trash. Constricting Chains: two players; now 70,000 and a root of 5 s for everybody.
UPDATE `spell_dbc` SET `MaxTargets` = 2 WHERE `ID` = 79589;

-- Maloriak. Scorching Blast (400,000) is divided among all who are hit; now each of them takes all of it.
DELETE FROM `spell_custom_attr` WHERE `spell_id` = 77679;
INSERT INTO `spell_custom_attr` (`spell_id`, `attributes`) VALUES (77679, 8);
-- Arcane Storm and Release Aberrations are there to be interrupted; now nothing stops them.
UPDATE `spell_dbc` SET `InterruptFlags` = 9, `ChannelInterruptFlags` = 8, `PreventionType` = 1
WHERE `ID` IN (77896, 77569);

-- Atramedes. Sonar Pulse: four discs. Sonar bombs: five players; now ten bombs of 20,000 every 3 s. Roaring Flame
-- Breath: one player.
UPDATE `spell_dbc` SET `MaxTargets` = 4 WHERE `ID` = 77672;
UPDATE `spell_dbc` SET `MaxTargets` = 5 WHERE `ID` = 92526;
UPDATE `spell_dbc` SET `MaxTargets` = 1 WHERE `ID` = 78207;

-- Nefarian. Onyxia's Electrical Charge every 3 s instead of every second (at 100 charges she kills everybody).
UPDATE `spell_dbc` SET `EffectAuraPeriod_1` = 3000 WHERE `ID` = 78949;
-- Shadowflame Breath: one hit of 35,000 in 1.5 s instead of three.
UPDATE `spell_dbc` SET `EffectAuraPeriod_2` = 1500 WHERE `ID` IN (77826, 94124, 94125);
-- Shadowflame Barrage: four players. Explosive Cinders (heroic): one. Shadowblaze Spark: one place.
UPDATE `spell_dbc` SET `MaxTargets` = 4 WHERE `ID` = 78621;
UPDATE `spell_dbc` SET `MaxTargets` = 1 WHERE `ID` IN (79339, 79813);
-- Blast Nova of the three prototypes: a channel of 40,000 for everybody every 2 s that nobody can interrupt now.
UPDATE `spell_dbc` SET `InterruptFlags` = 9, `ChannelInterruptFlags` = 8, `PreventionType` = 1 WHERE `ID` = 80734;

-- Maloriak (acore_world): the Aberrations and Prime Subjects in the chambers carry Drowned State (77564) in the original.
-- Without it the script finds none of them and he never releases any. It makes the fight longer: 18 Aberrations of
-- 210,000 health, and two Prime Subjects of 7.5 million in the second phase.
DELETE FROM `creature_template_addon` WHERE `entry` IN (41440, 41841);
INSERT INTO `creature_template_addon`
(`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(41440, 0, 0, 0, 0, 0, 0, '77564'),
(41841, 0, 0, 0, 0, 0, 0, '77564');
