-- Mogu'shan Vaults: the four looks of Feng the Accursed. With each spirit an aura (115743 Fist, 115740 Spear, 115742 Staff, 115741 Shield) turns him into
-- one of these creatures; without a row the core shows its stand-in model. They are never spawned. Source: 5.4.8 dump, MoP CreatureDisplayInfo.
-- Undo: 12_feng_looks_revert.sql

DELETE FROM `creature_template` WHERE `entry` IN (60016,60018,60019,60020);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(60016,0,0,0,0,0,'Feng the Accursed','Keeper of Champion Spirits',NULL,0,233,233,2,35,0,1,2.5,1,1,20,3,0,2.0143,2000,2000,1,1,2,33555200,0,0,0,6,270532716,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,2,'',18414),
(60018,0,0,0,0,0,'Feng the Accursed','Keeper of Champion Spirits',NULL,0,233,233,2,35,0,1,2.5,1,1,20,3,0,2.0143,2000,2000,1,1,2,33555200,0,0,0,6,270532716,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,2,'',18414),
(60019,0,0,0,0,0,'Feng the Accursed','Keeper of Champion Spirits',NULL,0,233,233,2,35,0,1,2.5,1,1,20,3,0,2.0143,2000,2000,1,1,2,33555200,0,0,0,6,270532716,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,2,'',18414),
(60020,0,0,0,0,0,'Feng the Accursed','Keeper of Champion Spirits',NULL,0,233,233,2,35,0,1,2.5,1,1,20,3,0,2.0143,2000,2000,1,1,2,33555200,0,0,0,6,270532716,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,2,'',18414);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (60016,60018,60019,60020);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(60016,0,41192,1,1,18414),
(60018,0,41196,1,1,18414),
(60019,0,41194,1,1,18414),
(60020,0,41193,1,1,18414);

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (41193,41194,41196);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`, `VerifiedBuild`) VALUES
(41193,1.2,6,0,0,18414),
(41194,1.2,6,0,0,18414),
(41196,1.2,6,0,0,18414);
