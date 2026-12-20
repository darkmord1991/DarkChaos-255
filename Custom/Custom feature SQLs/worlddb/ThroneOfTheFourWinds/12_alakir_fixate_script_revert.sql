-- Revert of 12_alakir_fixate_script.sql: 92041 goes back to having no script.
DELETE FROM `spell_script_names` WHERE `spell_id` = 92041 AND `ScriptName` = 'spell_alakir_fixate_on_hit';
