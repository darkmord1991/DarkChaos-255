-- The Stonecore (map 725): the instance portal at the Deepholm entrance
--
-- The entrance in Deepholm has two type-31 portal objects (GAMEOBJECT_TYPE_DUNGEON_DIFFICULTY: Data0 = map, Data1 =
-- difficulty). The client draws the one whose Data1 matches the group's dungeon difficulty and hides the other.
-- Only the heroic one, 207900, came in with the Deepholm import (guid 9721679, 'Deepholm-Nel'), so on normal
-- difficulty no portal shows.
--
--   * 207899 Doodad_InstanceNewPortal_Purple01 (normal): template from cata_world (display 8196 =
--     SPELLS\INSTANCENEWPORTAL_PURPLE.MDX, a stock 3.3.5 display), spawn from nelt_world (guid 121678, the same spot as
--     207900). guid = nelt guid + 9,600,000 like the rest of the Deepholm GO import; 9721678 was free on 2026-12-06.
--   * 207900 (heroic): its display was 9040 = SPELLS\INSTANCEPORTAL_GREEN_10MAN_HEROIC.MDX, a green raid portal.
--     Cata's 8197 = SPELLS\INSTANCENEWPORTAL_PURPLE_SKULL.MDX is in this server's DBC too, so it goes back to that.
-- No portal for DC Mythic (difficulty 2): Cata has none; the entrance trigger 6196 works for every difficulty.

-- ---------------------------------------------------------------------------
-- gameobject_template 207899 + addon
-- ---------------------------------------------------------------------------
DELETE FROM `gameobject_template` WHERE `entry` = 207899;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`,
    `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`,
    `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`,
    `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(207899,31,8196,'Doodad_InstanceNewPortal_Purple01','','','',3.11485,725,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',15595);

DELETE FROM `gameobject_template_addon` WHERE `entry` = 207899;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(207899,0,0,0,0,0,0,0,0);

-- ---------------------------------------------------------------------------
-- gameobject: the normal portal, next to the heroic one
-- ---------------------------------------------------------------------------
DELETE FROM `gameobject` WHERE `guid` = 9721678 AND `id` = 207899;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
    `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`,
    `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(9721678,207899,646,0,0,1,1,1030.45,615.471,158.111,1.78023,0,0,0.777145,0.629321,120,255,1,'',0,'Deepholm-Nel');

-- ---------------------------------------------------------------------------
-- 207900 (heroic portal): purple skull display instead of the green raid portal
-- ---------------------------------------------------------------------------
UPDATE `gameobject_template` SET `displayId` = 8197 WHERE `entry` = 207900 AND `displayId` = 9040;
