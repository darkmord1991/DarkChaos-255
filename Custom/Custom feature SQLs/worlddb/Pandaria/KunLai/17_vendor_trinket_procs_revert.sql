-- Revert of 06_trinket_procs.sql: no live row existed before it.
DELETE FROM `spell_proc` WHERE `SpellId` IN (118762,118763,118764,118765,118766,120259,120260,120261,120262,120263);
