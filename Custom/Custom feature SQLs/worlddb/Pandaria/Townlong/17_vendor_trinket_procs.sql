-- Trinkets and weapons (items 83245, 83246, 83247, 83248, 83249): the inner cooldown of their equip spells
-- (MoP Classic SpellAuraOptions.ProcCategoryRecovery). Chance and proc flags come from Spell.dbc. Needs
-- 05_spell_dbc.sql first; without these rows the buff can come back at once.
DELETE FROM `spell_proc` WHERE `SpellId` IN (122273,122274,122275,122276,122277);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(122273,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122274,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122275,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122276,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122277,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0);
