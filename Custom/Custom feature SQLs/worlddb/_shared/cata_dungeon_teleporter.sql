-- DarkChaos: teleporter entries for the Cata dungeons and raids. Re-runnable.
--
-- dc_teleporter (read by src/server/scripts/DC/Teleporters/dc_teleporter.cpp, cached at startup; reload in game with
-- `.dc teleporter reload`). Two new top-level menus, laid out like the stock ones they sit between (the loader sorts
-- a menu's entries by id):
--   150 Dungeons WOTLK -> 170 Dungeons Cataclysm -> 200 Raids Classic
--   300 Raids WOTLK    -> 350 Raids Cataclysm    -> 400 Level Areas
-- Like 151-169 / 301-305, the destinations are the world-side doors, not the inside of the instance: the player walks
-- through the entrance trigger, so dungeon_access_template's level check still applies. The doors are in Deepholm
-- (646), Uldum (752) and the Twilight Highlands (753), which the teleporter already offers (505, 430, 440).
-- Both factions, security 0, icon 2. "(N+)" = dungeon_access_template's normal-mode min_level.
--
-- Every point is the arrival point of the instance's own exit trigger (areatrigger_teleport 6194 / 6610 / 6488 /
-- 6487 / 6177 / 6673 / 6341, same as game_tele 10908 / 10932 / 10926 / 10928 / 10930 / 10934 / 10936). All seven
-- lie on the navmesh (nearest poly within 0.6 yd vertically) and outside the entrance trigger box (checked
-- 2026-12-17). The orientation faces the portal (atan2 from the point to the entrance trigger's centre) instead of
-- the exit's "walking away" facing.
--   171 The Stonecore              646  32.8 yd from trigger 6196
--   172 The Vortex Pinnacle        752  11.6 yd from 6612 (Skywall platform)
--   173 Lost City of the Tol'vir   752   8.5 yd from 6620
--   174 Halls of Origination       752  11.3 yd from 6485
--   175 Grim Batol                 753  17.0 yd from 6179
--   351 Throne of the Four Winds   752  26.4 yd from 6672 (Skywall platform)
--   352 The Bastion of Twilight    753  15.3 yd from 6354
-- Ids 170-175 and 350-352 were free (2026-12-17). The DELETEs cover the labels as well: the loader refuses
-- duplicate labels under one parent.
--
-- Re-run order: the `parent IN (170, 350)` DELETE also removes entries other files add under these menus:
-- Blackwing Descent 801 under "Raids Cataclysm" (BlackwingDescent/40_teleporter_public_menu.sql) and Blackrock
-- Caverns 176 under "Dungeons Cataclysm" (BlackrockCaverns/07_instance.sql). Re-run both after this one.
-- Undo: cata_dungeon_teleporter_revert.sql.
DELETE FROM `dc_teleporter` WHERE `parent` = 0 AND `name` IN ('Dungeons Cataclysm', 'Raids Cataclysm');
DELETE FROM `dc_teleporter` WHERE `parent` IN (170, 350);
DELETE FROM `dc_teleporter` WHERE `id` IN (170, 171, 172, 173, 174, 175, 350, 351, 352);
INSERT INTO `dc_teleporter`
    (`id`, `parent`, `type`, `faction`, `security_level`, `icon`, `name`, `map`, `x`, `y`, `z`, `o`, `comment`) VALUES
(170, 0, 1, -1, 0, 0, 'Dungeons Cataclysm', NULL, NULL, NULL, NULL, NULL, 'Cata 5-mans: world-side doors'),
(171, 170, 2, -1, 0, 2, 'The Stonecore (126+)', 646, 1023.72, 644.747, 156.672, 4.946,
    'Deepholm, exit 6194 arrival; map 725'),
(172, 170, 2, -1, 0, 2, 'The Vortex Pinnacle (160+)', 752, -11513.3, -2309.88, 608.393, 3.851,
    'Uldum Skywall platform, exit 6610 arrival; map 657'),
(173, 170, 2, -1, 0, 2, 'Lost City of the Tol''vir (164+)', 752, -10679.7, -1307.1, 17.3427, 3.378,
    'Uldum, exit 6488 arrival; map 755'),
(174, 170, 2, -1, 0, 2, 'Halls of Origination (166+)', 752, -10210.5, -1837.61, 20.1278, 3.146,
    'Uldum, exit 6487 arrival; map 644'),
(175, 170, 2, -1, 0, 2, 'Grim Batol (180+)', 753, -4058.4, -3450.03, 281.387, 0.335,
    'Twilight Highlands, exit 6177 arrival; map 670'),
(350, 0, 1, -1, 0, 0, 'Raids Cataclysm', NULL, NULL, NULL, NULL, NULL, 'Cata raids: world-side doors'),
(351, 350, 2, -1, 0, 2, 'Throne of the Four Winds (190+)', 752, -11351.5, 48.4549, 723.883, 1.947,
    'Uldum Skywall platform, exit 6673 arrival; map 754'),
(352, 350, 2, -1, 0, 2, 'The Bastion of Twilight (190+)', 753, -4892.19, -4235.68, 827.759, 2.082,
    'Twilight Highlands, exit 6341 arrival; map 671');

-- Report (CAST: `name` is latin1 in dc_teleporter, literals take the connection collation)
SELECT 'rows 170-175, 350-352 (want 9)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `dc_teleporter` WHERE `id` IN (170, 171, 172, 173, 174, 175, 350, 351, 352)
UNION ALL SELECT 'destinations whose map has no instance door trigger target (want 0)', CAST(COUNT(*) AS CHAR)
    FROM `dc_teleporter` `d`
    WHERE `d`.`parent` IN (170, 350) AND NOT EXISTS (SELECT 1 FROM `areatrigger` `a`
        JOIN `areatrigger_teleport` `t` ON `t`.`ID` = `a`.`entry`
        WHERE `a`.`map` = `d`.`map` AND `t`.`target_map` IN (725, 657, 755, 644, 670, 754, 671))
UNION ALL SELECT 'duplicate labels under any parent (want 0)', CAST(COUNT(*) AS CHAR)
    FROM (SELECT `parent`, `faction`, `security_level`, `name` FROM `dc_teleporter`
          GROUP BY `parent`, `faction`, `security_level`, `name` HAVING COUNT(*) > 1) `d`;
