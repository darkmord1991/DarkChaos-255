--
-- Flamewaker Shaman (3653093, Molten Front map 861): make its Flamewave (98210) work.
--
-- In Cata, 98210 is a 1 s cast fireball (speed 25, 40 yd) whose only effect is FORCE_CAST 98205 on the target.
-- 98205 then drops a 4 yd fire patch at the target's feet: 300 fire damage per second for 5 s.
-- HyjalCata/123_spell_dbc_round15.sql ported 98210 but not 98205, so every cast logged
-- "Spell::EffectForceCast of spell 98210: triggering unknown spell id 98205" (246 times on 12-03/04) and did nothing.
--
-- Porting 98205 as it is would not work here: Spell::EffectForceCast makes the TARGET the caster of 98205, so the
-- player would own the fire patch and it would burn the player's enemies, the Shaman included.
-- Instead 98210 itself now places the patch at the target, with the Shaman as caster:
--   effect 1 = PERSISTENT_AREA_AURA (27) at TARGET_DEST_TARGET_ENEMY (53), radius index 26 (4 yd),
--   aura PERIODIC_DAMAGE (3), 300 every 1000 ms, duration index 28 (5 s), damage class MAGIC.
-- The patch spawns when the fireball lands (Speed 25 is kept). The values are Cata's flat numbers with no creature
-- level scaling (SpellLevel 0), the same as every other Molten Front spell in 123_.
--
-- Note: re-running HyjalCata/123_spell_dbc_round15.sql restores the broken FORCE_CAST row; run this file after it.
UPDATE `spell_dbc` SET
    `DurationIndex` = 28,
    `DefenseType` = 1,
    `Effect_1` = 27,
    `EffectBasePoints_1` = 300,
    `EffectDieSides_1` = 0,
    `ImplicitTargetA_1` = 53,
    `ImplicitTargetB_1` = 0,
    `EffectRadiusIndex_1` = 26,
    `EffectAura_1` = 3,
    `EffectAuraPeriod_1` = 1000,
    `EffectTriggerSpell_1` = 0
WHERE `ID` = 98210;
