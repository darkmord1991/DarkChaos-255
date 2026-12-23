-- Galleon (62346) and Chief Salyis (62352) leave the Valley of the Four Winds until the level cap is 230.
-- Galleon is a level 233 world boss; he came in with the zone import, hostile and without a script, in a zone for levels 198 to 206.
-- He comes back with the world boss stage (K:/tmp/pandaria_step2/worldboss/sql/20_galleon.sql). Only these two spawns are removed.
-- Undo: 14_galleon_out_until_230_revert.sql

DELETE FROM `creature` WHERE `id` IN (62346,62352) AND `guid` IN (4416614,4416616) AND `map` = 870;
