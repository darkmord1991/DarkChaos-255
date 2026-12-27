-- =============================================================================
-- Jadefang, Deth'tilac and Whitefin: back after one hour (order of 2026-12-25)
-- =============================================================================
-- Jadefang (Deepholm, map 646) and Deth'tilac (Molten Front, map 861) came back after 300 seconds, Whitefin (Loch Modan,
-- map 753) after 600. Each stands at one place already, so only the time changes: 3600 seconds, as in files 01 to 03.
--
-- Independent of files 01 to 03. Works from the next server start. Can be run twice.
-- Undo: the file of the same name with _undo.
-- =============================================================================

-- Jadefang, Deth'tilac
UPDATE `creature` SET `spawntimesecs` = 3600 WHERE `id` IN (49822, 3654322) AND `guid` IN (9744216, 15301101)
  AND `spawntimesecs` = 300;

-- Whitefin
UPDATE `creature` SET `spawntimesecs` = 3600 WHERE `id` = 45401 AND `guid` = 14220185 AND `spawntimesecs` = 600;
