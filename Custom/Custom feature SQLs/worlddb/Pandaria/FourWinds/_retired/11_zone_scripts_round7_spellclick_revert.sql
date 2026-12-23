-- DarkChaos: revert of 11_zone_scripts_round7_spellclick.sql (Pandaria zone scripts round 7, Valley of the Four
-- Winds). Re-runnable. Restart the worldserver after it.

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 59985 AND `spell_id` = 56685;
