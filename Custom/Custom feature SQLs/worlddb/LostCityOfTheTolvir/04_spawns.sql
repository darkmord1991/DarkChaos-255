-- Lost City of the Tol'vir (map 755): spawns, addons, formations, patrol paths, gameobjects, summon groups, vehicle
-- accessory and spell click
--
-- Needs 03_ (templates). Copied from cata_world map 755: 194 creatures, 7 of its 8 gameobjects (Siamat's platform is
-- static map geometry since 2026-12-13, see 08_).
--
-- Creature GUIDs are kept as they are in cata_world (266659-339660; all 194 were free here on 2026-12-13, and so were
-- their creature_addon / creature_formations rows and the 7 waypoint paths). Gameobjects get new GUIDs 16575501-16575508:
-- 5 of the 8 Cata GUIDs are taken here. If an in-game spawn has taken one of the creature GUIDs since, the INSERT stops
-- with a duplicate key; check with
--   SELECT guid, id, map FROM creature WHERE guid IN (SELECT guid FROM cata_world.creature WHERE map = 755) AND map <> 755;
--
--   * spawnMask 7 (normal, heroic, DC Mythic) for Cata's normal+heroic spawns, 6 for its heroic-only ones.
--   * phaseMask 1; Barim (Cata PhaseGroup 391 = normal + spirit realm) 3, so he stays visible to players whom
--     Repentance (82139, phase aura misc 2) moves to phase 2. The spirit-realm adds are summoned by the C++ in phase 2.
--   * zoneId 5396; areaId Cata's when it is one of the subzones added to AreaTable.dbc (5631-5635), else 5396.
--   * equipment_id 1 where the entry has an equip set.
--   * Patrols keep their paths (creature_addon.path_id = guid * 10, as in cata); waypoint scripts are not used (action 0).
--   * creature_formations: as Stonecore (follow distance / angle only with the follow flag 512; inversion points -1 -> 0).

-- ---------------------------------------------------------------------------
-- creature
-- ---------------------------------------------------------------------------
DELETE FROM `creature` WHERE `map` = 755 AND `guid` IN (SELECT `guid` FROM `cata_world`.`creature` WHERE `map` = 755);

INSERT INTO `creature`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
     `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`,
     `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`,
     `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`)
SELECT
    c.`guid`, c.`id`, 755, 5396, IF(c.`areaId` IN (5631,5632,5633,5634,5635), c.`areaId`, 5396),
    IF((c.`spawnMask` & 1) <> 0, 7, 6), IF(c.`PhaseGroup` = 391, 3, 1),
    IF(EXISTS (SELECT 1 FROM `cata_world`.`creature_equip_template` e WHERE e.`CreatureID` = c.`id` AND e.`ID` = 1), 1, 0),
    c.`position_x`, c.`position_y`, c.`position_z`, c.`orientation`, c.`spawntimesecs`, c.`wander_distance`,
    0, c.`curhealth`, c.`curmana`, c.`MovementType`, 0, 0,
    0, '', 15595, 0, 'Lost City of the Tol''vir (cata_world)'
FROM `cata_world`.`creature` c
WHERE c.`map` = 755;

-- ---------------------------------------------------------------------------
-- creature_addon
-- ---------------------------------------------------------------------------
DELETE FROM `creature_addon` WHERE `guid` IN (SELECT `guid` FROM `cata_world`.`creature` WHERE `map` = 755);

INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`)
SELECT a.`guid`, a.`waypointPathId`, a.`mount`, a.`StandState` | (a.`VisFlags` << 16) | (a.`AnimTier` << 24),
    a.`SheathState` | (a.`PvPFlags` << 8), a.`emote`, COALESCE(a.`visibilityDistanceType`, 0), NULLIF(a.`auras`, '')
FROM `cata_world`.`creature_addon` a
JOIN `cata_world`.`creature` c ON c.`guid` = a.`guid` AND c.`map` = 755;

-- ---------------------------------------------------------------------------
-- waypoint_data (7 paths)
-- ---------------------------------------------------------------------------
DELETE FROM `waypoint_data` WHERE `id` IN (2852030,2852060,2951920,3133140,3148110,3395980,3396470);

INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`,
    `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`)
SELECT w.`id`, w.`point`, w.`position_x`, w.`position_y`, w.`position_z`, w.`orientation`, w.`velocity`, w.`delay`,
    w.`smoothTransition`, w.`move_type`, 0, 100, 0
FROM `cata_world`.`waypoint_data` w
WHERE w.`id` IN (2852030,2852060,2951920,3133140,3148110,3395980,3396470);

-- ---------------------------------------------------------------------------
-- creature_formations
-- ---------------------------------------------------------------------------
DELETE FROM `creature_formations` WHERE `memberGUID` IN (SELECT `guid` FROM `cata_world`.`creature` WHERE `map` = 755);

INSERT INTO `creature_formations` (`leaderGUID`, `memberGUID`, `dist`, `angle`, `groupAI`, `point_1`, `point_2`)
SELECT f.`LeaderGUID`, f.`MemberGUID`,
    IF(f.`LeaderGUID` <> f.`MemberGUID` AND (f.`GroupAI` & 512) <> 0, f.`FollowDistance`, 0),
    IF(f.`LeaderGUID` <> f.`MemberGUID` AND (f.`GroupAI` & 512) <> 0, f.`FollowAngle`, 0),
    f.`GroupAI`, GREATEST(COALESCE(f.`InversionPoint1`, 0), 0), GREATEST(COALESCE(f.`InversionPoint2`, 0), 0)
