-- DarkChaos: revert of 13_zone_scripts_round7_spellclick.sql (Pandaria zone scripts round 7, The Jade Forest).
-- Re-runnable. Restart the worldserver after it.

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (56850, 56851, 56852, 56853) AND `spell_id` = 56685;
