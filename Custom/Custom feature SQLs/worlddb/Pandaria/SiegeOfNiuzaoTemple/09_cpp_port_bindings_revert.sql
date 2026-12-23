-- Undo 09_cpp_port_bindings.sql (Siege of Niuzao Temple C++ port bindings): the rows it adds go.

DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 119393 AND `spell_effect` = -119386;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 120071;
DELETE FROM `spell_script_names` WHERE `spell_id` = 121981 AND `ScriptName` = 'spell_vojak_unstable_blast';
DELETE FROM `spell_script_names` WHERE `spell_id` = 120200 AND `ScriptName` = 'spell_amberwing_bombard';
