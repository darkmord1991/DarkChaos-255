-- The Stonecore (map 725): creature templates, normal and heroic
--
-- Copied from cata_world (TDB 434, its ScriptNames match the ported C++), the way BlackwingDescent/01_ and 07_ do it:
-- INSERT ... SELECT across schemas, so cata_world must be on the same MySQL server (it is, next to acore_world).
-- 50 entries: the 25 spawned entries the server lacks, the script- and spell-summoned ones (Corborus, Slabhide,
-- Bouncer Spike, Seismic Shard, Gravity Well, Imp, Stalactite / Lava Fissure triggers, Thrashing Charge, Rock Borer
-- 43917, Crystal Shard, Rupture, Rupture Controller), and every heroic entry (49xxx). Ozruk 42188 / 49654 existed
-- here without ScriptName and are replaced. Shared entries that already exist (World Trigger 22515, Generic Trigger
-- LAB 40350, Summon Enabler Stalker 53488, the three Shale Hatchlings) are left alone.
--
-- Cata -> this core:
--   * levels stay Cata's (normal 82-84, heroic 85-87; the band decision for Deepholm is still open). exp = 2.
--   * modelid1-4 + scale -> creature_template_model (Probability 1). resistance / spell columns are all 0 in the source.
--   * Heroic entries get the normal entry's faction / unit_class / npcflag / family / type / dmgschool (ObjectMgr
--     logs any difference), no AIName or ScriptName (the normal entry's are used), and lose Cata's " (1)" name suffix.
--   * lootid only where cata_world has loot rows for it (rev ...012); pickpocket / skin loot 0.
--   * AIName 'SmartAI' only on the ten entries rev ...011 gives rows; NullCreatureAI kept on the teleporters.
--   * CreatureImmunitiesId -361 (the immunity set of the WotLK dungeon bosses) for the four bosses and Millhouse, in
--     place of Cata's mechanic_immune_mask, which this core has no column for.
--   * flags_extra keeps Cata's bits (same meanings here), plus NO_MOVE_FLAGS_UPDATE (0x200) on the creatures whose
--     C++ switches gravity itself: Azil, Slabhide, Seismic Shard, Rock Borer 43917 (and their heroic entries).
--     Without it Creature::UpdateMovementFlags drops the scripted flight next to the floor.
--   * Teleporters 51396 / 51397 get UNIT_NPC_FLAG_SPELLCLICK (cata has npcflag 0; this core does not add it from
--     npc_spellclick_spells).
--
-- Stand-in displays: four Cata displays are not in this server's CreatureDisplayInfo.dbc (Corborus 33477, Slabhide
-- 36476, Rupture 36550, Crystal Shard 37175; the 12-05 DBC pass took its list from the spawned entries only). Without a
-- model the bosses would not spawn, so they get existing displays until the models are ported:
--   Corborus 43438/49642 -> 33863 (Rock Borer) x4; Slabhide 43214/49538 -> 33560 (Stone Drake) x2;
--   Rupture 49576 -> 31124 (Bouncer Spike: Cata's 36550 is the same model, 3285, at scale 0.75); Crystal Shard
--   49267 -> 19688 (Crystalspawn Giant) x0.35. Replace these rows when the real displays land.

-- ---------------------------------------------------------------------------
-- creature_template
-- ---------------------------------------------------------------------------
DELETE FROM `creature_template` WHERE `entry` IN (42188,42189,42333,42355,42428,42499,42691,42692,42695,42696,42789,
42808,42810,42845,43014,43159,43214,43242,43357,43391,43430,43438,43537,43662,43743,43917,49267,49576,49597,50048,51396,
51397,49538,49624,49642,49647,49648,49653,49654,49655,49656,49660,49661,49662,49663,49664,49665,49666,49667,49669);

INSERT INTO `creature_template`
    (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`,
     `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
     `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`,
     `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`,
     `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`,
     `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`,
     `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`,
     `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`)
SELECT
    ct.`entry`, ct.`difficulty_entry_1`, ct.`difficulty_entry_2`, ct.`difficulty_entry_3`, ct.`KillCredit1`, ct.`KillCredit2`,
    IF(ct.`name` LIKE '% (1)', LEFT(ct.`name`, CHAR_LENGTH(ct.`name`) - 4), ct.`name`), ct.`subname`, ct.`IconName`,
    ct.`gossip_menu_id`, ct.`minlevel`, ct.`maxlevel`, 2, ct.`faction`,
    ct.`npcflag` | IF(ct.`entry` IN (51396,51397), 16777216, 0),
    ct.`speed_walk`, ct.`speed_run`, 1, 1, 20, ct.`rank`, ct.`dmgschool`,
    ct.`DamageModifier`, ct.`BaseAttackTime`, ct.`RangeAttackTime`, ct.`BaseVariance`, ct.`RangeVariance`, ct.`unit_class`,
    ct.`unit_flags`, ct.`unit_flags2`, 0, ct.`family`, ct.`type`, ct.`type_flags`,
    IF(ct.`lootid` <> 0 AND EXISTS (SELECT 1 FROM `cata_world`.`creature_loot_template` l WHERE l.`Entry` = ct.`lootid`),
       ct.`lootid`, 0), 0,
    0, 0, ct.`VehicleId`, ct.`mingold`, ct.`maxgold`,
    CASE WHEN ct.`entry` IN (42691,42692,42696,42789,42808,42810,43014,43430,43537,49576) THEN 'SmartAI'
         WHEN ct.`entry` IN (51396,51397) THEN 'NullCreatureAI' ELSE '' END,
    ct.`MovementType`, ct.`HoverHeight`,
    ct.`HealthModifier`, ct.`ManaModifier`, ct.`ArmorModifier`, ct.`ExperienceModifier`, 0, ct.`movementId`,
    ct.`RegenHealth`, IF(ct.`entry` IN (42188,49654,42333,49624,43214,49538,43438,49642,43391,49653), -361, 0),
    ct.`flags_extra` | IF(ct.`entry` IN (42333,49624,43214,49538,42355,43917,49656), 512, 0),
    ct.`ScriptName`, 15595
FROM `cata_world`.`creature_template` ct
WHERE ct.`entry` IN (42188,42189,42333,42355,42428,42499,42691,42692,42695,42696,42789,42808,42810,42845,43014,43159,
43214,43242,43357,43391,43430,43438,43537,43662,43743,43917,49267,49576,49597,50048,51396,51397,49538,49624,49642,49647,
49648,49653,49654,49655,49656,49660,49661,49662,49663,49664,49665,49666,49667,49669);

-- Heroic entries: the fields ObjectMgr::CheckCreatureTemplate requires to match the normal entry.
UPDATE `creature_template` h
JOIN `creature_template` n ON n.`difficulty_entry_1` = h.`entry`
SET h.`faction` = n.`faction`, h.`unit_class` = n.`unit_class`, h.`npcflag` = n.`npcflag`, h.`family` = n.`family`,
    h.`type` = n.`type`, h.`dmgschool` = n.`dmgschool`, h.`exp` = n.`exp`, h.`AIName` = '', h.`ScriptName` = ''
WHERE n.`entry` IN (42188,42333,42428,42691,42692,42695,42696,42789,42808,42810,42845,43214,43391,43430,43438,43537,
43662,43917);

-- ---------------------------------------------------------------------------
-- creature_template_model (Cata displays; four stand-ins, see the header)
-- ---------------------------------------------------------------------------
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (42188,42189,42333,42355,42428,42499,42691,42692,42695,42696,
42789,42808,42810,42845,43014,43159,43214,43242,43357,43391,43430,43438,43537,43662,43743,43917,49267,49576,49597,50048,
51396,51397,49538,49624,49642,49647,49648,49653,49654,49655,49656,49660,49661,49662,49663,49664,49665,49666,49667,49669);

INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT m.`entry`, m.`idx`, m.`display`, m.`scale`, 1, 15595
FROM (
    SELECT `entry`, 0 AS `idx`, `modelid1` AS `display`, `scale` FROM `cata_world`.`creature_template` WHERE `modelid1` <> 0
    UNION ALL SELECT `entry`, 1, `modelid2`, `scale` FROM `cata_world`.`creature_template` WHERE `modelid2` <> 0
    UNION ALL SELECT `entry`, 2, `modelid3`, `scale` FROM `cata_world`.`creature_template` WHERE `modelid3` <> 0
    UNION ALL SELECT `entry`, 3, `modelid4`, `scale` FROM `cata_world`.`creature_template` WHERE `modelid4` <> 0
) m
WHERE m.`entry` IN (42188,42189,42333,42355,42428,42499,42691,42692,42695,42696,42789,42808,42810,42845,43014,43159,
43214,43242,43357,43391,43430,43438,43537,43662,43743,43917,49267,49576,49597,50048,51396,51397,49538,49624,49642,49647,
49648,49653,49654,49655,49656,49660,49661,49662,49663,49664,49665,49666,49667,49669)
  AND m.`entry` NOT IN (43438,49642,43214,49538,49576,49267);

INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(43438,0,33863,4,1,0),     -- Corborus: Rock Borer stand-in for Cata 33477
(49642,0,33863,4,1,0),
(43214,0,33560,2,1,0),     -- Slabhide: Stone Drake stand-in for Cata 36476
(49538,0,33560,2,1,0),
(49576,0,31124,1.6667,1,0), -- Rupture: Cata 36550 is model 3285 at 0.75; 31124 is 3285 at 0.45
(49267,0,19688,0.35,1,0);  -- Crystal Shard: stand-in for Cata 37175

-- ---------------------------------------------------------------------------
-- creature_template_addon (bytes re-packed: bytes1 = StandState | VisFlags << 16 | AnimTier << 24,
-- bytes2 = SheathState | PvPFlags << 8). Crystal Shard's aura 92079 exists in no client data here and is dropped.
-- ---------------------------------------------------------------------------
DELETE FROM `creature_template_addon` WHERE `entry` IN (42188,42189,42333,42355,42428,42499,42691,42692,42695,42696,
42789,42808,42810,42845,43014,43159,43214,43242,43357,43391,43430,43438,43537,43662,43743,43917,49267,49576,49597,50048,
51396,51397,49538,49624,49642,49647,49648,49653,49654,49655,49656,49660,49661,49662,49663,49664,49665,49666,49667,49669);

INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`)
SELECT a.`entry`, 0, a.`mount`, a.`StandState` | (a.`VisFlags` << 16) | (a.`AnimTier` << 24), a.`SheathState` | (a.`PvPFlags` << 8),
    a.`emote`, COALESCE(a.`visibilityDistanceType`, 0), NULLIF(IF(a.`auras` = '92079', '', a.`auras`), '')
FROM `cata_world`.`creature_template_addon` a
WHERE a.`entry` IN (42188,42189,42333,42355,42428,42499,42691,42692,42695,42696,42789,42808,42810,42845,43014,43159,
43214,43242,43357,43391,43430,43438,43537,43662,43743,43917,49267,49576,49597,50048,51396,51397,49538,49624,49642,49647,
49648,49653,49654,49655,49656,49660,49661,49662,49663,49664,49665,49666,49667,49669);

-- ---------------------------------------------------------------------------
-- creature_template_movement: the two hovering teleporters and the Seismic Shard (nelt_world InhabitType 7 / 4;
-- cata_world has no such column). Ground 1, Flight 1 = DisableGravity.
-- ---------------------------------------------------------------------------
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (42355,51396,51397);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(42355,1,0,1,0,0,0,0),
(51396,1,1,1,0,0,0,0),
(51397,1,1,1,0,0,0,0);

-- ---------------------------------------------------------------------------
-- creature_model_info for the 21 displays the 12-05 DBC pass added (none exist here; verified 2026-12-06).
-- ---------------------------------------------------------------------------
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (36695,37213,37214,37215,37216,37217,37218,37219,37220,37221,
37222,37223,37226,37227,37228,37234,37235,37236,37237,37238,37355);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`, `VerifiedBuild`)
SELECT m.`DisplayID`, m.`BoundingRadius`, m.`CombatReach`, m.`Gender`, 0, 15595
FROM `cata_world`.`creature_model_info` m
WHERE m.`DisplayID` IN (36695,37213,37214,37215,37216,37217,37218,37219,37220,37221,37222,37223,37226,37227,37228,37234,
37235,37236,37237,37238,37355);

-- ---------------------------------------------------------------------------
-- creature_equip_template (all 12 items are in this server's Item.dbc; the spawns in rev ...010 use set 1)
-- ---------------------------------------------------------------------------
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (42188,42189,42333,42355,42428,42499,42691,42692,42695,42696,
42789,42808,42810,42845,43014,43159,43214,43242,43357,43391,43430,43438,43537,43662,43743,43917,49267,49576,49597,50048,
51396,51397,49538,49624,49642,49647,49648,49653,49654,49655,49656,49660,49661,49662,49663,49664,49665,49666,49667,49669);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`)
SELECT e.`CreatureID`, e.`ID`, e.`ItemID1`, e.`ItemID2`, e.`ItemID3`, 15595
FROM `cata_world`.`creature_equip_template` e
WHERE e.`CreatureID` IN (42188,42189,42333,42355,42428,42499,42691,42692,42695,42696,42789,42808,42810,42845,43014,43159,
43214,43242,43357,43391,43430,43438,43537,43662,43743,43917,49267,49576,49597,50048,51396,51397,49538,49624,49642,49647,
49648,49653,49654,49655,49656,49660,49661,49662,49663,49664,49665,49666,49667,49669);
