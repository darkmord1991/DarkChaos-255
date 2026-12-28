-- Undo of 02_places_level_160_255.sql (characters database). Take the four maps out of Hotspots.EnabledMaps as well.
DELETE FROM `dc_hotspot_spawn_points` WHERE `map_id` IN (752, 753, 870, 1220);
