-- Throne of the Four Winds (map 754): the slipstreams to Al'Akir (47066) could not be clicked.
--
-- Needs 03_. Re-runnable (DELETE + INSERT).
--
-- Al'Akir summons the slipstreams (summon group 0) from template 47066, which carries UNIT_NPC_FLAG_SPELLCLICK.
-- ObjectMgr::LoadNPCSpellClickSpells strips that flag from every template without an npc_spellclick_spells row
-- (minipc Errors.log after the 2026-12-13 deploy), so the client never offered the click and
-- npc_totfw_slipstream::BeforeSpellClick never ran. One row keeps the flag. The script teleports the player in
-- BeforeSpellClick and returns false, so the row's spell is never cast: 56685 is the dummy the DC zone scripts
-- already use. Cata's 87742 is not in our Spell.dbc, and a row with an unknown spell is skipped at load.

DELETE FROM `npc_spellclick_spells` WHERE `spell_id` = 56685 AND `npc_entry` = 47066;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(47066, 56685, 1, 0); -- Slipstream
