-- Revert of 06_trinket_procs.sql: no live row existed before it.
DELETE FROM `spell_proc` WHERE `SpellId` IN (122697,122698,122699,122700,122701,122702,122703,122704,122705);
