-- Lost City of the Tol'vir (map 755): Siamat's platform becomes static map geometry (2026-12-13).
-- UldumDungeon_34_52.adt places tolvir_central_building_01.wmo (MODF uid 5994039) with Cata's "destroyable" flag 0x1.
-- The 3.3.5 client and vmap4_extractor both skip such placements, so the platform used to be drawn only through the
-- type-33 GO 205365 and the server had no collision or navmesh for it (Siamat and the wind-tunnel landings stand on it,
-- 35 yd above the ground mesh). The flag is now cleared in the client ADT and the 755 vmaps/mmaps are re-extracted, so
-- the GO spawn would draw the building a second time: remove it. 04_spawns.sql no longer inserts it either; the
-- gameobject_template row 205365 stays. Re-runnable.
DELETE FROM `gameobject` WHERE `guid` = 16575502 AND `id` = 205365;
