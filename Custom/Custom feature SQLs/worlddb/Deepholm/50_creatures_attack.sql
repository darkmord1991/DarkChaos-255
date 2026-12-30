-- Deepholm (map 646): creatures attack again
--
-- The import wrote 0 yards as the distance at which a creature notices somebody (305 of 312 kinds, 3,688 of 3,705 spawns). The core reads
-- less than 1 as "never", so nothing in the zone started a fight by itself, and the Gyreworms (quest 27046) never came out of the ground.
-- Other maps have 18 or 20. Not in the list: critters, invisible markers, and Red Mist (43370) and the summoned worm 42766. Nobody can hit
-- those two, so they would hold players in combat.
-- The zone becomes more dangerous. Run 51 together with this file.
-- Can be run again. Works from the next server start. Undo: 50_creatures_attack_revert.sql.

UPDATE `creature_template` SET `detection_range` = 20 WHERE `detection_range` < 1 AND `entry` IN (
  42465, 42466, 42467, 42468, 42469, 42470, 42471, 42472, 42475, 42479, 42521, 42522, 42523, 42524, 42525, 42527,
  42543, 42573, 42574, 42606, 42607, 42614, 42730, 42731, 42732, 42779, 42780, 42781, 42788, 42823, 42824, 42899,
  42900, 42914, 42916, 42917, 42918, 42921, 42923, 42924, 42925, 43026, 43032, 43036, 43038, 43048, 43065, 43071,
  43101, 43115, 43123, 43134, 43138, 43158, 43160, 43168, 43169, 43170, 43174, 43181, 43182, 43218, 43228, 43229,
  43232, 43233, 43234, 43250, 43254, 43258, 43319, 43339, 43344, 43356, 43358, 43367, 43368, 43372, 43373, 43374,
  43395, 43397, 43405, 43442, 43456, 43480, 43503, 43513, 43514, 43545, 43586, 43598, 43616, 43641, 43792, 43804,
  43805, 43806, 43807, 43809, 43810, 43818, 43835, 43836, 43837, 43871, 43897, 43898, 43952, 43954, 43960, 43966,
  43967, 43971, 43981, 43984, 43992, 43995, 44010, 44025, 44035, 44039, 44046, 44076, 44077, 44078, 44079, 44080,
  44081, 44124, 44126, 44131, 44135, 44143, 44148, 44151, 44152, 44153, 44189, 44204, 44218, 44220, 44221, 44222,
  44228, 44229, 44257, 44258, 44259, 44289, 44350, 44351, 44352, 44353, 44357, 44358, 44361, 44362, 44363, 44364,
  44371, 44372, 44425, 44619, 44631, 44633, 44634, 44642, 44644, 44646, 44647, 44649, 44666, 44667, 44668, 44669,
  44670, 44671, 44672, 44673, 44674, 44675, 44676, 44677, 44678, 44679, 44680, 44681, 44683, 44684, 44685, 44686,
  44768, 44769, 44772, 44799, 44802, 44818, 44823, 44830, 44835, 44847, 44849, 44855, 44875, 44879, 44885, 44886,
  44887, 44930, 44931, 44936, 44938, 44945, 44947, 44956, 44967, 44970, 44972, 44973, 44988, 44998, 45004, 45024,
  45033, 45034, 45035, 45036, 45037, 45038, 45039, 45043, 45064, 45084, 45091, 45289, 45290, 45293, 45294, 45297,
  45298, 45300, 45303, 45305, 45361, 45363, 45364, 45407, 45408, 45988, 47071, 47072, 47184, 47195, 47197, 48520,
  49815, 49816, 49822, 49956, 50041, 50059, 50060, 50061, 53738, 53739, 53894, 142522);

-- Five quest givers stand 12 to 17 yards from enemies and have no protection: enemies no longer attack them.
UPDATE `creature_template` SET `unit_flags` = `unit_flags` | 512 WHERE `entry` IN (42730, 43169, 43319, 44352, 44353);

-- One body of a Fungal Behemoth is not immune to players and would start to fight.
UPDATE `creature` SET `unit_flags` = 536888256 WHERE `guid` = 9708032 AND `id` = 42475;

-- The troggs around Stonehearth now also fight the Earthen by themselves. Blows between creatures do no damage to them, so
-- enough of them stay for We're Surrounded (26500) and Shatter Them! (26537).
DELETE FROM `creature_sparring` WHERE `GUID` IN (SELECT `guid` FROM `creature` WHERE `map` = 646 AND `id` IN (43134, 43228));
INSERT INTO `creature_sparring` (`GUID`, `SparringPCT`)
SELECT `guid`, 100 FROM `creature` WHERE `map` = 646 AND `id` IN (43134, 43228) AND `unit_flags` = 0;
