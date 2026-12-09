-- The Stonecore (map 725): the real boss / add displays in place of rev ...009's stand-ins
--
-- rev ...009 gave four script-summoned entries existing displays because their Cata displays were not in this server's
-- CreatureDisplayInfo.dbc. The DBC rows are now there (tools/sc_display_append.py, 2026-12-06; Custom/CSV DBC/
-- CreatureDisplayInfo.csv carries them), and every model they use was already in the client:
--   Corborus      43438 / 49642  33477  RingWorm        (CreatureModelData 500805, display scale 5)
--   Slabhide      43214 / 49538  36476  DragonDeepholm  (500800, display scale 2.5)
--   Rupture       49576          36550  BoneGuardSpike  (stock 3285, display scale 0.75)
--   Crystal Shard 49267          37175  Geode           (500799, display scale 1.25)
-- DisplayScale goes back to 1: Cata's creature_template scale is 1 for all six, the size is in the DBC row.
-- creature_model_info is Cata's (none of the four existed here; verified 2026-12-06). CombatReach 0 on Rupture and
-- Crystal Shard is Cata's too; ObjectMgr::LoadCreatureModelInfo raises anything under 0.1 to DEFAULT_COMBAT_REACH.
--
-- ORDER: the server must have the new CreatureDisplayInfo.dbc before this is applied and the worldserver restarts,
-- or ObjectMgr drops the unknown display ids and the bosses have no model at all.
-- The two door GameObjects (207343 display 10265, 204381 display 10091) need no SQL: their templates already name those
-- ids, which are now in GameObjectDisplayInfo.dbc.

-- ---------------------------------------------------------------------------
-- creature_template_model
-- ---------------------------------------------------------------------------
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (43438,49642,43214,49538,49576,49267);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(43438,0,33477,1,1,15595), -- Corborus
(49642,0,33477,1,1,15595),
(43214,0,36476,1,1,15595), -- Slabhide
(49538,0,36476,1,1,15595),
(49576,0,36550,1,1,15595), -- Rupture
(49267,0,37175,1,1,15595); -- Crystal Shard

-- ---------------------------------------------------------------------------
-- creature_model_info (cata_world)
-- ---------------------------------------------------------------------------
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (33477,36476,36550,37175);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`, `VerifiedBuild`) VALUES
(33477,1.525,12.5,2,0,15595),
(36476,0.775,11.25,2,0,15595),
(36550,0,0,2,0,15595),
(37175,0,0,2,0,15595);
