-- Reverts 16_land_mine_spellclick.sql.
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 44798 AND `spell_id` = 46598;
