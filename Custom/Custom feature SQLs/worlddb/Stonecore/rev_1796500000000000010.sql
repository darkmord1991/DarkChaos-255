-- The Stonecore (map 725): spawns, addons, formations, patrol paths, gameobjects
--
-- Needs rev ...009 (templates). Copied from cata_world map 725: 431 creatures, 6 gameobjects.
--
-- GUIDs are kept as they are in cata_world: creatures 340416-340852, gameobjects 220846-220851. Both ranges were empty
-- here on 2026-12-06 (creature, creature_addon, creature_formations, waypoint_data ids 3404160-3408529,
-- gameobject, gameobject_addon). Keeping them also keeps the Millhouse event working without a C++ change:
-- stonecore.h matches its two formations by leader GUID (340418 trash, 340492 last group).
-- If an in-game spawn has taken one of these GUIDs since, the INSERT stops with a duplicate key; check with
--   SELECT guid, id, map FROM creature WHERE guid BETWEEN 340416 AND 340852 AND map <> 725;
--
--   * spawnMask 7 (normal, heroic, DC Mythic), like the other DC Mythic dungeons; cata has 3. phaseMask 1.
--   * zoneId / areaId 16874: the 12-05 DBC pass moved Stonecore off the bake's 5088, which is taken here.
--   * equipment_id 1 where the entry has an equip set (cata leaves it 0, which here means no weapons).
--   * 12 patrols (MovementType 2) keep their paths: creature_addon.path_id = guid * 10, as in cata.
--   * creature_formations: GroupAI 3 / 512 / 515 mean the same here; follow distance and angle only where the follow
--     flag (512) is set and the row is not the leader's own, which is what CreatureGroups.cpp accepts silently;
--     inversion points -1 -> 0.
--
-- Gameobjects: the Corborus rock door (207343) and Slabhide's two rock walls (204381) use Cata displays 10265 / 10091,
-- which this server's GameObjectDisplayInfo.dbc does not have yet: those three spawns log "invalid displayId, not
-- loaded" and stay away until the display rows are ported (the fights work without them; the doors only gate).
-- 207407 Broken Pillar: its Cata lock 1959 does not exist here, so Data0 (lock) is 0. 207897 (normal portal) is
-- already in gameobject_template; 207898 (the heroic skull portal) is new.

-- ---------------------------------------------------------------------------
-- creature
-- ---------------------------------------------------------------------------
DELETE FROM `creature` WHERE `guid` BETWEEN 340416 AND 340852 AND `map` = 725;

INSERT INTO `creature`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
     `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`,
     `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`,
     `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`)
SELECT
    c.`guid`, c.`id`, 725, 16874, 16874, 7, 1,
    IF(EXISTS (SELECT 1 FROM `cata_world`.`creature_equip_template` e WHERE e.`CreatureID` = c.`id` AND e.`ID` = 1), 1, 0),
    c.`position_x`, c.`position_y`, c.`position_z`, c.`orientation`, c.`spawntimesecs`, c.`wander_distance`,
    0, c.`curhealth`, c.`curmana`, c.`MovementType`, 0, 0,
    0, '', 15595, 0, 'Stonecore (cata_world)'
FROM `cata_world`.`creature` c
WHERE c.`map` = 725;

-- ---------------------------------------------------------------------------
-- creature_addon (2 hovering teleporters, 12 patrols)
-- ---------------------------------------------------------------------------
DELETE FROM `creature_addon` WHERE `guid` IN (SELECT `guid` FROM `cata_world`.`creature` WHERE `map` = 725);

INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`)
SELECT a.`guid`, a.`waypointPathId`, a.`mount`, a.`StandState` | (a.`VisFlags` << 16) | (a.`AnimTier` << 24),
    a.`SheathState` | (a.`PvPFlags` << 8), a.`emote`, COALESCE(a.`visibilityDistanceType`, 0), NULLIF(a.`auras`, '')
FROM `cata_world`.`creature_addon` a
JOIN `cata_world`.`creature` c ON c.`guid` = a.`guid` AND c.`map` = 725;

-- ---------------------------------------------------------------------------
-- waypoint_data (12 paths, 77 points; walk / run only, no waypoint scripts)
-- ---------------------------------------------------------------------------
DELETE FROM `waypoint_data` WHERE `id` IN (
    SELECT a.`waypointPathId` FROM `cata_world`.`creature_addon` a
    JOIN `cata_world`.`creature` c ON c.`guid` = a.`guid` AND c.`map` = 725
    WHERE a.`waypointPathId` <> 0);

INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `velocity`, `delay`,
    `smoothTransition`, `move_type`, `action`, `action_chance`, `wpguid`)
SELECT w.`id`, w.`point`, w.`position_x`, w.`position_y`, w.`position_z`, w.`orientation`, w.`velocity`, w.`delay`,
    w.`smoothTransition`, w.`move_type`, w.`action`, w.`action_chance`, 0
FROM `cata_world`.`waypoint_data` w
WHERE w.`id` IN (
    SELECT a.`waypointPathId` FROM `cata_world`.`creature_addon` a
    JOIN `cata_world`.`creature` c ON c.`guid` = a.`guid` AND c.`map` = 725
    WHERE a.`waypointPathId` <> 0);

-- ---------------------------------------------------------------------------
-- creature_formations (29 groups, 194 rows; leaders 340418 / 340492 are the Millhouse event groups)
-- ---------------------------------------------------------------------------
DELETE FROM `creature_formations` WHERE `memberGUID` IN (SELECT `guid` FROM `cata_world`.`creature` WHERE `map` = 725);

INSERT INTO `creature_formations` (`leaderGUID`, `memberGUID`, `dist`, `angle`, `groupAI`, `point_1`, `point_2`)
SELECT f.`LeaderGUID`, f.`MemberGUID`,
    IF(f.`LeaderGUID` <> f.`MemberGUID` AND (f.`GroupAI` & 512) <> 0, f.`FollowDistance`, 0),
    IF(f.`LeaderGUID` <> f.`MemberGUID` AND (f.`GroupAI` & 512) <> 0, f.`FollowAngle`, 0),
    f.`GroupAI`, GREATEST(COALESCE(f.`InversionPoint1`, 0), 0), GREATEST(COALESCE(f.`InversionPoint2`, 0), 0)
FROM `cata_world`.`creature_formations` f
JOIN `cata_world`.`creature` m ON m.`guid` = f.`MemberGUID` AND m.`map` = 725
JOIN `cata_world`.`creature` l ON l.`guid` = f.`LeaderGUID` AND l.`map` = 725;

-- ---------------------------------------------------------------------------
-- gameobject_template + addon (204381 Rock Wall, 207343 Corborus rock door, 207407 Broken Pillar, 207898 heroic portal)
-- ---------------------------------------------------------------------------
DELETE FROM `gameobject_template` WHERE `entry` IN (204381,207343,207407,207898);

INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`,
    `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`,
    `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`,
    `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`)
SELECT t.`entry`, t.`type`, t.`displayId`, t.`name`, COALESCE(t.`IconName`, ''), COALESCE(t.`castBarCaption`, ''),
    COALESCE(t.`unk1`, ''), t.`size`,
    IF(t.`entry` = 207407, 0, t.`Data0`), t.`Data1`, t.`Data2`, t.`Data3`, t.`Data4`, t.`Data5`, t.`Data6`, t.`Data7`,
    t.`Data8`, t.`Data9`, t.`Data10`, t.`Data11`, t.`Data12`, t.`Data13`, t.`Data14`, t.`Data15`, t.`Data16`,
    t.`Data17`, t.`Data18`, t.`Data19`, t.`Data20`, t.`Data21`, t.`Data22`, t.`Data23`, '', '', 15595
FROM `cata_world`.`gameobject_template` t
WHERE t.`entry` IN (204381,207343,207407,207898);

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (204381,207343,207407,207898);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`)
SELECT a.`entry`, a.`faction`, a.`flags`, a.`mingold`, a.`maxgold`, a.`artkit0`, a.`artkit1`, a.`artkit2`, a.`artkit3`
FROM `cata_world`.`gameobject_template_addon` a
WHERE a.`entry` IN (204381,207343,207407,207898);

-- ---------------------------------------------------------------------------
-- gameobject (the two difficulty portals at the entrance, the rock door, two rock walls, the pillar)
-- ---------------------------------------------------------------------------
DELETE FROM `gameobject` WHERE `guid` BETWEEN 220846 AND 220851 AND `map` = 725;

INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
    `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`,
    `state`, `ScriptName`, `VerifiedBuild`, `Comment`)
SELECT g.`guid`, g.`id`, 725, 16874, 16874, 7, 1, g.`position_x`, g.`position_y`, g.`position_z`, g.`orientation`,
    g.`rotation0`, g.`rotation1`, g.`rotation2`, g.`rotation3`, g.`spawntimesecs`, g.`animprogress`, g.`state`, '',
    15595, 'Stonecore (cata_world)'
FROM `cata_world`.`gameobject` g
WHERE g.`map` = 725;
