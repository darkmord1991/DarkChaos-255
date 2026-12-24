-- Two Cataclysm instances: boss abilities that never came.
--
-- Database: acore_world. Active after a restart of the worldserver. BOTH INSTANCES GET HARDER.
--
-- Blackwing Descent: nine spells of the bosses could not add up, because their stack limit was 0. The clearest case is
-- Onyxia in the fight with Nefarian: her Electrical Charge never got beyond 1, so her overload never came. The limits are
-- those of the original.
-- Shadowfang Keep: three spells called creatures under their old ids. They were moved up by 5,000,000 when the keep was
-- built, and the scripts wait for the new ids. So Springvale's Desecration and Shield of the Perfidious and Walden's
-- Mystery Toxin never appeared.
--
-- Way back: 04_cata_boss_abilities.revert.sql. Can be run again.

START TRANSACTION;

UPDATE `spell_dbc` SET `CumulativeAura` = 99 WHERE `ID` = 77982 AND `CumulativeAura` = 0; -- Searing Flame (Maloriak)
UPDATE `spell_dbc` SET `CumulativeAura` = 10 WHERE `ID` = 78403 AND `CumulativeAura` = 0; -- Molten Tantrum
UPDATE `spell_dbc` SET `CumulativeAura` = 100 WHERE `ID` = 78949 AND `CumulativeAura` = 0; -- Electrical Charge (Onyxia): at 100 she overloads; it stayed at 1 for ever
UPDATE `spell_dbc` SET `CumulativeAura` = 100 WHERE `ID` = 79330 AND `CumulativeAura` = 0; -- Empower (Nefarian)
UPDATE `spell_dbc` SET `CumulativeAura` = 10 WHERE `ID` = 79353 AND `CumulativeAura` = 0; -- Shadow of Cowardice
UPDATE `spell_dbc` SET `CumulativeAura` = 99 WHERE `ID` = 79735 AND `CumulativeAura` = 0; -- Converted Power (Omnotron)
UPDATE `spell_dbc` SET `CumulativeAura` = 100 WHERE `ID` = 80011 AND `CumulativeAura` = 0; -- Soaked In Poison (Omnotron)
UPDATE `spell_dbc` SET `CumulativeAura` = 150 WHERE `ID` = 80627 AND `CumulativeAura` = 0; -- Stolen Power
UPDATE `spell_dbc` SET `CumulativeAura` = 4 WHERE `ID` = 82881 AND `CumulativeAura` = 0; -- Break (Chimaeron)

UPDATE `spell_dbc` SET `EffectMiscValue_1` = 5050503 WHERE `ID` = 93688 AND `Effect_1` = 28 AND `EffectMiscValue_1` = 50503; -- Desecration (Commander Springvale)
UPDATE `spell_dbc` SET `EffectMiscValue_1` = 5050522 WHERE `ID` = 93695 AND `Effect_1` = 28 AND `EffectMiscValue_1` = 50522; -- Conjure Mystery Toxin (Lord Walden)
UPDATE `spell_dbc` SET `EffectMiscValue_1` = 5050547 WHERE `ID` = 93716 AND `Effect_1` = 28 AND `EffectMiscValue_1` = 50547; -- Shield of the Perfidious (Commander Springvale)

COMMIT;
