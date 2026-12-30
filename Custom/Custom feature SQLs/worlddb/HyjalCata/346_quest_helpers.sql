-- Hyjal (map 750): the helpers of five boss quests come when they are called
--
-- 25555 Azralon: the Horn of Cenarius calls Goldrinn and five druids. 25550 King Moltron: the drums call Tortolla. 25776 Sethria: she
-- turns into a dragon at 66 % health, then the signal rocket calls four druids of the talon. 25310 Garnoth: the talisman makes the
-- bearer stronger. 25600 Pyrendius: a portal rune he stands next to douses him.
-- Only together with 345_quest_helper_spells.sql and with the new rows of Spell.dbc and the display tables on the server and in the
-- clients: without them the items stay dead and three creatures have no model.
-- Data: Neltharion's world database; health and damage follow our quest elites of this level. The kill also counts for everybody within
-- 60 yd, because a helper may do more than half of the damage.
-- Can be run again. Works from the next server start. Undo: 346_quest_helpers_revert.sql.

-- The helpers. They leave after three minutes.
DELETE FROM `creature_template` WHERE `entry` IN (3640955, 3640956, 3640999, 3641287, 3641942);
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `type_flags`, `AIName`, `HealthModifier`, `ManaModifier`, `RegenHealth`, `flags_extra`, `VerifiedBuild`) VALUES
(3640955, 'Goldrinn', '', 120, 120, 2, 2233, 1, 1.14286, 1, 1.74389, 2000, 2000, 1, 0, 2048, 10, 4, 'SmartAI', 12, 1, 1, 0, 15595),
(3640956, 'Nordrassil Druid', '', 118, 119, 2, 2233, 1, 1.14286, 0, 1.04481, 2000, 2000, 2, 0, 2048, 7, 0, 'SmartAI', 1, 2, 1, 0, 15595),
(3640999, 'Tortolla', '', 120, 120, 2, 2233, 1, 1, 1, 1.74389, 2000, 2000, 1, 0, 2048, 10, 4, 'SmartAI', 20, 1, 1, 0, 15595),
(3641287, 'Druid of the Talon', '', 117, 117, 2, 2233, 1, 1.14286, 0, 1.04481, 2000, 2000, 2, 0, 2048, 7, 0, 'SmartAI', 1, 2, 1, 0, 15595),
(3641942, 'Twilight Fissure', '', 117, 117, 2, 14, 1, 1.14286, 0, 1, 2000, 2000, 1, 33554432, 0, 10, 0, 'SmartAI', 1, 1, 1, 128, 15595);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3640955, 3640956, 3640999, 3641287, 3641942);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(3640955, 0, 32208, 1, 1, 15595),
(3640956, 0, 31228, 1, 1, 15595),
(3640956, 1, 31229, 1, 1, 15595),
(3640956, 2, 31230, 1, 1, 15595),
(3640956, 3, 31231, 1, 1, 15595),
(3640999, 0, 34372, 1, 1, 15595),
(3641287, 0, 21243, 1, 1, 15595),
(3641287, 1, 21244, 1, 1, 15595),
(3641942, 0, 15294, 1, 1, 15595);
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 3641287;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(3641287, 0, 0, 1, 0, 0, 0, 0);
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (32208, 32367, 34372);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`) VALUES
(32208, 3, 3.75, 2, 0),
(32367, 0.5, 5, 2, 0),
(34372, 1.55, 7, 2, 0);

-- Who comes where.
DELETE FROM `event_scripts` WHERE `id` IN (24583, 24606, 24699);
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(24583, 0, 10, 3640956, 180000, 0, 4255.38, -3342.58, 1019.48, 5.6119),
(24583, 0, 10, 3640956, 180000, 0, 4247.05, -3356.56, 1019.49, 6.03501),
(24583, 0, 10, 3640956, 180000, 0, 4246.78, -3371.48, 1019.93, 0.389091),
(24583, 0, 10, 3640956, 180000, 0, 4254.0, -3385.85, 1019.66, 0.770445),
(24583, 0, 10, 3640956, 180000, 0, 4244.91, -3353.11, 1019.37, 5.98484),
(24583, 5, 10, 3640955, 180000, 0, 4254.47, -3359.22, 1020.84, 6.10518),
(24606, 0, 10, 3640999, 180000, 0, 3853.51, -2767.94, 996.919, 3.27202),
(24699, 0, 10, 3641287, 180000, 0, 3421.9, -2413.07, 989.97, 4.66301),
(24699, 0, 10, 3641287, 180000, 0, 3434.7, -2418.98, 989.97, 4.08968),
(24699, 0, 10, 3641287, 180000, 0, 3443.8, -2432.18, 989.97, 3.31999),
(24699, 0, 10, 3641287, 180000, 0, 3416.2, -2447.6, 982.79, 1.24654);

-- The items cast now; once in three minutes.
UPDATE `item_template` SET `spellid_1` = 75554, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = 180000 WHERE `entry` = 54814;
UPDATE `item_template` SET `spellid_1` = 76421, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = 180000 WHERE `entry` = 55153;
UPDATE `item_template` SET `spellid_1` = 76607, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = 180000 WHERE `entry` = 55179;
UPDATE `item_template` SET `spellid_1` = 77346, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = 180000 WHERE `entry` = 56003;
-- What they do.
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND (`entryorguid` IN (3640955, 3640956, 3640999, 3641287, 3641942, 3641255, 3640845) OR (`entryorguid` IN (3640814, 3640998, 3639726) AND `id` > 0))) OR (`source_type` = 1 AND `entryorguid` BETWEEN 3803092 AND 3803096);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3640955, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 19, 3640814, 70, 0, 0, 0, 0, 0, 0, 'Goldrinn - Just summoned - Attack Azralon'),
(3640955, 0, 1, 2, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Goldrinn - On aggro - Say line 0'),
(3640955, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 24604, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Goldrinn - On aggro - Cast Furious Howl'),
(3640955, 0, 3, 4, 38, 0, 100, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Goldrinn - Azralon is dead - Say line 1'),
(3640955, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 6000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Goldrinn - Azralon is dead - Leave'),
(3640956, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 19, 3640814, 100, 0, 0, 0, 0, 0, 0, 'Nordrassil Druid - Just summoned - Attack the boss'),
(3640956, 0, 1, 0, 0, 0, 100, 0, 500, 2000, 2700, 4200, 0, 0, 11, 9739, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Nordrassil Druid - In combat - Cast Wrath'),
(3640956, 0, 2, 0, 0, 0, 100, 0, 4000, 9000, 15000, 22000, 0, 0, 11, 23380, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Nordrassil Druid - In combat - Cast Moonfire'),
(3640956, 0, 3, 0, 38, 0, 100, 0, 1, 1, 0, 0, 0, 0, 41, 6000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Nordrassil Druid - The boss is dead - Leave'),
(3641287, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 19, 3641255, 100, 0, 0, 0, 0, 0, 0, 'Druid of the Talon - Just summoned - Attack the boss'),
(3641287, 0, 1, 0, 0, 0, 100, 0, 500, 2000, 2700, 4200, 0, 0, 11, 9739, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Druid of the Talon - In combat - Cast Wrath'),
(3641287, 0, 2, 0, 0, 0, 100, 0, 4000, 9000, 15000, 22000, 0, 0, 11, 23380, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Druid of the Talon - In combat - Cast Moonfire'),
(3641287, 0, 3, 0, 38, 0, 100, 0, 1, 1, 0, 0, 0, 0, 41, 6000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Druid of the Talon - The boss is dead - Leave'),
(3641287, 0, 4, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 21, 100, 0, 0, 0, 0, 0, 0, 0, 'Druid of the Talon - Just summoned - Say line 0'),
(3640999, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 19, 3640998, 70, 0, 0, 0, 0, 0, 0, 'Tortolla - Just summoned - Attack King Moltron'),
(3640999, 0, 1, 0, 0, 0, 100, 0, 4000, 10000, 16000, 28000, 0, 0, 11, 80604, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Tortolla - In combat - Cast Crushing Bite'),
(3640999, 0, 2, 0, 0, 0, 100, 0, 1000, 2000, 9000, 12000, 0, 0, 11, 80605, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Tortolla - In combat - Cast Headbutt'),
(3640999, 0, 3, 0, 38, 0, 100, 0, 1, 1, 0, 0, 0, 0, 41, 5000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Tortolla - King Moltron is dead - Leave'),
(3640814, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Azralon the Gatekeeper - On aggro - Say line 0'),
(3640814, 0, 2, 0, 0, 0, 100, 0, 8800, 12900, 22300, 24900, 0, 0, 11, 61163, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Azralon the Gatekeeper - In combat - Cast Fire Nova'),
(3640814, 0, 3, 4, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3640814, 0, 0, 0, 0, 0, 18, 60, 0, 0, 0, 0, 0, 0, 0, 'Azralon the Gatekeeper - On death - Quest credit'),
(3640814, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 3640955, 100, 0, 0, 0, 0, 0, 0, 'Azralon the Gatekeeper - On death - Tell Goldrinn'),
(3640814, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 11, 3640956, 100, 0, 0, 0, 0, 0, 0, 'Azralon the Gatekeeper - On death - Tell the druids'),
(3640998, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3640998, 0, 0, 0, 0, 0, 18, 60, 0, 0, 0, 0, 0, 0, 0, 'King Moltron - On death - Quest credit'),
(3640998, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 3640999, 100, 0, 0, 0, 0, 0, 0, 'King Moltron - On death - Tell Tortolla'),
(3639726, 0, 1, 2, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3639726, 0, 0, 0, 0, 0, 18, 60, 0, 0, 0, 0, 0, 0, 0, 'Garnoth - On death - Quest credit'),
(3639726, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 75554, 0, 0, 0, 0, 0, 18, 60, 0, 0, 0, 0, 0, 0, 0, 'Garnoth - On death - End the talisman'),
(3639726, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 75567, 0, 0, 0, 0, 0, 18, 60, 0, 0, 0, 0, 0, 0, 0, 'Garnoth - On death - End the strength of the talisman'),
(3641255, 0, 0, 1, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sethria - On reset - Back to her elven looks'),
(3641255, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 77355, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sethria - On reset - Remove Dragon Transformation'),
(3641255, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sethria - On reset - Phase 1'),
(3641255, 0, 3, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sethria - On aggro - Say line 0'),
(3641255, 0, 4, 0, 0, 1, 100, 0, 500, 1500, 3000, 4500, 0, 0, 11, 78129, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sethria - In combat (phase 1) - Cast Twilight Bolt'),
(3641255, 0, 5, 0, 0, 0, 100, 0, 5000, 12000, 15000, 20000, 0, 0, 11, 78160, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sethria - In combat - Cast Twilight Fissure'),
(3641255, 0, 6, 7, 2, 1, 100, 1, 1, 66, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sethria - At 66 % health - Phase 2'),
(3641255, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 77355, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sethria - At 66 % health - Cast Dragon Transformation'),
(3641255, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 32367, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sethria - At 66 % health - Turn into a dragon'),
(3641255, 0, 9, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sethria - At 66 % health - Say line 1'),
(3641255, 0, 10, 0, 0, 2, 100, 0, 2000, 5000, 8000, 16000, 0, 0, 11, 78143, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sethria - In combat (phase 2) - Cast Twilight Breath'),
(3641255, 0, 11, 12, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3641255, 0, 0, 0, 0, 0, 18, 60, 0, 0, 0, 0, 0, 0, 0, 'Sethria - On death - Quest credit'),
(3641255, 0, 12, 13, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sethria - On death - Say line 2'),
(3641255, 0, 13, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 11, 3641287, 100, 0, 0, 0, 0, 0, 0, 'Sethria - On death - Tell the druids'),
(3641942, 0, 0, 0, 60, 0, 100, 0, 5000, 5000, 60000, 60000, 0, 0, 11, 78162, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Fissure - After 5 s - Cast Void Blast'),
(3640845, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius - On aggro - Say line 0'),
(3640845, 0, 1, 0, 0, 0, 100, 0, 5000, 8000, 15500, 17800, 0, 0, 11, 18543, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius - In combat - Cast Flame Lash'),
(3640845, 0, 2, 3, 38, 0, 100, 0, 1, 1, 2000, 2000, 0, 0, 11, 76353, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius - A portal rune opens next to him - Cast Portal to the Abyssal Maw'),
(3640845, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius - Portal rune - Say line 2'),
(3640845, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius - Portal rune - Say line 1'),
(3640845, 0, 5, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3640845, 0, 0, 0, 0, 0, 18, 60, 0, 0, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius - On death - Quest credit'),
(3803092, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 3640845, 12, 0, 0, 0, 0, 0, 0, 'Portal Rune - Used - Tell Pyrendius if he stands next to it'),
(3803093, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 3640845, 12, 0, 0, 0, 0, 0, 0, 'Portal Rune - Used - Tell Pyrendius if he stands next to it'),
(3803094, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 3640845, 12, 0, 0, 0, 0, 0, 0, 'Portal Rune - Used - Tell Pyrendius if he stands next to it'),
(3803095, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 3640845, 12, 0, 0, 0, 0, 0, 0, 'Portal Rune - Used - Tell Pyrendius if he stands next to it'),
(3803096, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 3640845, 12, 0, 0, 0, 0, 0, 0, 'Portal Rune - Used - Tell Pyrendius if he stands next to it');
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3641255, 3640845) AND `AIName` = '';
-- Helpers and runes do a part of the work: the kill counts even if the players did less than half of the damage.
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2097152 WHERE `entry` IN (3640814, 3640998, 3641255, 3640845);
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` BETWEEN 3803092 AND 3803096 AND `AIName` = '';

