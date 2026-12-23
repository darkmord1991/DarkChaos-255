-- Revert of 18_heroic230.sql: removes its rows, nothing else.

DELETE FROM `achievement_criteria_data` WHERE `criteria_id` IN (18407,19007,19009,19083,19109,19131,19133,19134,19135,19147,19278,19603,19604,19605,19606,19608,19609,19667,19668,19669,19670,19671,19672,19673,19674,19806,19807,19808,20284,20982,20983,21277,50298,50299,50300,50301,50302,50303,50304,50305,50306,50317,50318,50319,50322);

DELETE FROM `achievement_reward` WHERE `ID` IN (6926, 6927);

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_dc_pandaria_feat_aura' AND `spell_id` IN (107351,113765,116286,118795);

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_dc_pandaria_feat_cast' AND `spell_id` IN (107153,113866,119076);
