-- Scenario Theramore's Fall, Horde (map 999), 1 to 3 players, level 230. Run it once against the world database; a second run gives
-- the same rows. Needs the server build with the second set of scenarios. Undo: 03_theramores_fall_horde_revert.sql.

-- Pandaria 190-230: server rows of the MoP spells the zone imports name (zones 999): 3 spells.
--
-- spell_dbc: MoP Classic 5.5.4 data in the 3.3.5 layout (rules in the generator's docstring, every mapping case in
-- tools/out/spells_report.md). The same rows go into Custom/CSV DBC/Spell.csv and Spell.dbc: the client needs those
-- (staged in K:/tmp/pandaria_step2/spells/stage with the new cast-time / duration / summon / icon rows; the server
-- needs the new SpellCastTimes, SpellDuration and SummonProperties rows in its DBC folder too, before this file is
-- applied: without them those casts are instant, those auras end at once, those summons fail).
-- spell_target_position: the 5.4.8 rows of the DEST_DB effects (0).
-- zones: 999

DELETE FROM `spell_dbc` WHERE `ID` IN (84368,114683,948200);
INSERT INTO `spell_dbc` (`ID`, `Category`, `DispelType`, `Mechanic`, `Attributes`, `AttributesEx`, `AttributesEx2`, `AttributesEx3`, `AttributesEx4`, `AttributesEx5`, `AttributesEx6`, `AttributesEx7`, `ShapeshiftMask`, `unk_320_2`, `ShapeshiftExclude`, `unk_320_3`, `Targets`, `TargetCreatureType`, `RequiresSpellFocus`, `FacingCasterFlags`, `CasterAuraState`, `TargetAuraState`, `ExcludeCasterAuraState`, `ExcludeTargetAuraState`, `CasterAuraSpell`, `TargetAuraSpell`, `ExcludeCasterAuraSpell`, `ExcludeTargetAuraSpell`, `CastingTimeIndex`, `RecoveryTime`, `CategoryRecoveryTime`, `InterruptFlags`, `AuraInterruptFlags`, `ChannelInterruptFlags`, `ProcTypeMask`, `ProcChance`, `ProcCharges`, `MaxLevel`, `BaseLevel`, `SpellLevel`, `DurationIndex`, `PowerType`, `ManaCost`, `ManaCostPerLevel`, `ManaPerSecond`, `ManaPerSecondPerLevel`, `RangeIndex`, `Speed`, `ModalNextSpell`, `CumulativeAura`, `Totem_1`, `Totem_2`, `Reagent_1`, `Reagent_2`, `Reagent_3`, `Reagent_4`, `Reagent_5`, `Reagent_6`, `Reagent_7`, `Reagent_8`, `ReagentCount_1`, `ReagentCount_2`, `ReagentCount_3`, `ReagentCount_4`, `ReagentCount_5`, `ReagentCount_6`, `ReagentCount_7`, `ReagentCount_8`, `EquippedItemClass`, `EquippedItemSubclass`, `EquippedItemInvTypes`, `Effect_1`, `Effect_2`, `Effect_3`, `EffectDieSides_1`, `EffectDieSides_2`, `EffectDieSides_3`, `EffectRealPointsPerLevel_1`, `EffectRealPointsPerLevel_2`, `EffectRealPointsPerLevel_3`, `EffectBasePoints_1`, `EffectBasePoints_2`, `EffectBasePoints_3`, `EffectMechanic_1`, `EffectMechanic_2`, `EffectMechanic_3`, `ImplicitTargetA_1`, `ImplicitTargetA_2`, `ImplicitTargetA_3`, `ImplicitTargetB_1`, `ImplicitTargetB_2`, `ImplicitTargetB_3`, `EffectRadiusIndex_1`, `EffectRadiusIndex_2`, `EffectRadiusIndex_3`, `EffectAura_1`, `EffectAura_2`, `EffectAura_3`, `EffectAuraPeriod_1`, `EffectAuraPeriod_2`, `EffectAuraPeriod_3`, `EffectMultipleValue_1`, `EffectMultipleValue_2`, `EffectMultipleValue_3`, `EffectChainTargets_1`, `EffectChainTargets_2`, `EffectChainTargets_3`, `EffectItemType_1`, `EffectItemType_2`, `EffectItemType_3`, `EffectMiscValue_1`, `EffectMiscValue_2`, `EffectMiscValue_3`, `EffectMiscValueB_1`, `EffectMiscValueB_2`, `EffectMiscValueB_3`, `EffectTriggerSpell_1`, `EffectTriggerSpell_2`, `EffectTriggerSpell_3`, `EffectPointsPerCombo_1`, `EffectPointsPerCombo_2`, `EffectPointsPerCombo_3`, `EffectSpellClassMaskA_1`, `EffectSpellClassMaskA_2`, `EffectSpellClassMaskA_3`, `EffectSpellClassMaskB_1`, `EffectSpellClassMaskB_2`, `EffectSpellClassMaskB_3`, `EffectSpellClassMaskC_1`, `EffectSpellClassMaskC_2`, `EffectSpellClassMaskC_3`, `SpellVisualID_1`, `SpellVisualID_2`, `SpellIconID`, `ActiveIconID`, `SpellPriority`, `Name_Lang_enUS`, `Name_Lang_enGB`, `Name_Lang_koKR`, `Name_Lang_frFR`, `Name_Lang_deDE`, `Name_Lang_enCN`, `Name_Lang_zhCN`, `Name_Lang_enTW`, `Name_Lang_zhTW`, `Name_Lang_esES`, `Name_Lang_esMX`, `Name_Lang_ruRU`, `Name_Lang_ptPT`, `Name_Lang_ptBR`, `Name_Lang_itIT`, `Name_Lang_Unk`, `Name_Lang_Mask`, `NameSubtext_Lang_enUS`, `NameSubtext_Lang_enGB`, `NameSubtext_Lang_koKR`, `NameSubtext_Lang_frFR`, `NameSubtext_Lang_deDE`, `NameSubtext_Lang_enCN`, `NameSubtext_Lang_zhCN`, `NameSubtext_Lang_enTW`, `NameSubtext_Lang_zhTW`, `NameSubtext_Lang_esES`, `NameSubtext_Lang_esMX`, `NameSubtext_Lang_ruRU`, `NameSubtext_Lang_ptPT`, `NameSubtext_Lang_ptBR`, `NameSubtext_Lang_itIT`, `NameSubtext_Lang_Unk`, `NameSubtext_Lang_Mask`, `Description_Lang_enUS`, `Description_Lang_enGB`, `Description_Lang_koKR`, `Description_Lang_frFR`, `Description_Lang_deDE`, `Description_Lang_enCN`, `Description_Lang_zhCN`, `Description_Lang_enTW`, `Description_Lang_zhTW`, `Description_Lang_esES`, `Description_Lang_esMX`, `Description_Lang_ruRU`, `Description_Lang_ptPT`, `Description_Lang_ptBR`, `Description_Lang_itIT`, `Description_Lang_Unk`, `Description_Lang_Mask`, `AuraDescription_Lang_enUS`, `AuraDescription_Lang_enGB`, `AuraDescription_Lang_koKR`, `AuraDescription_Lang_frFR`, `AuraDescription_Lang_deDE`, `AuraDescription_Lang_enCN`, `AuraDescription_Lang_zhCN`, `AuraDescription_Lang_enTW`, `AuraDescription_Lang_zhTW`, `AuraDescription_Lang_esES`, `AuraDescription_Lang_esMX`, `AuraDescription_Lang_ruRU`, `AuraDescription_Lang_ptPT`, `AuraDescription_Lang_ptBR`, `AuraDescription_Lang_itIT`, `AuraDescription_Lang_Unk`, `AuraDescription_Lang_Mask`, `ManaCostPct`, `StartRecoveryCategory`, `StartRecoveryTime`, `MaxTargetLevel`, `SpellClassSet`, `SpellClassMask_1`, `SpellClassMask_2`, `SpellClassMask_3`, `MaxTargets`, `DefenseType`, `PreventionType`, `StanceBarOrder`, `EffectChainAmplitude_1`, `EffectChainAmplitude_2`, `EffectChainAmplitude_3`, `MinFactionID`, `MinReputation`, `RequiredAuraVision`, `RequiredTotemCategoryID_1`, `RequiredTotemCategoryID_2`, `RequiredAreasID`, `SchoolMask`, `RuneCostID`, `SpellMissileID`, `PowerDisplayID`, `EffectBonusMultiplier_1`, `EffectBonusMultiplier_2`, `EffectBonusMultiplier_3`, `SpellDescriptionVariableID`, `SpellDifficultyID`) VALUES
(84368,0,0,0,67109120,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,101,0,0,0,0,21,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1507,0,552005,0,0,'Arcane Shackles','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0),
(114683,0,0,0,262144,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,19,0,0,15,0,0,0,101,0,0,20,20,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,2,0,0,1,0,0,0,0,0,8075,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,536870912,0,0,0,0,0,0,0,7749,0,2294,0,0,'Arcane Blast','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,0,133,1500,0,0,0,0,0,0,1,1,0,1,1,0,0,0,0,0,0,0,64,0,0,0,1,0,0,0,0),
(948200,0,1,0,65536,136,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,16,0,0,15,0,0,0,101,0,0,20,20,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,2,0,0,1,0,0,0,0,0,8075,0,0,0,0,0,22,0,0,15,0,0,13,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,965,0,122,0,0,'Arcane Explosion','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,0,0,1500,0,0,0,0,0,0,1,1,0,1,0,0,0,0,0,0,0,0,64,0,0,0,1,0,0,0,0);

-- Scenario Theramore's Fall (Horde) (map 999): creature_model_info of the displays 03_ uses that have none here (36 rows, the 5.4.8
-- dump's). New displays are rows of this stage's CreatureDisplayInfo.dbc: the server skips them until it is deployed.

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (34551,40220,40236,40275,40278,40288,40304,40312,40318,40319,40320,40325,40326,40327,40328,40341,40342,40343,40344,40345,40349,40350,40352,40588,40589,40682,40683,40684,40685,40899,40900,40901,40902,40925,43581,43582);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`, `VerifiedBuild`) VALUES
(34551,0.306,1.5,0,0,18414),
(40220,0.306,1.5,0,0,18414),
(40236,2,1.5,0,0,18414),
(40275,0.306,1.5,0,0,18414),
(40278,0.3817,1.65,0,0,18414),
(40288,5.525,2.6,2,0,18414),
(40304,0.383,1.5,0,0,18414),
(40312,0.3366,1.65,0,0,18414),
(40318,0.4092,1.65,0,0,18414),
(40319,0.372,1.5,0,0,18414),
(40320,0.4092,1.65,0,0,18414),
(40325,0.3366,1.65,0,0,18414),
(40326,0.306,1.5,0,0,18414),
(40327,0.306,1.5,0,0,18414),
(40328,0.306,1.5,0,0,18414),
(40341,0.306,1.5,0,0,18414),
(40342,0.306,1.5,0,0,18414),
(40343,0.306,1.5,0,0,18414),
(40344,0.306,1.5,0,0,18414),
(40345,0.306,1.5,0,0,18414),
(40349,0.208,1.5,1,0,18414),
(40350,0.208,1.5,1,0,18414),
(40352,0.2288,1.65,1,0,18414),
(40588,0.3366,1.65,0,0,18414),
(40589,0.3366,1.65,0,0,18414),
(40682,0.306,1.5,0,0,18414),
(40683,0.306,1.5,0,0,18414),
(40684,0.306,1.5,0,0,18414),
(40685,0.306,1.5,0,0,18414),
(40899,0.208,1.5,1,0,18414),
(40900,0.208,1.5,1,0,18414),
(40901,0.208,1.5,1,0,18414),
(40902,0.208,1.5,1,0,18414),
(40925,0.306,1.5,0,0,18414),
(43581,0.3672,1.8,0,0,18414),
(43582,0.3672,1.8,0,0,18414);

-- Scenario Theramore's Fall (Horde) (map 999): creature and gameobject templates
--
-- 30 creature templates of the 5.4.8 dump: what is spawned on the map and what its scripts and spells summon.
-- Not written: 58792 (the wreck of a tank: the tank itself lies there); 59566 (live with the Alliance's side (tfa));
--   64688 (flames on the ships: the instance script sets a ship on fire when its powder has blown up); 64709 (embers
--   of the same flames); 65571 (live with the Alliance's side (tfa)); 65801 (a bunny that counts kills); 68216 (a
--   bunny that counts kills). Live already, not touched: none.
-- Levels: bosses 232, elites 231, the rest 230. Health is a multiple of a same-level player P(L) = 13134 + (L - 80)
--   * 515 and is made for three players without tank and healer; the instance script lowers it for one or two
--   (pandaria_scenario.cpp). Damage per swing as a share of P. Both through tools/pandaria_band.py modifiers(), exp
--   2:
--   Theramore Footman 2.5 x / 1.3 %, Baldruc 60 x / 5.5 %, Theramore Gryphon 14 x / 3 %, Big Bessa 60 x / 6 %,
--   Hedric Evencane 90 x / 6 %, Theramore Officer 9 x / 3 %, 7th Fleet Marine 2.5 x / 1.4 %, 7th Fleet Sailor 2.5 x
--   / 1 %, 7th Fleet Squallshaper 4 x / 1.2 %, Squallshaper Lanara 26 x / 3.5 %, Captain Tellern 30 x / 4.5 %,
--   Captain Dashing 30 x / 4.5 %, Theramore Marksman 2.5 x / 1.1 %, Theramore Faithful 3 x / 1 %, Theramore Arcanist
--   3.5 x / 1 %, Knight of Theramore 10 x / 3 %.
-- ScriptName: 6 names of the C++ port (src/server/scripts/DC/Pandaria/Scenarios).
-- Displays: 36 are new DBC rows; a creature without a valid display does not spawn, so the DBC goes in first.
-- 1 MoP displays map to DC displays with the same model and textures; DisplayScale keeps MoP's size: 45390 -> 1149.
-- Gameobjects: 1 templates; not written: 211293 (the closed gates of the city, two of them at its far ends: no
--   client has the model, and nothing of the scenario is behind them); live already: 3769 (Potbelly Stove); 3799
--   (Cozy Fire); 3800 (Cozy Fire); 4087 (Anvil); 4088 (Anvil); 4089 (Anvil); 4090 (Forge); 22602 (Cozy Fire); 22603
--   (Cozy Fire); 22604 (Cozy Fire); 22605 (Cozy Fire); 22606 (Cozy Fire); 22772 (Cozy Fire); 22773 (Cozy Fire);
--   22774 (Cozy Fire); 22775 (Cozy Fire); 22776 (Cozy Fire); 22777 (Cozy Fire); 22783 (Wooden Chair); 22803 (Wooden
--   Chair); 22804 (Wooden Chair); 22806 (Wooden Chair); 22811 (Wooden Chair); 22812 (Wooden Chair); 22813 (Wooden
--   Chair); 23013 (Wooden Chair); 23014 (Wooden Chair); 23015 (Wooden Chair); 36979 (Wooden Chair); 36980 (Wooden
--   Chair); 36981 (Wooden Chair); 36982 (Wooden Chair); 36983 (High Back Chair); 36984 (High Back Chair); 36985
--   (High Back Chair); 36986 (High Back Chair); 36987 (High Back Chair); 36988 (High Back Chair); 36989 (High Back
--   Chair); 36996 (Wooden Chair); 36997 (Wooden Chair); 36998 (Wooden Chair); 123244 (Anvil); 148540 (Wooden Chair);
--   148544 (Wooden Chair); 148547 (Wooden Chair); 148549 (Wooden Chair); 148550 (Wooden Chair); 148551 (Wooden
--   Chair); 148554 (Wooden Chair); 148556 (Wooden Chair); 148557 (Wooden Chair); 148567 (Wooden Chair); 169264
--   (Wooden Chair); 169265 (Wooden Chair); 169266 (Wooden Chair); 169267 (Wooden Chair); 169268 (Wooden Chair);
--   169269 (Wooden Chair); 169270 (Wooden Chair); 169271 (Wooden Chair); 169272 (Wooden Chair); 169273 (Wooden
--   Chair); 169274 (Wooden Chair); 169275 (Wooden Chair); 169276 (Wooden Chair); 169277 (Wooden Chair); 169278
--   (Wooden Chair); 169279 (Wooden Chair); 169280 (Wooden Chair); 169281 (Wooden Chair); 169282 (Wooden Chair);
--   169283 (Wooden Chair); 169284 (Wooden Chair); 169285 (Wooden Chair); 169287 (Wooden Chair); 169288 (Wooden
--   Chair); 169289 (Wooden Chair); 169290 (Wooden Chair); 169291 (Wooden Chair); 169292 (Wooden Chair); 169293
--   (Wooden Chair); 177164 (Portcullis); 177165 (Portcullis); 177494 (Wooden Chair); 177495 (Wooden Chair); 177496
--   (Wooden Chair); 177497 (Wooden Chair); 177498 (Wooden Chair); 177499 (Wooden Chair); 177500 (Wooden Chair);
--   177501 (Wooden Chair); 177502 (Wooden Chair); 177503 (Wooden Chair); 177504 (Wooden Chair); 177928 (Onyxia's
--   Gate); 180049 (Mug 01).
-- 872200 is a copy of 58870: the quest giver outside.

DELETE FROM `creature_template` WHERE `entry` IN (58612,58665,58765,58777,58782,58787,58788,58816,58840,58870,58877,58878,58912,58913,58914,58929,58934,58939,58948,59088,59089,59317,59595,59596,59654,64560,64564,64565,65232,872200);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(58612,0,0,0,0,0,'Theramore Footman',NULL,NULL,0,230,230,2,14,0,1,1.14286,1,1,20,0,0,0.2434,2000,2000,1,1,1,0,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,0.9168,1,1,1,0,0,1,0,0,'npc_tfh_soldier',18414),
(58665,0,0,0,0,0,'Rig This Powder Barrel!',NULL,NULL,0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,33555200,0,0,0,10,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_tfh_friend',18414),
(58765,0,0,0,0,0,'Blastmaster Sparkfuse',NULL,NULL,0,230,230,2,35,0,1,1.14286,1,1,20,1,0,1,2000,2000,1,1,1,768,0,0,0,7,2097224,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_tfh_friend',18414),
(58777,0,0,0,0,0,'Baldruc','Gryphon Master',NULL,0,231,231,2,14,0,1,1.14286,1,1,20,1,0,1.0063,2000,2000,1,1,2,0,0,0,0,7,2149582920,0,0,0,0,0,0,0,'',0,1,22.0049,1,1,1,0,0,1,-286,0,'npc_tf_storm_caller',18414),
(58782,0,0,0,0,0,'Theramore Gryphon',NULL,NULL,0,230,230,2,14,0,1,1.14286,1,1,20,0,0,0.5617,2000,2000,1,1,1,0,0,0,0,1,0,0,0,0,0,0,0,0,'',0,1,5.1342,1,1,1,0,0,1,0,0,'npc_tfh_soldier',18414),
(58787,0,0,0,0,0,'Big Bessa','Captain Stormwall''s Tank',NULL,0,231,231,2,14,0,1,1.14286,1,1,20,1,0,1.1238,2000,2000,1,1,1,0,0,0,0,9,2149613640,0,0,0,0,0,0,0,'',0,1,22.0049,1,1,1,0,0,1,-361,0,'npc_tf_war_engine',18414),
(58788,0,0,0,0,0,'Unmanned Tank',NULL,NULL,0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,768,0,0,0,9,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_tfh_friend',18414),
(58816,0,0,0,0,0,'Thalen Songweaver','Horde Spy',NULL,0,230,230,2,35,1,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,8,768,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_tfh_friend',18414),
(58840,0,0,0,0,0,'Hedric Evencane','Captain of the Guard',NULL,0,232,232,2,14,0,1,1.14286,1,1,20,1,0,1.1243,2000,2000,1,1,1,0,0,0,0,7,2149580872,0,0,0,0,0,0,0,'',0,1,33.009,1,1,1,0,0,1,-361,0,'npc_tfh_hedric_evencane',18414),
(58870,0,0,0,0,0,'Captain Drok','The Sea Wolf',NULL,0,230,230,2,35,1,1,1.14286,1,1,20,1,0,1,2000,2000,1,1,1,768,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_tfh_friend',18414),
(58877,0,0,0,0,0,'Sea Wolf Marine',NULL,NULL,0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,768,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,0,'npc_tfh_friend',18414),
(58878,0,0,0,0,0,'Sergeant Brond',NULL,NULL,0,230,230,2,35,0,1,1.14286,1,1,20,1,0,1,2000,2000,1,1,1,768,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,0,'npc_tfh_friend',18414),
(58912,0,0,0,0,0,'Slaughtered Footman',NULL,NULL,0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,33555200,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,0,'',18414),
(58913,0,0,0,0,0,'Theramore Officer',NULL,NULL,0,231,231,2,14,0,1,1.14286,1,1,20,1,0,0.5619,2000,2000,1,1,1,0,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,3.3007,1,1,1,0,0,1,0,0,'npc_tfh_soldier',18414),
(58914,0,0,0,0,0,'Slaughtered Officer',NULL,NULL,0,230,230,2,35,0,1,1.14286,1,1,20,1,0,1,2000,2000,1,1,1,33555200,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,0,'',18414),
(58929,0,0,0,0,0,'7th Fleet Marine',NULL,NULL,0,230,230,2,14,0,1,1.14286,1,1,20,0,0,0.2621,2000,2000,1,1,1,0,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,0.9168,1,1,1,0,0,1,0,0,'npc_tfh_soldier',18414),
(58934,0,0,0,0,0,'7th Fleet Sailor',NULL,NULL,0,230,230,2,14,0,1,1.14286,1,1,20,0,0,0.1872,2000,2000,1,1,4,0,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,0.9168,1,1,1,0,0,1,0,0,'npc_tfh_soldier',18414),
(58939,0,0,0,0,0,'7th Fleet Squallshaper',NULL,NULL,0,230,230,2,14,0,1,1.14286,1,1,20,0,0,0.2195,2000,2000,1,1,2,0,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1.4669,1,1,1,0,0,1,0,0,'npc_tfh_soldier',18414),
(58948,0,0,0,0,0,'Squallshaper Lanara','Storm Maven',NULL,0,231,231,2,14,0,1,1.14286,1,1,20,1,0,0.6404,2000,2000,1,1,2,0,0,0,0,7,2097224,0,0,0,0,0,0,0,'',0,1,9.5355,1,1,1,0,0,1,-286,0,'npc_tfh_captain',18414),
(59088,0,0,0,0,0,'Captain Tellern',NULL,NULL,0,231,231,2,14,0,1,1.14286,1,1,20,1,0,0.8429,2000,2000,1,1,1,0,0,0,0,7,2097224,0,0,0,0,0,0,0,'',0,1,11.0025,1,1,1,0,0,1,-286,0,'npc_tfh_captain',18414),
(59089,0,0,0,0,0,'Captain Dashing',NULL,NULL,0,231,231,2,14,0,1,1.14286,1,1,20,1,0,0.8429,2000,2000,1,1,1,0,0,0,0,7,2097224,0,0,0,0,0,0,0,'',0,1,11.0025,1,1,1,0,0,1,-286,0,'npc_tfh_captain',18414),
(59317,0,0,0,0,0,'Theramore Marksman',NULL,NULL,0,230,230,2,14,0,1,1.14286,1,1,20,0,0,0.2059,2000,2000,1,1,4,0,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,0.9168,1,1,1,0,0,1,0,0,'npc_tfh_soldier',18414),
(59595,0,0,0,0,0,'Theramore Faithful',NULL,NULL,0,230,230,2,14,0,1,1.14286,1,1,20,0,0,0.1829,2000,2000,1,1,2,0,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1.1002,1,1,1,0,0,1,0,0,'npc_tfh_soldier',18414),
(59596,0,0,0,0,0,'Theramore Arcanist',NULL,NULL,0,230,230,2,14,0,1,1.14286,1,1,20,0,0,0.1829,2000,2000,1,1,2,0,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1.2836,1,1,1,0,0,1,0,0,'npc_tfh_soldier',18414),
(59654,0,0,0,0,0,'Knight of Theramore',NULL,NULL,0,231,231,2,14,0,1,1.14286,1,1,20,1,0,0.5489,2000,2000,1,1,2,0,0,0,0,7,2048,0,0,0,0,0,0,0,'',0,1,3.6675,1,1,1,0,0,1,0,0,'npc_tfh_soldier',18414),
(64560,0,0,0,0,0,'Lady Jaina Proudmoore','Ruler of Theramore',NULL,0,230,230,2,35,0,1,1.14286,1,1,20,1,0,1,2000,2000,1,1,2,768,0,0,0,7,2097228,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_tfh_friend',18414),
(64564,0,0,0,0,0,'Rhonin','Leader of the Kirin Tor',NULL,0,230,230,2,35,0,1,1.14286,1,1,20,1,0,1,2000,2000,1,1,2,768,0,0,0,7,2097228,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_tfh_friend',18414),
(64565,0,0,0,0,0,'Kalecgos','Aspect of Magic',NULL,0,230,230,2,35,0,1,1.14286,1,1,20,1,0,1,2000,2000,1,1,2,768,0,0,0,2,2097228,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_tfh_friend',18414),
(65232,0,0,0,0,0,'Krenk Choplimb','Field Surgeon',NULL,0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,768,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,0,'npc_tfh_friend',18414),
(872200,0,0,0,0,0,'Captain Drok','The Sea Wolf',NULL,0,230,230,2,1735,3,1,1.14286,1,1,20,1,0,1,2000,2000,1,1,1,33536,0,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,0,'',18414);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (58612,58665,58765,58777,58782,58787,58788,58816,58840,58870,58877,58878,58912,58913,58914,58929,58934,58939,58948,59088,59089,59317,59595,59596,59654,64560,64564,64565,65232,872200);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(58612,0,40220,1,1,18414),
(58665,0,40236,1,1,18414),
(58765,0,40275,1,1,18414),
(58777,0,40278,1,1,18414),
(58782,0,1149,0.9,1,18414),
(58787,0,25341,1,1,18414),
(58788,0,40288,1,1,18414),
(58816,0,40304,1,1,18414),
(58840,0,40312,1,1,18414),
(58870,0,40318,1,1,18414),
(58877,0,40319,1,1,18414),
(58878,0,40320,1,1,18414),
(58912,0,40220,1,1,18414),
(58913,0,40325,1,1,18414),
(58914,0,40325,1,1,18414),
(58914,1,40326,1,1,18414),
(58914,2,40327,1,1,18414),
(58914,3,40328,1,1,18414),
(58929,0,40341,1,1,18414),
(58934,0,40342,1,1,18414),
(58934,1,40343,1,1,18414),
(58934,2,40344,1,1,18414),
(58934,3,40345,1,1,18414),
(58939,0,40349,1,1,18414),
(58939,1,40350,1,1,18414),
(58948,0,40352,1,1,18414),
(59088,0,40588,1,1,18414),
(59089,0,40589,1,1,18414),
(59317,0,40682,1,1,18414),
(59317,1,40683,1,1,18414),
(59317,2,40684,1,1,18414),
(59317,3,40685,1,1,18414),
(59595,0,40899,1,1,18414),
(59595,1,40900,1,1,18414),
(59596,0,40901,1,1,18414),
(59596,1,40902,1,1,18414),
(59654,0,40925,1,1,18414),
(64560,0,30863,1,1,18414),
(64564,0,43581,1,1,18414),
(64565,0,43582,1,1,18414),
(65232,0,34551,1,1,18414),
(872200,0,40318,1,1,18414);

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (58612,58665,58765,58777,58782,58787,58788,58816,58840,58870,58877,58878,58912,58913,58914,58929,58934,58939,58948,59088,59089,59317,59595,59596,59654,64560,64564,64565,65232,872200);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(58612,1,1,0,0,NULL,NULL,NULL),
(58665,1,1,0,0,NULL,NULL,NULL),
(58765,1,1,0,0,NULL,NULL,NULL),
(58777,1,1,0,0,NULL,NULL,NULL),
(58782,1,1,0,0,NULL,NULL,NULL),
(58787,1,1,0,0,NULL,NULL,NULL),
(58788,1,1,0,0,NULL,NULL,NULL),
(58816,1,1,0,0,NULL,NULL,NULL),
(58840,1,1,0,0,NULL,NULL,NULL),
(58870,1,1,0,0,NULL,NULL,NULL),
(58877,1,1,0,0,NULL,NULL,NULL),
(58878,1,1,0,0,NULL,NULL,NULL),
(58912,1,1,0,0,NULL,NULL,NULL),
(58913,1,1,0,0,NULL,NULL,NULL),
(58914,1,1,0,0,NULL,NULL,NULL),
(58929,1,1,0,0,NULL,NULL,NULL),
(58934,1,1,0,0,NULL,NULL,NULL),
(58939,1,1,0,0,NULL,NULL,NULL),
(58948,1,1,0,0,NULL,NULL,NULL),
(59088,1,1,0,0,NULL,NULL,NULL),
(59089,1,1,0,0,NULL,NULL,NULL),
(59317,1,1,0,0,NULL,NULL,NULL),
(59595,1,1,0,0,NULL,NULL,NULL),
(59596,1,1,0,0,NULL,NULL,NULL),
(59654,1,1,0,0,NULL,NULL,NULL),
(64560,1,1,0,0,NULL,NULL,NULL),
(64564,1,1,0,0,NULL,NULL,NULL),
(64565,1,1,0,0,NULL,NULL,NULL),
(65232,1,1,0,0,NULL,NULL,NULL),
(872200,1,1,0,0,NULL,NULL,NULL);

DELETE FROM `creature_template_addon` WHERE `entry` IN (58612,58665,58765,58777,58782,58787,58788,58816,58840,58870,58877,58878,58912,58913,58914,58929,58934,58939,58948,59088,59089,59317,59595,59596,59654,64560,64564,64565,65232,872200);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(58612,0,0,0,1,0,0,NULL),
(58665,0,0,0,1,0,0,NULL),
(58765,0,0,0,1,0,0,NULL),
(58777,0,17697,33554432,1,0,0,NULL),
(58782,0,0,33554432,1,0,0,NULL),
(58787,0,0,0,1,0,0,NULL),
(58788,0,0,0,1,0,0,NULL),
(58816,0,0,0,1,0,0,'84368'),
(58840,0,0,0,1,0,0,NULL),
(58870,0,0,0,0,0,0,NULL),
(58877,0,0,0,1,0,0,NULL),
(58878,0,0,0,1,0,0,NULL),
(58912,0,0,0,1,0,0,'29266'),
(58913,0,0,0,1,0,0,NULL),
(58914,0,0,0,1,0,0,'29266'),
(58929,0,0,0,0,0,0,NULL),
(58934,0,0,0,1,0,0,NULL),
(58939,0,0,0,1,0,0,NULL),
(58948,0,0,0,1,0,0,NULL),
(59088,0,0,0,0,0,0,NULL),
(59089,0,0,0,0,0,0,NULL),
(59317,0,0,0,2,0,0,NULL),
(59595,0,2410,0,1,0,0,NULL),
(59596,0,2410,0,1,0,0,NULL),
(59654,0,8469,0,1,0,0,NULL),
(64560,0,0,0,256,0,0,NULL),
(64564,0,0,0,0,0,0,NULL),
(64565,0,0,0,0,0,0,NULL),
(65232,0,0,0,1,0,0,NULL),
(872200,0,0,0,0,0,0,NULL);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (58612,58665,58765,58777,58782,58787,58788,58816,58840,58870,58877,58878,58912,58913,58914,58929,58934,58939,58948,59088,59089,59317,59595,59596,59654,64560,64564,64565,65232,872200);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(58612,1,1899,1984,2551,18414),
(58765,1,4994,2081,0,18414),
(58777,1,62032,0,0,18414),
(58840,1,80132,0,0,18414),
(58870,1,46957,0,0,18414),
(58877,1,12290,0,2550,18414),
(58878,1,13625,13625,2550,18414),
(58912,1,1899,1984,2551,18414),
(58913,1,33180,0,2551,18414),
(58914,1,33180,0,2551,18414),
(58929,1,1899,79347,2551,18414),
(58934,1,1897,0,6886,18414),
(58939,1,11588,0,6230,18414),
(58948,1,49935,79712,6230,18414),
(59088,1,80130,80131,2551,18414),
(59089,1,61620,0,2551,18414),
(59317,1,1896,0,2551,18414),
(59595,1,12591,0,0,18414),
(59596,1,13751,0,0,18414),
(59654,1,86540,9607,0,18414),
(64560,1,2177,12869,0,18414),
(64564,1,42139,0,0,18414),
(65232,1,2827,0,0,18414),
(872200,1,46957,0,0,18414);

DELETE FROM `gameobject_template` WHERE `entry` IN (215852);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(215852,5,4395,'Portal to Orgrimmar','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',18414);

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (215852);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(215852,1735,0,0,0,0,0,0,0);

-- Scenario Theramore's Fall (Horde) (map 999): creature and gameobject spawns
--
-- Needs 03_. GUID = the dump's GUID + 3,200,000 (3742694-3743400 and 3735003-3735118), free on 2026-12-31 in
--   creature, creature_addon, gameobject and gameobject_addon; the Comment keeps the dump's GUID. spawnMask 1 (a
--   scenario has one difficulty; the dump's is MoP's 4096).
-- 331 creature spawns of 491, 102 gameobject spawns of 104. Not spawned: Theramore Footman (58612) x 25, 7th Fleet
--   Sailor (58934) x 12, Theramore Marksman (59317) x 55, Crackling Flames (64688) x 62, Theramore Embers Bunny
--   (64709) x 6.
-- Object rotation: sin and cos of half the orientation, the dump's own four values only for a tilted object (the
--   others are missing or stale there, and this server sends them to the client while its collision follows the
--   orientation).
-- Left out: 55 marksmen on the watch towers (no way leads up there, nobody without a bow could end the fight) and 37
--   footmen and sailors of the nine thickest groups.
-- The flames on the ships (64688, 64709) are not spawned: the instance script sets a ship on fire when its powder
--   has blown up.

DELETE FROM `creature` WHERE `map` = 999 AND `guid` IN (3742694,3742695,3742697,3742698,3742699,3742700,3742701,3742702,3742703,3742704,3742705,3742706,3742707,3742708,3742709,3742710,3742711,3742712,3742713,3742714,3742715,3742716,3742717,3742719,3742720,3742721,3742722,3742723,3742724,3742726,3742727,3742728,3742729,3742730,3742731,3742732,3742733,3742734,3742735,3742736,3742737,3742738,3742739,3742740,3742741,3742742,3742743,3742744,3742746,3742747,3742748,3742749,3742750,3742751,3742752,3742755,3742757,3742758,3742759,3742760,3742761,3742762,3742763,3742764,3742765,3742766,3742767,3742768,3742769,3742770,3742771,3742772,3742774,3742775,3742776,3742777,3742778,3742779,3742780,3742781,3742783,3742784,3742785,3742787,3742788,3742790,3742791,3742792,3742794,3742795,3742796,3742798,3742800,3742801,3742802,3742803,3742809,3742872,3742873,3742875,3742876,3742877,3742882,3742885,3742886,3742887,3742889,3742890,3742891,3742892,3742893,3742894,3742895,3742896,3742897,3742898,3742899,3742900,3742901,3742902,3742903,3742904,3742905,3742906,3742907,3742908,3742909,3742910,3742912,3742913,3742914,3742917,3742918,3742919,3742920,3742921,3742922,3742924,3742925,3742926,3742927,3742933,3742934,3742935,3742936,3742937,3742938,3742940,3742941,3742942,3742943,3742944,3742945,3742946,3742947,3742951,3742952,3742955,3742956,3742958,3742960,3742961,3742962,3742964,3742965,3742966,3742967,3742973,3742977,3742980,3742981,3742984,3742988,3742990,3742992,3742993,3742994,3742995,3742996,3742997,3742998,3742999,3743001,3743003,3743004,3743006,3743007,3743008,3743011,3743012,3743013,3743014,3743016,3743017,3743018,3743020,3743021,3743022,3743023,3743024,3743025,3743026,3743027,3743028,3743029,3743030,3743031,3743032,3743033,3743042,3743048,3743053,3743057,3743058,3743070,3743071,3743073,3743101,3743103,3743105,3743106,3743108,3743109,3743110,3743113,3743114,3743117,3743121,3743122,3743125,3743143,3743145,3743146,3743151,3743159,3743160,3743161,3743162,3743172,3743178,3743187,3743189,3743190,3743199,3743200,3743203,3743209,3743210,3743212,3743215,3743216,3743217,3743218,3743219,3743221,3743222,3743223,3743224,3743225,3743227,3743228,3743229,3743231,3743232,3743235,3743236,3743237,3743239,3743240,3743245,3743248,3743251,3743252,3743253,3743254,3743256,3743259,3743267,3743268,3743269,3743270,3743272,3743273,3743283,3743288,3743289,3743290,3743291,3743293,3743297,3743307,3743318,3743319,3743321,3743322,3743323,3743325,3743326,3743328,3743331,3743333,3743335,3743336,3743337,3743338,3743340,3743341,3743345,3743347,3743352,3743353,3743357,3743358,3743359,3743360,3743361,3743366,3743371,3743372,3743373,3743380,3743386,3743388,3743391,3743392,3743393,3743395,3743397,3743398,3743399,3743400) AND `id` IN (58612,58665,58765,58777,58782,58787,58788,58816,58840,58870,58877,58878,58912,58913,58914,58929,58934,58939,58948,59088,59089,59317,59595,59596,59654,64560,64564,64565,65232);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(3742694,65232,999,17130,17130,1,1,1,-3820.03,-4795.48,11.4457,0.350549,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542694'),
(3742695,58877,999,17130,17130,1,1,1,-3805.5,-4774.33,7.4912,2.35619,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542695'),
(3742697,58877,999,17130,17130,1,1,1,-3806.79,-4773.09,7.4912,2.32129,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542697'),
(3742698,58877,999,17130,17130,1,1,1,-3796.32,-4766.87,7.49995,3.87463,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542698'),
(3742699,58912,999,17130,17130,1,1,1,-3871.14,-4717.3,8.80826,1.11701,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542699'),
(3742700,58877,999,17130,17130,1,1,1,-3817.62,-4758.65,4.05006,2.67035,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542700'),
(3742701,58870,999,17130,17130,1,1,1,-3794.68,-4769.59,7.50275,3.94444,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542701'),
(3742702,58912,999,17130,17130,1,1,1,-3861.96,-4723.64,8.8978,6.0912,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542702'),
(3742703,58948,999,17130,17130,1,1,1,-3906.73,-4758.04,13.5215,2.53073,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542703'),
(3742704,58912,999,17130,17130,1,1,1,-3828.37,-4753.92,3.68737,5.84685,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542704'),
(3742705,59088,999,17130,17130,1,1,1,-3914.1,-4679.64,13.1005,0.767945,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542705'),
(3742706,58912,999,17130,17130,1,1,1,-3830.04,-4759.52,3.76717,5.16617,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542706'),
(3742707,58877,999,17130,17130,1,1,1,-3791.94,-4771.26,7.50177,3.97935,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542707'),
(3742708,58877,999,17130,17130,1,1,1,-3821.77,-4806.04,12.6325,0.942478,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542708'),
(3742709,58877,999,17130,17130,1,1,1,-3822.37,-4769.27,4.17612,2.02458,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542709'),
(3742710,58934,999,17130,17130,1,1,1,-3907.96,-4755.76,13.6107,4.64258,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542710'),
(3742711,58934,999,17130,17130,1,1,1,-3909.56,-4757.7,13.4845,0.331613,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542711'),
(3742712,58765,999,17130,17130,1,1,1,-3876.13,-4590,8.74628,3.94444,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542712'),
(3742713,58665,999,17130,17130,1,1,0,-3907.83,-4753.79,13.6682,5.46288,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542713'),
(3742714,58912,999,17130,17130,1,1,1,-3800.9,-4660.36,8.5963,3.42085,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542714'),
(3742715,58929,999,17130,17130,1,1,1,-3929.63,-4779.36,7.76489,4.01736,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542715'),
(3742716,58929,999,17130,17130,1,1,1,-3923.88,-4754.52,13.1191,2.44346,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542716'),
(3742717,58912,999,17130,17130,1,1,1,-3812.51,-4666.55,8.64066,0.820305,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542717'),
(3742719,58929,999,17130,17130,1,1,1,-3940.03,-4774.45,17.8182,5.0091,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542719'),
(3742720,58934,999,17130,17130,1,1,1,-3939.71,-4775.94,0.526271,5.18363,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542720'),
(3742721,58934,999,17130,17130,1,1,1,-3923.21,-4673.52,0.526277,5.14872,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542721'),
(3742722,58929,999,17130,17130,1,1,1,-3898.53,-4659.91,7.84817,3.92699,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542722'),
(3742723,58939,999,17130,17130,1,1,1,-3910.82,-4670.5,7.84847,5.35816,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542723'),
(3742724,58929,999,17130,17130,1,1,1,-3894.7,-4656.74,13.6558,2.74017,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542724'),
(3742726,58934,999,17130,17130,1,1,1,-3937.34,-4776.78,0.526272,3.33358,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542726'),
(3742727,58934,999,17130,17130,1,1,1,-3939.32,-4776.86,17.9282,1.8326,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542727'),
(3742728,58934,999,17130,17130,1,1,1,-3910.29,-4673.44,7.84824,1.23918,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542728'),
(3742729,58934,999,17130,17130,1,1,1,-3908.29,-4671.6,7.84938,3.31613,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542729'),
(3742730,58929,999,17130,17130,1,1,1,-3922.68,-4674.99,0.526277,1.8326,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542730'),
(3742731,58665,999,17130,17130,1,1,0,-3921.81,-4679.49,17.7321,5.37561,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542731'),
(3742732,58929,999,17130,17130,1,1,1,-3925.91,-4690.43,7.84776,0.750492,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542732'),
(3742733,58934,999,17130,17130,1,1,1,-3897.36,-4656.9,13.5946,0.802851,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542733'),
(3742734,58934,999,17130,17130,1,1,1,-3897.18,-4654.23,13.6656,5.07891,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542734'),
(3742735,58934,999,17130,17130,1,1,1,-3930.04,-4684.8,18.926,5.46288,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542735'),
(3742736,58912,999,17130,17130,1,1,1,-3881.12,-4598.27,8.79415,5.75959,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542736'),
(3742737,58913,999,17130,17130,1,1,1,-3784.26,-4608.11,10.9632,2.45932,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542737'),
(3742738,58877,999,17130,17130,1,1,1,-3869.64,-4588.34,9.02033,0.541052,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542738'),
(3742739,58612,999,17130,17130,1,1,1,-3784.93,-4604.89,10.9648,4.22365,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542739'),
(3742740,59317,999,17130,17130,1,1,1,-3793.03,-4602.67,45.969,1.00577,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542740'),
(3742741,58612,999,17130,17130,1,1,1,-3787.26,-4605.09,10.9644,5.39048,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542741'),
(3742742,58912,999,17130,17130,1,1,1,-3874.11,-4595.16,8.75877,4.60767,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542742'),
(3742743,58877,999,17130,17130,1,1,1,-3870.14,-4593.49,8.73079,0.10472,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542743'),
(3742744,58612,999,17130,17130,1,1,1,-3787.41,-4608.64,10.9632,0.904486,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542744'),
(3742746,58877,999,17130,17130,1,1,1,-3882.88,-4580.12,8.72366,1.46608,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542746'),
(3742747,58914,999,17130,17130,1,1,1,-3883.93,-4587.57,8.75034,5.0091,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542747'),
(3742748,58877,999,17130,17130,1,1,1,-3878.85,-4587.71,8.74523,3.735,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542748'),
(3742749,58877,999,17130,17130,1,1,1,-3876.9,-4580.99,9.09502,0.680678,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542749'),
(3742750,58878,999,17130,17130,1,1,1,-3874.48,-4585.79,8.719,0.767945,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542750'),
(3742751,58912,999,17130,17130,1,1,1,-3889.87,-4588.52,8.76659,3.05433,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542751'),
(3742752,58912,999,17130,17130,1,1,1,-3881.45,-4573.59,8.9924,4.53786,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542752'),
(3742755,58934,999,17130,17130,1,1,1,-3941.73,-4627.75,7.76479,3.82375,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542755'),
(3742757,58929,999,17130,17130,1,1,1,-3942.94,-4612.51,13.112,4.0041,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542757'),
(3742758,58929,999,17130,17130,1,1,1,-3944.31,-4615.62,0.526279,6.02139,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542758'),
(3742759,58929,999,17130,17130,1,1,1,-3961.04,-4643.36,7.84824,0.401426,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542759'),
(3742760,58934,999,17130,17130,1,1,1,-3966.04,-4642.52,20.0382,1.58825,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542760'),
(3742761,58934,999,17130,17130,1,1,1,-3957.06,-4643.21,7.84771,2.70526,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542761'),
(3742762,58934,999,17130,17130,1,1,1,-3958.47,-4640.59,7.84804,4.5204,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542762'),
(3742763,58929,999,17130,17130,1,1,1,-3970.43,-4576.91,7.84822,3.90351,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542763'),
(3742764,58934,999,17130,17130,1,1,1,-3966.35,-4640.34,19.3737,4.97419,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542764'),
(3742765,58929,999,17130,17130,1,1,1,-3963.44,-4576.44,13.523,1.69297,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542765'),
(3742766,58939,999,17130,17130,1,1,1,-3963.8,-4573.34,13.6449,4.81711,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542766'),
(3742767,58665,999,17130,17130,1,1,0,-3954.05,-4633.54,17.7077,4.97663,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542767'),
(3742768,58929,999,17130,17130,1,1,1,-3987.49,-4598.35,0.365705,4.12988,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542768'),
(3742769,58929,999,17130,17130,1,1,1,-3984.38,-4595.08,13.135,5.06145,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542769'),
(3742770,58929,999,17130,17130,1,1,1,-3990.75,-4600.01,0.367525,3.71883,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542770'),
(3742771,58665,999,17130,17130,1,1,0,-3987.94,-4599.69,17.6869,5.5676,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542771'),
(3742772,58934,999,17130,17130,1,1,1,-3983.58,-4596.99,13.0832,1.98968,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542772'),
(3742774,58929,999,17130,17130,1,1,1,-3982.35,-4586.45,7.84854,3.89208,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542774'),
(3742775,58612,999,17130,17130,1,1,1,-3959.41,-4680.21,7.72175,0.772116,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542775'),
(3742776,58934,999,17130,17130,1,1,1,-3996.23,-4596.66,18.098,2.04204,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542776'),
(3742777,58934,999,17130,17130,1,1,1,-3997.25,-4594.48,18.035,5.11381,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542777'),
(3742778,58929,999,17130,17130,1,1,1,-3919.09,-4765.92,7.76621,4.39321,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542778'),
(3742779,58612,999,17130,17130,1,1,1,-4009.03,-4706.7,4.54162,5.53095,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542779'),
(3742780,58612,999,17130,17130,1,1,1,-4006.88,-4704.48,4.45076,5.44593,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542780'),
(3742781,58929,999,17130,17130,1,1,1,-4005.32,-4747.6,0.526281,0.977384,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542781'),
(3742783,58934,999,17130,17130,1,1,1,-4004.21,-4745.92,0.526281,4.11898,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542783'),
(3742784,58939,999,17130,17130,1,1,1,-4019.92,-4739.52,7.76575,1.00844,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542784'),
(3742785,58929,999,17130,17130,1,1,1,-3987.85,-4764.57,7.84587,3.75246,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542785'),
(3742787,58934,999,17130,17130,1,1,1,-3989.45,-4765.75,7.847,0.645772,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542787'),
(3742788,58934,999,17130,17130,1,1,1,-3940.23,-4778.86,0.526271,0.959931,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542788'),
(3742790,58665,999,17130,17130,1,1,0,-4008.68,-4754.33,13.1484,5.63741,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542790'),
(3742791,58934,999,17130,17130,1,1,1,-3947.06,-4791.46,7.84581,2.37365,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542791'),
(3742792,58934,999,17130,17130,1,1,1,-4016.88,-4745.04,13.2033,0.056187,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542792'),
(3742794,58934,999,17130,17130,1,1,1,-3950.62,-4789.84,7.84495,6.16101,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542794'),
(3742795,58934,999,17130,17130,1,1,1,-3947.86,-4788.9,7.84708,4.18879,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542795'),
(3742796,58934,999,17130,17130,1,1,1,-4018.5,-4741.62,0.526275,2.19912,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542796'),
(3742798,58612,999,17130,17130,1,1,1,-3900.11,-4499.69,13.1706,2.22816,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542798'),
(3742800,58913,999,17130,17130,1,1,1,-3903.32,-4498.96,13.1707,0.463827,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542800'),
(3742801,58612,999,17130,17130,1,1,1,-3899.34,-4497.48,13.1705,3.39499,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542801'),
(3742802,64564,999,17130,17130,1,1,1,-3748.12,-4443.34,30.6348,1.93092,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542802'),
(3742803,64565,999,17130,17130,1,1,0,-3750.29,-4441.21,30.6348,5.94746,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542803'),
(3742809,58777,999,17130,17130,1,1,1,-3799.26,-4512.04,11.625,3.89208,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542809'),
(3742872,58782,999,17130,17130,1,1,0,-3792.22,-4512.77,11.625,4.10152,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542872'),
(3742873,58612,999,17130,17130,1,1,1,-3902.51,-4495.88,13.1701,5.19218,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542873'),
(3742875,58782,999,17130,17130,1,1,0,-3799.93,-4504.65,11.63,4.10152,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542875'),
(3742876,64560,999,17130,17130,1,1,1,-3747.74,-4440.75,30.6348,3.9466,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542876'),
(3742877,59595,999,17130,17130,1,1,1,-3812.49,-4524.45,9.35031,3.90623,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542877'),
(3742882,59317,999,17130,17130,1,1,1,-3892.26,-4491.46,48.1763,4.98912,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542882'),
(3742885,58612,999,17130,17130,1,1,1,-3741.23,-4528.68,11.9802,0.424261,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542885'),
(3742886,58612,999,17130,17130,1,1,1,-3810.98,-4457.83,12.7781,4.65941,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542886'),
(3742887,58612,999,17130,17130,1,1,1,-3812.87,-4460.74,12.7781,4.65895,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542887'),
(3742889,59596,999,17130,17130,1,1,1,-3812.76,-4458.74,12.7655,4.65872,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542889'),
(3742890,59317,999,17130,17130,1,1,1,-3740.14,-4528.87,35.9776,3.60048,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542890'),
(3742891,59595,999,17130,17130,1,1,1,-3732.97,-4556.03,11.9803,0.404619,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542891'),
(3742892,58612,999,17130,17130,1,1,1,-3730.84,-4547.23,11.9803,0.369598,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542892'),
(3742893,58612,999,17130,17130,1,1,1,-3729.27,-4556.92,4.82586,2.85334,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542893'),
(3742894,58612,999,17130,17130,1,1,1,-3724.42,-4521.24,11.9802,5.16819,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542894'),
(3742895,58612,999,17130,17130,1,1,1,-3717.98,-4545.19,25.9037,0.455587,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542895'),
(3742896,58612,999,17130,17130,1,1,1,-3720.3,-4525.71,25.9037,3.58852,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542896'),
(3742897,59596,999,17130,17130,1,1,1,-3718.59,-4522.71,25.9037,3.60535,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542897'),
(3742898,58612,999,17130,17130,1,1,1,-3727.81,-4554.37,11.9803,0.672749,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542898'),
(3742899,58612,999,17130,17130,1,1,1,-3720.55,-4540.63,25.9037,0.325186,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542899'),
(3742900,59595,999,17130,17130,1,1,1,-3717.75,-4542.23,10.4812,0.525534,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542900'),
(3742901,59596,999,17130,17130,1,1,1,-3721.46,-4543.96,25.9036,0.503467,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542901'),
(3742902,58612,999,17130,17130,1,1,1,-3716.59,-4538.37,10.4812,0.418077,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542902'),
(3742903,58612,999,17130,17130,1,1,1,-3717.68,-4542.22,25.9037,0.325186,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542903'),
(3742904,58913,999,17130,17130,1,1,1,-3729.14,-4551.08,11.9803,0.456611,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542904'),
(3742905,58612,999,17130,17130,1,1,1,-3728.32,-4553.03,4.82586,2.83431,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542905'),
(3742906,58612,999,17130,17130,1,1,1,-3722.19,-4521.55,25.9037,3.63136,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542906'),
(3742907,58612,999,17130,17130,1,1,1,-3714.26,-4544.08,10.4812,0.573165,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542907'),
(3742908,59596,999,17130,17130,1,1,1,-3807.88,-4399.33,11.5905,3.10602,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542908'),
(3742909,59317,999,17130,17130,1,1,1,-3807.93,-4397.59,11.9118,3.10601,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542909'),
(3742910,59317,999,17130,17130,1,1,1,-3808.05,-4401.06,12.0383,3.10601,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542910'),
(3742912,59317,999,17130,17130,1,1,1,-3810.99,-4399.22,12.0056,3.10601,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542912'),
(3742913,59654,999,17130,17130,1,1,1,-3808.4,-4409.28,12.6093,4.21396,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542913'),
(3742914,59654,999,17130,17130,1,1,1,-3806.4,-4410.01,12.5939,4.14046,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542914'),
(3742917,59317,999,17130,17130,1,1,1,-3723.1,-4414.79,26.434,0.863083,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542917'),
(3742918,59596,999,17130,17130,1,1,1,-3726.62,-4411.44,26.4954,0.777427,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542918'),
(3742919,59317,999,17130,17130,1,1,1,-3722.97,-4409.62,25.2969,0.460213,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542919'),
(3742920,59595,999,17130,17130,1,1,1,-3720.73,-4417.49,26.4074,0.739775,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542920'),
(3742921,58913,999,17130,17130,1,1,1,-3717.8,-4410.05,24.1487,1.02862,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542921'),
(3742922,59317,999,17130,17130,1,1,1,-3718.06,-4414.68,25.1711,1.28725,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542922'),
(3742924,58612,999,17130,17130,1,1,1,-3720.29,-4406.49,23.7819,1.01063,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542924'),
(3742925,58913,999,17130,17130,1,1,1,-3710.72,-4395.28,18.4536,1.07831,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542925'),
(3742926,58612,999,17130,17130,1,1,1,-3712.47,-4395.04,18.999,1.06085,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542926'),
(3742927,58612,999,17130,17130,1,1,1,-3710.07,-4397.35,18.8108,1.2262,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542927'),
(3742933,58788,999,17130,17130,1,1,0,-3728.96,-4326.44,10.5077,3.16806,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542933'),
(3742934,58612,999,17130,17130,1,1,1,-3715.18,-4342.73,10.6842,1.82753,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542934'),
(3742935,58788,999,17130,17130,1,1,0,-3791.8,-4297.25,9.34021,0.541052,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542935'),
(3742936,58788,999,17130,17130,1,1,0,-3736.83,-4286.5,8.77179,3.77403,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542936'),
(3742937,58612,999,17130,17130,1,1,1,-3715.02,-4339.39,10.6842,1.99828,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542937'),
(3742938,59317,999,17130,17130,1,1,1,-3694.08,-4321.12,25.5763,2.35089,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542938'),
(3742940,59654,999,17130,17130,1,1,1,-3671.65,-4425.78,11.2674,4.65787,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542940'),
(3742941,58840,999,17130,17130,1,1,1,-3732.19,-4549.4,27.1975,0.418879,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542941'),
(3742942,59654,999,17130,17130,1,1,1,-3673.64,-4425.43,11.2669,4.65793,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542942'),
(3742943,59595,999,17130,17130,1,1,1,-3643.93,-4416.21,9.96144,2.93701,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542943'),
(3742944,58612,999,17130,17130,1,1,1,-3642,-4416.7,9.92371,2.86013,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542944'),
(3742945,59317,999,17130,17130,1,1,1,-3645.3,-4417.72,10.049,2.91411,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542945'),
(3742946,58612,999,17130,17130,1,1,1,-3644.53,-4414.35,10.1332,2.90758,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542946'),
(3742947,59317,999,17130,17130,1,1,1,-3595.56,-4427.16,27.368,3.89666,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542947'),
(3742951,59317,999,17130,17130,1,1,1,-3667.65,-4510.26,10.1595,1.56682,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542951'),
(3742952,59317,999,17130,17130,1,1,1,-3669.65,-4510.1,10.3445,1.56676,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542952'),
(3742955,59317,999,17130,17130,1,1,1,-3683.56,-4525.94,10.7417,0.544782,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542955'),
(3742956,58612,999,17130,17130,1,1,1,-3671.64,-4507.02,10.3797,1.56682,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542956'),
(3742958,58612,999,17130,17130,1,1,1,-3674.87,-4499.96,10.7549,2.13333,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542958'),
(3742960,58612,999,17130,17130,1,1,1,-3703.93,-4558.55,25.9037,3.58852,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542960'),
(3742961,58816,999,17130,17130,1,1,0,-3725.61,-4555.95,4.82586,2.86957,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542961'),
(3742962,58612,999,17130,17130,1,1,1,-3704.75,-4560.6,11.9802,1.9767,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542962'),
(3742964,58612,999,17130,17130,1,1,1,-3705.81,-4554.38,25.9037,3.63136,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542964'),
(3742965,59596,999,17130,17130,1,1,1,-3702.4,-4555.45,25.9037,3.65657,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542965'),
(3742966,58612,999,17130,17130,1,1,1,-3721.6,-4569.2,11.9802,0.428883,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542966'),
(3742967,59317,999,17130,17130,1,1,1,-3723.11,-4569.64,35.9625,0.467452,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542967'),
(3742973,58929,999,17130,17130,1,1,1,-3917.39,-4754.78,13.3048,3.10148,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542973'),
(3742977,58929,999,17130,17130,1,1,1,-3932.94,-4783.32,7.76638,4.02932,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542977'),
(3742980,58929,999,17130,17130,1,1,1,-3930.36,-4780.25,7.76489,4.02,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542980'),
(3742981,59317,999,17130,17130,1,1,1,-3787.66,-4612.15,45.9694,2.77913,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542981'),
(3742984,58929,999,17130,17130,1,1,1,-3937.72,-4606.41,13.2221,1.48456,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542984'),
(3742988,58929,999,17130,17130,1,1,1,-3975.49,-4585.21,0.488729,4.11622,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542988'),
(3742990,58929,999,17130,17130,1,1,1,-3978.4,-4589.82,0.442953,3.86213,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542990'),
(3742992,58612,999,17130,17130,1,1,1,-3968.36,-4689.09,5.16385,0.793373,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542992'),
(3742993,58612,999,17130,17130,1,1,1,-3966.43,-4682.85,6.3707,0.793581,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542993'),
(3742994,59089,999,17130,17130,1,1,1,-4089.94,-4537.42,13.0923,5.07756,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542994'),
(3742995,58612,999,17130,17130,1,1,1,-4012.91,-4703.58,4.8274,2.36865,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542995'),
(3742996,58612,999,17130,17130,1,1,1,-4020.2,-4694.9,5.12591,2.53753,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542996'),
(3742997,58612,999,17130,17130,1,1,1,-3965.61,-4534.02,9.07233,0.396874,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 542997'),
(3742998,58934,999,17130,17130,1,1,1,-4013.94,-4735.99,13.0745,5.57975,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542998'),
(3742999,58939,999,17130,17130,1,1,1,-4022.18,-4743.1,7.76504,1.00846,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 542999'),
(3743001,58934,999,17130,17130,1,1,1,-4010.04,-4744.43,13.1226,4.17137,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543001'),
(3743003,58612,999,17130,17130,1,1,1,-3963.93,-4523.1,8.79355,0.761386,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543003'),
(3743004,59317,999,17130,17130,1,1,1,-3904.56,-4498.53,48.1763,1.70875,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543004'),
(3743006,58665,999,17130,17130,1,1,0,-4076.49,-4511.3,13.6639,5.5676,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543006'),
(3743007,58934,999,17130,17130,1,1,1,-4081.72,-4535.93,13.0066,0.003274,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543007'),
(3743008,58929,999,17130,17130,1,1,1,-4079.29,-4517.6,7.8482,3.9968,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543008'),
(3743011,58929,999,17130,17130,1,1,1,-4075.41,-4521.31,7.84819,3.82227,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543011'),
(3743012,58934,999,17130,17130,1,1,1,-4085.01,-4536.79,13.0353,3.67634,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543012'),
(3743013,58934,999,17130,17130,1,1,1,-4083.24,-4523.15,0.526275,2.35619,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543013'),
(3743014,58934,999,17130,17130,1,1,1,-4081.64,-4510.56,13.4745,4.55531,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543014'),
(3743016,58934,999,17130,17130,1,1,1,-4079.74,-4512.96,13.5165,2.89725,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543016'),
(3743017,58934,999,17130,17130,1,1,1,-4093.25,-4529.43,7.84824,6.19592,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543017'),
(3743018,58934,999,17130,17130,1,1,1,-4098,-4551.21,7.84747,2.37365,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543018'),
(3743020,58934,999,17130,17130,1,1,1,-4098.79,-4548.66,7.84773,4.18879,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543020'),
(3743021,58934,999,17130,17130,1,1,1,-4088.93,-4538.77,0.526281,2.53073,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543021'),
(3743022,58934,999,17130,17130,1,1,1,-4086.21,-4522.09,0.526277,0.10472,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543022'),
(3743023,58934,999,17130,17130,1,1,1,-4084.2,-4512.43,13.3176,6.26573,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543023'),
(3743024,58934,999,17130,17130,1,1,1,-4089.49,-4530.42,7.84853,2.6529,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543024'),
(3743025,58934,999,17130,17130,1,1,1,-4104.21,-4547.99,18.8216,4.18879,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543025'),
(3743026,58934,999,17130,17130,1,1,1,-4101.55,-4549.59,7.84796,6.16101,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543026'),
(3743027,58934,999,17130,17130,1,1,1,-4101.08,-4537.19,0.526275,5.39307,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543027'),
(3743028,58934,999,17130,17130,1,1,1,-4106.97,-4548.93,19.1265,6.16101,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543028'),
(3743029,58934,999,17130,17130,1,1,1,-4097.52,-4538.81,0.526276,3.12414,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543029'),
(3743030,58934,999,17130,17130,1,1,1,-4104.67,-4540.02,18.1602,5.70723,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543030'),
(3743031,58934,999,17130,17130,1,1,1,-4103.42,-4550.54,18.9926,2.37365,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543031'),
(3743032,58934,999,17130,17130,1,1,1,-4102.63,-4541.12,18.0666,2.70526,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543032'),
(3743033,58934,999,17130,17130,1,1,1,-4100.69,-4540.51,0.526274,1.06465,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543033'),
(3743042,58612,999,17130,17130,1,1,1,-3819.1,-4511.41,10.979,3.77025,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543042'),
(3743048,58913,999,17130,17130,1,1,1,-3831.08,-4525.9,10.0661,3.84959,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543048'),
(3743053,59596,999,17130,17130,1,1,1,-3813.92,-4543.08,10.3812,3.97064,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543053'),
(3743057,59595,999,17130,17130,1,1,1,-3812.98,-4509.65,11.1491,4.07607,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543057'),
(3743058,58612,999,17130,17130,1,1,1,-3812.79,-4547.67,10.2463,3.95737,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543058'),
(3743070,59595,999,17130,17130,1,1,1,-3745.32,-4503.01,13.0751,3.37963,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543070'),
(3743071,59596,999,17130,17130,1,1,1,-3744.38,-4506.9,12.7334,3.37983,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543071'),
(3743073,59317,999,17130,17130,1,1,1,-3739.26,-4528.43,35.9777,3.60048,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543073'),
(3743101,58612,999,17130,17130,1,1,1,-3715.66,-4341.49,10.6842,5.22946,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543101'),
(3743103,58913,999,17130,17130,1,1,1,-3678.61,-4387.02,10.4464,0.521359,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543103'),
(3743105,58612,999,17130,17130,1,1,1,-3681.14,-4386.47,10.6055,0.494698,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543105'),
(3743106,59317,999,17130,17130,1,1,1,-3700.41,-4314.73,20.1785,2.35089,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543106'),
(3743108,58612,999,17130,17130,1,1,1,-3679.41,-4389.47,10.5728,0.486146,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543108'),
(3743109,58612,999,17130,17130,1,1,1,-3672.91,-4404.01,10.7372,4.74417,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543109'),
(3743110,59317,999,17130,17130,1,1,1,-3674.73,-4401.06,10.7322,4.74411,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543110'),
(3743113,58612,999,17130,17130,1,1,1,-3685.83,-4480.84,11.7242,0.626964,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543113'),
(3743114,59595,999,17130,17130,1,1,1,-3687.01,-4479.22,11.8268,0.627553,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543114'),
(3743117,58612,999,17130,17130,1,1,1,-3688.63,-4480.4,11.8575,0.625754,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543117'),
(3743121,59317,999,17130,17130,1,1,1,-3685.39,-4478.05,11.7579,0.628657,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543121'),
(3743122,58612,999,17130,17130,1,1,1,-3678.75,-4527.43,10.3605,0.52608,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543122'),
(3743125,59317,999,17130,17130,1,1,1,-3704.02,-4560,35.9712,3.60921,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543125'),
(3743143,58877,999,17130,17130,1,1,1,-3884,-4610.27,8.86274,3.83972,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543143'),
(3743145,58877,999,17130,17130,1,1,1,-3892.31,-4602.21,8.83593,3.9619,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543145'),
(3743146,59317,999,17130,17130,1,1,1,-3790.47,-4611.08,45.9695,2.77931,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543146'),
(3743151,59596,999,17130,17130,1,1,1,-3770.98,-4512.35,12.2926,3.30797,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543151'),
(3743159,59317,999,17130,17130,1,1,1,-3723.42,-4569.8,35.955,0.467452,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543159'),
(3743160,59654,999,17130,17130,1,1,1,-3775.87,-4509.12,12.3864,0.165864,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543160'),
(3743161,59595,999,17130,17130,1,1,1,-3771.64,-4508.41,12.5805,3.30793,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543161'),
(3743162,59654,999,17130,17130,1,1,1,-3774.93,-4513.01,12.0701,3.30802,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543162'),
(3743172,59317,999,17130,17130,1,1,1,-3722.97,-4520.38,35.9785,3.60052,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543172'),
(3743178,59317,999,17130,17130,1,1,1,-3711.31,-4539.1,10.3843,2.9538,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543178'),
(3743187,58612,999,17130,17130,1,1,1,-3669.65,-4505.21,10.2918,4.72184,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543187'),
(3743189,59595,999,17130,17130,1,1,1,-3669.64,-4507.21,10.3176,4.70859,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543189'),
(3743190,59317,999,17130,17130,1,1,1,-3667.65,-4507.21,10.2864,4.71859,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543190'),
(3743199,59317,999,17130,17130,1,1,1,-3661.45,-4415.58,10.7077,6.07499,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543199'),
(3743200,59595,999,17130,17130,1,1,1,-3652.66,-4414.4,10.2952,6.0786,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543200'),
(3743203,58612,999,17130,17130,1,1,1,-3661.3,-4412.12,10.7511,6.0762,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543203'),
(3743209,58929,999,17130,17130,1,1,1,-3917.47,-4770.09,13.0617,2.94844,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543209'),
(3743210,58929,999,17130,17130,1,1,1,-3921.08,-4759.8,7.76486,5.52047,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543210'),
(3743212,59317,999,17130,17130,1,1,1,-3792.21,-4608.87,45.9687,2.0102,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543212'),
(3743215,58934,999,17130,17130,1,1,1,-3934.4,-4619.99,7.76491,4.30372,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543215'),
(3743216,58934,999,17130,17130,1,1,1,-3936.47,-4623.17,7.76536,3.96757,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543216'),
(3743217,58929,999,17130,17130,1,1,1,-3952.18,-4623.29,13.0307,0.199801,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543217'),
(3743218,58612,999,17130,17130,1,1,1,-3916.57,-4666.77,13.0647,0.194457,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543218'),
(3743219,58612,999,17130,17130,1,1,1,-3909.09,-4665.32,13.2127,0.196368,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543219'),
(3743221,58929,999,17130,17130,1,1,1,-3973.75,-4583.09,0.460535,4.58392,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543221'),
(3743222,58929,999,17130,17130,1,1,1,-3978.36,-4580.02,0.448039,5.52928,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543222'),
(3743223,58612,999,17130,17130,1,1,1,-4006.24,-4709.59,4.32468,5.48386,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543223'),
(3743224,58612,999,17130,17130,1,1,1,-3996.7,-4715.39,4.07885,5.5755,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543224'),
(3743225,58929,999,17130,17130,1,1,1,-3931.01,-4779.79,7.76205,1.00685,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543225'),
(3743227,58934,999,17130,17130,1,1,1,-4022.96,-4732.74,13.2919,0.487079,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543227'),
(3743228,58939,999,17130,17130,1,1,1,-4015.91,-4733.21,7.76491,1.78024,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543228'),
(3743229,58934,999,17130,17130,1,1,1,-4022.55,-4732.96,13.2968,5.67603,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543229'),
(3743231,58612,999,17130,17130,1,1,1,-4016.63,-4575.44,9.10814,3.3247,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543231'),
(3743232,59317,999,17130,17130,1,1,1,-3897.82,-4500.82,48.1763,3.40408,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543232'),
(3743235,58934,999,17130,17130,1,1,1,-4087.56,-4539.92,13.09,3.54302,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543235'),
(3743236,58612,999,17130,17130,1,1,1,-4034.1,-4569.52,9.51292,5.55327,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543236'),
(3743237,58934,999,17130,17130,1,1,1,-4091.7,-4542.61,13.3916,0.750492,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543237'),
(3743239,58612,999,17130,17130,1,1,1,-3819.21,-4542.75,9.66995,3.83983,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543239'),
(3743240,58612,999,17130,17130,1,1,1,-3817.77,-4546.15,9.9149,3.9077,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543240'),
(3743245,58913,999,17130,17130,1,1,1,-3830.48,-4525.39,10.0861,3.84959,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543245'),
(3743248,59317,999,17130,17130,1,1,1,-3817.32,-4523.65,9.22531,3.86585,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543248'),
(3743251,59595,999,17130,17130,1,1,1,-3834.04,-4528.19,10.322,3.86333,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543251'),
(3743252,58612,999,17130,17130,1,1,1,-3822.01,-4545.77,9.51716,3.9279,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543252'),
(3743253,59317,999,17130,17130,1,1,1,-3811.83,-4529.41,9.4172,3.94355,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543253'),
(3743254,59317,999,17130,17130,1,1,1,-3815.01,-4526.95,9.22531,3.90372,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543254'),
(3743256,58612,999,17130,17130,1,1,1,-3814.07,-4463.98,12.7609,4.75259,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543256'),
(3743259,58612,999,17130,17130,1,1,1,-3809.18,-4473.29,12.7459,1.9084,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543259'),
(3743267,59317,999,17130,17130,1,1,1,-3741.05,-4529.32,35.9776,3.60048,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543267'),
(3743268,58612,999,17130,17130,1,1,1,-3700.41,-4487.74,12.3663,0.445692,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543268'),
(3743269,58612,999,17130,17130,1,1,1,-3697.74,-4488.68,12.1605,0.44531,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543269'),
(3743270,59317,999,17130,17130,1,1,1,-3696.8,-4486.02,12.1605,0.445472,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543270'),
(3743272,59595,999,17130,17130,1,1,1,-3698.68,-4486.92,12.2458,0.445558,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543272'),
(3743273,59317,999,17130,17130,1,1,1,-3712.84,-4564.46,35.974,3.60921,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543273'),
(3743283,58787,999,17130,17130,1,1,0,-3770.97,-4316.35,9.72351,1.95132,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543283'),
(3743288,58612,999,17130,17130,1,1,1,-3715.43,-4355.44,10.6842,1.92548,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543288'),
(3743289,58612,999,17130,17130,1,1,1,-3715.4,-4360.06,10.6842,2.19052,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543289'),
(3743290,58612,999,17130,17130,1,1,1,-3713.57,-4358.06,10.6842,2.0004,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543290'),
(3743291,59596,999,17130,17130,1,1,1,-3715.86,-4357.06,10.6842,1.61467,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543291'),
(3743293,59317,999,17130,17130,1,1,1,-3701.54,-4313.59,19.2063,5.49247,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543293'),
(3743297,59595,999,17130,17130,1,1,1,-3673.04,-4399.75,10.7328,1.60249,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543297'),
(3743307,58929,999,17130,17130,1,1,1,-3918.91,-4765.35,7.76638,4.39321,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543307'),
(3743318,59317,999,17130,17130,1,1,1,-3779.97,-4608.1,45.969,4.22459,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543318'),
(3743319,58929,999,17130,17130,1,1,1,-3982.4,-4578.4,0.44295,0.880289,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543319'),
(3743321,58934,999,17130,17130,1,1,1,-3939.35,-4613.46,7.76487,6.06586,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543321'),
(3743322,58612,999,17130,17130,1,1,1,-3960.07,-4680.85,7.53843,3.91363,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543322'),
(3743323,58929,999,17130,17130,1,1,1,-3978.04,-4577.09,0.442948,0.215223,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543323'),
(3743325,58934,999,17130,17130,1,1,1,-3942.71,-4614.29,7.7651,1.20682,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543325'),
(3743326,58612,999,17130,17130,1,1,1,-4006.29,-4705.15,4.39868,2.3043,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543326'),
(3743328,58929,999,17130,17130,1,1,1,-3928.47,-4768.86,7.76485,2.55694,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543328'),
(3743331,58939,999,17130,17130,1,1,1,-4014.62,-4737.03,7.76523,5.0385,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543331'),
(3743333,58934,999,17130,17130,1,1,1,-4011.17,-4749.38,13.1636,4.5664,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543333'),
(3743335,59317,999,17130,17130,1,1,1,-3902.1,-4488.96,48.1761,0.183148,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543335'),
(3743336,58612,999,17130,17130,1,1,1,-4033.86,-4573.76,9.44395,5.55169,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543336'),
(3743337,58612,999,17130,17130,1,1,1,-4031.85,-4571.53,9.39454,5.55327,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543337'),
(3743338,58934,999,17130,17130,1,1,1,-4082.74,-4516.72,13.237,4.84674,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543338'),
(3743340,58612,999,17130,17130,1,1,1,-3809.44,-4538.14,10.3897,3.9077,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543340'),
(3743341,58612,999,17130,17130,1,1,1,-3816.03,-4551.09,9.81801,3.95127,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543341'),
(3743345,58612,999,17130,17130,1,1,1,-3846.34,-4547.21,9.13999,3.72931,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543345'),
(3743347,58612,999,17130,17130,1,1,1,-3838.94,-4560.94,8.65521,3.66071,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543347'),
(3743352,58612,999,17130,17130,1,1,1,-3841.56,-4565.78,8.46083,3.42991,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543352'),
(3743353,58612,999,17130,17130,1,1,1,-3852.77,-4546.49,8.70449,4.34311,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543353'),
(3743357,58612,999,17130,17130,1,1,1,-3814.25,-4469.3,12.7459,1.90819,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543357'),
(3743358,59596,999,17130,17130,1,1,1,-3812.28,-4469.68,12.7615,1.90834,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543358'),
(3743359,58612,999,17130,17130,1,1,1,-3810.98,-4468.15,12.7615,1.90848,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543359'),
(3743360,58612,999,17130,17130,1,1,1,-3811.62,-4471.56,12.7459,1.90837,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543360'),
(3743361,59317,999,17130,17130,1,1,1,-3723.89,-4520.84,35.9785,3.60052,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543361'),
(3743366,59596,999,17130,17130,1,1,1,-3715.19,-4497.17,12.6494,3.56498,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543366'),
(3743371,59317,999,17130,17130,1,1,1,-3699.65,-4485.01,12.469,3.61526,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543371'),
(3743372,58612,999,17130,17130,1,1,1,-3700.22,-4487.55,12.2544,3.60382,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543372'),
(3743373,59317,999,17130,17130,1,1,1,-3696.7,-4485.69,12.2322,3.63412,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543373'),
(3743380,59317,999,17130,17130,1,1,1,-3717.76,-4566.94,35.9756,3.60921,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543380'),
(3743386,58612,999,17130,17130,1,1,1,-3675.09,-4386.79,10.3819,3.69709,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543386'),
(3743388,58612,999,17130,17130,1,1,1,-3668.96,-4408.46,10.7196,4.9929,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543388'),
(3743391,59317,999,17130,17130,1,1,1,-3605.73,-4412.31,27.3624,5.49407,7200,5,0,1,0,1,0,0,0,'',18414,0,'SCN-548 543391'),
(3743392,58913,999,17130,17130,1,1,1,-3690.51,-4391.06,11.5742,3.0771,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543392'),
(3743393,58612,999,17130,17130,1,1,1,-3688.48,-4391.01,11.133,3.13378,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543393'),
(3743395,58612,999,17130,17130,1,1,1,-3691.39,-4389.21,11.6337,3.09661,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543395'),
(3743397,58612,999,17130,17130,1,1,1,-3713.65,-4338.07,10.779,5.2544,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543397'),
(3743398,58612,999,17130,17130,1,1,1,-3716.69,-4336.4,10.6842,5.2546,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543398'),
(3743399,59317,999,17130,17130,1,1,1,-3701.35,-4313.77,19.3703,2.35089,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543399'),
(3743400,59596,999,17130,17130,1,1,1,-3715.37,-4338.58,10.6842,5.25441,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 543400');

DELETE FROM `gameobject` WHERE `map` = 999 AND `guid` IN (3735003,3735006,3735007,3735008,3735009,3735010,3735011,3735012,3735013,3735014,3735015,3735016,3735017,3735018,3735019,3735020,3735021,3735022,3735023,3735024,3735025,3735026,3735027,3735028,3735029,3735030,3735031,3735032,3735033,3735034,3735035,3735036,3735037,3735038,3735039,3735040,3735041,3735042,3735043,3735044,3735045,3735046,3735047,3735048,3735049,3735050,3735051,3735052,3735053,3735054,3735055,3735056,3735057,3735058,3735059,3735060,3735061,3735062,3735063,3735064,3735065,3735066,3735067,3735068,3735069,3735070,3735071,3735072,3735073,3735074,3735075,3735076,3735077,3735078,3735079,3735080,3735081,3735082,3735083,3735084,3735085,3735086,3735087,3735088,3735089,3735090,3735091,3735092,3735093,3735094,3735095,3735096,3735097,3735098,3735099,3735100,3735101,3735102,3735103,3735116,3735117,3735118) AND `id` IN (3769,3799,3800,4087,4088,4089,4090,22602,22603,22604,22605,22606,22772,22773,22774,22775,22776,22777,22783,22803,22804,22806,22811,22812,22813,23013,23014,23015,36979,36980,36981,36982,36983,36984,36985,36986,36987,36988,36989,36996,36997,36998,123244,148540,148544,148547,148549,148550,148551,148554,148556,148557,148567,169264,169265,169266,169267,169268,169269,169270,169271,169272,169273,169274,169275,169276,169277,169278,169279,169280,169281,169282,169283,169284,169285,169287,169288,169289,169290,169291,169292,169293,177164,177165,177494,177495,177496,177497,177498,177499,177500,177501,177502,177503,177504,177928,180049);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(3735003,177928,999,17130,17130,1,1,-4722.48,-3737.78,55.964,0.619591,0,0,0.304864,0.952396,7200,255,1,'',18414,'SCN-548 535003'),
(3735006,177164,999,17130,17130,1,1,-2757.28,-5036.39,8.33406,0.026179,0,0,0.013089,0.999914,7200,255,1,'',18414,'SCN-548 535006'),
(3735007,177165,999,17130,17130,1,1,-2731.27,-4994.16,7.48227,0.026179,0,0,0.013089,0.999914,7200,255,1,'',18414,'SCN-548 535007'),
(3735008,23015,999,17130,17130,1,1,-3792.49,-4615.12,10.8557,0.802851,0,0,0.390731,0.920505,7200,255,1,'',18414,'SCN-548 535008'),
(3735009,23014,999,17130,17130,1,1,-3780,-4603.94,10.8863,4.90438,0,0,0.636076,-0.771626,7200,255,1,'',18414,'SCN-548 535009'),
(3735010,23013,999,17130,17130,1,1,-3776.99,-4605.54,10.8863,4.26733,0,0,0.845728,-0.533615,7200,255,1,'',18414,'SCN-548 535010'),
(3735011,23013,999,17130,17130,1,1,-3900.93,-4503.69,13.0936,2.43473,0,0,0.938191,0.346119,7200,255,1,'',18414,'SCN-548 535011'),
(3735012,23014,999,17130,17130,1,1,-3898.61,-4501.21,13.0936,3.07177,0,0,0.999391,0.034904,7200,255,1,'',18414,'SCN-548 535012'),
(3735013,22605,999,17130,17130,1,1,-3842.37,-4460.73,12.5429,5.49779,0,0,0.382682,-0.92388,7200,255,1,'',18414,'SCN-548 535013'),
(3735014,36984,999,17130,17130,1,1,-3740.22,-4553.11,27.2239,0.43633,0,0,0.216438,0.976296,7200,255,1,'',18414,'SCN-548 535014'),
(3735015,36985,999,17130,17130,1,1,-3741.99,-4549.49,27.2239,0.43633,0,0,0.216438,0.976296,7200,255,1,'',18414,'SCN-548 535015'),
(3735016,36987,999,17130,17130,1,1,-3742.9,-4543.63,27.2239,5.19236,0,0,0.518771,-0.854913,7200,255,1,'',18414,'SCN-548 535016'),
(3735017,36983,999,17130,17130,1,1,-3738.72,-4556.2,27.2239,0.43633,0,0,0.216438,0.976296,7200,255,1,'',18414,'SCN-548 535017'),
(3735018,22602,999,17130,17130,1,1,-3842.72,-4460.19,17.4598,2.01586,0,0,0.845729,0.533613,7200,255,1,'',18414,'SCN-548 535018'),
(3735019,23015,999,17130,17130,1,1,-3906.17,-4486.25,13.063,5.25344,0,0,0.492424,-0.870355,7200,255,1,'',18414,'SCN-548 535019'),
(3735020,22603,999,17130,17130,1,1,-3843.65,-4460.38,17.4598,4.20625,0,0,0.861628,-0.507541,7200,255,1,'',18414,'SCN-548 535020'),
(3735021,22604,999,17130,17130,1,1,-3843.5,-4460.22,12.5429,4.20625,0,0,0.861628,-0.507541,7200,255,1,'',18414,'SCN-548 535021'),
(3735022,36986,999,17130,17130,1,1,-3739.36,-4541.71,27.2239,5.19236,0,0,0.518771,-0.854913,7200,255,1,'',18414,'SCN-548 535022'),
(3735023,22606,999,17130,17130,1,1,-3842.57,-4460.04,12.5429,2.01586,0,0,0.845729,0.533613,7200,255,1,'',18414,'SCN-548 535023'),
(3735024,36980,999,17130,17130,1,1,-3736.07,-4549.83,11.9048,0.418879,0,0,0.207912,0.978148,7200,255,1,'',18414,'SCN-548 535024'),
(3735025,36981,999,17130,17130,1,1,-3733.18,-4548.4,11.9048,3.59538,0,0,0.97437,-0.224952,7200,255,1,'',18414,'SCN-548 535025'),
(3735026,36997,999,17130,17130,1,1,-3734.81,-4577.39,11.9048,6.15229,0,0,0.065401,-0.997859,7200,255,1,'',18414,'SCN-548 535026'),
(3735027,3769,999,17130,17130,1,1,-3734.46,-4578.74,11.9707,0.549777,0,0,0.27144,0.962455,7200,255,1,'',18414,'SCN-548 535027'),
(3735028,169271,999,17130,17130,1,1,-3754.41,-4466.63,65.138,1.56207,0,0,0.704015,0.710185,7200,255,1,'',18414,'SCN-548 535028'),
(3735029,36998,999,17130,17130,1,1,-3731.79,-4578.11,11.9048,3.27252,0,0,0.997858,-0.065417,7200,255,1,'',18414,'SCN-548 535029'),
(3735030,36996,999,17130,17130,1,1,-3733.1,-4579.59,11.9048,1.09083,0,0,0.518773,0.854912,7200,255,1,'',18414,'SCN-548 535030'),
(3735031,148567,999,17130,17130,1,1,-3758.77,-4460.62,56.2621,1.20428,0,0,0.566407,0.824125,7200,255,1,'',18414,'SCN-548 535031'),
(3735032,148556,999,17130,17130,1,1,-3759.97,-4448.65,30.5908,0.67195,0,0,0.32969,0.944089,7200,255,1,'',18414,'SCN-548 535032'),
(3735033,169276,999,17130,17130,1,1,-3767.9,-4456.58,65.1185,0.619591,0,0,0.304864,0.952396,7200,255,1,'',18414,'SCN-548 535033'),
(3735034,148557,999,17130,17130,1,1,-3751.66,-4452.02,30.5908,1.7366,0,0,0.763232,0.646125,7200,255,1,'',18414,'SCN-548 535034'),
(3735035,148554,999,17130,17130,1,1,-3753.5,-4452.2,30.5908,1.44862,0,0,0.662619,0.748957,7200,255,1,'',18414,'SCN-548 535035'),
(3735036,148544,999,17130,17130,1,1,-3763.35,-4458.22,56.2621,1.02102,0,0,0.488622,0.872495,7200,255,1,'',18414,'SCN-548 535036'),
(3735037,169287,999,17130,17130,1,1,-3765.22,-4459.15,65.1185,0.872664,0,0,0.422618,0.906308,7200,255,1,'',18414,'SCN-548 535037'),
(3735038,36989,999,17130,17130,1,1,-3730.54,-4559.79,27.2239,2.00713,0,0,0.843392,0.537299,7200,255,1,'',18414,'SCN-548 535038'),
(3735039,36982,999,17130,17130,1,1,-3722.04,-4538.69,25.8541,0.331611,0,0,0.165047,0.986286,7200,255,1,'',18414,'SCN-548 535039'),
(3735040,36988,999,17130,17130,1,1,-3734.16,-4561.56,27.2239,2.00713,0,0,0.843392,0.537299,7200,255,1,'',18414,'SCN-548 535040'),
(3735041,169290,999,17130,17130,1,1,-3768.54,-4452.31,56.2621,0.418879,0,0,0.207912,0.978148,7200,255,1,'',18414,'SCN-548 535041'),
(3735042,169280,999,17130,17130,1,1,-3770.08,-4447.37,56.2621,0.23562,0,0,0.117538,0.993068,7200,255,1,'',18414,'SCN-548 535042'),
(3735043,169285,999,17130,17130,1,1,-3757.18,-4442.73,30.5908,5.89921,0,0,0.19081,-0.981627,7200,255,1,'',18414,'SCN-548 535043'),
(3735044,169272,999,17130,17130,1,1,-3752.56,-4466.7,65.138,1.56207,0,0,0.704015,0.710185,7200,255,1,'',18414,'SCN-548 535044'),
(3735045,36979,999,17130,17130,1,1,-3717.64,-4547.56,25.8541,0.453785,0,0,0.224951,0.97437,7200,255,1,'',18414,'SCN-548 535045'),
(3735046,169284,999,17130,17130,1,1,-3746.37,-4447.24,30.5908,2.82743,0,0,0.987688,0.156436,7200,255,1,'',18414,'SCN-548 535046'),
(3735047,169266,999,17130,17130,1,1,-3775.58,-4443.88,65.138,6.27446,0,0,0.004363,-0.99999,7200,255,1,'',18414,'SCN-548 535047'),
(3735048,148540,999,17130,17130,1,1,-3767.18,-4434.94,56.2621,5.73341,0,0,0.271439,-0.962456,7200,255,1,'',18414,'SCN-548 535048'),
(3735049,169281,999,17130,17130,1,1,-3740.07,-4454.4,56.2621,2.59181,0,0,0.962455,0.271442,7200,255,1,'',18414,'SCN-548 535049'),
(3735050,169265,999,17130,17130,1,1,-3775.66,-4445.73,65.138,6.27446,0,0,0.004363,-0.99999,7200,255,1,'',18414,'SCN-548 535050'),
(3735051,169289,999,17130,17130,1,1,-3757.49,-4452.96,65.017,5.85558,0,0,0.212177,-0.977231,7200,255,1,'',18414,'SCN-548 535051'),
(3735052,169278,999,17130,17130,1,1,-3751.61,-4449.81,64.9716,5.22726,0,0,0.503774,-0.863835,7200,255,1,'',18414,'SCN-548 535052'),
(3735053,169292,999,17130,17130,1,1,-3741.8,-4438.33,30.5908,3.5343,0,0,0.980784,-0.195094,7200,255,1,'',18414,'SCN-548 535053'),
(3735054,169274,999,17130,17130,1,1,-3741.29,-4458.39,65.0896,2.33001,0,0,0.91879,0.394746,7200,255,1,'',18414,'SCN-548 535054'),
(3735055,169279,999,17130,17130,1,1,-3769.57,-4439.52,56.2621,5.91667,0,0,0.182234,-0.983255,7200,255,1,'',18414,'SCN-548 535055'),
(3735056,169275,999,17130,17130,1,1,-3739.91,-4457.16,65.0896,2.33001,0,0,0.91879,0.394746,7200,255,1,'',18414,'SCN-548 535056'),
(3735057,169282,999,17130,17130,1,1,-3737.16,-4441.97,56.2621,3.37722,0,0,0.993068,-0.117541,7200,255,1,'',18414,'SCN-548 535057'),
(3735058,169283,999,17130,17130,1,1,-3761.26,-4429.75,56.2621,5.13127,0,0,0.544638,-0.838671,7200,255,1,'',18414,'SCN-548 535058'),
(3735059,148547,999,17130,17130,1,1,-3737.67,-4449.82,56.2621,2.77507,0,0,0.983255,0.182237,7200,255,1,'',18414,'SCN-548 535059'),
(3735060,148551,999,17130,17130,1,1,-3756.33,-4428.21,56.2621,4.94801,0,0,0.619093,-0.785317,7200,255,1,'',18414,'SCN-548 535060'),
(3735061,169277,999,17130,17130,1,1,-3746.88,-4447.23,64.9848,5.85558,0,0,0.212177,-0.977231,7200,255,1,'',18414,'SCN-548 535061'),
(3735062,169268,999,17130,17130,1,1,-3731.59,-4443.6,65.138,3.13286,0,0,0.99999,0.004366,7200,255,1,'',18414,'SCN-548 535062'),
(3735063,169269,999,17130,17130,1,1,-3752.84,-4422.71,65.138,4.70366,0,0,0.710186,-0.704014,7200,255,1,'',18414,'SCN-548 535063'),
(3735064,169273,999,17130,17130,1,1,-3767.92,-4433.23,65.0837,6.27446,0,0,0.004363,-0.99999,7200,255,1,'',18414,'SCN-548 535064'),
(3735065,148550,999,17130,17130,1,1,-3748.47,-4428.72,56.2621,4.34587,0,0,0.824126,-0.566406,7200,255,1,'',18414,'SCN-548 535065'),
(3735066,169264,999,17130,17130,1,1,-3744.39,-4435.12,40.9638,4.02298,0,0,0.904456,-0.426567,7200,255,1,'',18414,'SCN-548 535066'),
(3735067,169288,999,17130,17130,1,1,-3745.55,-4442.19,65.017,5.01782,0,0,0.59131,-0.806444,7200,255,1,'',18414,'SCN-548 535067'),
(3735068,169293,999,17130,17130,1,1,-3747.05,-4433.02,30.5908,4.13643,0,0,0.878817,-0.477159,7200,255,1,'',18414,'SCN-548 535068'),
(3735069,169270,999,17130,17130,1,1,-3754.69,-4422.64,65.138,4.70366,0,0,0.710186,-0.704014,7200,255,1,'',18414,'SCN-548 535069'),
(3735070,169291,999,17130,17130,1,1,-3743.89,-4431.12,56.2621,4.16261,0,0,0.872496,-0.488621,7200,255,1,'',18414,'SCN-548 535070'),
(3735071,148549,999,17130,17130,1,1,-3738.7,-4437.04,56.2621,3.56047,0,0,0.978148,-0.207911,7200,255,1,'',18414,'SCN-548 535071'),
(3735072,169267,999,17130,17130,1,1,-3731.66,-4445.46,65.138,3.13286,0,0,0.99999,0.004366,7200,255,1,'',18414,'SCN-548 535072'),
(3735073,4090,999,17130,17130,1,1,-3792.84,-4369.9,14.9825,6.17847,0,0,0.052334,-0.99863,7200,255,1,'',18414,'SCN-548 535073'),
(3735074,123244,999,17130,17130,1,1,-3788.06,-4365.35,16.7905,3.61284,0,0,0.972369,-0.233449,7200,255,1,'',18414,'SCN-548 535074'),
(3735075,4087,999,17130,17130,1,1,-3789.3,-4375.33,16.7905,2.1293,0,0,0.874619,0.48481,7200,255,1,'',18414,'SCN-548 535075'),
(3735076,4088,999,17130,17130,1,1,-3796.44,-4364.35,16.7905,4.93928,0,0,0.622515,-0.782608,7200,255,1,'',18414,'SCN-548 535076'),
(3735077,4089,999,17130,17130,1,1,-3800.78,-4368.29,16.7905,0.689404,0,0,0.337916,0.941176,7200,255,1,'',18414,'SCN-548 535077'),
(3735078,3800,999,17130,17130,1,1,-3695.51,-4330.83,11.3553,2.2951,0,0,0.91176,0.410722,7200,255,1,'',18414,'SCN-548 535078'),
(3735079,3799,999,17130,17130,1,1,-3694.96,-4331.54,11.3553,1.00356,0,0,0.480987,0.876728,7200,255,1,'',18414,'SCN-548 535079'),
(3735080,22811,999,17130,17130,1,1,-3630.92,-4457,13.6253,5.57633,0,0,0.346116,-0.938192,7200,255,1,'',18414,'SCN-548 535080'),
(3735081,22804,999,17130,17130,1,1,-3612.28,-4467.7,14.2567,4.7473,0,0,0.694657,-0.719341,7200,255,1,'',18414,'SCN-548 535081'),
(3735082,177495,999,17130,17130,1,1,-3612.23,-4471.02,14.2567,1.56207,0,0,0.704015,0.710185,7200,255,1,'',18414,'SCN-548 535082'),
(3735083,177499,999,17130,17130,1,1,-3631.1,-4458.34,13.6253,0.043632,0,0,0.021814,0.999762,7200,255,1,'',18414,'SCN-548 535083'),
(3735084,22772,999,17130,17130,1,1,-3609.18,-4462.32,14.1975,1.45735,0,0,0.665882,0.746057,7200,255,1,'',18414,'SCN-548 535084'),
(3735085,22783,999,17130,17130,1,1,-3616.32,-4478.92,21.0994,1.24791,0,0,0.584249,0.811574,7200,255,1,'',18414,'SCN-548 535085'),
(3735086,177498,999,17130,17130,1,1,-3627.95,-4456.65,13.6253,4.7473,0,0,0.694657,-0.719341,7200,255,1,'',18414,'SCN-548 535086'),
(3735087,177504,999,17130,17130,1,1,-3614.06,-4447.5,21.2141,4.72984,0,0,0.70091,-0.71325,7200,255,1,'',18414,'SCN-548 535087'),
(3735088,22806,999,17130,17130,1,1,-3613.95,-4467.99,14.2567,5.31453,0,0,0.465613,-0.884988,7200,255,1,'',18414,'SCN-548 535088'),
(3735089,22813,999,17130,17130,1,1,-3624.62,-4456.84,13.6253,4.07535,0,0,0.892978,-0.450101,7200,255,1,'',18414,'SCN-548 535089'),
(3735090,177497,999,17130,17130,1,1,-3626.34,-4456.61,13.6253,4.6164,0,0,0.740217,-0.672368,7200,255,1,'',18414,'SCN-548 535090'),
(3735091,22774,999,17130,17130,1,1,-3609.7,-4459.43,14.1975,3.15906,0,0,0.999962,-0.008734,7200,255,1,'',18414,'SCN-548 535091'),
(3735092,177494,999,17130,17130,1,1,-3610.71,-4470.69,14.2567,2.36492,0,0,0.92554,0.378649,7200,255,1,'',18414,'SCN-548 535092'),
(3735093,22773,999,17130,17130,1,1,-3608.34,-4460.25,14.1975,0.523598,0,0,0.258819,0.965926,7200,255,1,'',18414,'SCN-548 535093'),
(3735094,177500,999,17130,17130,1,1,-3610,-4456.39,21.0994,4.3895,0,0,0.811575,-0.584248,7200,255,1,'',18414,'SCN-548 535094'),
(3735095,177503,999,17130,17130,1,1,-3612.27,-4447.47,21.2141,4.72984,0,0,0.70091,-0.71325,7200,255,1,'',18414,'SCN-548 535095'),
(3735096,22803,999,17130,17130,1,1,-3610.7,-4467.91,14.2567,3.91827,0,0,0.925539,-0.378651,7200,255,1,'',18414,'SCN-548 535096'),
(3735097,177502,999,17130,17130,1,1,-3619.42,-4469.03,21.2141,0.209439,0,0,0.104528,0.994522,7200,255,1,'',18414,'SCN-548 535097'),
(3735098,22777,999,17130,17130,1,1,-3609.68,-4460.89,14.1975,4.24988,0,0,0.850351,-0.526215,7200,255,1,'',18414,'SCN-548 535098'),
(3735099,177501,999,17130,17130,1,1,-3610.16,-4459.02,21.0994,1.94604,0,0,0.826589,0.562806,7200,255,1,'',18414,'SCN-548 535099'),
(3735100,22812,999,17130,17130,1,1,-3629.55,-4456.69,13.6253,4.7473,0,0,0.694657,-0.719341,7200,255,1,'',18414,'SCN-548 535100'),
(3735101,177496,999,17130,17130,1,1,-3613.8,-4470.69,14.2567,1.19555,0,0,0.562805,0.82659,7200,255,1,'',18414,'SCN-548 535101'),
(3735102,22776,999,17130,17130,1,1,-3619.4,-4492.68,14.7255,1.52716,0,0,0.691512,0.722365,7200,255,1,'',18414,'SCN-548 535102'),
(3735103,22775,999,17130,17130,1,1,-3618.2,-4492.08,14.7255,0.122171,0,0,0.061048,0.998135,7200,255,1,'',18414,'SCN-548 535103'),
(3735116,180049,999,17130,17130,1,1,-4089.02,-4538.13,0.442948,0.680677,0,0,0.333806,0.942642,7200,255,1,'',18414,'SCN-548 535116'),
(3735117,180049,999,17130,17130,1,1,-4083.12,-4522.53,0.442941,0.157079,0,0,0.078459,0.996917,7200,255,1,'',18414,'SCN-548 535117'),
(3735118,180049,999,17130,17130,1,1,-4085.77,-4522.58,0.442942,4.06662,0,0,0.894934,-0.446199,7200,255,1,'',18414,'SCN-548 535118');

-- Scenario Theramore's Fall (Horde) (map 999): SmartAI, texts, gossip, conditions, spell script bindings
--
-- Needs 01_ (spells) and 03_.

DELETE FROM `creature_text` WHERE `CreatureID` IN (58765,58777,58787,58816,58840,58870);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(58777,0,0,'The ships are aflame! Troops, to the harbor!',14,0,100,0,0,0,0,0,'Baldruc'),
(58777,1,0,'Avoid or destroy Baldruc''s Storm Totems.',41,0,100,0,0,0,0,0,'Baldruc'),
(58787,0,0,'Don''t get caught in Big Bessa''s sights.',41,0,100,0,0,0,0,0,'Big Bessa'),
(58816,0,0,'Ah, it''s about time. Will you free me, or did you have... other ideas?',12,0,100,1,0,0,0,0,'Thalen Songweaver'),
(58816,1,0,'The Captain of the Guard upstairs, Hedric Evencane, should posses a key. Please, make haste. We do not have all night, you know!',12,0,100,1,0,0,0,0,'Thalen Songweaver'),
(58816,2,0,'My thanks! Shall we make our way off this miserable little island?',12,0,100,0,0,0,0,0,'Thalen Songweaver'),
(58816,3,0,'The "failed" siege was merely a feint, of course. You didn''t realize?',12,0,100,0,0,0,0,0,'Thalen Songweaver'),
(58816,4,0,'Even now an airship draws near; its arcane payload will flatten Theramore Isle and everyone still standing upon it.',12,0,100,0,0,0,0,0,'Thalen Songweaver'),
(58816,5,0,'There we go. Should you pass through Silvermoon City, come and say hello, hmmm? Al diel shala...',12,0,100,0,0,0,0,0,'Thalen Songweaver'),
(58840,0,0,'%s draws his sword and shield.',41,0,100,0,0,0,0,0,'Hedric Evencane'),
(58840,1,0,'%s drops his shield and draws a dagger.',41,0,100,0,0,0,0,0,'Hedric Evencane'),
(58870,0,0,'The unthinkable has happened: Our siege on Theramore has failed.',12,0,100,5,0,0,0,0,'Captain Drok'),
(58870,1,0,'You''re the contingency plan. Your mission is to infiltrate Theramore Isle.',12,0,100,1,0,0,0,0,'Captain Drok'),
(58870,2,0,'Burn their ships. Butcher their flight master. Sabotage their war machines. And rescue our spy!',12,0,100,25,0,0,0,0,'Captain Drok'),
(58765,0,0,'We''re gonna turn this place into a sinkhole, heh.',12,0,100,0,0,0,0,0,'Blastmaster Sparkfuse');

-- Scenario Theramore's Fall (Horde) (map 999): instance, access, graveyard, .tele, teleporter, the quest giver's way in
--
-- instance_template: script instance_theramores_fall_horde, parent 870 (the map the way out leads to). Players and
--   playerbots, 1 to 3: MapDifficulty.dbc of this stage has the limit, one difficulty. No dungeon finder: 3.3.5's
--   knows only groups of five with roles.
-- dungeon_access_template: level 230. A first run takes the id after the highest id of the other rows, a re-run
--   keeps it; game_tele, game_graveyard and dc_teleporter the same way.
-- game_graveyard: one inside the map, so whoever releases stays there; the instance script raises the dead after a
--   fight.
-- dc_teleporter: under the live menu "Scenarios and events", to the quest giver on map 870. He leads the group in,
--   playerbots included, by gossip (npc_dc_scenario_guide).

DELETE FROM `instance_template` WHERE `map` = 999;
INSERT INTO `instance_template` (`map`, `parent`, `script`, `allowMount`) VALUES
(999,870,'instance_theramores_fall_horde',0);

SET @DAT_ID := (SELECT `id` FROM `dungeon_access_template` WHERE `map_id` = 999 ORDER BY `id` LIMIT 1);
SET @DAT_ID := CASE WHEN @DAT_ID IS NULL THEN (SELECT `id` + 1 FROM `dungeon_access_template` ORDER BY `id` DESC LIMIT 1) ELSE @DAT_ID END;
DELETE FROM `dungeon_access_template` WHERE `map_id` = 999;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(@DAT_ID,999,0,230,0,0,'Theramore''s Fall (Horde) (scenario)');

SET @GY_ID := (SELECT `id` FROM `game_graveyard` WHERE `Map` = 999 ORDER BY `id` LIMIT 1);
SET @GY_ID := CASE WHEN @GY_ID IS NULL THEN (SELECT `id` + 1 FROM `game_graveyard` ORDER BY `id` DESC LIMIT 1) ELSE @GY_ID END;
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 17130;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(@GY_ID,17130,0,'DC999 Theramore''s Fall (Horde)');

DELETE FROM `game_graveyard` WHERE `Map` = 999;
INSERT INTO `game_graveyard` (`ID`, `Map`, `x`, `y`, `z`, `Comment`) VALUES
(@GY_ID,999,-3800,-4776,7.5,'DC999 Theramore''s Fall (Horde)');

SET @TELE_ID := (SELECT `id` FROM `game_tele` WHERE `name` = 'TheramoresFallHordeInside' ORDER BY `id` LIMIT 1);
SET @TELE_ID := CASE WHEN @TELE_ID IS NULL THEN (SELECT `id` + 1 FROM `game_tele` ORDER BY `id` DESC LIMIT 1) ELSE @TELE_ID END;
DELETE FROM `game_tele` WHERE `name` = 'TheramoresFallHordeInside';
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(@TELE_ID,-3800,-4776,7.5,0.95,999,'TheramoresFallHordeInside');

SET @TP_MENU := (SELECT `id` FROM `dc_teleporter` WHERE `parent` = 0 AND `type` = 1 AND `name` = 'Scenarios and events' ORDER BY `id` LIMIT 1);
SET @TP_ID := (SELECT `id` FROM `dc_teleporter` WHERE `type` = 2 AND `map` = 870 AND `name` = 'Theramore''s Fall, Horde (230)' ORDER BY `id` LIMIT 1);
SET @TP_ID := CASE WHEN @TP_ID IS NULL THEN (SELECT `id` + 1 FROM `dc_teleporter` ORDER BY `id` DESC LIMIT 1) ELSE @TP_ID END;
DELETE FROM `dc_teleporter` WHERE `type` = 2 AND `map` = 870 AND `name` = 'Theramore''s Fall, Horde (230)';
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `faction`, `security_level`, `comment`, `icon`, `name`, `map`, `x`, `y`, `z`, `o`) VALUES
(@TP_ID,@TP_MENU,2,1,0,'Scenario Theramore''s Fall (Horde): beside its quest giver',2,'Theramore''s Fall, Horde (230)',870,1595,929.4,424.09,0.15);

-- The quest giver outside is a spawn of our own at the Shrine of Two Moons: neither MoP's data nor the dump has a
--   giver for this scenario (MoP offered it once to everybody who logged in).
DELETE FROM `creature` WHERE `map` = 870 AND `guid` = 3761000 AND `id` IN (872200);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(3761000,872200,870,5840,6554,1,1,1,1599,930,424.09,3.29,300,0,0,1,0,0,0,0,0,'npc_dc_scenario_guide',18414,0,'SCN quest giver');

-- Scenario Theramore's Fall (Horde) (map 999): its quests
--
-- A quest of our own: the dump has none for this scenario. Given and paid by Captain Drok (872200) at the Shrine of
--   Two Moons. For the Horde only (AllowableRaces 1237320626).
-- Levels: QuestLevel -1, MinLevel 230. Money and XP difficulty as MoP.
-- Daily (Flags 0x1000, SpecialFlags 1; MoP: once): 306020. Each pays 100 Upgrade Tokens (300311) as well.
-- Needs 03_creature_templates.sql and this port's DBC tables. Undo: 08_quests_revert.sql.
-- note: 306020: map mark 0 (map 870) is this port's own, the dump has none
-- note: 306020: map mark 1 (map 999) is this port's own, the dump has none

DELETE FROM `quest_template` WHERE `ID` IN (306020);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`, `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`, `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`, `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`, `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `RewardFactionFlags`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(306020,2,-1,230,5840,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4104,0,300311,100,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1237320626,'Theramore''s Fall','Sail to Theramore, burn the Alliance fleet, cripple the city''s defenses and free Thalen Songweaver.','You there, $c! Our siege on Theramore has failed. That is what they believe over there, and that is what they should believe.$B$BWhile they count their dead, the Sea Wolf brings a handful of good fighters into their harbor. Burn their ships. Butcher their flight master. Sabotage their war machines.$B$BAnd bring back our spy, Thalen Songweaver of the Sunreavers. They have locked him up in the cellar of the citadel.$B$BWe sail as soon as you are ready.','','Return to Captain Drok at the Shrine of Two Moons in the Vale of Eternal Blossoms.',58816,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Scenario Complete','','','',0);

DELETE FROM `quest_template_addon` WHERE `ID` IN (306020);
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`) VALUES
(306020,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1);

DELETE FROM `quest_request_items` WHERE `ID` IN (306020);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(306020,0,0,'Is the spy safe? And the fleet?',0);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (306020);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(306020,0,0,0,0,0,0,0,0,'Good. Their fleet lies at the bottom of the bay, and nobody there knows what is on its way to them.$B$BYou have done your part, $N. What comes now is the Warchief''s work. I did not ask him about it, and you should not ask him either.',0);

DELETE FROM `quest_poi` WHERE `QuestID` IN (306020);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(306020,0,-1,870,1212,0,0,0,0),
(306020,1,0,999,3262,0,0,0,0);

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (306020);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(306020,0,0,1599,930,0),
(306020,1,0,-3726,-4556,0);

DELETE FROM `creature_queststarter` WHERE `id` = 872200 AND `quest` IN (306020);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(872200,306020);

DELETE FROM `creature_questender` WHERE `id` = 872200 AND `quest` IN (306020);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(872200,306020);
