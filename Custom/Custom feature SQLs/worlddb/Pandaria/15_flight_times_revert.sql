-- Undo of 15_flight_times.sql: the flight times in seconds as they were on 2026-12-22.

UPDATE `spell_dbc` SET `Speed` = 0.5 WHERE `ID` IN (
  83720,86013,92859,92860,92861);

UPDATE `spell_dbc` SET `Speed` = 0.75 WHERE `ID` IN (
  92023);

UPDATE `spell_dbc` SET `Speed` = 1 WHERE `ID` IN (
  77917,77941,114531,126000,147144,147146);

UPDATE `spell_dbc` SET `Speed` = 1.5 WHERE `ID` IN (
  86369,91081,92898,92899,92900);

UPDATE `spell_dbc` SET `Speed` = 2 WHERE `ID` IN (
  78010,86386,92920,92921,92922,93378,97247,107098,110262,124864,124867,128469,129775,130496,130849);

UPDATE `spell_dbc` SET `Speed` = 2.5 WHERE `ID` IN (
  79466,92557,119078);

UPDATE `spell_dbc` SET `Speed` = 3 WHERE `ID` IN (
  97775,117010,129395);

UPDATE `spell_dbc` SET `Speed` = 4 WHERE `ID` IN (
  81685,92153,93178,93179,93180,94974);

UPDATE `spell_dbc` SET `Speed` = 5 WHERE `ID` IN (
  76676);

UPDATE `spell_dbc` SET `Speed` = 6 WHERE `ID` IN (
  83733);
