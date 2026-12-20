-- Halls of Origination (map 644): the Lift of the Makers moves again, as two cars. Re-runnable.
--
-- Cata's 207547 is one type-11 car with three stops: the bottom (z 79.27), the Chamber of Life and Death (+250.84)
-- and the Halls of Rajh (+339.48). A 3.3.5 transport has a home and a single stop, so the shaft gets two cars:
--   * 207547, the lower car: bottom <-> middle floor. Type 5 -> 11, Data0 (pauseAtTime) 10000 = Cata's first stop
--     frame, Data1 (startOpen) 0 = it waits at the bottom. Flags 32 -> 40 (Cata's value): 0x8 GO_FLAG_TRANSPORT is
--     what the client's CGGameObject_C::IsTransport() reads. Without it you fall through the moving car and are never
--     carried. 83 of the 104 stock 3.3.5 transports use 40. 04_spawns.sql wrote 32 when the lift was a static object.
--   * 207548, the upper car (a new DC entry, also unused in Cata): middle <-> top floor, Data0 6667. A copy of
--     207547, spawned at the middle stop: guid 16575490 (free, no SQL file uses it), z 79.2668 + 250.836.
-- Their frames are TransportAnimation rows 192544-192613 (Custom/CSV DBC/TransportAnimation.csv): Cata's 207547
-- frames 0-10000 and 10000-16667, each followed by a mirrored way back.
--
-- ORDER: the server's TransportAnimation.dbc must have those rows before the server starts with this file applied. A
-- type-11 object without frames is not spawned (StaticTransport::Create, "No AnimationInfo"). The controllers then
-- fall back to the old teleport, so nothing breaks, but the lift is gone.
-- go_hoo_the_makers_lift_controller (halls_of_origination.cpp) drives both cars. The upper car comes down only after
-- the lower car has left the middle floor; a car that has to move away as a side effect must be empty.
-- 04_spawns.sql turns 207547 back into a static object: re-run this file after re-running 04_.
--
-- Undo: 17_lift_of_the_makers_revert.sql.
UPDATE `gameobject_template` SET `type` = 11, `Data0` = 10000, `Data1` = 0 WHERE `entry` = 207547;
UPDATE `gameobject_template_addon` SET `flags` = 40 WHERE `entry` = 207547;

DELETE FROM `gameobject_template` WHERE `entry` = 207548;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`,
    `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`,
    `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`,
    `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(207548, 11, 9052, 'Lift of the Makers', '', '', '', 1, 6667, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, '', '', 0);

DELETE FROM `gameobject_template_addon` WHERE `entry` = 207548;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`,
    `artkit2`, `artkit3`) VALUES
(207548, 1375, 40, 0, 0, 0, 0, 0, 0);

DELETE FROM `gameobject` WHERE `guid` = 16575490 AND `id` = 207548;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`,
    `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`,
    `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(16575490, 207548, 644, 4945, 4945, 7, 1, -505.522, 193.411, 330.1028, 3.14159, 0, 0, 1, 0.00000126759, 7200, 255, 1,
    '', 0, 'Halls of Origination: Lift of the Makers, upper car (DC, 17_lift_of_the_makers.sql)');

-- Report
SELECT 'lift cars as transports (want 2)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `gameobject_template` WHERE `entry` IN (207547, 207548) AND `type` = 11
UNION ALL
SELECT 'lift cars with GO_FLAG_TRANSPORT (want 2)', CAST(COUNT(*) AS CHAR)
    FROM `gameobject_template_addon` WHERE `entry` IN (207547, 207548) AND `flags` & 8 = 8
UNION ALL
SELECT 'lift car spawns on map 644 (want 2)', CAST(COUNT(*) AS CHAR)
    FROM `gameobject` WHERE `map` = 644 AND `id` IN (207547, 207548);
