-- Throne of the Four Winds (map 754): Al'Akir's Fixate. His passive 92039 procs 92041 on each melee hit; 92041 is a
-- script effect whose base points name 92040 (SPELL_AURA_MOD_TAUNT, 10 s) and had no script, so Fixate did nothing.
-- spell_alakir_fixate_on_hit (DC/ThroneOfTheFourWinds/boss_alakir.cpp) makes the player he hits cast 92040 back at
-- him. Needs the worldserver build that carries that script. Revert: 12_alakir_fixate_script_revert.sql.
DELETE FROM `spell_script_names` WHERE `spell_id` = 92041 AND `ScriptName` = 'spell_alakir_fixate_on_hit';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(92041, 'spell_alakir_fixate_on_hit');
