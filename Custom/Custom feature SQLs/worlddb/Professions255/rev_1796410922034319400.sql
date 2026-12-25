-- DarkChaos professions: a forge and an anvil beside the three Pandaria trainers whose recipes need them
-- (check_professions.py "trainers of anvil and forge recipes above 450 have one within 80 yd"): Smeltmaster
-- Ashpaw 65092 and Rockseeker Guo 67024 (Mining: smelting needs a forge), Mai the Jade Shaper 65098
-- (Jewelcrafting: anvil at 90 yd). Owner's request 2026-12-24. Map 870, Jade Forest, phase 1.
-- Templates as on 84 other Pandaria spots: Forge 211464 (pa_forge_01, focus 3) and Anvil 209886
-- (pa_anvil_01, focus 1), radius 10. Spots 4.5-5.5 yd beside each trainer on plain terrain: height from
-- the server map files (tools/balance/mapheight.py), clear of the ADT doodads and buildings, facing as the
-- trainer. Guids 3889900-3889905 reserved by the Pandaria port for these (not written by its generators).
-- The objects appear after the next server start. Re-running gives the same result.
-- professions_pandaria_forges_revert_1796410922034319970.sql undoes it.

DELETE FROM `gameobject` WHERE `guid` = 3889900 AND `id` = 211464;
DELETE FROM `gameobject` WHERE `guid` = 3889901 AND `id` = 209886;
DELETE FROM `gameobject` WHERE `guid` = 3889902 AND `id` = 211464;
DELETE FROM `gameobject` WHERE `guid` = 3889903 AND `id` = 209886;
DELETE FROM `gameobject` WHERE `guid` = 3889904 AND `id` = 211464;
DELETE FROM `gameobject` WHERE `guid` = 3889905 AND `id` = 209886;
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
 `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`,
 `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`)
VALUES
(3889900, 211464, 870, 5785, 5955, 1, 1, 2286.776, -1768.978, 234.065, 4.1942,
 0, 0, 0.8646698, -0.5023407, 120, 255, 1, '', 0, 'professions: Forge beside Smeltmaster Ashpaw 65092'),
(3889901, 209886, 870, 5785, 5955, 1, 1, 2288.353, -1765.371, 234.065, 4.1942,
 0, 0, 0.8646698, -0.5023407, 120, 255, 1, '', 0, 'professions: Anvil beside Smeltmaster Ashpaw 65092'),
(3889902, 211464, 870, 5785, 6204, 1, 1, 2023.653, -1909.649, 207.276, 3.27361,
 0, 0, 0.9978222, -0.0659607, 120, 255, 1, '', 0, 'professions: Forge beside Mai the Jade Shaper 65098'),
(3889903, 209886, 870, 5785, 6204, 1, 1, 2023.643, -1901.334, 207.276, 3.27361,
 0, 0, 0.9978222, -0.0659607, 120, 255, 1, '', 0, 'professions: Anvil beside Mai the Jade Shaper 65098'),
(3889904, 211464, 870, 5785, 6516, 1, 1, -342.605, -1691.308, 46.305, 0.94162,
 0, 0, 0.453607, 0.8912018, 120, 255, 1, '', 0, 'professions: Forge beside Rockseeker Guo 67024'),
(3889905, 209886, 870, 5785, 6516, 1, 1, -349.881, -1686.012, 46.262, 0.94162,
 0, 0, 0.453607, 0.8912018, 120, 255, 1, '', 0, 'professions: Anvil beside Rockseeker Guo 67024');
