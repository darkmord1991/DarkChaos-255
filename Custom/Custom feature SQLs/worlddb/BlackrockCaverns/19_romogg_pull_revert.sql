-- Undo of 19_romogg_pull.sql: Chains of Woe (75464) gets its old radius back

UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 28 WHERE `ID` = 75464;
