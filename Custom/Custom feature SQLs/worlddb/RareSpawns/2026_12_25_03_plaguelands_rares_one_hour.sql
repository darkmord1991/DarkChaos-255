-- =============================================================================
-- Rares of the Plaguelands (map 751): one hour in place of five minutes (order of 2026-12-25)
-- =============================================================================
-- The nine rares of this map that still had 300 seconds, the default of their import. Each stands at one place
-- already, so only the time changes: 3600 seconds, as in files 01 and 02 of the same day.
-- With an hour they also reach the limit of the rare announcer on this map (RareSpawn.Announce.MinRespawnSecs = 3600):
-- they get a marker on the map and a line in the chat of their zone, like the other rares there.
--
-- Independent of files 01 and 02. Works from the next server start. Can be run twice.
-- Undo: the file of the same name with _undo.
-- =============================================================================

-- Foreman Marcrid, Foulmane, The Husk, Death Knight Soulbearer, Ranger Lord Hawkspear, Gish the Unmoving,
-- Deathspeaker Selendre, High General Abbendis, Nerubian Overseer
UPDATE `creature` SET `spawntimesecs` = 3600 WHERE `id` IN (
  3601844, 3601847, 3601851, 3610818, 3610824, 3610825, 3610827, 3610828, 3616184)
  AND `guid` IN (
  13013924, 13013925, 13013931, 13070213, 13070219, 13070220, 13070222, 13070223, 13084282)
  AND `spawntimesecs` = 300;
