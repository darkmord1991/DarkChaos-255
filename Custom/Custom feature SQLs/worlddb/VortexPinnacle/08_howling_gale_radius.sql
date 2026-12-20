-- The Vortex Pinnacle (map 657): Howling Gale knockbacks reach the whole map. Written 2026-12-14; the owner applies.
--
-- Howling Gale 45572 carries 85084, a periodic trigger every 500 ms. Its script (spell_vp_howling_gale) casts the
-- strong knockback 85159 on every tick, or the weak 85085 for 10 ticks after the gale is hit. Both downported rows
-- knock back the enemies around the caster with SpellRadius 28 = 50,000 yd, so every pulse hits every player on the
-- map that the gale can see, not just the ones on its bridge. The two gales stand 190-220 yd from the Altairus
-- landing: bots there were knocked back south-east twice a second, so no bot run and no `.dc test` run ever left
-- the landing (last: tr-20261214-112352-1), and one bot was pushed off the edge. Real players get the same.
--
-- Project Neltharion's 4.3.4 SpellMgr corrects 85085 to EFFECT_RADIUS_20_YARDS. 85159 gets the same radius, since
-- it is what the gale casts by default. 3.3.5 SpellRadius 9 = 20 yd. Effect 2 (the dummy aura that sets aura
-- state 22) keeps its own radius.
--
-- Server only: spell_dbc overrides Spell.dbc on load, and the client never uses this radius. Spell.csv keeps 28.
-- Needs a worldserver restart (spell_dbc has no reload command). Re-apply after a regenerated 01_spell_dbc.sql.
-- Revert: 08_howling_gale_radius_revert.sql.

UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 9 WHERE `ID` IN (85085, 85159) AND `EffectRadiusIndex_1` = 28;
