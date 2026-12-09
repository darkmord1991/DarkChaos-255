-- The Stonecore (map 725): area trigger definitions, Twilight Documents object
--
-- rev ...007 added areatrigger_teleport 6196 / 6194 and areatrigger_scripts 6076 / 6070, but this core does not read
-- trigger shapes from AreaTrigger.dbc: ObjectMgr::LoadAreaTriggers loads them from the world table `areatrigger`, and
-- every areatrigger_* row whose id is missing there is dropped at startup ("Area trigger (ID:...) does not exist in
-- `AreaTrigger.dbc`", minipc start 2026-12-06 09:02 UTC). Without these rows the Deepholm entrance, the exit and both
-- boss intros do nothing (`.tele Stonecore` / `StonecoreInside` still work).
--
-- Values = the AreaTrigger.dbc rows the 12-05 DBC pass added (Custom/CSV DBC/AreaTrigger.csv; retail
-- AreaTrigger.db2 boxes, radius 0). Columns: length / width / height / orientation = Box_Length / Box_Width /
-- Box_Height / Box_Yaw.

DELETE FROM `areatrigger` WHERE `entry` IN (6070,6076,6194,6196);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `radius`, `length`, `width`, `height`, `orientation`) VALUES
(6070,725,1221.91,1175.65,252.334,0,40.14,12.19,40.1,5.655),
(6076,725,1107.95,880.764,287.377,0,35.77,94.76,93.57,0.1366),
(6194,725,814.599,986.16,322.045,0,18.78,28.77,44.98,0),
(6196,646,1031.33,612.83,152.164,0,27.83,12.29,51.61,0.2058);

-- ---------------------------------------------------------------------------
-- gameobject_template 207415 Twilight Documents
-- ---------------------------------------------------------------------------
-- Millhouse casts 93167 when Corborus breaks in; spell_sc_twilight_documents summons this chest. Its Validate() asks
-- for the template, so without it the script is not bound ("did not pass Validate()", same start) and nothing drops.
-- From cata_world (chest, display 183, lock 43, flags 4 = NODESPAWN, open text 23645), except loot: Cata's 36130
-- holds only item 65734 for quest 28815 "Twilight Documents", and neither is in this DB (Yrsa's quests 28814 / 28815
-- are an open item). Data1 = 0 until they are imported; then set it back to 36130 with its loot row.
DELETE FROM `gameobject_template` WHERE `entry` = 207415;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`,
    `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`,
    `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`,
    `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(207415,3,183,'Twilight Documents','','','',1,43,0,1,0,0,0,0,0,0,0,0,0,0,0,23645,0,0,0,0,0,0,0,0,0,'','',15595);

DELETE FROM `gameobject_template_addon` WHERE `entry` = 207415;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(207415,0,4,0,0,0,0,0,0);
