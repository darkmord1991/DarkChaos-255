-- Revert of 11_terrace.sql: removes its rows, nothing else.

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (19518,19519,19520,19521,19624,19625,19626,19647,19648,19649,19650,19979,20018,20394,20395,20396,20397,20398,20399,20400,20401,20402,20403,20404,20405,20408,20409,23242,23243,50017,50018,50019,50020,50314);

DELETE FROM `achievement_reward` WHERE `ID` IN (6734);

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_dc_pandaria_feat_aura' AND `spell_id` IN (119985,125652,125786,669985);
