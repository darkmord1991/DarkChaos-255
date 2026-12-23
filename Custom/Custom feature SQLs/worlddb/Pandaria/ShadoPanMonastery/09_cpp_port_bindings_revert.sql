-- Undo 09_cpp_port_bindings.sql (Shado-Pan Monastery C++ port bindings): the rows it adds go, and the three templates
-- get back the empty ScriptName 03_ writes. Run it before 03_creature_templates_revert.sql.

DELETE FROM `spell_proc` WHERE `SpellId` = 106827;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (106332,106681,106682);
DELETE FROM `spell_script_names` WHERE `spell_id` = 107202 AND `ScriptName` = 'spell_spm_invoke_lightning_nova';
DELETE FROM `spell_script_names` WHERE `spell_id` IN (111129,118918) AND `ScriptName` = 'spell_spm_players_only';
DELETE FROM `spell_script_names` WHERE `spell_id` = 106979 AND `ScriptName` = 'spell_spm_fire_arrow_patch';
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_taran_zhu_add_hate';
UPDATE `gameobject_template` SET `ScriptName` = ''
WHERE `entry` = 213457 AND `ScriptName` = 'go_containment_override';
UPDATE `creature_template` SET `ScriptName` = ''
WHERE `entry` IN (56766,58201) AND `ScriptName` = 'npc_achiev_prisoned_sha';
