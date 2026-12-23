-- Pandaria, patch 5.1 landfall: takes back 18_phases.sql

DELETE FROM `dc_quest_phase` WHERE `map` = 870 AND `phase_mask` IN (8192,16384);
