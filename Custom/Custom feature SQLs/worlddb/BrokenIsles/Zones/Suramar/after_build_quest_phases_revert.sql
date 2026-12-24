-- Suramar: takes the rows of after_build_quest_phases.sql out again

DELETE FROM `dc_quest_phase` WHERE `map` = 1220 AND `phase_mask` IN (2,4,8,16,32,64,128) AND `comment` LIKE 'Suramar: %';
DELETE FROM `spell_script_names` WHERE `spell_id` = 202477 AND `ScriptName` = 'spell_suramar_masquerade_dc';