FROM `cata_world`.`creature_formations` f
JOIN `cata_world`.`creature` m ON m.`guid` = f.`MemberGUID` AND m.`map` = 755
JOIN `cata_world`.`creature` l ON l.`guid` = f.`LeaderGUID` AND l.`map` = 755;

-- ---------------------------------------------------------------------------
-- gameobject_template + addon
--   205365 Siamat's Platform (type 33): the WMO display 9881 came with the step-3 DBC deploy. Cata's Data are
--     DestructibleModelData fields that mean something else in a 3.3.5 building, so they are all 0 here. Since
--     2026-12-13 the template is kept but NOT spawned: the platform is static map geometry (MODF flag 0x1 cleared in
--     UldumDungeon_34_52.adt, 755 vmaps/mmaps re-extracted), and a spawn would draw the building twice.
--   207409 Tol'vir Grave: a Cata questgiver chest (lock 1959, quest list 16166; neither exists here) -> generic (5).
-- The difficulty portals 206660 / 206661 already exist (spawned on Uldum at the entrance); their map id becomes 755.
-- ---------------------------------------------------------------------------
DELETE FROM `gameobject_template` WHERE `entry` IN (205365,207409);

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`,
    `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`,
    `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`,
    `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`)
SELECT t.`entry`, IF(t.`entry` = 207409, 5, t.`type`), t.`displayId`, t.`name`, COALESCE(t.`IconName`, ''),
    COALESCE(t.`castBarCaption`, ''), COALESCE(t.`unk1`, ''), t.`size`,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 15595
FROM `cata_world`.`gameobject_template` t
WHERE t.`entry` IN (205365,207409);

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (205365,207409);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(205365,1375,32,0,0,0,0,0,0),
(207409,0,4,0,0,0,0,0,0);

UPDATE `gameobject_template` SET `Data0` = 755 WHERE `entry` IN (206660,206661) AND `type` = 31;

-- ---------------------------------------------------------------------------
-- gameobject (dome, grave, the two exit portals, three torches). Siamat's platform (cata guid 200067 -> 16575502) is
-- left out since 2026-12-13; the DELETE still covers 16575502 so a re-run removes an older spawn of it.
-- ---------------------------------------------------------------------------
DELETE FROM `gameobject` WHERE `guid` BETWEEN 16575501 AND 16575508;

INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
    `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`,
    `state`, `ScriptName`, `VerifiedBuild`, `Comment`)
SELECT CASE g.`guid` WHEN 200066 THEN 16575501 WHEN 200068 THEN 16575503
        WHEN 204676 THEN 16575504 WHEN 204677 THEN 16575505 WHEN 220778 THEN 16575506 WHEN 220779 THEN 16575507
        ELSE 16575508 END,
    g.`id`, 755, 5396, IF(g.`areaId` IN (5631,5632,5633,5634,5635), g.`areaId`, 5396), 7, 1,
    g.`position_x`, g.`position_y`, g.`position_z`, g.`orientation`,
    g.`rotation0`, g.`rotation1`, g.`rotation2`, g.`rotation3`, g.`spawntimesecs`, g.`animprogress`, g.`state`, '',
    15595, CONCAT('Lost City of the Tol''vir (cata_world guid ', g.`guid`, ')')
FROM `cata_world`.`gameobject` g
WHERE g.`map` = 755 AND g.`guid` IN (200066,200068,204676,204677,220778,220779,220780);

-- ---------------------------------------------------------------------------
-- creature_summon_groups: the six Wind Tunnels the instance summons once Siamat's platform opens (summoner = map)
-- ---------------------------------------------------------------------------
DELETE FROM `creature_summon_groups` WHERE `summonerId` = 755 AND `summonerType` = 2;

INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`,
    `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`)
SELECT s.`summonerId`, s.`summonerType`, s.`groupId`, s.`entry`, s.`position_x`, s.`position_y`, s.`position_z`,
    s.`orientation`, s.`summonType`, s.`summonTime`, 'Lost City of the Tol''vir - Wind Tunnel'
FROM `cata_world`.`creature_summon_groups` s
WHERE s.`summonerId` = 755 AND s.`summonerType` = 2;

-- ---------------------------------------------------------------------------
-- vehicle_template_accessory (land mine vehicle carries the mine) and npc_spellclick_spells (Wind Tunnel ride)
-- ---------------------------------------------------------------------------
DELETE FROM `vehicle_template_accessory` WHERE `entry` = 44798;
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`)
SELECT v.`entry`, v.`accessory_entry`, v.`seat_id`, v.`minion`, v.`description`, v.`summontype`, v.`summontimer`
FROM `cata_world`.`vehicle_template_accessory` v
WHERE v.`entry` = 44798;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 48092;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`)
SELECT n.`npc_entry`, n.`spell_id`, n.`cast_flags`, n.`user_type`
FROM `cata_world`.`npc_spellclick_spells` n
WHERE n.`npc_entry` = 48092;
