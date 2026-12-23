-- DarkChaos: Pandaria zone scripts round 7, Valley of the Four Winds (map 870): the spellclick row that 30254 Learn
-- and Grow II: Tilling and Planting needs. Hand-written 2026-12-21 (CET) on top of 10_zone_scripts_round7.sql as
-- applied that day.
--
-- 10 gave the Untilled Soil (59985) UNIT_NPC_FLAG_SPELLCLICK and a SmartAI on-spellclick credit, but at load the core
-- strips that flag from every template that has no npc_spellclick_spells row (ObjectMgr::LoadNPCSpellClickSpells), so
-- the soil could not be clicked. Now its click casts 56685 (CSA Dummy Effect 1), the stock dummy for a click that only
-- feeds SmartAI. The same row is in tools/data/ported_scripts.json, field spellclick_ac.
--
-- Order: after 10_zone_scripts_round7.sql. Re-runnable. Restart the worldserver afterwards (the flag is stripped
-- while the server loads). Revert: 11_zone_scripts_round7_spellclick_revert.sql, also when 10 is reverted.

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 59985 AND `spell_id` = 56685;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(59985, 56685, 1, 0);
