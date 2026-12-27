-- Home cities: starting reputation of the worgen and of the added races (2026-12-26). Belongs to the new Faction.dbc, but does no harm alone.
--
-- 1. Two rows repeated Stormwind and Undercity from the file with the race numbers of Cataclysm, where a worgen has another number than here.
--    Worgen therefore started neutral to both cities. Without the rows the file counts, and it is right.
-- 2. Argent Crusade, Guardians of Hyjal and Avengers of Hyjal: open to every race, as for the old ones.
--
-- Run any time, works from the next server start. Can be run twice. Way back: 07_home_cities_revert.sql

DELETE FROM `faction_dbc` WHERE `ID` IN (68, 72);
UPDATE `faction_dbc` SET `ReputationRaceMask_1` = 2147483647 WHERE `ID` IN (1106, 1158, 1204);
