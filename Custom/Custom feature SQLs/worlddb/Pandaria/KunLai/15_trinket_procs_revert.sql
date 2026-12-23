-- Revert of 06_trinket_procs.sql: no live row existed before it.
DELETE FROM `spell_proc` WHERE `SpellId` IN (120181,120182,120183,120184,120185,120186,120187,120188,120189,120190);
