-- Lost City of the Tol'vir (map 755): spellclick row for the Tol'vir Land Mine Vehicle (44798).
--
-- 44798 has a vehicle_template_accessory row (44796 Tol'vir Land Mine in seat 0, minion 1) but no
-- npc_spellclick_spells row, so the accessory never boards it and the worldserver logs a load error for it.
-- The row is the Cata 4.3.4 one (cata_world): 46598 Ride Vehicle Hardcoded, cast_flags 1 (the clicker is the
-- caster), user_type 0.
-- Revert: 16_land_mine_spellclick_revert.sql. (2026-12-17)

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 44798 AND `spell_id` = 46598;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(44798, 46598, 1, 0);
