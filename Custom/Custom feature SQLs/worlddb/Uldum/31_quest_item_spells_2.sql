-- DarkChaos: Uldum (map 752) quest-item spells, round 2, 2026-12-18. The two items 25_ left out: their use spells
-- were not in our Spell.dbc, so the items did nothing. The Cata 4.3.4 rows (plus what they trigger) are appended to
-- the staged Spell.dbc (_stage_questspells2_20261218, base 0cc6028b; effects with no 3.3.5 meaning rewritten or
-- dropped, visuals this client lacks zeroed). This file adds the world side.
--
-- APPLY ONLY AFTER that Spell.dbc is in this server's data/dbc, then restart (conditions, SmartAI and templates load
-- at startup). Earlier, the conditions name unknown spells and are skipped.
-- Re-runnable. Re-apply after a re-run of 08_smartai.sql or 28_error_fixes.sql: 08_ rewrites the Cursed Engineer's
-- rows and 28_ sets its AIName back to ''.
-- Revert: 31_quest_item_spells_2.revert.sql.
--
-- Item -> spell -> effect here.
--   62398 Holographic Projector  87020 -> 87018 puts a projection (new bunny 46682) 2 yd in front of you for 14 s.
--                                Its SmartAI picks one of three holograms: it takes the look of an Eredar (23334,
--                                dancing), a blue Mechanostrider (10666) or a shark (12203) and pulses 87316-87318
--                                each second for 10 s. Cursed Engineers within 11 yd of it turn friendly, face it,
--                                say their line after 2 s and turn hostile again after 6 s (Neltharion's lists
--                                4661700-4661702, already in 08_) (27761). The Cata hologram visuals 18506/18511 are
--                                not in this client, hence the morphs.
--   62813 Refurbished Trooper    88236 turns you into a Schnottz Air Trooper (46979) for 30 min, in Schnottz's
--         Uniform                Landing (area 5602) only; cancel it from the buff bar (27969). Cosmetic: the
--                                Slacking Laborers answer the gossip with or without it.

-- 1. The projection: an invisible bunny (model 11686) the SmartAI below gives a look.
DELETE FROM `creature_template` WHERE `entry` = 46682;
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`,
    `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`,
    `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`,
    `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`,
    `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`,
    `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`,
    `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`,
    `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(46682, 0, 0, 0, 0, 0, 'Holographic Projection', '', '', 0, 1, 1, 2, 35, 0, 1, 1.14286, 1, 1, 20, 0, 0, 1, 2000,
    2000, 1, 1, 1, 33555200, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0, '',
    15595);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 46682;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(46682, 0, 11686, 1, 1, 15595);

-- 2. SmartAI: the projection picks a hologram; the Cursed Engineers answer it (Neltharion's rows 0-2, with a 12 s
--    cooldown in place of its marker aura 151082, which no source has).
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 46617 AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46617 AND `source_type` = 0 AND `id` IN (0, 1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46682 AND `source_type` = 0 AND `id` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (4668200, 4668201, 4668202) AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(46682, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 87, 4668200, 4668201, 4668202, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Holographic Projection - summoned - one of lists 4668200-4668202 (the hologram) (Uldum fix 31)'),
(4668200, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 23334, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Holographic Projection list - look of an Eredar (display 23334) (Uldum fix 31)'),
(4668200, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 17, 10, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Holographic Projection list - dance (Uldum fix 31)'),
(4668200, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 87317, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Holographic Projection list - cast Holographic Projector Periodic - Eredar 87317 (Uldum fix 31)'),
(4668201, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 10666, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Holographic Projection list - look of a blue Mechanostrider (display 10666) (Uldum fix 31)'),
(4668201, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 87318, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Holographic Projection list - cast Holographic Projector Periodic - Strider 87318 (Uldum fix 31)'),
(4668202, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 3, 0, 12203, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Holographic Projection list - look of a shark (display 12203) (Uldum fix 31)'),
(4668202, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 87316, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Holographic Projection list - cast Holographic Projector Periodic - Shark 87316 (Uldum fix 31)'),
(46617, 0, 0, 0, 8, 0, 100, 0, 87122, 0, 12000, 12000, 0, 0, 80, 4661700, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Cursed Engineer - sees the Eredar hologram 87122 - list 4661700 (friendly, faces it, talks) (Uldum fix 31)'),
(46617, 0, 1, 0, 8, 0, 100, 0, 87125, 0, 12000, 12000, 0, 0, 80, 4661701, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Cursed Engineer - sees the Mechanostrider hologram 87125 - list 4661701 (Uldum fix 31)'),
(46617, 0, 2, 0, 8, 0, 100, 0, 87126, 0, 12000, 12000, 0, 0, 80, 4661702, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Cursed Engineer - sees the shark hologram 87126 - list 4661702 (Uldum fix 31)');

-- 3. Target and cast conditions (13 = implicit target, group = effect mask; 17 = cast).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87020;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87122;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87125;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87126;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 88236;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 87020, 0, 0, 29, 0, 46682, 30, 0, 1, 0, 0, '',
    'DC Uldum quest item spells 2: Holographic Projector: no projection already running within 30 yd'),
(13, 1, 87122, 0, 0, 31, 0, 3, 46617, 0, 0, 0, 0, '',
    'DC Uldum quest item spells 2: Projector Effect - Eredar: hits Cursed Engineers'),
(13, 1, 87122, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, '', 'DC Uldum quest item spells 2: Projector Effect - Eredar: alive'),
(13, 1, 87125, 0, 0, 31, 0, 3, 46617, 0, 0, 0, 0, '',
    'DC Uldum quest item spells 2: Projector Effect - Strider: hits Cursed Engineers'),
(13, 1, 87125, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, '', 'DC Uldum quest item spells 2: Projector Effect - Strider: alive'),
(13, 1, 87126, 0, 0, 31, 0, 3, 46617, 0, 0, 0, 0, '',
    'DC Uldum quest item spells 2: Projector Effect - Shark: hits Cursed Engineers'),
(13, 1, 87126, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, '', 'DC Uldum quest item spells 2: Projector Effect - Shark: alive'),
(17, 0, 88236, 0, 0, 23, 0, 5602, 0, 0, 0, 39, 0, '',
    'DC Uldum quest item spells 2: Refurbished Trooper Uniform: only in Schnottz''s Landing (area 5602)');
