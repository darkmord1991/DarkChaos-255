-- Revert of 06_trinket_procs.sql: no live row existed before it.
DELETE FROM `spell_proc` WHERE `SpellId` IN (122319,122320,122321,122322,122323,122324,122325,122326,122327,122328,128387);
