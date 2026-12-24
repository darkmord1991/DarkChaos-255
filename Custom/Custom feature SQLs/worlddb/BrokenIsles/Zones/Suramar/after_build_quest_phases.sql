-- Suramar: the quest phases (dc_quest_phase with areas)
--
-- ONLY AFTER THE WORLDSERVER BUILD that reads the column `areas` (foundations of the Broken Isles, patches 04 and 05) and after
-- 05_quest_phase_areas.sql: an older worldserver would show every rule on the whole map. Not in the numbered list for that reason.
-- Until this file is in, the spawns with a bit are seen by nobody; everything else of the zone works without it.
-- Quest bits used on map 1220: 1, 2, 3, 4, 5, 6, 7. Read at startup.

-- dc_quest_phase
DELETE FROM `dc_quest_phase` WHERE `map` = 1220 AND `phase_mask` IN (2,4,8,16,32,64,128) AND `comment` LIKE 'Suramar: %';
INSERT INTO `dc_quest_phase` (`map`, `phase_mask`, `quest`, `quest_status_mask`, `quest2`, `quest2_status_mask`, `team`, `areas`, `comment`) VALUES
(1220,2,41463,66,0,0,0,'8231 8232','Suramar: the nightmare in the Dappled Hollow'),
(1220,2,40391,66,0,0,0,'7840 7963 8351 8395','Suramar: the army of the allies at Meredil, the Promenade and the harbour'),
(1220,2,40632,66,0,0,0,'7840 7963 8351 8395','Suramar: the army of the allies at Meredil, the Promenade and the harbour'),
(1220,2,44725,66,0,0,0,'8481','Suramar: the soul engine at the Felsoul Advance'),
(1220,2,45064,106,0,0,0,'8384 8503','Suramar: the Felborne at their outpost'),
(1220,4,40009,40,0,0,0,'7928','Suramar: the keepers of Shal''Aran'),
(1220,4,44724,106,0,0,0,'8395','Suramar: the harvest of souls in Astravar Harbor'),
(1220,4,44832,106,0,0,0,'8431','Suramar: guards of the Sanctum of Order'),
(1220,4,44919,106,0,0,0,'8021 8087','Suramar: the attack on the Lunastre Estate'),
(1220,8,43582,40,0,0,0,'8351 8352 8379 8441','Suramar: the loyalists at the Gilded Market'),
(1220,8,38695,106,0,0,0,'8382 8434','Suramar: the lockdown of the Waning Crescent'),
(1220,8,44964,106,0,0,0,'7928 8399 8400 8405','Suramar: the channelers at the three waygates'),
(1220,16,40972,66,0,0,0,'7928 8173 8434','Suramar: refugees and repairs in Shal''Aran'),
(1220,16,44752,64,0,0,0,'7963','Suramar: the Legion on the Grand Promenade'),
(1220,32,44790,40,0,0,0,'7840','Suramar: the raid on Meredil'),
(1220,32,45066,40,0,0,0,'7966 7988 8087','Suramar: the rifts in Oculeth''s Test Chamber'),
(1220,32,41877,106,0,0,0,'7970 8353 8385','Suramar: the uproar in the Evermoon Commons'),
(1220,64,45209,40,0,0,0,'8148 8353 8397 8431','Suramar: the guards at the Terrace of Enlightenment'),
(1220,64,41215,40,0,0,0,'8087','Suramar: the hunt in the Crimson Thicket'),
(1220,128,40747,42,0,0,0,'7965 7988','Suramar: the Nightborne at the Warpwind Cliffs'),
(1220,128,44738,41,0,0,0,'8148 8353 8395','Suramar: the guards of Astravar Harbor');

-- spell_script_names: the disguise of the city (suramar_disguise_dc.cpp)
DELETE FROM `spell_script_names` WHERE `spell_id` = 202477 AND `ScriptName` = 'spell_suramar_masquerade_dc';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(202477,'spell_suramar_masquerade_dc');
