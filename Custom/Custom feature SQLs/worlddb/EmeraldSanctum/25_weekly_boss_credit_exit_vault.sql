-- Emerald Sanctum (map 824): quest credit for all four Wakeners, a way out in every mode, Great Vault item level
--
-- 1. The boss of the week changes on Tuesday 2026-12-29 15:00 CET from Ysondre to Lethon, then Emeriss, then Taerar. Quest 700804
--    "This Week's Wakener" asks for Ysondre (4030002) only, so three weeks out of four it could not be finished.
--    Now the other three count as Ysondre for quests. The encounter credit (instance_encounters) needs the next build.
-- 2. The teleporter inside, the only way out of the raid, stood in one mode of three.
-- 3. The Great Vault had no item level for this raid and offered item level 264 (level 80 gear). The raid's own items in
--    dc_vault_loot_table cover 430 to 470.
-- Can be run again. Works from the next server start. Undo: 25_weekly_boss_credit_exit_vault_undo.sql.

UPDATE `creature_template` SET `KillCredit1` = 4030002 WHERE `entry` IN (4030003, 4030004, 4030005) AND `KillCredit1` = 0;

UPDATE `creature` SET `spawnMask` = 7 WHERE `guid` = 16622011 AND `id` = 800002 AND `map` = 824;

DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 824;
INSERT INTO `dc_vault_raid_item_level` (`map_id`, `difficulty`, `item_level`, `comment`) VALUES
(824, 0, 450, 'Emerald Sanctum, first mode'),
(824, 1, 450, 'Emerald Sanctum, second mode'),
(824, 2, 450, 'Emerald Sanctum, third mode');
