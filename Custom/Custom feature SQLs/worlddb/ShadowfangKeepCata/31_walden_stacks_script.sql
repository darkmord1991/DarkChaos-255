-- Shadowfang Keep (map 825), Lord Walden: the script of Toxic Coagulant on the debuff that stacks
--
-- The debuff on the players is 93617: three stacks, then it turns into a root. The script that watches the stacks was bound to 93572,
-- the aura on Walden himself, which never stacks, so nobody was ever rooted.
-- Run it together with the build that carries the new boss_lord_walden.cpp: with the old one the server refuses the script at the start
-- (a line in the error log, nothing worse). Needs 29_spell_interrupts_and_stacks.sql for the three stacks.
-- Can be run again. Works from the next server start. Undo: 31_walden_stacks_script_undo.sql.

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_walden_toxic_coagulent';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(93617, 'spell_walden_toxic_coagulent');
