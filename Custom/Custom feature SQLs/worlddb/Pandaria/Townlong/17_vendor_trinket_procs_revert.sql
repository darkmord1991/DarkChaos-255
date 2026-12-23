-- Revert of 06_trinket_procs.sql: no live row existed before it.
DELETE FROM `spell_proc` WHERE `SpellId` IN (122273,122274,122275,122276,122277);
