-- DarkChaos: Uldum (map 752) inns: rest areas at Ramkahen, Schnottz's Landing and the Oasis of Vir'sar.
-- Uldum step 6. Re-runnable.
--
-- A rest area needs three rows that agree:
--   * client AreaTrigger.dbc (Custom/CSV DBC/AreaTrigger.csv, same ids, map 752, deployed with this file):
--     the client tests only that and tells the server when the player enters;
--   * world `areatrigger` (this file): the server checks the shape itself and never reads AreaTrigger.dbc;
--   * `areatrigger_tavern` (this file): marks the trigger as an inn.
--
-- Ids and shapes are retail's (12.0.7 AreaTrigger.db2; Cata 4.3.4 clients carry no AreaTrigger table) and
-- match the Cata tavern list (cata_world.areatrigger_tavern 6471, 6475, 6524). The orientation column is the
-- box yaw. None of the four ids existed in acore (`areatrigger` max entry 7007).
--   6471  Schnottz's Landing - 01   box 68.8 x 52.9 x 38.2, yaw 0.181   (Cata phase 324)
--   6475  Schnottz's Landing - 02   box 21.9 x 18.1 x 9.2,  yaw 6.231   the hostel, Arcane Guest Registry 49528
--   6524  Ramkahen                  box 38.3 x 30.3 x 40,   yaw 0       innkeeper Kazemde 48886
--   6529  Oasis of Vir'sar          sphere r 12                         innkeeper Yasmin 49406
-- 6529 is a DC choice: retail has a trigger of that size around Yasmin's inn, but neither Cata nor TrinityCore
-- list it as a tavern. Without it the Oasis has an innkeeper who binds but no rest.
-- The Cata phases of 6471/6475 do not apply: the port keeps one phase per spawn and rest areas have none.
-- The innkeepers' gossip already has "Make this inn your home" (menus 9868 and 12499); the Arcane Guest
-- Registry binds through its innkeeper flag without gossip.
DELETE FROM `areatrigger` WHERE `entry` IN (6471, 6475, 6524, 6529);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `radius`, `length`, `width`, `height`, `orientation`) VALUES
(6471, 752, -10686.9, 926.273, 38.417, 0, 68.8, 52.91, 38.18, 0.1812),
(6475, 752, -10673.5, 1084.95, 25.1862, 0, 21.87, 18.09, 9.157, 6.231),
(6524, 752, -9388.99, -959.061, 113.764, 0, 38.28, 30.31, 40, 0),
(6529, 752, -8325.48, 793.608, 152.545, 12, 0, 0, 0, 0);

DELETE FROM `areatrigger_tavern` WHERE `id` IN (6471, 6475, 6524, 6529);
INSERT INTO `areatrigger_tavern` (`id`, `name`, `faction`) VALUES
(6471, 'Uldum - Schnottz''s Landing - 01', 6),
(6475, 'Uldum - Schnottz''s Landing - 02', 6),
(6524, 'Uldum - Ramkahen', 6),
(6529, 'Uldum - Oasis of Vir''sar (DC)', 6);

-- Report
SELECT 'map 752 tavern triggers (want 4)' AS `check`, COUNT(*) AS `result`
    FROM `areatrigger_tavern` `t` JOIN `areatrigger` `a` ON `a`.`entry` = `t`.`id` WHERE `a`.`map` = 752
UNION ALL SELECT 'innkeepers 48886/49406/49528 with the innkeeper flag (want 3)', COUNT(*)
    FROM `creature_template` WHERE `entry` IN (48886, 49406, 49528) AND (`npcflag` & 65536) <> 0
UNION ALL SELECT 'innkeepers 48886/49406/49528 spawned on map 752 (want 3)', COUNT(DISTINCT `id`)
    FROM `creature` WHERE `map` = 752 AND `id` IN (48886, 49406, 49528);
