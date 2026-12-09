-- DarkChaos professions, phase 4: an anvil and a forge in the crater trainer ring (map 37)
--
-- The crater's Grand Master trainers stood 227-243 yd from the nearest anvil, and map 37 has no forge at all, so
-- their recipes above 450 that need one could not be crafted there (38 Blacksmithing, 6 Engineering and 2
-- Jewelcrafting recipes need an anvil, smelting needs a forge). Same objects as the Jade Forest hub
-- (rev_1796410922034272500.sql):
--   9001582  Blacksmith's Anvil 1684 (anvil focus, 10 yd), between the Blacksmithing trainer 3111525 and the Alchemy
--            trainer 3111524, 4 yd from each, on the side away from the Blacksmithing recipe vendor; the Engineering
--            and Jewelcrafting trainers stand 20 and 39 yd from it
--   9001583  Forge 1685 (forge focus, 10 yd), between the Mining trainer 3111533 and the Skinning trainer 3111534,
--            4 yd from each, on the side away from the Metal & Stone and Mining recipe vendors
-- Both stand at the ring's floor height (368.289) and face the way the trainer beside them does. Spots not checked in
-- game: move them with .gobject move if one sits in the way. The guids are free in the world DB (no addon, pool or
-- game event rows) and far below the 16,777,215 spawn id cap.
-- Checked by tools/professions/check_professions.py ("trainers of anvil and forge recipes above 450").
-- Re-running gives the same result. Undo: professions_phase4_crater_focus_revert_1796410922034276900.sql.
-- Apply to acore_world, then restart the worldserver.

DELETE FROM `gameobject` WHERE `guid` IN (9001582, 9001583) AND `id` IN (1684, 1685);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(9001582, 1684, 37, 0, 0, 1, 1, 22.437, 1175.176, 368.289, 6.042, 0, 0, -0.120241, 0.992745, 120, 255, 1, '', 0, 'DC professions: crater anvil beside the Blacksmithing trainer'),
(9001583, 1685, 37, 0, 0, 1, 1, 26.896, 1158.679, 368.289, 0.587, 0, 0, 0.289188, 0.957272, 120, 255, 1, '', 0, 'DC professions: crater forge beside the Mining trainer');
