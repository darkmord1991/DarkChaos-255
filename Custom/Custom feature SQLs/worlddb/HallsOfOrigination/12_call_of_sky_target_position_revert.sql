-- Revert of 12_call_of_sky_target_position.sql.
DELETE FROM `spell_target_position` WHERE `ID` = 90750 AND `EffectIndex` = 0;
