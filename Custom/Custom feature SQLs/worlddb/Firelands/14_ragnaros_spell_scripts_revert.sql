-- Undo of 14_ragnaros_spell_scripts.sql: the rows as 05_scripts.sql had them on 2026-12-29 (needs a restart).
DELETE FROM `spell_script_names` WHERE `spell_id` IN (98159, 98259, 98260, 99267, 100110, 100111, 100459, 100472, 100645, 100751, 101249, 101250, 101251, 101387, 101388, 101389);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(98259, 'spell_ragnaros_cast_effect_value'),
(98260, 'spell_ragnaros_cast_effect_value'),
(100110, 'spell_ragnaros_cast_effect_value'),
(100111, 'spell_ragnaros_cast_effect_value'),
(100472, 'spell_ragnaros_target_casts_effect_value');
