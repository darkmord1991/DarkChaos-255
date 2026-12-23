-- Revert of 01_release1_2.sql: removes its rows, nothing else.

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (19013,19108,19130,19234,19694,19695,21048,21049,21050,21055,21056,21057,21062,21063,21064,21069,21070,21071,21076,21077,21078,21083,21084,21085,21090,21091,21092,21097,21098,21099,22732,22733,22942,50307,50308);

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_dc_pandaria_feat_aura' AND `spell_id` IN (116271);
