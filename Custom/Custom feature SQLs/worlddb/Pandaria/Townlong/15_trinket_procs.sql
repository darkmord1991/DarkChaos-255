-- Trinkets and weapons (items 83731, 83732, 83733, 83734, 83735, 83736, 83737, 83738, 83739, 83740, 88585): the inner cooldown of their equip spells
-- (MoP Classic SpellAuraOptions.ProcCategoryRecovery). Chance and proc flags come from Spell.dbc. Needs
-- 05_spell_dbc.sql first; without these rows the buff can come back at once.
DELETE FROM `spell_proc` WHERE `SpellId` IN (122319,122320,122321,122322,122323,122324,122325,122326,122327,122328,128387);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(122319,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122320,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122321,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122322,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122323,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122324,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122325,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122326,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122327,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(122328,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(128387,0,0,0,0,0,0,0,2,0,0,0,0,0,30000,0);
