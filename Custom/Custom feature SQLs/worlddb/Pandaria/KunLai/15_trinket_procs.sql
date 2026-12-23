-- Kun-Lai Summit reward trinkets (items 82574-82583): the 50 s inner cooldown of their equip spells (MoP Classic
-- SpellAuraOptions.ProcCategoryRecovery). Chance and proc flags come from Spell.dbc. Needs 05_spell_dbc.sql first; without
-- these rows the 20 s buff can come back at once.
-- Coin of Blessings, Coin of Serendipity, Coin of Luck, Coin of Good Fortune, Luckydo Coin, Lorewalker's Mark, Lorewalker's Emblem, Lorewalker's Sigil, Lorewalker's Medallion, Lorewalker's Insignia
DELETE FROM `spell_proc` WHERE `SpellId` IN (120181,120182,120183,120184,120185,120186,120187,120188,120189,120190);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(120181,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120182,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120183,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120184,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120185,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120186,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120187,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120188,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120189,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(120190,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0);