DELETE FROM `creature_text` WHERE `CreatureID` IN (3640955, 3641287, 3640814, 3641255, 3640845);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3640814, 0, 0, 'Feel the fury of Ragnaros!', 14, 0, 100, 0, 0, 0, 0, 0, 'Azralon'),
(3640845, 0, 0, 'Impurity! Your fragile flesh defiles my work.', 12, 0, 100, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius'),
(3640845, 1, 0, 'Water! Here!?', 12, 0, 100, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius'),
(3640845, 1, 1, 'I''ll get you, mortal! And your little wolves too!', 12, 0, 100, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius'),
(3640845, 1, 2, 'Aiiieee!', 12, 0, 100, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius'),
(3640845, 1, 3, 'It ... burns!', 12, 0, 100, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius'),
(3640845, 1, 4, 'This <glub> is not over yet, mortal...', 12, 0, 100, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius'),
(3640845, 2, 0, '%s howls in fury as he is doused by water!', 16, 0, 100, 0, 0, 0, 0, 0, 'Forgemaster Pyrendius'),
(3640955, 0, 0, 'You know nothing of fury, worm!', 14, 0, 100, 0, 0, 0, 0, 0, 'Goldrinn'),
(3640955, 1, 0, 'Let this be a lesson to those who would defile Hyjal.', 12, 0, 100, 0, 0, 0, 0, 0, 'Goldrinn'),
(3641255, 0, 0, 'This is our mountain now, mortal. Begone!', 12, 0, 100, 0, 0, 21681, 0, 0, 'Sethria'),
(3641255, 1, 0, 'You are little more than insects! When I am done with you, I will burn your shrine to the ground!', 12, 0, 100, 0, 0, 21682, 0, 0, 'Sethria'),
(3641255, 2, 0, 'You buy time... but not your lives... my hatchery remains...', 12, 0, 100, 0, 0, 21683, 0, 0, 'Sethria'),
(3641287, 0, 0, 'We''re coming, $n! Keep her occupied while we loop around for an attack.', 12, 0, 100, 0, 0, 0, 0, 0, 'Druid of the Talon');
