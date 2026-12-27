-- DarkChaos hotspots: empty the cache of spawn points (about 155,000 rows).
-- The rows were read back with a wrong column width and never used, so every server start added about 390 more.
-- It is only a cache: the server fills it again within a few minutes after its next start.
DELETE FROM `dc_hotspot_spawn_points`;
