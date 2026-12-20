-- Halls of Origination (map 644): Call of Sky 90750 (heroic Isiset) is TARGET_DEST_DB and had no spell_target_position
-- row. Cata's row (cata_world, effect 0). The boss script summons Spatial Flux 48707 at the same point itself
-- (boss_isiset.cpp SpatialFluxPos), so this only completes the spell for anything that casts it.
-- Revert: 12_call_of_sky_target_position_revert.sql.
DELETE FROM `spell_target_position` WHERE `ID` = 90750 AND `EffectIndex` = 0;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(90750, 0, 644, -489.698, 415.624, 343.943, 0, 0);
