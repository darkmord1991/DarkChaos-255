-- Revert of Audit20261219 06_excavator_pick.sql (value as written by 02_creature_equipment.sql).
UPDATE `creature_equip_template` SET `ItemID1` = 42424 WHERE `CreatureID` = 48204 AND `ID` = 1 AND `ItemID1` = 2901;
