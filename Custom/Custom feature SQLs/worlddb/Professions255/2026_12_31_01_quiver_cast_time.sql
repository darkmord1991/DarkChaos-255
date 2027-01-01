-- The 8 quiver and ammo pouch recipes of Leatherworking (levels 100-255) take 5 seconds instead of 12.5.
-- Their cast time row 35 shortens with the level in the client only; the server always used its full 12.5 seconds.
-- Row 6 is a fixed 5 seconds.
-- For the database acore_world. Can be run again. Loads at the next server start.
-- Undo: 2026_12_31_01_quiver_cast_time_undo.sql.

UPDATE `spell_dbc` SET `CastingTimeIndex` = 6 WHERE `ID` BETWEEN 362734 AND 362741 AND `CastingTimeIndex` = 35;
