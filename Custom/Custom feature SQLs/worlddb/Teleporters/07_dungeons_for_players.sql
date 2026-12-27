-- Teleporter NPC (800002, 4500002): the menu "Dark Chaos dungeons" (800) for all players.
-- For acore_world. Only table dc_teleporter. No build. Takes effect at the next start or with the command: .dc teleporter reload
-- Who is too low for a dungeon is stopped at its door, as at every other door. Way back: 07_dungeons_for_players_undo.sql
-- The Karazhan Crypts (map 2875, entry 811) are empty and have no entry level: they stay with the game masters. So does the raid menu 850.
UPDATE `dc_teleporter` SET `security_level` = 1 WHERE `id` = 811 AND `map` = 2875;
UPDATE `dc_teleporter` SET `security_level` = 0 WHERE `id` = 800 AND `type` = 1;
