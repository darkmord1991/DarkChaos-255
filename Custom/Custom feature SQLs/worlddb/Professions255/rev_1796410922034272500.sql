-- DarkChaos professions, phase 4: an anvil and a forge in the Jade Forest hub trainer ring (map 745)
--
-- The hub had no spell focus object at all, so the recipes above 450 that need one could not be crafted there:
-- 38 Blacksmithing, 6 Engineering and 2 Jewelcrafting recipes need an anvil, smelting needs a forge.
--   9001580  Blacksmith's Anvil 1684 (anvil focus, 10 yd), 4 yd beside the Blacksmithing trainer 9001546;
--            the Engineering and Jewelcrafting trainers stand 47 and 63 yd from it
--   9001581  Forge 1685 (forge focus, 10 yd), 4 yd beside the Mining trainer 9001550, on the side away from
--            the Metal & Stone vendor
-- Both stand at the trainers' floor height and face the way the trainer does. Spots not checked in game: move
-- them with .gobject move if one sits in a wall. The guids are free in the world DB (no addon, pool or game event
-- rows) and far below the 16,777,215 spawn id cap. The crater (map 37) trainers are not touched here.
-- Checked by tools/professions/check_professions.py ("trainers of anvil and forge recipes above 450").
-- Re-running gives the same result. Undo: professions_phase4_hub_focus_revert_1796410922034274900.sql.
-- Apply to acore_world, then restart the worldserver.

DELETE FROM `gameobject` WHERE `guid` IN (9001580, 9001581) AND `id` IN (1684, 1685);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(9001580, 1684, 745, 0, 0, 1, 1, 813.87, -2465.92, 176.301, 6.028, 0, 0, -0.127247, 0.991871, 120, 255, 1, '', 0, 'DC professions: hub anvil beside the Blacksmithing trainer'),
(9001581, 1685, 745, 0, 0, 1, 1, 857.667, -2471.849, 176.301, 4.352, 0, 0, -0.822386, 0.56893, 120, 255, 1, '', 0, 'DC professions: hub forge beside the Mining trainer');
