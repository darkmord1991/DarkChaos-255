-- Audit20261219 10: Blackrock Slayer out from under the stock fortress overhang (map 753, Burning Steppes)
-- Revert: 10_brf_blackrock_slayer.revert.sql.
--
-- Map 753 renders and collides with the stock blackrockorcfortress.wmo (uid 188552). Cata reshaped it and removed the
-- low overhang lip at z 144.6, so Neltharion's spawn (-7666.49, -1435.28, 140.845) stands with the lip 3.8 yd above
-- its floor and the rock cutting its body from 141 to 144.6. With that lip the stock navmesh has no floor there (only
-- the terrain at 133.6), so the Slayer is off the navmesh when pulled. 2.5 yd south on the same floor (z 140.8) the
-- navmesh is there and no stock face lies within a 1.5 yd x 5.5 yd body. Stationary spawn (no wander, path, formation
-- or per-guid script); orientation unchanged. tools/gen_sgbs_import.py CRE_POS_FIX keeps the spot on a re-run.
UPDATE `creature` SET `position_x` = -7668.99, `position_y` = -1435.28, `position_z` = 140.8
WHERE `guid` = 14056770 AND `id` = 4307027 AND `map` = 753;
