-- Lost City of the Tol'vir (map 755): creature templates, normal and heroic, in the Uldum band (160-170)
--
-- Copied from cata_world (TDB 434; its ScriptNames match the CataTC scripts ported to src/server/scripts/DC/
-- LostCityOfTheTolvir) the way Stonecore's rev ...009 does it: INSERT ... SELECT across schemas, cata_world on the same
-- MySQL server. 91 entries: the 62 normal ones the instance spawns, summons (boss spells, SmartAI, scripts) or scripts
-- (wind tunnels, land mines, Augh), and their 29 heroic entries. Entries that already exist here are shared and left
-- alone: 37231 Rope Beam Stalker, 47720 Camel, 50038 Captain Hadan, 53488 Summon Enabler Stalker and the critters
-- (49725, 49732, 49743, 49835, 50490, 50491, 50496).
--
-- Cata -> this core:
--   * modelid1-4 + scale -> creature_template_model. Every display is in this server's CreatureDisplayInfo.dbc since
--     the step-3 DBC deploy (27 were added then).
--   * Heroic entries get the normal entry's faction / unit_class / npcflag / family / type / dmgschool / exp and no
--     AIName / ScriptName (ObjectMgr::CheckCreatureTemplate), and lose Cata's " (1)" name suffix.
--   * AIName: Cata's value (SmartAI rows come in 05_). lootid only where cata_world or bfa_world has rows (06_).
--   * CreatureImmunitiesId -361 (WotLK dungeon boss immunities) on the bosses, normal and heroic.
--   * flags_extra keeps Cata's bits (same meanings here), | 0x200 (NO_MOVE_FLAGS_UPDATE) on the creatures whose
--     gravity the C++ switches: Siamat (normal + heroic) and the Wind Tunnel, which also keeps UNIT_NPC_FLAG_SPELLCLICK.
--   * Wind Tunnel / landing zone float (creature_template_movement Flight 1, Cata static flag FLOATING).
--   * Barim's spirit realm: Cata phase 173 becomes phasemask 2 (see 82139 in 01_ and the C++).
--
-- BAND (owner's plan for the 160-220 band: Uldum 160-170, its dungeon normal 164-166 / heroic 168-170). Same rule as
-- Stonecore's rev ...020, computed here from the freshly inserted Cata values, so the file stays idempotent:
--   level   boss 166 / heroic 170, elite 165 / 169, add 164 / 168, mechanics and friendly NPCs 166.
--   health  each creature keeps its stock HP as a multiple of a same-level player, P(L) = 13134 + (L - 80) * 515;
--           heroic: its own ratio or the normal one x 1.35, whichever is higher.
--   damage  bosses 11 %, trash elites 7.5 % of P per swing, adds keep their own ratio; heroic x 1.2.
--   coin    stock coin x new level / stock level.
-- Verify after apply (same query as Stonecore's rev ...020 with the entry list below).

-- ---------------------------------------------------------------------------
-- creature_template
-- ---------------------------------------------------------------------------
DELETE FROM `creature_template` WHERE `entry` IN (43612,43614,43650,43655,43658,43801,43817,43926,43927,43934,44234,
44261,44541,44577,44586,44704,44709,44711,44712,44713,44796,44798,44819,44840,44896,44897,44898,44922,44924,44926,44932,
44976,44977,44980,44981,44982,45001,45007,45062,45063,45065,45096,45097,45122,45124,45126,45259,45268,45269,45342,45377,
45378,45379,48092,48097,48904,48906,48907,49045,49219,50036,50037,
48932,48951,48953,48954,49043,49220,49256,49257,49258,49260,49311,49315,49317,49318,49319,49320,49321,49322,49323,49324,
49325,49326,49327,49328,49330,49331,49333,49334,51088);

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
    ct.`entry`, ct.`difficulty_entry_1`, 0, 0, ct.`KillCredit1`, ct.`KillCredit2`,
    IF(ct.`name` LIKE '% (1)', LEFT(ct.`name`, CHAR_LENGTH(ct.`name`) - 4), ct.`name`), ct.`subname`, ct.`IconName`,
    ct.`gossip_menu_id`, ct.`minlevel`, ct.`maxlevel`, 2, ct.`faction`,
    ct.`npcflag` | IF(ct.`entry` = 48092, 16777216, 0),
    ct.`speed_walk`, ct.`speed_run`, 1, 1, 20, ct.`rank`, ct.`dmgschool`,
    ct.`DamageModifier`, ct.`BaseAttackTime`, ct.`RangeAttackTime`, ct.`BaseVariance`, ct.`RangeVariance`, ct.`unit_class`,
    ct.`unit_flags`, ct.`unit_flags2`, 0, ct.`family`, ct.`type`, ct.`type_flags`,
    IF(ct.`lootid` <> 0 AND (EXISTS (SELECT 1 FROM `cata_world`.`creature_loot_template` l WHERE l.`Entry` = ct.`lootid`)
        OR EXISTS (SELECT 1 FROM `bfa_world`.`creature_loot_template` b WHERE b.`Entry` = ct.`lootid`)), ct.`lootid`,
        IF(EXISTS (SELECT 1 FROM `bfa_world`.`creature_loot_template` b WHERE b.`Entry` = ct.`entry`), ct.`entry`, 0)),
    0, 0, 0, ct.`VehicleId`, ct.`mingold`, ct.`maxgold`,
    IF(ct.`AIName` IN ('SmartAI', 'NullCreatureAI', 'PassiveAI', 'AggressorAI', 'ReactorAI', 'CritterAI', 'TriggerAI'),
        ct.`AIName`, ''),
    ct.`MovementType`, ct.`HoverHeight`,
    ct.`HealthModifier`, ct.`ManaModifier`, ct.`ArmorModifier`, ct.`ExperienceModifier`, 0, ct.`movementId`,
    ct.`RegenHealth`, IF(ct.`entry` IN (44577,48932,43614,49043,49045,43612,48951,44819,51088), -361, 0),
    ct.`flags_extra` | IF(ct.`entry` IN (44819,51088,48092), 512, 0),
    ct.`ScriptName`, 15595
FROM `cata_world`.`creature_template` ct
WHERE ct.`entry` IN (43612,43614,43650,43655,43658,43801,43817,43926,43927,43934,44234,44261,44541,44577,44586,44704,
44709,44711,44712,44713,44796,44798,44819,44840,44896,44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,44982,
45001,45007,45062,45063,45065,45096,45097,45122,45124,45126,45259,45268,45269,45342,45377,45378,45379,48092,48097,48904,
48906,48907,49045,49219,50036,50037,
48932,48951,48953,48954,49043,49220,49256,49257,49258,49260,49311,49315,49317,49318,49319,49320,49321,49322,49323,49324,
49325,49326,49327,49328,49330,49331,49333,49334,51088);

-- Heroic entries: the fields ObjectMgr::CheckCreatureTemplate requires to match the normal entry.
UPDATE `creature_template` h
JOIN `creature_template` n ON n.`difficulty_entry_1` = h.`entry`
SET h.`faction` = n.`faction`, h.`unit_class` = n.`unit_class`, h.`npcflag` = n.`npcflag`, h.`family` = n.`family`,
    h.`type` = n.`type`, h.`dmgschool` = n.`dmgschool`, h.`exp` = n.`exp`, h.`AIName` = '', h.`ScriptName` = ''
WHERE n.`entry` IN (43612,43614,43658,43927,43934,44261,44577,44704,44819,44896,44897,44898,44922,44924,44926,44932,
44976,44977,44980,44981,44982,45062,45063,45097,45122,45259,45268,45269,49219);

-- ---------------------------------------------------------------------------
-- Band: health / damage first (they read the Cata levels), heroic before normal (it reads the normal Cata values),
-- then coin, then the levels.
-- ---------------------------------------------------------------------------
UPDATE `creature_template` h
JOIN `creature_template` n ON n.`difficulty_entry_1` = h.`entry`
JOIN (SELECT 44577 AS `entry`, 'boss' AS `role` UNION ALL SELECT 43614, 'boss' UNION ALL SELECT 43612, 'boss'
    UNION ALL SELECT 44819, 'boss' UNION ALL SELECT 44896, 'elite' UNION ALL SELECT 44897, 'elite'
    UNION ALL SELECT 44898, 'elite' UNION ALL SELECT 44922, 'elite' UNION ALL SELECT 44924, 'elite'
    UNION ALL SELECT 44926, 'elite' UNION ALL SELECT 44932, 'elite' UNION ALL SELECT 44976, 'elite'
    UNION ALL SELECT 44977, 'elite' UNION ALL SELECT 44980, 'elite' UNION ALL SELECT 44981, 'elite'
    UNION ALL SELECT 44982, 'elite' UNION ALL SELECT 45062, 'elite' UNION ALL SELECT 45097, 'elite'
    UNION ALL SELECT 45122, 'elite' UNION ALL SELECT 44261, 'elite' UNION ALL SELECT 43927, 'elite'
    UNION ALL SELECT 45259, 'elite' UNION ALL SELECT 45268, 'elite' UNION ALL SELECT 45269, 'elite'
    UNION ALL SELECT 43658, 'add' UNION ALL SELECT 43934, 'add' UNION ALL SELECT 44704, 'add'
    UNION ALL SELECT 45063, 'add' UNION ALL SELECT 49219, 'add') r ON r.`entry` = n.`entry`
JOIN `creature_classlevelstats` cn ON cn.`level` = n.`minlevel` AND cn.`class` = n.`unit_class`
JOIN `creature_classlevelstats` ch ON ch.`level` = h.`minlevel` AND ch.`class` = h.`unit_class`
JOIN `creature_classlevelstats` cx ON cx.`class` = h.`unit_class`
    AND cx.`level` = CASE r.`role` WHEN 'boss' THEN 170 WHEN 'elite' THEN 169 ELSE 168 END
SET h.`HealthModifier` = GREATEST(ch.`basehp2` * h.`HealthModifier` / (13134 + (h.`minlevel` - 80) * 515),
        cn.`basehp2` * n.`HealthModifier` / (13134 + (n.`minlevel` - 80) * 515) * 1.35)
        * (13134 + (cx.`level` - 80) * 515) / cx.`basehp2`,
    h.`DamageModifier` = CASE r.`role` WHEN 'boss' THEN 0.110 WHEN 'elite' THEN 0.075
        ELSE cn.`damage_exp2` * n.`DamageModifier` * 1.25 / (13134 + (n.`minlevel` - 80) * 515) END
        * 1.2 * (13134 + (cx.`level` - 80) * 515) / (cx.`damage_exp2` * 1.25)
WHERE cn.`basehp2` > 0 AND ch.`basehp2` > 0 AND cx.`basehp2` > 0 AND cx.`damage_exp2` > 0;

UPDATE `creature_template` t
JOIN (SELECT 44577 AS `entry`, 'boss' AS `role`, 166 AS `lvl` UNION ALL SELECT 43614, 'boss', 166
    UNION ALL SELECT 43612, 'boss', 166 UNION ALL SELECT 44819, 'boss', 166 UNION ALL SELECT 49045, 'boss_hc', 170
    UNION ALL SELECT 44896, 'elite', 165 UNION ALL SELECT 44897, 'elite', 165 UNION ALL SELECT 44898, 'elite', 165
    UNION ALL SELECT 44922, 'elite', 165 UNION ALL SELECT 44924, 'elite', 165 UNION ALL SELECT 44926, 'elite', 165
    UNION ALL SELECT 44932, 'elite', 165 UNION ALL SELECT 44976, 'elite', 165 UNION ALL SELECT 44977, 'elite', 165
    UNION ALL SELECT 44980, 'elite', 165 UNION ALL SELECT 44981, 'elite', 165 UNION ALL SELECT 44982, 'elite', 165
    UNION ALL SELECT 45062, 'elite', 165 UNION ALL SELECT 45097, 'elite', 165 UNION ALL SELECT 45122, 'elite', 165
    UNION ALL SELECT 44261, 'elite', 165 UNION ALL SELECT 45096, 'elite', 165 UNION ALL SELECT 43927, 'elite', 165
    UNION ALL SELECT 45259, 'elite', 165 UNION ALL SELECT 45268, 'elite', 165 UNION ALL SELECT 45269, 'elite', 165
    UNION ALL SELECT 45377, 'elite', 165 UNION ALL SELECT 45378, 'elite', 165 UNION ALL SELECT 45379, 'elite', 165
    UNION ALL SELECT 43658, 'add', 164 UNION ALL SELECT 43934, 'add', 164 UNION ALL SELECT 44704, 'add', 164
    UNION ALL SELECT 44234, 'add', 164 UNION ALL SELECT 48906, 'add', 164 UNION ALL SELECT 49219, 'add', 164
    UNION ALL SELECT 45063, 'add', 164) r ON r.`entry` = t.`entry`
JOIN `creature_classlevelstats` c0 ON c0.`level` = t.`minlevel` AND c0.`class` = t.`unit_class`
JOIN `creature_classlevelstats` c1 ON c1.`level` = r.`lvl` AND c1.`class` = t.`unit_class`
SET t.`HealthModifier` = c0.`basehp2` * t.`HealthModifier` / (13134 + (t.`minlevel` - 80) * 515)
        * (13134 + (r.`lvl` - 80) * 515) / c1.`basehp2`,
    t.`DamageModifier` = CASE r.`role` WHEN 'boss' THEN 0.110 WHEN 'boss_hc' THEN 0.132 WHEN 'elite' THEN 0.075
        ELSE c0.`damage_exp2` * t.`DamageModifier` * 1.25 / (13134 + (t.`minlevel` - 80) * 515) END
        * (13134 + (r.`lvl` - 80) * 515) / (c1.`damage_exp2` * 1.25)
WHERE c0.`basehp2` > 0 AND c1.`basehp2` > 0 AND c1.`damage_exp2` > 0;

-- coin and levels: every imported entry; heroic levels by their normal entry's role
UPDATE `creature_template` t
JOIN (SELECT n.`entry` AS `entry`, CASE WHEN n.`entry` IN (44577,43614,43612,44819) THEN 166
        WHEN n.`entry` IN (43658,43934,44704,44234,48906,49219,45063) THEN 164
        WHEN n.`entry` IN (44896,44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,44982,45062,45097,45122,
            44261,45096,43927,45259,45268,45269,45377,45378,45379) THEN 165
        WHEN n.`entry` = 49045 THEN 170 ELSE 166 END AS `lvl`
    FROM `creature_template` n
    WHERE n.`entry` IN (43612,43614,43650,43655,43658,43801,43817,43926,43927,43934,44234,44261,44541,44577,44586,44704,
        44709,44711,44712,44713,44796,44798,44819,44840,44896,44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,
        44982,45001,45007,45062,45063,45065,45096,45097,45122,45124,45126,45259,45268,45269,45342,45377,45378,45379,48092,
        48097,48904,48906,48907,49045,49219,50036,50037)
    UNION ALL
    SELECT n.`difficulty_entry_1`, CASE WHEN n.`entry` IN (44577,43614,43612,44819) THEN 170
        WHEN n.`entry` IN (43658,43934,44704,49219,45063) THEN 168 ELSE 169 END
    FROM `creature_template` n
    WHERE n.`difficulty_entry_1` <> 0 AND n.`entry` IN (43612,43614,43658,43927,43934,44261,44577,44704,44819,44896,
        44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,44982,45062,45063,45097,45122,45259,45268,45269,
        49219)) r ON r.`entry` = t.`entry`
SET t.`mingold` = ROUND(t.`mingold` * r.`lvl` / GREATEST(t.`maxlevel`, 1)),
    t.`maxgold` = ROUND(t.`maxgold` * r.`lvl` / GREATEST(t.`maxlevel`, 1));

UPDATE `creature_template` t
JOIN (SELECT n.`entry` AS `entry`, CASE WHEN n.`entry` IN (44577,43614,43612,44819) THEN 166
        WHEN n.`entry` IN (43658,43934,44704,44234,48906,49219,45063) THEN 164
        WHEN n.`entry` IN (44896,44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,44982,45062,45097,45122,
            44261,45096,43927,45259,45268,45269,45377,45378,45379) THEN 165
        WHEN n.`entry` = 49045 THEN 170 ELSE 166 END AS `lvl`
    FROM `creature_template` n
    WHERE n.`entry` IN (43612,43614,43650,43655,43658,43801,43817,43926,43927,43934,44234,44261,44541,44577,44586,44704,
        44709,44711,44712,44713,44796,44798,44819,44840,44896,44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,
        44982,45001,45007,45062,45063,45065,45096,45097,45122,45124,45126,45259,45268,45269,45342,45377,45378,45379,48092,
        48097,48904,48906,48907,49045,49219,50036,50037)
    UNION ALL
    SELECT n.`difficulty_entry_1`, CASE WHEN n.`entry` IN (44577,43614,43612,44819) THEN 170
        WHEN n.`entry` IN (43658,43934,44704,49219,45063) THEN 168 ELSE 169 END
    FROM `creature_template` n
    WHERE n.`difficulty_entry_1` <> 0 AND n.`entry` IN (43612,43614,43658,43927,43934,44261,44577,44704,44819,44896,
        44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,44982,45062,45063,45097,45122,45259,45268,45269,
        49219)) r ON r.`entry` = t.`entry`
SET t.`minlevel` = r.`lvl`, t.`maxlevel` = r.`lvl`;

-- ---------------------------------------------------------------------------
-- creature_template_model (Cata displays)
-- ---------------------------------------------------------------------------
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (43612,43614,43650,43655,43658,43801,43817,43926,43927,
43934,44234,44261,44541,44577,44586,44704,44709,44711,44712,44713,44796,44798,44819,44840,44896,44897,44898,44922,44924,
44926,44932,44976,44977,44980,44981,44982,45001,45007,45062,45063,45065,45096,45097,45122,45124,45126,45259,45268,45269,
45342,45377,45378,45379,48092,48097,48904,48906,48907,49045,49219,50036,50037,48932,48951,48953,48954,49043,49220,49256,
49257,49258,49260,49311,49315,49317,49318,49319,49320,49321,49322,49323,49324,49325,49326,49327,49328,49330,49331,49333,
49334,51088);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`)
SELECT m.`entry`, m.`idx`, m.`display`, m.`scale`, 1, 15595
FROM (
    SELECT `entry`, 0 AS `idx`, `modelid1` AS `display`, `scale` FROM `cata_world`.`creature_template` WHERE `modelid1` <> 0
    UNION ALL SELECT `entry`, 1, `modelid2`, `scale` FROM `cata_world`.`creature_template` WHERE `modelid2` <> 0
    UNION ALL SELECT `entry`, 2, `modelid3`, `scale` FROM `cata_world`.`creature_template` WHERE `modelid3` <> 0
    UNION ALL SELECT `entry`, 3, `modelid4`, `scale` FROM `cata_world`.`creature_template` WHERE `modelid4` <> 0
) m
WHERE m.`entry` IN (43612,43614,43650,43655,43658,43801,43817,43926,43927,43934,44234,44261,44541,44577,44586,44704,
44709,44711,44712,44713,44796,44798,44819,44840,44896,44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,44982,
45001,45007,45062,45063,45065,45096,45097,45122,45124,45126,45259,45268,45269,45342,45377,45378,45379,48092,48097,48904,
48906,48907,49045,49219,50036,50037,48932,48951,48953,48954,49043,49220,49256,49257,49258,49260,49311,49315,49317,49318,
49319,49320,49321,49322,49323,49324,49325,49326,49327,49328,49330,49331,49333,49334,51088);

-- ---------------------------------------------------------------------------
-- creature_template_addon (bytes1 = StandState | VisFlags << 16 | AnimTier << 24, bytes2 = SheathState | PvPFlags << 8).
-- Every aura is in Spell.dbc / spell_dbc since step 3 (13 of them came in round 2); 59632 Shrink is a server-side
-- spell_dbc row.
-- ---------------------------------------------------------------------------
DELETE FROM `creature_template_addon` WHERE `entry` IN (43612,43614,43650,43655,43658,43801,43817,43926,43927,43934,
44234,44261,44541,44577,44586,44704,44709,44711,44712,44713,44796,44798,44819,44840,44896,44897,44898,44922,44924,44926,
44932,44976,44977,44980,44981,44982,45001,45007,45062,45063,45065,45096,45097,45122,45124,45126,45259,45268,45269,45342,
45377,45378,45379,48092,48097,48904,48906,48907,49045,49219,50036,50037,48932,48951,48953,48954,49043,49220,49256,49257,
49258,49260,49311,49315,49317,49318,49319,49320,49321,49322,49323,49324,49325,49326,49327,49328,49330,49331,49333,49334,
51088);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`)
SELECT a.`entry`, 0, a.`mount`, a.`StandState` | (a.`VisFlags` << 16) | (a.`AnimTier` << 24), a.`SheathState` | (a.`PvPFlags` << 8),
    a.`emote`, COALESCE(a.`visibilityDistanceType`, 0), NULLIF(a.`auras`, '')
FROM `cata_world`.`creature_template_addon` a
WHERE a.`entry` IN (43612,43614,43650,43655,43658,43801,43817,43926,43927,43934,44234,44261,44541,44577,44586,44704,
44709,44711,44712,44713,44796,44798,44819,44840,44896,44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,44982,
45001,45007,45062,45063,45065,45096,45097,45122,45124,45126,45259,45268,45269,45342,45377,45378,45379,48092,48097,48904,
48906,48907,49045,49219,50036,50037,48932,48951,48953,48954,49043,49220,49256,49257,49258,49260,49311,49315,49317,49318,
49319,49320,49321,49322,49323,49324,49325,49326,49327,49328,49330,49331,49333,49334,51088);

-- ---------------------------------------------------------------------------
-- creature_template_movement: the two Cata creatures with static flag FLOATING (0x20000000), the Wind Tunnel and its
-- landing zone. Flight 1 = DisableGravity. Siamat floats by script (SetDisableGravity on his last phase).
-- ---------------------------------------------------------------------------
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (48092,48097);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(48092,1,0,1,0,0,0,0),
(48097,1,0,1,0,0,0,0);

-- Heroic trash with no loot of its own drops the normal entry's loot (Stonecore rule).
UPDATE `creature_template` h
JOIN `creature_template` n ON n.`difficulty_entry_1` = h.`entry`
SET h.`lootid` = n.`lootid`
WHERE h.`lootid` = 0 AND n.`lootid` <> 0 AND n.`entry` IN (43612,43614,43658,43927,43934,44261,44577,44704,44819,44896,
44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,44982,45062,45063,45097,45122,45259,45268,45269,49219);

-- ---------------------------------------------------------------------------
-- creature_equip_template (all items exist here; checked 2026-12-13)
-- ---------------------------------------------------------------------------
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (43612,44896,44897,44898,44922,44924,44926,44932,44976,44977,
44980,44981,44982,45007,45062,45122,45377,45378,45379,49045,50036,50037);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`)
SELECT e.`CreatureID`, e.`ID`, e.`ItemID1`, e.`ItemID2`, e.`ItemID3`, 15595
FROM `cata_world`.`creature_equip_template` e
WHERE e.`CreatureID` IN (43612,44896,44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,44982,45007,45062,45122,
45377,45378,45379,49045,50036,50037);
