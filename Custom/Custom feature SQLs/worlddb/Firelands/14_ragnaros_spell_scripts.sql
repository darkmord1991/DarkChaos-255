-- Firelands (map 720), Ragnaros: 16 spells get the names their scripts have in the code. 05_scripts.sql gave five of them the names of the two shared
-- C++ classes, which the server does not know ("assigned in the database, but has no code"), and left out the other eleven. Without the
-- scripts Wrath of Ragnaros, Magma Trap, Living Meteor, Blazing Heat, Cloudburst, Breadth of Frost and Entrapping Roots do nothing.
-- Needs a restart. Undo: 14_ragnaros_spell_scripts_revert.sql

DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_ragnaros_cast_effect_value', 'spell_ragnaros_target_casts_effect_value');
DELETE FROM `spell_script_names` WHERE `spell_id` IN (98159, 98259, 98260, 99267, 100110, 100111, 100459, 100472, 100645, 100751, 101249, 101250, 101251, 101387, 101388, 101389);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(98159, 'spell_ragnaros_magma_trap'),
(98259, 'spell_ragnaros_wrath_of_ragnaros'),
(98260, 'spell_ragnaros_wrath_of_ragnaros'),
(99267, 'spell_ragnaros_living_meteor'),
(100110, 'spell_ragnaros_wrath_of_ragnaros'),
(100111, 'spell_ragnaros_wrath_of_ragnaros'),
(100459, 'spell_ragnaros_blazing_heat'),
(100472, 'spell_ragnaros_breadth_of_frost_trigger'),
(100645, 'spell_ragnaros_entrapping_roots'),
(100751, 'spell_ragnaros_cloudburst'),
(101249, 'spell_ragnaros_blazing_heat'),
(101250, 'spell_ragnaros_blazing_heat'),
(101251, 'spell_ragnaros_blazing_heat'),
(101387, 'spell_ragnaros_living_meteor'),
(101388, 'spell_ragnaros_living_meteor'),
(101389, 'spell_ragnaros_living_meteor');
