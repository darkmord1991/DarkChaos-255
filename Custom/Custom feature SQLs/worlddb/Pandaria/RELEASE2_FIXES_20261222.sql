-- Release 2, small fixes in one file (2026-12-22): 11_instance_portals, 12_mount_items, 14_galleon_out_until_230, 15_flight_times.
-- Run once on acore_world, best before the restart with release 2. Running it twice changes nothing more.
-- 13_node_heights.sql is not in here: it belongs to the cave repair. Undo: the four *_revert.sql files.

-- ==== 11_instance_portals.sql

-- Pandaria: show the entrance and exit portals of the Temple of the Jade Serpent and Stormstout Brewery.
-- Both are type 31 objects with MoP's data (instance type 1, difficulty id 214). The 3.3.5 client reads these two fields as
-- map and difficulty and shows the portal only when the difficulty is the player's (0 to 2): 214 never is. As plain objects
-- (type 5) they are always shown. Same look, same places; the way in and out stays with the area triggers.
-- Run it after RELEASE2_APPLY_20261222.sql. Needs a restart and an empty client cache (Cache/WDB).
UPDATE `gameobject_template` SET `type` = 5, `Data0` = 0, `Data1` = 0
  WHERE `entry` IN (211640, 212899) AND `type` = 31 AND `Data0` = 1 AND `Data1` = 214;

-- ==== 12_mount_items.sql

-- Pandaria: ten mount items teach a mount that works.
-- They came with MoP's mount spells, and those point to creatures this server does not have, so nothing would be mounted.
-- The server already has the same ten mounts under its own spells (the items 300504 to 301370); the items teach those now.
-- Not in here: Grand Gryphon (93385), which has no source in the game and no own version.
-- Run it after RELEASE2_APPLY_20261222.sql. Needs a restart and an empty client cache (Cache/WDB).
UPDATE `item_template` SET `spellid_2` = CASE `entry`
    WHEN 79802 THEN 300866 WHEN 81354 THEN 301700 WHEN 85429 THEN 300864 WHEN 85430 THEN 300861 WHEN 89362 THEN 300899
    WHEN 89390 THEN 300903 WHEN 89391 THEN 300898 WHEN 94229 THEN 300841 WHEN 94230 THEN 300834 WHEN 94231 THEN 300839 END
  WHERE `spellid_1` = 55884 AND (`entry`, `spellid_2`) IN ((79802, 113199), (81354, 118089), (85429, 123993), (85430, 123992),
    (89362, 130086), (89390, 130137), (89391, 130138), (94229, 138425), (94230, 138424), (94231, 138426));

-- ==== 14_galleon_out_until_230.sql

-- Galleon (62346) and Chief Salyis (62352) leave the Valley of the Four Winds until the level cap is 230.
-- Galleon is a level 233 world boss; he came in with the zone import, hostile and without a script, in a zone for levels 198 to 206.
-- He comes back with the world boss stage (K:/tmp/pandaria_step2/worldboss/sql/20_galleon.sql). Only these two spawns are removed.

DELETE FROM `creature` WHERE `id` IN (62346,62352) AND `guid` IN (4416614,4416616) AND `map` = 870;

-- ==== 15_flight_times.sql

-- Flight times that were read as speeds: 46 spells of the Cataclysm and Pandaria content
--
-- Since Cataclysm some spells (AttributesEx9 0x10) store their flight TIME in seconds in the field Speed. This core reads yards per second,
-- so "2 seconds" became 15 seconds for 30 yards, and "0.5 seconds" a full minute: these missiles and meteorites practically never landed.
-- The new value is 40 / time (exact at 40 yards, shorter below). Written with tools/flight_times.py.
-- Spells come from the server's table at start-up, so this takes effect with the next restart. A second run changes nothing.

UPDATE `spell_dbc` SET `Speed` = 80 WHERE `ID` IN (
  83720,86013,92859,92860,92861) AND `Speed` = 0.5;

UPDATE `spell_dbc` SET `Speed` = 53.3333 WHERE `ID` IN (
  92023) AND `Speed` = 0.75;

UPDATE `spell_dbc` SET `Speed` = 40 WHERE `ID` IN (
  77917,77941,114531,126000,147144,147146) AND `Speed` = 1;

UPDATE `spell_dbc` SET `Speed` = 26.6667 WHERE `ID` IN (
  86369,91081,92898,92899,92900) AND `Speed` = 1.5;

UPDATE `spell_dbc` SET `Speed` = 20 WHERE `ID` IN (
  78010,86386,92920,92921,92922,93378,97247,107098,110262,124864,124867,128469,129775,130496,130849) AND `Speed` = 2;

UPDATE `spell_dbc` SET `Speed` = 16 WHERE `ID` IN (
  79466,92557,119078) AND `Speed` = 2.5;

UPDATE `spell_dbc` SET `Speed` = 13.3333 WHERE `ID` IN (
  97775,117010,129395) AND `Speed` = 3;

UPDATE `spell_dbc` SET `Speed` = 10 WHERE `ID` IN (
  81685,92153,93178,93179,93180,94974) AND `Speed` = 4;

UPDATE `spell_dbc` SET `Speed` = 8 WHERE `ID` IN (
  76676) AND `Speed` = 5;

UPDATE `spell_dbc` SET `Speed` = 6.66667 WHERE `ID` IN (
  83733) AND `Speed` = 6;
