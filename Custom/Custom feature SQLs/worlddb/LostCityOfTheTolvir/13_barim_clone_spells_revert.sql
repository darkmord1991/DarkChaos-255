-- Reverts 13_barim_clone_spells.sql (the C++ then has no spell to cast: keep the two together).
DELETE FROM `spell_dbc` WHERE `ID` IN (81961,82219);
