-- Trinkets and weapons (items 81661, 81662, 81663, 81664, 81665, 82696, 82697, 82698, 82699, 82700): the inner cooldown of their equip spells
-- (MoP Classic SpellAuraOptions.ProcCategoryRecovery). Chance and proc flags come from Spell.dbc. Needs
-- 05_spell_dbc.sql first; without these rows the buff can come back at once.
DELETE FROM `spell_proc` WHERE `SpellId` IN (118762,118763,118764,118765,118766,120259,120260,120261,120262,120263);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(118762,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118763,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118764,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118765,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118766,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120259,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120260,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120261,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120262,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120263,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0);
