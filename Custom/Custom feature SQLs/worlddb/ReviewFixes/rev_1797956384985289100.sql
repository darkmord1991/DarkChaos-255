-- Pandaren placeholder displays 500136-500173: their model file (creature\pandaren\pandamale.m2, pandafemale.m2) is in no
-- archive and no creature uses them. CreatureDisplayInfo.dbc lost the 38 rows on 2026-12-22; without this the server logs
-- "Table `creature_model_info` has model for not existed display id" for each of them at every start.
DELETE FROM `creature_model_info` WHERE `DisplayID` BETWEEN 500136 AND 500173;
