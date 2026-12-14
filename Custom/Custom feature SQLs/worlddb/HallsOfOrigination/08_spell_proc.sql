-- Halls of Origination (map 644): spell_proc rows for auras that proc from DBC data since the 2026-12-13 spell
-- sub-table backfill (tools/spell_subtable_backfill.py under worlddb/Deepholm). Needs 01_ (spell_dbc). Re-runnable.
--   * 74880 Arcane Energy: Spell.dbc now carries ProcTypeMask 0x14 (done melee), ProcChance 100, so every hit adds a
--     stack of 74881 (max 10). Cata limits that with a spell_proc row: hit phase, 2 s cooldown. ProcFlags, Chance and
--     Charges stay 0 here, so the core takes them from the DBC row.
--   * Not here: 76870 / 89867 Seed of Chaos. The aura sits on players, so any proc data would make the player proc onto
--     the mobs; it stays without proc data, as the backfill left it.
DELETE FROM `spell_proc` WHERE `SpellId` = 74880;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(74880,0,0,0,0,0,0,0,2,0,0,0,0,0,2000,0);
