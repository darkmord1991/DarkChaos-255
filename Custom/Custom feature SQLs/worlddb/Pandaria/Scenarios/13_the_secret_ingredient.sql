-- Scenario The Secret Ingredient (map 1157), 1 to 3 players, level 230. Run it once against the world database; a second run gives
-- the same rows. Needs the server build with the second set of scenarios. Undo: 13_the_secret_ingredient_revert.sql.

-- Pandaria 190-230: server rows of the MoP spells the zone imports name (zones 1157): 11 spells.
--
-- spell_dbc: MoP Classic 5.5.4 data in the 3.3.5 layout (rules in the generator's docstring, every mapping case in
-- tools/out/spells_report.md). The same rows go into Custom/CSV DBC/Spell.csv and Spell.dbc: the client needs those
-- (staged in K:/tmp/pandaria_step2/spells/stage with the new cast-time / duration / summon / icon rows; the server
-- needs the new SpellCastTimes, SpellDuration and SummonProperties rows in its DBC folder too, before this file is
-- applied: without them those casts are instant, those auras end at once, those summons fail).
-- spell_target_position: the 5.4.8 rows of the DEST_DB effects (0).
-- zones: 1157

DELETE FROM `spell_dbc` WHERE `ID` IN (146421,146422,146423,146448,146472,146473,146474,147621,949200,949201,949202);
INSERT INTO `spell_dbc` (`ID`, `Category`, `DispelType`, `Mechanic`, `Attributes`, `AttributesEx`, `AttributesEx2`, `AttributesEx3`, `AttributesEx4`, `AttributesEx5`, `AttributesEx6`, `AttributesEx7`, `ShapeshiftMask`, `unk_320_2`, `ShapeshiftExclude`, `unk_320_3`, `Targets`, `TargetCreatureType`, `RequiresSpellFocus`, `FacingCasterFlags`, `CasterAuraState`, `TargetAuraState`, `ExcludeCasterAuraState`, `ExcludeTargetAuraState`, `CasterAuraSpell`, `TargetAuraSpell`, `ExcludeCasterAuraSpell`, `ExcludeTargetAuraSpell`, `CastingTimeIndex`, `RecoveryTime`, `CategoryRecoveryTime`, `InterruptFlags`, `AuraInterruptFlags`, `ChannelInterruptFlags`, `ProcTypeMask`, `ProcChance`, `ProcCharges`, `MaxLevel`, `BaseLevel`, `SpellLevel`, `DurationIndex`, `PowerType`, `ManaCost`, `ManaCostPerLevel`, `ManaPerSecond`, `ManaPerSecondPerLevel`, `RangeIndex`, `Speed`, `ModalNextSpell`, `CumulativeAura`, `Totem_1`, `Totem_2`, `Reagent_1`, `Reagent_2`, `Reagent_3`, `Reagent_4`, `Reagent_5`, `Reagent_6`, `Reagent_7`, `Reagent_8`, `ReagentCount_1`, `ReagentCount_2`, `ReagentCount_3`, `ReagentCount_4`, `ReagentCount_5`, `ReagentCount_6`, `ReagentCount_7`, `ReagentCount_8`, `EquippedItemClass`, `EquippedItemSubclass`, `EquippedItemInvTypes`, `Effect_1`, `Effect_2`, `Effect_3`, `EffectDieSides_1`, `EffectDieSides_2`, `EffectDieSides_3`, `EffectRealPointsPerLevel_1`, `EffectRealPointsPerLevel_2`, `EffectRealPointsPerLevel_3`, `EffectBasePoints_1`, `EffectBasePoints_2`, `EffectBasePoints_3`, `EffectMechanic_1`, `EffectMechanic_2`, `EffectMechanic_3`, `ImplicitTargetA_1`, `ImplicitTargetA_2`, `ImplicitTargetA_3`, `ImplicitTargetB_1`, `ImplicitTargetB_2`, `ImplicitTargetB_3`, `EffectRadiusIndex_1`, `EffectRadiusIndex_2`, `EffectRadiusIndex_3`, `EffectAura_1`, `EffectAura_2`, `EffectAura_3`, `EffectAuraPeriod_1`, `EffectAuraPeriod_2`, `EffectAuraPeriod_3`, `EffectMultipleValue_1`, `EffectMultipleValue_2`, `EffectMultipleValue_3`, `EffectChainTargets_1`, `EffectChainTargets_2`, `EffectChainTargets_3`, `EffectItemType_1`, `EffectItemType_2`, `EffectItemType_3`, `EffectMiscValue_1`, `EffectMiscValue_2`, `EffectMiscValue_3`, `EffectMiscValueB_1`, `EffectMiscValueB_2`, `EffectMiscValueB_3`, `EffectTriggerSpell_1`, `EffectTriggerSpell_2`, `EffectTriggerSpell_3`, `EffectPointsPerCombo_1`, `EffectPointsPerCombo_2`, `EffectPointsPerCombo_3`, `EffectSpellClassMaskA_1`, `EffectSpellClassMaskA_2`, `EffectSpellClassMaskA_3`, `EffectSpellClassMaskB_1`, `EffectSpellClassMaskB_2`, `EffectSpellClassMaskB_3`, `EffectSpellClassMaskC_1`, `EffectSpellClassMaskC_2`, `EffectSpellClassMaskC_3`, `SpellVisualID_1`, `SpellVisualID_2`, `SpellIconID`, `ActiveIconID`, `SpellPriority`, `Name_Lang_enUS`, `Name_Lang_enGB`, `Name_Lang_koKR`, `Name_Lang_frFR`, `Name_Lang_deDE`, `Name_Lang_enCN`, `Name_Lang_zhCN`, `Name_Lang_enTW`, `Name_Lang_zhTW`, `Name_Lang_esES`, `Name_Lang_esMX`, `Name_Lang_ruRU`, `Name_Lang_ptPT`, `Name_Lang_ptBR`, `Name_Lang_itIT`, `Name_Lang_Unk`, `Name_Lang_Mask`, `NameSubtext_Lang_enUS`, `NameSubtext_Lang_enGB`, `NameSubtext_Lang_koKR`, `NameSubtext_Lang_frFR`, `NameSubtext_Lang_deDE`, `NameSubtext_Lang_enCN`, `NameSubtext_Lang_zhCN`, `NameSubtext_Lang_enTW`, `NameSubtext_Lang_zhTW`, `NameSubtext_Lang_esES`, `NameSubtext_Lang_esMX`, `NameSubtext_Lang_ruRU`, `NameSubtext_Lang_ptPT`, `NameSubtext_Lang_ptBR`, `NameSubtext_Lang_itIT`, `NameSubtext_Lang_Unk`, `NameSubtext_Lang_Mask`, `Description_Lang_enUS`, `Description_Lang_enGB`, `Description_Lang_koKR`, `Description_Lang_frFR`, `Description_Lang_deDE`, `Description_Lang_enCN`, `Description_Lang_zhCN`, `Description_Lang_enTW`, `Description_Lang_zhTW`, `Description_Lang_esES`, `Description_Lang_esMX`, `Description_Lang_ruRU`, `Description_Lang_ptPT`, `Description_Lang_ptBR`, `Description_Lang_itIT`, `Description_Lang_Unk`, `Description_Lang_Mask`, `AuraDescription_Lang_enUS`, `AuraDescription_Lang_enGB`, `AuraDescription_Lang_koKR`, `AuraDescription_Lang_frFR`, `AuraDescription_Lang_deDE`, `AuraDescription_Lang_enCN`, `AuraDescription_Lang_zhCN`, `AuraDescription_Lang_enTW`, `AuraDescription_Lang_zhTW`, `AuraDescription_Lang_esES`, `AuraDescription_Lang_esMX`, `AuraDescription_Lang_ruRU`, `AuraDescription_Lang_ptPT`, `AuraDescription_Lang_ptBR`, `AuraDescription_Lang_itIT`, `AuraDescription_Lang_Unk`, `AuraDescription_Lang_Mask`, `ManaCostPct`, `StartRecoveryCategory`, `StartRecoveryTime`, `MaxTargetLevel`, `SpellClassSet`, `SpellClassMask_1`, `SpellClassMask_2`, `SpellClassMask_3`, `MaxTargets`, `DefenseType`, `PreventionType`, `StanceBarOrder`, `EffectChainAmplitude_1`, `EffectChainAmplitude_2`, `EffectChainAmplitude_3`, `MinFactionID`, `MinReputation`, `RequiredAuraVision`, `RequiredTotemCategoryID_1`, `RequiredTotemCategoryID_2`, `RequiredAreasID`, `SchoolMask`, `RuneCostID`, `SpellMissileID`, `PowerDisplayID`, `EffectBonusMultiplier_1`, `EffectBonusMultiplier_2`, `EffectBonusMultiplier_3`, `SpellDescriptionVariableID`, `SpellDifficultyID`) VALUES
(146421,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,0,0,15,0,0,0,101,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,64,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,949200,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3881,0,565800,0,0,'Make Noodle Soup','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,0,133,1500,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0),
(146422,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,19,0,0,15,0,0,0,101,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,64,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,949201,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3881,0,565801,0,0,'Make Dragon''s Nest Noodle Soup','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,0,133,1500,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0),
(146423,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,14,0,0,15,0,0,0,101,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,64,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,949202,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3881,0,565802,0,0,'Make Pandaren Treasures Noodle Soup','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,0,133,1500,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0),
(146448,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,101,0,0,0,0,9,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,358,0,0,'Waiting for Food','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0),
(146472,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,101,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,51,0,565800,0,0,'Eating Noodle Soup','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0),
(146473,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,101,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,51,0,565801,0,0,'Eating Dragon''s Nest Noodle Soup','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0),
(146474,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,101,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,51,0,565802,0,0,'Eating Pandaren Treasures Noodle Soup','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0),
(147621,0,0,0,128,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,101,0,0,0,0,9,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,'Timer Visual - 30','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0),
(949200,0,0,0,256,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,101,0,0,0,0,9,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,127900,0,565800,0,0,'Noodle Soup','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'Bring it to a customer who ordered this soup. Just walk up to them.','','','','','','','','','','','','','','','',16712190,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0),
(949201,0,0,0,256,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,101,0,0,0,0,9,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,127901,0,565801,0,0,'Dragon''s Nest Noodle Soup','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'Bring it to a customer who ordered this soup. Just walk up to them.','','','','','','','','','','','','','','','',16712190,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0),
(949202,0,0,0,256,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,101,0,0,0,0,9,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,127902,0,565802,0,0,'Pandaren Treasures Noodle Soup','','','','','','','','','','','','','','','',16712190,'','','','','','','','','','','','','','','','',0,'','','','','','','','','','','','','','','','',0,'Bring it to a customer who ordered this soup. Just walk up to them.','','','','','','','','','','','','','','','',16712190,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0);

-- Scenario The Secret Ingredient (map 1157): creature_model_info of the displays 03_ uses that have none here (6 rows, the 5.4.8
-- dump's). New displays are rows of this stage's CreatureDisplayInfo.dbc: the server skips them until it is deployed.

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (50994,51018,51019,51020,51021,51022);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`, `VerifiedBuild`) VALUES
(50994,0.347,1.5,2,0,18414),
(51018,0.347,1.5,2,0,18414),
(51019,0.347,1.5,2,0,18414),
(51020,100,100,2,0,18414),
(51021,0.347,1.5,2,0,18414),
(51022,0.347,1.5,2,0,18414);

-- Scenario The Secret Ingredient (map 1157): creature and gameobject templates
--
-- 23 creature templates of the 5.4.8 dump: what is spawned on the map and what its scripts and spells summon.
-- Not written: 72928 (vehicle seat); 72952 (the cart as a vehicle); 72960 (invisible); 72961 (an invisible helper of
--   MoP's vehicle seats; here a soup is an aura of the player); 72962 (an invisible helper of MoP's vehicle seats;
--   here a soup is an aura of the player); 72963 (an invisible helper of MoP's vehicle seats; here a soup is an aura
--   of the player); 73365 (credit for the queue of the scenario finder). Live already, not touched: 64231 (Sungshin
--   Ironpaw); 72426 (Lin Chao-Wei).
-- Levels: bosses 232, elites 231, the rest 230. Health is a multiple of a same-level player P(L) = 13134 + (L - 80)
--   * 515 and is made for three players without tank and healer; the instance script lowers it for one or two
--   (pandaria_scenario.cpp). Damage per swing as a share of P. Both through tools/pandaria_band.py modifiers(), exp
--   2:
--   .
-- ScriptName: 3 names of the C++ port (src/server/scripts/DC/Pandaria/Scenarios).
-- Displays: 6 are new DBC rows; a creature without a valid display does not spawn, so the DBC goes in first.
-- 4 MoP displays map to DC displays with the same model and textures; DisplayScale keeps MoP's size: 51176 -> 44466,
--   51242 -> 44466, 51243 -> 44466, 51244 -> 44466.
-- Gameobjects: 13 templates; not written: none; live already: 211976 (a door of a brewery far off); 211977 (a door
--   of a brewery far off); 211981 (a door of a brewery far off); 211982 (a door of a brewery far off); 214163
--   (Oven); 216310 (Grill Table).
-- The guests' second line is the soup they want. Lin Chao-Wei (873200) is a copy of 72426, the original stays at the
--   coast.
-- Own objects: three noodle carts to click (873200-873202), the bowls (873203-873208).

DELETE FROM `creature_template` WHERE `entry` IN (72913,72914,72915,72916,72917,72918,72919,72920,72921,72922,72923,72924,72925,72926,72948,72949,72950,72951,72984,73316,73417,74052,873200);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(72913,0,0,0,0,0,'Merchant','Dragon''s Nest Noodle Soup','ui-cursor-move',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72914,0,0,0,0,0,'Merchant','Dragon''s Nest Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72915,0,0,0,0,0,'Scholar','Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72916,0,0,0,0,0,'Scholar','Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72917,0,0,0,0,0,'Farmhand','Pandaren Treasures Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72918,0,0,0,0,0,'Farmhand','Pandaren Treasures Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72919,0,0,0,0,0,'Impatient Merchant','Dragon''s Nest Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72920,0,0,0,0,0,'Impatient Merchant','Dragon''s Nest Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72921,0,0,0,0,0,'Impatient Scholar','Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72922,0,0,0,0,0,'Impatient Scholar','Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72923,0,0,0,0,0,'Impatient Farmhand','Pandaren Treasures Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72924,0,0,0,0,0,'Impatient Farmhand','Pandaren Treasures Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72925,0,0,0,0,0,'Hungry Merchant','Dragon''s Nest Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72926,0,0,0,0,0,'Hungry Merchant','Dragon''s Nest Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72948,0,0,0,0,0,'Hungry Scholar','Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72949,0,0,0,0,0,'Hungry Scholar','Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72950,0,0,0,0,0,'Hungry Farmhand','Pandaren Treasures Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72951,0,0,0,0,0,'Hungry Farmhand','Pandaren Treasures Noodle Soup','point',0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_customer',18414),
(72984,0,0,0,0,0,'Complete the Scenario: Finding the Secret Ingredient',NULL,NULL,0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,0,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,0,'',18414),
(73316,0,0,0,0,0,'Sungshin Ironpaw',NULL,NULL,0,230,230,2,35,1,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_sungshin_ironpaw',18414),
(73417,0,0,0,0,0,'Complete a shift at the Halfhill Noodle Stand',NULL,NULL,0,230,230,2,14,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,0,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,0,'',18414),
(74052,0,0,0,0,0,'Complete the Bonus Objective During the Scenario: Noodle Time',NULL,NULL,0,230,230,2,14,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,0,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,0,'',18414),
(873200,0,0,0,0,0,'Lin Chao-Wei',NULL,NULL,0,230,230,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,2,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,8192,'npc_sis_kitchen_helper',18414);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (72913,72914,72915,72916,72917,72918,72919,72920,72921,72922,72923,72924,72925,72926,72948,72949,72950,72951,72984,73316,73417,74052,873200);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(72913,0,50994,1,1,18414),
(72914,0,51018,1,1,18414),
(72915,0,51019,1,1,18414),
(72916,0,51020,1,1,18414),
(72917,0,51021,1,1,18414),
(72918,0,51022,1,1,18414),
(72919,0,50994,1,1,18414),
(72920,0,51018,1,1,18414),
(72921,0,51019,1,1,18414),
(72922,0,51020,1,1,18414),
(72923,0,51021,1,1,18414),
(72924,0,51022,1,1,18414),
(72925,0,50994,1,1,18414),
(72926,0,51018,1,1,18414),
(72948,0,51019,1,1,18414),
(72949,0,51020,1,1,18414),
(72950,0,51021,1,1,18414),
(72951,0,51022,1,1,18414),
(72984,0,20292,1,1,18414),
(73316,0,44565,1,1,18414),
(73417,0,20292,1,1,18414),
(74052,0,20292,1,1,18414),
(873200,0,49805,1,1,18414);

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (72913,72914,72915,72916,72917,72918,72919,72920,72921,72922,72923,72924,72925,72926,72948,72949,72950,72951,72984,73316,73417,74052,873200);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(72913,1,1,0,0,NULL,NULL,NULL),
(72914,1,1,0,0,NULL,NULL,NULL),
(72915,1,1,0,0,NULL,NULL,NULL),
(72916,1,1,0,0,NULL,NULL,NULL),
(72917,1,1,0,0,NULL,NULL,NULL),
(72918,1,1,0,0,NULL,NULL,NULL),
(72919,1,1,0,0,NULL,NULL,NULL),
(72920,1,1,0,0,NULL,NULL,NULL),
(72921,1,1,0,0,NULL,NULL,NULL),
(72922,1,1,0,0,NULL,NULL,NULL),
(72923,1,1,0,0,NULL,NULL,NULL),
(72924,1,1,0,0,NULL,NULL,NULL),
(72925,1,1,0,0,NULL,NULL,NULL),
(72926,1,1,0,0,NULL,NULL,NULL),
(72948,1,1,0,0,NULL,NULL,NULL),
(72949,1,1,0,0,NULL,NULL,NULL),
(72950,1,1,0,0,NULL,NULL,NULL),
(72951,1,1,0,0,NULL,NULL,NULL),
(72984,1,1,0,0,NULL,NULL,NULL),
(73316,1,1,0,0,NULL,NULL,NULL),
(73417,1,1,0,0,NULL,NULL,NULL),
(74052,1,1,0,0,NULL,NULL,NULL),
(873200,1,1,0,0,NULL,NULL,NULL);

DELETE FROM `creature_template_addon` WHERE `entry` IN (72913,72914,72915,72916,72917,72918,72919,72920,72921,72922,72923,72924,72925,72926,72948,72949,72950,72951,72984,73316,73417,74052,873200);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(873200,0,0,0,1,0,0,'146383');

DELETE FROM `gameobject_template` WHERE `entry` IN (221724,221726,221738,223742,873200,873201,873202,873203,873204,873205,873206,873207,873208);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(221724,5,101018,'Table','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',18414),
(221726,5,102032,'Stool','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',18414),
(221738,5,11439,'Bench','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',18414),
(223742,5,102037,'Stove','','','',0.97,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',18414),
(873200,22,102600,'Noodle Soup','Interact','','',1,146421,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','go_sis_noodle_cart',18414),
(873201,22,102192,'Dragon''s Nest Noodle Soup','Interact','','',1,146422,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','go_sis_noodle_cart',18414),
(873202,22,102150,'Pandaren Treasures Noodle Soup','Interact','','',1,146423,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','go_sis_noodle_cart',18414),
(873203,5,102603,'Noodle Soup','','','',1.2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',18414),
(873204,5,102601,'Dragon''s Nest Noodle Soup','','','',1.2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',18414),
(873205,5,102602,'Pandaren Treasures Noodle Soup','','','',1.2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',18414),
(873206,5,102603,'Noodle Soup','','','',2.5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',18414),
(873207,5,102601,'Dragon''s Nest Noodle Soup','','','',2.5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',18414),
(873208,5,102602,'Pandaren Treasures Noodle Soup','','','',2.5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',18414);

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (873203,873204,873205,873206,873207,873208);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(873203,0,16,0,0,0,0,0,0),
(873204,0,16,0,0,0,0,0,0),
(873205,0,16,0,0,0,0,0,0),
(873206,0,16,0,0,0,0,0,0),
(873207,0,16,0,0,0,0,0,0),
(873208,0,16,0,0,0,0,0,0);

-- Scenario The Secret Ingredient (map 1157): creature and gameobject spawns
--
-- Needs 03_. GUID = the dump's GUID + 3,200,000 (3757949-3757949 and 3220908-3766005), free on 2026-12-31 in
--   creature, creature_addon, gameobject and gameobject_addon; the Comment keeps the dump's GUID. spawnMask 1 (a
--   scenario has one difficulty; the dump's is MoP's 4096).
-- 1 creature spawns of 1, 20 gameobject spawns of 14. Not spawned: nothing.
-- Object rotation: sin and cos of half the orientation, the dump's own four values only for a tilted object (the
--   others are missing or stale there, and this server sends them to the client while its collision follows the
--   orientation).
-- The guests and Lin Chao-Wei are not spawned: the instance script brings them in. The three carts and the bowls
--   over them stand where MoP's player finds his cart: along the south-east side of the tables.

DELETE FROM `creature` WHERE `map` = 1157 AND `guid` IN (3757949) AND `id` IN (73316);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(3757949,73316,1157,6863,6863,1,1,0,-268.498,599.595,167.548,6.20845,7200,0,0,1,0,0,0,0,0,'',18414,0,'SCN-548 557949');

DELETE FROM `gameobject` WHERE `map` = 1157 AND `guid` IN (3220908,3220909,3220911,3220912,3220913,3220914,3220915,3220916,3220917,3220918,3220920,3220923,3220924,3220925,3766000,3766001,3766002,3766003,3766004,3766005) AND `id` IN (211976,211977,211981,211982,214163,216310,221724,221726,221738,223742,873200,873201,873202,873206,873207,873208);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(3220908,221726,1157,6863,6863,1,1,-258.413,597.519,167.548,1.33318,0,0,0.61831,0.785935,300,0,1,'',18414,'SCN-548 20908'),
(3220909,221726,1157,6863,6863,1,1,-263.689,601.899,167.548,1.33318,0,0,0.61831,0.785935,300,0,1,'',18414,'SCN-548 20909'),
(3220911,221726,1157,6863,6863,1,1,-252.592,598.724,167.548,1.33318,0,0,0.61831,0.785935,300,0,1,'',18414,'SCN-548 20911'),
(3220912,221726,1157,6863,6863,1,1,-257.276,602.899,167.548,1.33318,0,0,0.61831,0.785935,300,0,1,'',18414,'SCN-548 20912'),
(3220913,221724,1157,6863,6863,1,1,-264.075,600.361,167.548,1.33318,0,0,0.61831,0.785935,300,0,1,'',18414,'SCN-548 20913'),
(3220914,221724,1157,6863,6863,1,1,-252.904,597.307,167.548,1.33318,0,0,0.61831,0.785935,300,0,1,'',18414,'SCN-548 20914'),
(3220915,223742,1157,6863,6863,1,1,-265.203,611.988,167.548,2.05162,0,0,0.855134,0.518406,300,0,1,'',18414,'SCN-548 20915'),
(3220916,216310,1157,6863,6863,1,1,-222.747,526.27,190.891,1.03847,0,0,0.496216,0.868199,300,0,1,'',18414,'SCN-548 20916'),
(3220917,214163,1157,6863,6863,1,1,474.229,-272.371,210.875,5.11083,0,0,0.553181,-0.833061,300,0,1,'',18414,'SCN-548 20917'),
(3220918,221738,1157,6863,6863,1,1,-229.939,506.901,190.912,5.77648,0,0,0.250651,-0.968078,300,0,1,'',18414,'SCN-548 20918'),
(3220920,211976,1157,6863,6863,1,1,-738.26,1288.93,116.461,1.84132,0,0,0.796001,0.605295,300,0,1,'',18414,'SCN-548 20920'),
(3220923,211977,1157,6863,6863,1,1,-781.651,1378.07,126.857,1.84132,0,0,0.796001,0.605295,300,0,1,'',18414,'SCN-548 20923'),
(3220924,211981,1157,6863,6863,1,1,-756.273,1427.16,139.657,0.270525,0,0,0.13485,0.990866,300,0,1,'',18414,'SCN-548 20924'),
(3220925,211982,1157,6863,6863,1,1,-794.358,1416.6,139.657,0.270525,0,0,0.13485,0.990866,300,0,1,'',18414,'SCN-548 20925'),
(3766000,873200,1157,6863,6863,1,1,-264.1,586,167.55,1.5708,0,0,0.707108,0.707105,180,100,1,'',18414,'SCN hand'),
(3766001,873201,1157,6863,6863,1,1,-256.5,587.5,167.55,1.5708,0,0,0.707108,0.707105,180,100,1,'',18414,'SCN hand'),
(3766002,873202,1157,6863,6863,1,1,-248.5,589.5,167.55,1.5708,0,0,0.707108,0.707105,180,100,1,'',18414,'SCN hand'),
(3766003,873206,1157,6863,6863,1,1,-264.1,586,171.65,1.5708,0,0,0.707108,0.707105,180,100,1,'',18414,'SCN hand'),
(3766004,873207,1157,6863,6863,1,1,-256.5,587.5,172.05,1.5708,0,0,0.707108,0.707105,180,100,1,'',18414,'SCN hand'),
(3766005,873208,1157,6863,6863,1,1,-248.5,589.5,172.15,1.5708,0,0,0.707108,0.707105,180,100,1,'',18414,'SCN hand');

-- Scenario The Secret Ingredient (map 1157): SmartAI, texts, gossip, conditions, spell script bindings
--
-- Needs 01_ (spells) and 03_.

DELETE FROM `creature_text` WHERE `CreatureID` IN (72913,72914,72915,72916,72917,72918,72919,72920,72921,72922,72923,72924,72925,72926,72948,72949,72950,72951,73316,873200);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(72916,0,0,'Wow, I have quite an appetite today!',12,0,100,0,0,0,0,0,'Scholar'),
(72916,1,0,'I heard they discovered the lost secret of the Lin family''s secret ingredient noodle soup.',12,0,100,0,0,0,0,0,'Scholar'),
(73316,0,0,'Welcome, $n. I''ve had the market area cleared to make room for Halfhill''s first noodle stand, run by you!',12,0,100,3,0,0,0,0,'Sungshin Ironpaw'),
(73316,4,0,'Once seated, a customer will wait a short while for you to deliver their noodle soup. Be sure to get the customer their food before they decide to leave.',12,0,100,0,0,0,0,0,'Sungshin Ironpaw'),
(73316,5,0,'Make some noodle soup for your customer. This is a scholar so they like the simplicity of a standard noodle soup. Try making one now.',12,0,100,0,0,0,0,0,'Sungshin Ironpaw'),
(73316,6,0,'Now that the soup is made, take it to your customer. Just walk up to them. Soups will go bad if you carry them about too long so only make what you need for your customers.',12,0,100,0,0,0,0,0,'Sungshin Ironpaw'),
(73316,7,0,'Excellent! Now your customer will happily eat the noodle soup you''ve made for them. When they''re done they''ll leave happy.',12,0,100,4,0,0,0,0,'Sungshin Ironpaw'),
(73316,8,0,'Some tips: You can always tell what a customer wants by their outfit.',12,0,100,0,0,0,0,0,'Sungshin Ironpaw'),
(73316,9,0,'Some customers are hungry, they''ll want a second bowl after they finish their first.',12,0,100,0,0,0,0,0,'Sungshin Ironpaw'),
(73316,10,0,'Other customers are impatient, they won''t wait as long; but are really happy when they are served quickly.',12,0,100,0,0,0,0,0,'Sungshin Ironpaw'),
(73316,11,0,'Now get out there and make some noodle soup!',12,0,100,0,0,0,0,0,'Sungshin Ironpaw'),
(73316,12,0,'Well done!',12,0,100,4,0,0,0,0,'Sungshin Ironpaw'),
(72913,2,0,'Dragon''s Nest for me! I only buy the best.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72913,2,1,'One Dragon''s Nest noodle soup! I made a fine deal today.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72913,3,0,'Worth every copper!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72913,3,1,'I could sell this in every town of Pandaria!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72913,4,0,'That is not what I ordered. Dragon''s Nest, if you please.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72913,5,0,'Time is money, and you have spent enough of mine.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72914,2,0,'Dragon''s Nest for me! I only buy the best.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72914,2,1,'One Dragon''s Nest noodle soup! I made a fine deal today.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72914,3,0,'Worth every copper!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72914,3,1,'I could sell this in every town of Pandaria!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72914,4,0,'That is not what I ordered. Dragon''s Nest, if you please.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72914,5,0,'Time is money, and you have spent enough of mine.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72915,2,0,'A bowl of noodle soup, please. There is wisdom in simplicity.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72915,2,1,'Just noodle soup for me. I still have a scroll to finish.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72915,3,0,'Ah. A clear broth, a clear mind.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72915,3,1,'Simple, and perfect.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72915,4,0,'That is far too fancy for me. A plain noodle soup, please.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72915,5,0,'I could have copied a whole scroll by now. Good day.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72916,2,0,'A bowl of noodle soup, please. There is wisdom in simplicity.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72916,2,1,'Just noodle soup for me. I still have a scroll to finish.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72916,3,0,'Ah. A clear broth, a clear mind.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72916,3,1,'Simple, and perfect.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72916,4,0,'That is far too fancy for me. A plain noodle soup, please.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72916,5,0,'I could have copied a whole scroll by now. Good day.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72917,2,0,'Pandaren Treasures, with everything in it! I was in the fields all day.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72917,2,1,'One Pandaren Treasures, please!',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72917,3,0,'Now that is a meal!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72917,3,1,'It tastes like home.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72917,4,0,'Hm. That is not a Pandaren Treasures.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72917,5,0,'Those turnips will not pull themselves. I have to go.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72918,2,0,'Pandaren Treasures, with everything in it! I was in the fields all day.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72918,2,1,'One Pandaren Treasures, please!',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72918,3,0,'Now that is a meal!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72918,3,1,'It tastes like home.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72918,4,0,'Hm. That is not a Pandaren Treasures.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72918,5,0,'Those turnips will not pull themselves. I have to go.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72919,2,0,'Dragon''s Nest for me! I only buy the best.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72919,2,1,'One Dragon''s Nest noodle soup! I made a fine deal today.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72919,3,0,'Worth every copper!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72919,3,1,'I could sell this in every town of Pandaria!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72919,4,0,'That is not what I ordered. Dragon''s Nest, if you please.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72919,5,0,'Time is money, and you have spent enough of mine.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72920,2,0,'Dragon''s Nest for me! I only buy the best.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72920,2,1,'One Dragon''s Nest noodle soup! I made a fine deal today.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72920,3,0,'Worth every copper!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72920,3,1,'I could sell this in every town of Pandaria!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72920,4,0,'That is not what I ordered. Dragon''s Nest, if you please.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72920,5,0,'Time is money, and you have spent enough of mine.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72921,2,0,'A bowl of noodle soup, please. There is wisdom in simplicity.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72921,2,1,'Just noodle soup for me. I still have a scroll to finish.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72921,3,0,'Ah. A clear broth, a clear mind.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72921,3,1,'Simple, and perfect.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72921,4,0,'That is far too fancy for me. A plain noodle soup, please.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72921,5,0,'I could have copied a whole scroll by now. Good day.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72922,2,0,'A bowl of noodle soup, please. There is wisdom in simplicity.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72922,2,1,'Just noodle soup for me. I still have a scroll to finish.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72922,3,0,'Ah. A clear broth, a clear mind.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72922,3,1,'Simple, and perfect.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72922,4,0,'That is far too fancy for me. A plain noodle soup, please.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72922,5,0,'I could have copied a whole scroll by now. Good day.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72923,2,0,'Pandaren Treasures, with everything in it! I was in the fields all day.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72923,2,1,'One Pandaren Treasures, please!',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72923,3,0,'Now that is a meal!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72923,3,1,'It tastes like home.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72923,4,0,'Hm. That is not a Pandaren Treasures.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72923,5,0,'Those turnips will not pull themselves. I have to go.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72924,2,0,'Pandaren Treasures, with everything in it! I was in the fields all day.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72924,2,1,'One Pandaren Treasures, please!',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72924,3,0,'Now that is a meal!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72924,3,1,'It tastes like home.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72924,4,0,'Hm. That is not a Pandaren Treasures.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72924,5,0,'Those turnips will not pull themselves. I have to go.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72925,2,0,'Dragon''s Nest for me! I only buy the best.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72925,2,1,'One Dragon''s Nest noodle soup! I made a fine deal today.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72925,3,0,'Worth every copper!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72925,3,1,'I could sell this in every town of Pandaria!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72925,4,0,'That is not what I ordered. Dragon''s Nest, if you please.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72925,5,0,'Time is money, and you have spent enough of mine.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72926,2,0,'Dragon''s Nest for me! I only buy the best.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72926,2,1,'One Dragon''s Nest noodle soup! I made a fine deal today.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72926,3,0,'Worth every copper!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72926,3,1,'I could sell this in every town of Pandaria!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72926,4,0,'That is not what I ordered. Dragon''s Nest, if you please.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72926,5,0,'Time is money, and you have spent enough of mine.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72948,2,0,'A bowl of noodle soup, please. There is wisdom in simplicity.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72948,2,1,'Just noodle soup for me. I still have a scroll to finish.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72948,3,0,'Ah. A clear broth, a clear mind.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72948,3,1,'Simple, and perfect.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72948,4,0,'That is far too fancy for me. A plain noodle soup, please.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72948,5,0,'I could have copied a whole scroll by now. Good day.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72949,2,0,'A bowl of noodle soup, please. There is wisdom in simplicity.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72949,2,1,'Just noodle soup for me. I still have a scroll to finish.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72949,3,0,'Ah. A clear broth, a clear mind.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72949,3,1,'Simple, and perfect.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72949,4,0,'That is far too fancy for me. A plain noodle soup, please.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72949,5,0,'I could have copied a whole scroll by now. Good day.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72950,2,0,'Pandaren Treasures, with everything in it! I was in the fields all day.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72950,2,1,'One Pandaren Treasures, please!',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72950,3,0,'Now that is a meal!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72950,3,1,'It tastes like home.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72950,4,0,'Hm. That is not a Pandaren Treasures.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72950,5,0,'Those turnips will not pull themselves. I have to go.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72951,2,0,'Pandaren Treasures, with everything in it! I was in the fields all day.',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72951,2,1,'One Pandaren Treasures, please!',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72951,3,0,'Now that is a meal!',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72951,3,1,'It tastes like home.',12,0,100,4,0,0,0,0,'guest of the noodle stand'),
(72951,4,0,'Hm. That is not a Pandaren Treasures.',12,0,100,274,0,0,0,0,'guest of the noodle stand'),
(72951,5,0,'Those turnips will not pull themselves. I have to go.',12,0,100,14,0,0,0,0,'guest of the noodle stand'),
(72925,0,0,'Wow, I have quite an appetite today!',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72926,0,0,'Wow, I have quite an appetite today!',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72948,0,0,'Wow, I have quite an appetite today!',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72949,0,0,'Wow, I have quite an appetite today!',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72950,0,0,'Wow, I have quite an appetite today!',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(72951,0,0,'Wow, I have quite an appetite today!',12,0,100,1,0,0,0,0,'guest of the noodle stand'),
(73316,13,0,'Lin! Somebody is waiting for a soup!',12,0,100,25,0,0,0,0,'Sungshin Ironpaw'),
(73316,13,1,'Lin, give our cook a hand with the tables!',12,0,100,25,0,0,0,0,'Sungshin Ironpaw'),
(873200,0,0,'One soup, still hot!',12,0,100,1,0,0,0,0,'Lin Chao-Wei'),
(873200,0,1,'Here you are. Thank you for waiting.',12,0,100,1,0,0,0,0,'Lin Chao-Wei');

-- Scenario The Secret Ingredient (map 1157): instance, access, graveyard, .tele, teleporter, the quest giver's way in
--
-- instance_template: script instance_the_secret_ingredient, parent 870 (the map the way out leads to). Players and
--   playerbots, 1 to 3: MapDifficulty.dbc of this stage has the limit, one difficulty. No dungeon finder: 3.3.5's
--   knows only groups of five with roles.
-- dungeon_access_template: level 230. A first run takes the id after the highest id of the other rows, a re-run
--   keeps it; game_tele, game_graveyard and dc_teleporter the same way.
-- game_graveyard: one inside the map, so whoever releases stays there; the instance script raises the dead after a
--   fight.
-- dc_teleporter: under the live menu "Scenarios and events", to the quest giver on map 870. He leads the group in,
--   playerbots included, by gossip (npc_dc_scenario_guide).

DELETE FROM `instance_template` WHERE `map` = 1157;
INSERT INTO `instance_template` (`map`, `parent`, `script`, `allowMount`) VALUES
(1157,870,'instance_the_secret_ingredient',0);

SET @DAT_ID := (SELECT `id` FROM `dungeon_access_template` WHERE `map_id` = 1157 ORDER BY `id` LIMIT 1);
SET @DAT_ID := CASE WHEN @DAT_ID IS NULL THEN (SELECT `id` + 1 FROM `dungeon_access_template` ORDER BY `id` DESC LIMIT 1) ELSE @DAT_ID END;
DELETE FROM `dungeon_access_template` WHERE `map_id` = 1157;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(@DAT_ID,1157,0,230,0,0,'The Secret Ingredient (scenario)');

SET @GY_ID := (SELECT `id` FROM `game_graveyard` WHERE `Map` = 1157 ORDER BY `id` LIMIT 1);
SET @GY_ID := CASE WHEN @GY_ID IS NULL THEN (SELECT `id` + 1 FROM `game_graveyard` ORDER BY `id` DESC LIMIT 1) ELSE @GY_ID END;
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 6863;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(@GY_ID,6863,0,'DC1157 The Secret Ingredient');

DELETE FROM `game_graveyard` WHERE `Map` = 1157;
INSERT INTO `game_graveyard` (`ID`, `Map`, `x`, `y`, `z`, `Comment`) VALUES
(@GY_ID,1157,-260.2,590.5,167.7,'DC1157 The Secret Ingredient');

SET @TELE_ID := (SELECT `id` FROM `game_tele` WHERE `name` = 'TheSecretIngredientInside' ORDER BY `id` LIMIT 1);
SET @TELE_ID := CASE WHEN @TELE_ID IS NULL THEN (SELECT `id` + 1 FROM `game_tele` ORDER BY `id` DESC LIMIT 1) ELSE @TELE_ID END;
DELETE FROM `game_tele` WHERE `name` = 'TheSecretIngredientInside';
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(@TELE_ID,-260.2,590.5,167.7,1.4,1157,'TheSecretIngredientInside');

SET @TP_MENU := (SELECT `id` FROM `dc_teleporter` WHERE `parent` = 0 AND `type` = 1 AND `name` = 'Scenarios and events' ORDER BY `id` LIMIT 1);
SET @TP_ID := (SELECT `id` FROM `dc_teleporter` WHERE `type` = 2 AND `map` = 870 AND `name` = 'The Secret Ingredient (230)' ORDER BY `id` LIMIT 1);
SET @TP_ID := CASE WHEN @TP_ID IS NULL THEN (SELECT `id` + 1 FROM `dc_teleporter` ORDER BY `id` DESC LIMIT 1) ELSE @TP_ID END;
DELETE FROM `dc_teleporter` WHERE `type` = 2 AND `map` = 870 AND `name` = 'The Secret Ingredient (230)';
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `faction`, `security_level`, `comment`, `icon`, `name`, `map`, `x`, `y`, `z`, `o`) VALUES
(@TP_ID,@TP_MENU,2,-1,0,'Scenario The Secret Ingredient: beside its quest giver',2,'The Secret Ingredient (230)',870,-241.5,575,167.75,2.86);

-- The quest giver outside is a spawn of the Valley of the Four Winds; only its ScriptName changes (it had none).
UPDATE `creature` SET `ScriptName` = 'npc_dc_scenario_guide' WHERE `guid` = 4414096 AND `id` = 64231;

-- Scenario The Secret Ingredient (map 1157): its quests
--
-- Given and paid by Sungshin Ironpaw (64231) at the Halfhill Market. 33027 once, 33146 is the daily, 33358 a small
--   daily bonus without tokens (MoP's bonus goal: 30,000 points; here twenty soups in a row).
-- Not here: 33018 and 33020 (an object of the Timeless Isle and the Sha of Doubt for cooks with skill 700).
--   Objective texts are ours where MoP's name the scenario finder.
-- Levels: QuestLevel -1, MinLevel 230. Money and XP difficulty as MoP, except (QUEST_FIX in dcfg_sis.py) 33027
--   LogDescription, QuestSortID, RewardAmount1, RewardItem1, RewardMoney, RewardXPDifficulty; 33146 LogDescription,
--   QuestSortID, RewardMoney, RewardXPDifficulty; 33358 LogDescription, QuestSortID, RewardAmount1, RewardItem1,
--   RewardMoney, RewardXPDifficulty.
-- Daily (Flags 0x1000, SpecialFlags 1; MoP: once): 33146, 33358. Each pays 100 Upgrade Tokens (300311) as well.
-- Needs 03_creature_templates.sql and this port's DBC tables. Undo: 08_quests_revert.sql.
-- note: 33027 QuestInfoID 98: QuestInfo not here -> 0
-- note: 33027 RewardDisplaySpell 145062: spell not here -> 0
-- note: 33027 RewardSpell 149113: spell not here -> 0
-- note: 33146 QuestInfoID 98: QuestInfo not here -> 0
-- note: 33146: MoP's currency [(402, 1)]: not ported
-- note: 33358 QuestInfoID 98: QuestInfo not here -> 0
-- note: 33358: MoP's currency [(402, 1)]: not ported

DELETE FROM `quest_template` WHERE `ID` IN (33027,33146,33358);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`, `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`, `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`, `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`, `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `RewardFactionFlags`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(33027,2,-1,230,5805,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,8,0,300311,100,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'The Secret Ingredient Is...','Tell Sungshin Ironpaw at the Halfhill Market when you are ready, and serve her customers at the noodle stand.','The best way to go about doing this is through hands-on experience.$B$BI''ve arranged for merchants, scholars, and farmers from all over Pandaria to come for a taste test of your soups. We''ll get the best results if you can match them to the soups they prefer.$B$BIt''s time to find the secret ingredient!','','Return to Sungshin Ironpaw at the Halfhill Market in the Valley of the Four Winds.',72984,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Find the Secret Ingredient','','','',18414),
(33146,2,-1,230,5805,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4096,0,300311,100,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Noodle Time','Complete a shift at Sungshin Ironpaw''s noodle stand in Halfhill.','Hello, $n. Care to work the noodle stand again?$B$BJust let me know when you''re ready to work another shift and I''ll get everything set up.','','Return to Sungshin Ironpaw at the Halfhill Market in the Valley of the Four Winds.',73417,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Complete a shift at the Halfhill noodle stand','','','',18414),
(33358,2,-1,230,5805,0,0,0,0,0,0,0,3,57000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Noodle Time: Bonus','Serve twenty soups in a row at Sungshin Ironpaw''s noodle stand in Halfhill. The row breaks when a customer leaves without a soup.','Hello, $n. Think you''re a truly extraordinary noodle chef?$B$BLet''s see what you''ve got!','','Return to Sungshin Ironpaw at the Halfhill Market in the Valley of the Four Winds.',74052,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Complete the bonus objective during the scenario: Noodle Time','','','',18414);

DELETE FROM `quest_template_addon` WHERE `ID` IN (33027,33146,33358);
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`) VALUES
(33027,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0),
(33146,0,0,0,33027,0,0,0,0,0,0,0,0,0,0,0,0,1),
(33358,0,0,0,33027,0,0,0,0,0,0,0,0,0,0,0,0,1);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (33027,33146,33358);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(33027,0,0,0,0,0,0,0,0,'Well done, $n. All those people came by to taste your noodle soup and YOU made them so happy!$B$BDon''t you see? The secret ingredient is in you!$B$BCome back whenever you like. Halfhill will always be hungry for your noodle soup!',18414),
(33146,0,0,0,0,0,0,0,0,'Great work $n! Everyone always loves it when they hear that you''ll be making noodle soup. People come from all over Pandaria just to try a taste.',18414),
(33358,0,0,0,0,0,0,0,0,'Excellent work $n! Everyone always loves it when they hear that you''ll be making noodle soup. People come from all over Pandaria just to try a taste.',18414);

DELETE FROM `quest_poi` WHERE `QuestID` IN (33027,33146,33358);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(33027,0,-1,870,1207,0,0,0,18414),
(33027,1,0,870,1207,0,0,0,18414),
(33027,2,0,870,1207,0,0,0,18414),
(33146,0,-1,870,1207,0,0,0,18414),
(33146,1,0,870,1207,0,0,0,18414),
(33146,2,0,870,1207,0,0,0,18414),
(33358,0,-1,870,1207,0,0,0,18414),
(33358,1,0,870,1207,0,0,0,18414),
(33358,2,0,870,1207,0,0,0,18414);

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (33027,33146,33358);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(33027,0,0,-245,576,18414),
(33027,1,0,-245,576,18414),
(33027,2,0,-241,567,18414),
(33146,0,0,-245,576,18414),
(33146,1,0,-245,576,18414),
(33146,2,0,-250,573,18414),
(33358,0,0,-245,576,18414),
(33358,1,0,-245,579,18414),
(33358,2,0,-241,573,18414);

DELETE FROM `creature_queststarter` WHERE `id` = 64231 AND `quest` IN (33027,33146,33358);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(64231,33027),
(64231,33146),
(64231,33358);

DELETE FROM `creature_questender` WHERE `id` = 64231 AND `quest` IN (33027,33146,33358);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(64231,33027),
(64231,33146),
(64231,33358);
