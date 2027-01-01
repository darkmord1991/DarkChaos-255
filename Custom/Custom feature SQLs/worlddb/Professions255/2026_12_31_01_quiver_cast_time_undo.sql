-- Takes 2026_12_31_01_quiver_cast_time.sql back: the quiver and ammo pouch recipes take 12.5 seconds again.
-- For the database acore_world.

UPDATE `spell_dbc` SET `CastingTimeIndex` = 35 WHERE `ID` BETWEEN 362734 AND 362741 AND `CastingTimeIndex` = 6;
