-- Revert of 08_howling_gale_radius.sql: Howling Gale knockbacks 85085 / 85159 back to SpellRadius 28 (50,000 yd),
-- as 01_spell_dbc.sql writes them. Needs a worldserver restart.

UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 28 WHERE `ID` IN (85085, 85159) AND `EffectRadiusIndex_1` = 9;
