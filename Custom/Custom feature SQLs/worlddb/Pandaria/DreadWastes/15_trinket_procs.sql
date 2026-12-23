-- Trinkets and weapons (items 84071, 84072, 84073, 84074, 84075, 84076, 84077, 84078, 84079): the inner cooldown of their equip spells
-- (MoP Classic SpellAuraOptions.ProcCategoryRecovery). Chance and proc flags come from Spell.dbc. Needs
-- 05_spell_dbc.sql first; without these rows the buff can come back at once.
DELETE FROM `spell_proc` WHERE `SpellId` IN (122697,122698,122699,122700,122701,122702,122703,122704,122705);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(122697,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122698,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122699,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122700,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122701,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122702,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122703,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122704,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122705,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0);
