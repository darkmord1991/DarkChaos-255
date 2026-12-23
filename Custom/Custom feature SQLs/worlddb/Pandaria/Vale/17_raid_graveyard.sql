-- Vale of Eternal Blossoms: graveyard 4575 "Vale Raid GY" goes, with its spirit healer. It is MoP 5.4's graveyard of the destroyed Vale (the way to
-- the Siege of Orgrimmar); this release brings the Vale of before, and there its place lies 24 yards under the lake: the dead would wake up under the
-- ground. Both factions keep the eight other graveyards of the zone (4278 to 4281, 4356, 4407, 4443 for both, 4276 Alliance, 4277 Horde).
-- 02_graveyards.sql made the rows: after another run of that file run this one again.
DELETE FROM `graveyard_zone` WHERE `ID` = 4575 AND `GhostZone` = 5840;
DELETE FROM `game_graveyard` WHERE `ID` = 4575;
DELETE FROM `creature` WHERE `guid` = 3870083 AND `id` = 6491;
