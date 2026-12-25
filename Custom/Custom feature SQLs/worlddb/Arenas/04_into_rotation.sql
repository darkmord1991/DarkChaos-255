-- Arenas 4/5: "All Arenas" picks the six new arenas too (acore_world).
-- ONLY WHEN THE CLIENTS OF ALL PLAYERS HAVE THE NEW MAPS: a client without them cannot load the arena.
-- Takes effect with the console command .reload battleground_template or at the next start.
-- One arena alone, without this file: .bg template set weight 41 1 (0 takes it out again).
-- Written by tools/ar_sql.py.

UPDATE `battleground_template` SET `Weight` = 1 WHERE `ID` IN (41, 42, 43, 44, 45, 46);
