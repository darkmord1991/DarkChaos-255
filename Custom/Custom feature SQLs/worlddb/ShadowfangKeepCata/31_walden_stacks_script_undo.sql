-- Shadowfang Keep (map 825): takes 31_walden_stacks_script.sql back.

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_walden_toxic_coagulent';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(93572, 'spell_walden_toxic_coagulent');
