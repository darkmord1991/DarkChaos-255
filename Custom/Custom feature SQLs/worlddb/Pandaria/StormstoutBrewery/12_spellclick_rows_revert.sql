-- Undo 12_spellclick_rows.sql (Stormstout Brewery): neither creature can be clicked again.

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (56682,56731) AND `spell_id` = 56685;
