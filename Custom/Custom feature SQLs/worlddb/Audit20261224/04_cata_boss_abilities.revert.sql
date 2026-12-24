-- Undo of 04_cata_boss_abilities.sql

START TRANSACTION;

UPDATE `spell_dbc` SET `CumulativeAura` = 0 WHERE `ID` = 77982 AND `CumulativeAura` = 99; -- Searing Flame (Maloriak)
UPDATE `spell_dbc` SET `CumulativeAura` = 0 WHERE `ID` = 78403 AND `CumulativeAura` = 10; -- Molten Tantrum
UPDATE `spell_dbc` SET `CumulativeAura` = 0 WHERE `ID` = 78949 AND `CumulativeAura` = 100; -- Electrical Charge (Onyxia): at 100 she overloads; it stayed at 1 for ever
UPDATE `spell_dbc` SET `CumulativeAura` = 0 WHERE `ID` = 79330 AND `CumulativeAura` = 100; -- Empower (Nefarian)
UPDATE `spell_dbc` SET `CumulativeAura` = 0 WHERE `ID` = 79353 AND `CumulativeAura` = 10; -- Shadow of Cowardice
UPDATE `spell_dbc` SET `CumulativeAura` = 0 WHERE `ID` = 79735 AND `CumulativeAura` = 99; -- Converted Power (Omnotron)
UPDATE `spell_dbc` SET `CumulativeAura` = 0 WHERE `ID` = 80011 AND `CumulativeAura` = 100; -- Soaked In Poison (Omnotron)
UPDATE `spell_dbc` SET `CumulativeAura` = 0 WHERE `ID` = 80627 AND `CumulativeAura` = 150; -- Stolen Power
UPDATE `spell_dbc` SET `CumulativeAura` = 0 WHERE `ID` = 82881 AND `CumulativeAura` = 4; -- Break (Chimaeron)

UPDATE `spell_dbc` SET `EffectMiscValue_1` = 50503 WHERE `ID` = 93688 AND `Effect_1` = 28 AND `EffectMiscValue_1` = 5050503; -- Desecration (Commander Springvale)
UPDATE `spell_dbc` SET `EffectMiscValue_1` = 50522 WHERE `ID` = 93695 AND `Effect_1` = 28 AND `EffectMiscValue_1` = 5050522; -- Conjure Mystery Toxin (Lord Walden)
UPDATE `spell_dbc` SET `EffectMiscValue_1` = 50547 WHERE `ID` = 93716 AND `Effect_1` = 28 AND `EffectMiscValue_1` = 5050547; -- Shield of the Perfidious (Commander Springvale)

COMMIT;
