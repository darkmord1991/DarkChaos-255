-- DarkChaos: Pandaria zone scripts round 7, The Jade Forest (map 870): the spellclick rows that 29999 The Rider's
-- Bind needs. Hand-written 2026-12-21 (CET) on top of 12_zone_scripts_round7.sql as applied that day.
--
-- 12 gave the four Playful Serpents UNIT_NPC_FLAG_SPELLCLICK and a SmartAI on-spellclick credit, but at load the core
-- strips that flag from every template that has no npc_spellclick_spells row (ObjectMgr::LoadNPCSpellClickSpells), so
-- the serpents could not be clicked. Now each serpent's click casts 56685 (CSA Dummy Effect 1), the stock dummy for a
-- click that only feeds SmartAI. The same rows are in tools/data/ported_scripts.json, field spellclick_ac.
--
-- Order: after 12_zone_scripts_round7.sql. Re-runnable. Restart the worldserver afterwards (the flag is stripped
-- while the server loads). Revert: 13_zone_scripts_round7_spellclick_revert.sql, also when 12 is reverted.

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (56850, 56851, 56852, 56853) AND `spell_id` = 56685;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(56850, 56685, 1, 0),
(56851, 56685, 1, 0),
(56852, 56685, 1, 0),
(56853, 56685, 1, 0);
