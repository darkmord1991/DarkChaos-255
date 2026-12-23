-- Flight times that were read as speeds: 46 spells of the Cataclysm and Pandaria content
--
-- Since Cataclysm some spells (AttributesEx9 0x10) store their flight TIME in seconds in the field Speed. This core reads yards per second,
-- so "2 seconds" became 15 seconds for 30 yards, and "0.5 seconds" a full minute: these missiles and meteorites practically never landed.
-- The new value is 40 / time (exact at 40 yards, shorter below). Written with tools/flight_times.py.
-- Spells come from the server's table at start-up, so this takes effect with the next restart. A second run changes nothing.
-- Undo: 15_flight_times_revert.sql

UPDATE `spell_dbc` SET `Speed` = 80 WHERE `ID` IN (
  83720,86013,92859,92860,92861) AND `Speed` = 0.5;

UPDATE `spell_dbc` SET `Speed` = 53.3333 WHERE `ID` IN (
  92023) AND `Speed` = 0.75;

UPDATE `spell_dbc` SET `Speed` = 40 WHERE `ID` IN (
  77917,77941,114531,126000,147144,147146) AND `Speed` = 1;

UPDATE `spell_dbc` SET `Speed` = 26.6667 WHERE `ID` IN (
  86369,91081,92898,92899,92900) AND `Speed` = 1.5;

UPDATE `spell_dbc` SET `Speed` = 20 WHERE `ID` IN (
  78010,86386,92920,92921,92922,93378,97247,107098,110262,124864,124867,128469,129775,130496,130849) AND `Speed` = 2;

UPDATE `spell_dbc` SET `Speed` = 16 WHERE `ID` IN (
  79466,92557,119078) AND `Speed` = 2.5;

UPDATE `spell_dbc` SET `Speed` = 13.3333 WHERE `ID` IN (
  97775,117010,129395) AND `Speed` = 3;

UPDATE `spell_dbc` SET `Speed` = 10 WHERE `ID` IN (
  81685,92153,93178,93179,93180,94974) AND `Speed` = 4;

UPDATE `spell_dbc` SET `Speed` = 8 WHERE `ID` IN (
  76676) AND `Speed` = 5;

UPDATE `spell_dbc` SET `Speed` = 6.66667 WHERE `ID` IN (
  83733) AND `Speed` = 6;
