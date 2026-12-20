-- Audit20261219 06: follow-up to 02_creature_equipment.sql
-- Generated 2026-12-19 after the minipc start. Revert: 06_excavator_pick.revert.sql.
--
-- 02 gave Schnottz Excavator 48204 (map 752) the TC_Cata prop 42424 "Diamond Tipped Pick". It is a quest item
-- (class 12, InventoryType 0), so the core rejects it at load ("is not equipable in a hand, forced to 0") and the
-- excavators stay unarmed. They get Mining Pick 2901 instead, which the Explorers' League and Reliquary
-- Excavators in Uldum already carry. 48204 was the only row from 02 with a non-weapon item.
UPDATE `creature_equip_template` SET `ItemID1` = 2901 WHERE `CreatureID` = 48204 AND `ID` = 1 AND `ItemID1` = 42424;
