-- Undo of 2026_12_24_10_raid_faults.sql, for the database acore_world

UPDATE `creature_template` SET `unit_flags` = 262208 WHERE `entry` IN (114709, 1514709, 1614709, 1714709, 114809, 1514809, 1614809, 1714809) AND `unit_flags` = 64;
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` IN (115850, 1515850, 1615850, 1715850, 126527, 1526527, 1626527, 1726527, 127050, 1527050, 1627050, 1727050) AND `unit_flags` = 33555202;
UPDATE `spell_dbc` SET `Effect_2` = 0, `EffectAura_2` = 0, `EffectBasePoints_2` = 0, `EffectDieSides_2` = 0, `EffectAuraPeriod_2` = 0, `ImplicitTargetA_2` = 0 WHERE `ID` = 251815 AND `Effect_2` = 6 AND `EffectBasePoints_2` = 23053;
