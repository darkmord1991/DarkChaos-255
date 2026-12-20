-- The Stonecore (map 725): gameobject_template 204337 Stalactite
--
-- Slabhide's stalactites land as spell 80647 (effect 76, SUMMON_OBJECT_WILD, MiscValue 204337), and
-- boss_slabhide.cpp deletes them by GO_STALACTITE (stonecore.h) when the fight ends. The template was never imported
-- (rev 009 and 014 brought other objects only), so every landing failed with "Gameobject (GUID: N Entry: 204337) not
-- created: non-existing entry in gameobject_template" (minipc 2026-12-19: 3,672 lines in one fight, 300 a minute).
-- Without the objects there is nothing to hide behind from Crystal Storm (92265) on heroic.
--
-- Values = cata_world (door type 0, closed, display 10562, size 2, faction 1375, flags 32 = NODESPAWN).
-- Display 10562 (deepholm_stalagtite01.mdx, Cata id, free here) was appended to GameObjectDisplayInfo on 2026-12-19
-- by tools/sc_display_append.py --godi-ids 10562 (Custom/DBCs, Custom/CSV DBC and the Windows server folder).
-- The model only blocks line of sight after the GameObjectModels.dtree pass is run again for this display.

DELETE FROM `gameobject_template` WHERE `entry` = 204337;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`,
    `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`,
    `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`,
    `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(204337,0,10562,'Stalactite','','','',2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',15595);

DELETE FROM `gameobject_template_addon` WHERE `entry` = 204337;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(204337,1375,32,0,0,0,0,0,0);
