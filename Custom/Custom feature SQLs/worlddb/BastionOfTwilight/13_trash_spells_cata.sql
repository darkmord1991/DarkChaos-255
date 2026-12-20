-- The Bastion of Twilight (map 671): 12_trash_smartai.sql's stand-in spells swapped back to the Cata ids, and
-- the rows 12_ left out for want of client rows. Needs 12_ and 13_spell_dbc.sql. Re-runnable.
--
-- * smart_scripts: the 9 trash entries' full sets are rewritten. Same events, timers, targets and 10/25-player
--   flags as 12_; the 13 stand-ins (SMART_ACTION_CUSTOM_CAST at the Cata base points) become plain casts of
--   the Cata spells: Dismantle 84832, Multi-Shot 84836, Dark Pool 84853, Hungering Shadows 84856, Dark
--   Mending 84855, Twist Phase 84838 (one row; 12_'s store-target + two link rows), Flamestrike 93362 / 93383,
--   Lightning Shock 93278 / 93387, Vaporize 93306 / 93389 (one row each; 12_'s link rows dropped), Frost
--   Whirl 93340, Shockwave 93325 / 93386. New: Soul Blade's Blade Barrier 84567 on aggro (nelt_world; the
--   absorb is spell_bot_blade_barrier in bastion_of_twilight.cpp), the Phase-Twister's out-of-combat Twist
--   Phase 84737 channel (cata_world; the combat cast interrupts it), Spike 44765's Chain 83487 (cata_world).
-- * creature_template 50297 Flamestrike: the summon of 93362 / 93383 (8 s), missing here. Cata's template
--   (faction 14, displays 1126 / 11686) in the shape of this port's other stalkers (46364); SmartAI instead of
--   Neltharion's npc_BOT_flamestrike_trigger: passive, casts its burning-ground aura 93363 (-> 93364, the
--   25-player 93384 through 01_'s spelldifficulty row).
-- * conditions (spell implicit targets, cata_world): 84092 -> Halfus (cast by the Storm Rider from
--   boss_halfus_wyrmbreaker.cpp), 84737 -> Invisible Stalker 42098, 83487 -> the four enslaved dragons.
-- * spell_script_names: 84567 spell_bot_blade_barrier.
-- Revert: 13_trash_spells_cata_revert.sql (back to 12_). Generator: BastionOfTwilight/tools/gen_r2_sql.py (round-2 client spell rows, 2026-12-17)

DELETE FROM `creature_template` WHERE `entry` = 50297;
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(50297, 0, 0, 0, 0, 0, 'Flamestrike', '', '', 0, 190, 190, 2, 14, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 1, 33554432, 2048, 0, 0, 10, 1024, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 8320, '', 15595);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 50297;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(50297, 0, 1126, 1, 1, 15595),
(50297, 1, 11686, 1, 1, 15595);

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (44765);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (45261,45264,45265,45266,45267,49817,49821,49825,49826,44765,50297);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(45261, 0, 0, 0, 0, 0, 100, 0, 5000, 5000, 11000, 13000, 0, 0, 11, 78660, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Shadow Knight - In Combat - Cast ''Devastate'''),
(45261, 0, 1, 0, 0, 0, 100, 0, 9000, 9000, 22000, 22000, 0, 0, 11, 84832, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Shadow Knight - In Combat - Cast ''Dismantle'''),
(45261, 0, 2, 0, 2, 0, 100, 1, 0, 20, 0, 0, 0, 0, 11, 84827, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Shadow Knight - Between 0-20% Health - Cast ''Shield Mastery'' (No Repeat)'),
(45264, 0, 0, 0, 0, 0, 100, 0, 0, 800, 2300, 3900, 0, 0, 11, 84837, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Crossfire - In Combat - Cast ''Shoot'' (ranged: combat move)'),
(45264, 0, 1, 0, 0, 0, 100, 0, 8000, 8000, 18900, 19900, 0, 0, 11, 84836, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Crossfire - In Combat - Cast ''Multi-Shot'''),
(45264, 0, 2, 0, 0, 0, 100, 0, 5000, 5000, 22000, 23000, 0, 0, 11, 90488, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Crossfire - In Combat - Cast ''Wyvern Sting'''),
(45264, 0, 3, 0, 2, 0, 100, 1, 0, 50, 0, 0, 0, 0, 11, 36828, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Crossfire - Between 0-50% Health - Cast ''Rapid Fire'' (No Repeat)'),
(45264, 0, 4, 0, 2, 0, 100, 1, 0, 15, 0, 0, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Crossfire - Between 0-15% Health - Flee For Assist (No Repeat)'),
(45265, 0, 0, 0, 0, 0, 100, 0, 3500, 5500, 14600, 17800, 0, 0, 11, 84849, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Soul Blade - In Combat - Cast ''Soul Blade'' (aura not present)'),
(45265, 0, 1, 0, 0, 0, 100, 0, 8000, 8000, 42000, 48000, 0, 0, 11, 84853, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Soul Blade - In Combat - Cast ''Dark Pool'''),
(45265, 0, 2, 0, 4, 0, 100, 1, 0, 0, 0, 0, 0, 0, 11, 84567, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Soul Blade - On Aggro - Cast ''Blade Barrier'' (No Repeat)'),
(45266, 0, 0, 0, 0, 0, 100, 0, 8000, 8000, 17800, 19200, 0, 0, 11, 84856, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Dark Mender - In Combat - Cast ''Hungering Shadows'''),
(45266, 0, 1, 0, 74, 0, 100, 0, 2000, 4000, 15000, 20000, 60, 40, 11, 84855, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Dark Mender - On Friendly Below 60% Health - Cast ''Dark Mending'''),
(45267, 0, 0, 0, 0, 0, 100, 0, 5000, 6000, 14500, 15600, 0, 0, 11, 84838, 1, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Phase-Twister - In Combat - Cast ''Twist Phase'' on a random player (interrupts the channel)'),
(45267, 0, 1, 0, 1, 0, 100, 1, 8000, 8000, 0, 0, 0, 0, 11, 84737, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Phase-Twister - Out of Combat - Channel ''Twist Phase'' on its Invisible Stalker (No Repeat)'),
(49817, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 0, 0, 11, 93336, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Inferno - On Aggro - Cast ''Ward of Combustion'' (No Repeat)'),
(49817, 0, 1, 0, 0, 0, 100, 10, 8000, 8000, 16900, 19800, 0, 0, 11, 93362, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Inferno - In Combat - Cast ''Flamestrike'' (10-player)'),
(49817, 0, 2, 0, 0, 0, 100, 20, 8000, 8000, 16900, 19800, 0, 0, 11, 93383, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Inferno - In Combat - Cast ''Flamestrike'' (25-player)'),
(49821, 0, 0, 0, 0, 0, 100, 10, 3500, 4100, 11300, 13800, 0, 0, 11, 93278, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Zephyr - In Combat - Cast ''Lightning Shock'' (10-player)'),
(49821, 0, 1, 0, 0, 0, 100, 20, 3500, 4100, 11300, 13800, 0, 0, 11, 93387, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Zephyr - In Combat - Cast ''Lightning Shock'' (25-player)'),
(49821, 0, 2, 0, 0, 0, 100, 0, 10500, 10500, 41200, 43500, 0, 0, 11, 93277, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Zephyr - In Combat - Cast ''Rending Gale'' (25-player 93388 via spelldifficulty_dbc)'),
(49821, 0, 3, 0, 0, 0, 100, 10, 8900, 8900, 15600, 16800, 0, 0, 11, 93306, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Zephyr - In Combat - Cast ''Vaporize'' (10-player)'),
(49821, 0, 5, 0, 0, 0, 100, 20, 8900, 8900, 15600, 16800, 0, 0, 11, 93389, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Zephyr - In Combat - Cast ''Vaporize'' (25-player)'),
(49825, 0, 0, 0, 0, 0, 100, 0, 8100, 8200, 19900, 21200, 0, 0, 11, 93340, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Deluge - In Combat - Cast ''Frost Whirl'' (25-player tick 93382 via spelldifficulty_dbc)'),
(49825, 0, 1, 0, 0, 0, 100, 0, 1000, 1000, 54200, 55600, 0, 0, 11, 93335, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Deluge - In Combat - Cast ''Icy Shroud'''),
(49826, 0, 0, 0, 0, 0, 100, 0, 11300, 12600, 38900, 41200, 0, 0, 11, 93327, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Rumbler - In Combat - Cast ''Entomb'' (25-player 93385 via spelldifficulty_dbc)'),
(49826, 0, 1, 0, 0, 0, 100, 10, 5500, 5500, 15600, 17900, 0, 0, 11, 93325, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Rumbler - In Combat - Cast ''Shockwave'' (10-player)'),
(49826, 0, 2, 0, 0, 0, 100, 20, 5500, 5500, 15600, 17900, 0, 0, 11, 93386, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Rumbler - In Combat - Cast ''Shockwave'' (25-player)'),
(44765, 0, 0, 0, 60, 0, 100, 1, 200, 200, 0, 0, 0, 0, 11, 83487, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Spike - On Update - Cast ''Chain'' on its dragon (No Repeat)'),
(50297, 0, 0, 1, 63, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flamestrike - On Just Created - Set Reactstate Passive'),
(50297, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 93363, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Flamestrike - On Link - Cast ''Flamestrike'' (burning ground; 25-player 93384 via spelldifficulty_dbc)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (84092,84737,83487);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 84092, 0, 0, 31, 0, 3, 44600, 0, 0, 0, 0, '', 'Cyclone Winds - Target Halfus Wyrmbreaker'),
(13, 1, 84737, 0, 0, 31, 0, 3, 42098, 0, 0, 0, 0, '', 'Twist Phase - Target Invisible Stalker'),
(13, 1, 83487, 0, 0, 31, 0, 3, 44645, 0, 0, 0, 0, '', 'Chain - Target Nether Scion'),
(13, 1, 83487, 0, 1, 31, 0, 3, 44652, 0, 0, 0, 0, '', 'Chain - Target Slate Dragon'),
(13, 1, 83487, 0, 2, 31, 0, 3, 44650, 0, 0, 0, 0, '', 'Chain - Target Storm Rider'),
(13, 1, 83487, 0, 3, 31, 0, 3, 44797, 0, 0, 0, 0, '', 'Chain - Target Time Warden');

DELETE FROM `spell_script_names` WHERE `spell_id` = 84567 AND `ScriptName` = 'spell_bot_blade_barrier';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(84567, 'spell_bot_blade_barrier');
