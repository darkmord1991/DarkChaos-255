-- Small faults in the data of the Legion raids (Trial of Valor, The Nighthold, Antorus).
-- For the database acore_world. Can be run again. Takes effect at the next restart, together with the new worldserver.
-- Undo: 2026_12_24_10_raid_faults_undo.sql

-- Trial of Valor, Helya: Grimelord and Night Watch Mariner came with the flag "stunned" (262144), so they never cast one of their spells. 64 stays.
UPDATE `creature_template` SET `unit_flags` = 64 WHERE `entry` IN (114709, 1514709, 1614709, 1714709, 114809, 1514809, 1614809, 1714809) AND `unit_flags` = 262208;

-- Invisible helpers without a script that players and bots could attack and so stay in combat with: 15 around Ariadne in the Nighthold, two portals before the Felhounds in Antorus.
-- 33555202 = not attackable (2), immune to players (256) and to creatures (512), not selectable (33554432)
UPDATE `creature_template` SET `unit_flags` = 33555202 WHERE `entry` IN (115850, 1515850, 1615850, 1715850, 126527, 1526527, 1626527, 1726527, 127050, 1527050, 1627050, 1727050) AND `unit_flags` = 0;

-- Antorus, Argus: Edge of Obliteration has lost its damage over time in the import (every 2 seconds, normal amount; the script sets the amount of each difficulty).
UPDATE `spell_dbc` SET `Effect_2` = 6, `EffectAura_2` = 3, `EffectBasePoints_2` = 23053, `EffectDieSides_2` = 0, `EffectAuraPeriod_2` = 2000, `ImplicitTargetA_2` = 1 WHERE `ID` = 251815 AND `Effect_2` = 0;
