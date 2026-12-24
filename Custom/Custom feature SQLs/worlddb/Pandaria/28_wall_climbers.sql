-- DarkChaos Pandaria: Gate of the Setting Sun (962), four mantid that hang in the air outside of the wall (2026-12-23).
-- They stand at z 366.5, 15 yards below the top, with no floor under them. The instance script summons these climbers itself
-- when a group comes along (WallJumpers), so these copies are not needed. No other table names them.
-- Undo: 28_wall_climbers_revert.sql. Active after a restart of the worldserver.
DELETE FROM `creature` WHERE `guid` BETWEEN 4442282 AND 4442285 AND `map` = 962 AND `id` IN (58108, 59801);
