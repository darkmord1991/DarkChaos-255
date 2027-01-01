-- Crescent Grove (map 823): more time for the keystone runs
--
-- Since the weaker swings (file 25) groups get through without a death, but not in time. The limit is about 2,500 seconds at every
-- key level. Runs without a death took 2,251 and 2,499 seconds at +2, 2,847 at +10 and 2,930 at +12.
-- boss_extra_seconds is added to the limit, times the health factor of the key: 350 gives 2,850 seconds at +2, 3,145 at +10
-- and 3,280 at +12.
-- Can be run again. Works from the next server start. Undo: 26_key_time_undo.sql.

UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 350 WHERE `map_id` = 823;
