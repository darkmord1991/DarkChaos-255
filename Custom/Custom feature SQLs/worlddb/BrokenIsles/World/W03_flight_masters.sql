-- Broken Isles: flight masters the zone import could not bring, and the masters of our own two points.
-- Written by tools/w_taxi.py. After the zones' 02_ and 04_ files (their templates and looks are used).
-- Needs the staged TaxiNodes, TaxiPath and TaxiPathNode rows on the server and in the clients.

DELETE FROM `creature_template` WHERE `entry` IN (90639, 100559, 111314, 111418, 110971, 111420);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(90639, 0, 0, 0, 0, 0, 'Stagtamer Maliana', 'Flight Master', NULL, 0, 238, 238, 2, 35, 8192, 1, 1.1429, 1, 1, 20, 0, 0, 1, 2000, 2000, 1, 1, 2, 33536, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0, '', 26972),
(100559, 0, 0, 0, 0, 0, 'Lassa Skymane', 'Flight Master', NULL, 0, 244, 244, 2, 2785, 8192, 1, 1.1429, 1, 1, 20, 0, 0, 0.8475, 2000, 2000, 1, 1, 1, 32768, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 16.9956, 1, 1, 1, 0, 0, 1, 0, 0, '', 26972),
(111314, 0, 0, 0, 0, 0, 'Visser the Scalekeeper', 'Flight Master', NULL, 0, 248, 248, 2, 35, 8192, 1, 1.1429, 1, 1, 20, 1, 0, 1, 2000, 2000, 1, 1, 2, 33536, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 15, 1, 1, 1, 0, 0, 1, 0, 0, '', 26972),
(111418, 0, 0, 0, 0, 0, 'Trainee Starwhisper', 'Flight Master', NULL, 0, 234, 234, 2, 35, 8192, 1, 1.1429, 1, 1, 20, 0, 0, 0.844, 2000, 2000, 1, 1, 4, 32768, 2048, 0, 0, 7, 4096, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 0.9952, 1, 1, 1, 0, 0, 1, 0, 0, '', 26972),
(110971, 0, 0, 0, 0, 0, 'Adept Jena Moonrath', 'Flight Master', NULL, 0, 234, 234, 2, 35, 8192, 1, 1.1429, 1, 1, 20, 0, 0, 0.844, 2000, 2000, 1, 1, 1, 32768, 2048, 0, 0, 7, 4096, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 0.9952, 1, 1, 1, 0, 0, 1, 0, 0, '', 26972),
(111420, 0, 0, 0, 0, 0, 'Fluga the Scalekeeper', 'Flight Master', NULL, 0, 248, 248, 2, 35, 8192, 1, 1.1429, 1, 1, 20, 1, 0, 1, 2000, 2000, 1, 1, 2, 33536, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 15, 1, 1, 1, 0, 0, 1, 0, 0, '', 26972);

DELETE FROM `creature_template_model` WHERE (`CreatureID`, `Idx`) IN ((90639, 0), (100559, 0), (111314, 0), (111418, 0), (110971, 0), (111420, 0));
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(90639, 0, 31228, 1, 1, 26972),
(100559, 0, 65469, 1, 1, 26972),
(111314, 0, 70871, 1, 1, 26972),
(111418, 0, 71861, 1, 1, 26972),
(110971, 0, 71858, 1, 1, 26972),
(111420, 0, 70871, 1, 1, 26972);

DELETE FROM `creature` WHERE `guid` IN (5716180, 5716181, 5716182, 5716183, 5716184, 5716185, 5716186, 5716187);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(5716180, 90639, 1220, 7334, 7535, 1, 1, 0, 1411.44, 7142.12, 61.389, 3.42, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'BI-WORLD flight master of Challiane''s Terrace, Azsuna'),
(5716181, 100559, 1220, 7503, 7949, 1, 1, 0, 3896.98, 3501.42, 800.452, 3.37, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'BI-WORLD flight master of Stonehoof Watch, Highmountain'),
(5716182, 111314, 1220, 7541, 7857, 1, 1, 0, 4764.16, -180.46, 17.002, 4.25, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'BI-WORLD flight master of Shield''s Rest, Stormheim'),
(5716183, 111418, 1220, 7334, 8370, 1, 1, 0, -1801.61, 6421.05, 178.719, 4.01, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'BI-WORLD flight master of Watchers'' Aerie, Azsuna'),
(5716184, 110971, 1220, 7334, 8350, 1, 1, 0, -227.23, 7734.89, 139.238, 3.09, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'BI-WORLD flight master of Illidari Perch, Azsuna'),
(5716185, 111420, 1220, 7541, 8393, 1, 1, 0, 1800.12, 1809.34, 298.393, 2.64, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'BI-WORLD flight master of Hafr Fjall, Stormheim'),
(5716186, 111675, 1220, 7637, 8434, 1, 1, 0, 427, 4033, 1.439, 3.9, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'BI-WORLD flight master of The Waning Crescent, Suramar'),
(5716187, 111675, 1220, 7637, 7963, 1, 1, 0, 1287, 4396, 113.013, 3.9, 300, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'BI-WORLD flight master of The Grand Promenade, Suramar');
