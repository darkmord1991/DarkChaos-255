-- Broken Isles: Emerald Nightmare (map 1520): scripts of spells
-- Undo: 22_raid_spell_scripts.sql

DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_cenarius_ancient_dream_dc','spell_en_befoulment_dc','spell_en_hateful_rebuke_dc','spell_en_shared_damage_dc','spell_ilgynoth_spew_corruption_dc','spell_xavius_dream_simulacrum_dc','spell_xavius_soul_dc');
