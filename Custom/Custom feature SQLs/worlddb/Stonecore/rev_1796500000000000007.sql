-- The Stonecore (map 725): entrance, exit and instance binding
--
-- The first slice of the Stonecore world DB (step 3 of 00_SOURCES_AND_ASSETS.md), so the dungeon can be entered:
--   * instance_template: MapMgr refuses a dungeon map without one (CANNOT_ENTER_UNINSTANCED_DUNGEON), so neither
--     the trigger nor a GM teleport could get in. Binds the C++ instance script, which is live since 2026-12-05.
--   * areatrigger_teleport 6196 (the entrance box on Deepholm at 1031.3, 612.8, 152.2) and 6194 (the exit box
--     inside): targets from cata_world. The boxes are in AreaTrigger.dbc on the client and the server already.
--     6196 also ends LFGMgr's "cant find areatrigger for map 725" at startup.
--   * areatrigger_scripts 6076/6070: the Corborus and Slabhide intro triggers of the C++ (they only advance the
--     instance's event progress).
-- Still missing: spawns, creature templates, loot, texts, the Deepholm portal object 207899 (no template here),
-- level gating and LFG rows. Until those come, the instance is empty; on entry the instance script tries to summon
-- Corborus (43438) and Slabhide (43214), which have no template yet, so it only logs that.

DELETE FROM `instance_template` WHERE `map` = 725;
INSERT INTO `instance_template` (`map`, `parent`, `script`, `allowMount`) VALUES
(725,0,'instance_stonecore',0);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (6194,6196);
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`,
`target_position_z`, `target_orientation`) VALUES
(6194,'Stonecore - Exit to Deepholm',646,1023.72,644.747,156.672,1.74533),
(6196,'Stonecore - Entrance',725,851.052,986.474,317.266,0);

DELETE FROM `areatrigger_scripts` WHERE `entry` IN (6070,6076);
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(6070,'at_sc_slabhide_intro'),
(6076,'at_sc_corborus_intro');
