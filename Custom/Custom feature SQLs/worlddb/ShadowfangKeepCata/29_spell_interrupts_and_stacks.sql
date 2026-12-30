-- Shadowfang Keep (map 825): casts can be interrupted and effects stack, as in Cataclysm
--
-- The spell import read Spell.dbc and SpellEffect.dbc only. Cataclysm keeps interrupts and stack sizes in two side tables, so all 49 spells
-- below had 0 there. Two results: no cast in the dungeon could be interrupted, and Lord Springvale waits for three stacks of
-- Unholy Power (93686, heroic 93735) that never came, so he never used his strongest abilities.
-- Values from the Cataclysm 4.3.4 tables, cut to the bits this core knows (same rule as Deepholm/tools/spell_subtable_backfill.py).
-- Cooldowns are left out on purpose: they could block the timers of the scripts.
-- Still to do: the same values in Spell.csv and the clients (the cast bar shows a shield until then).
-- Can be run again. Works from the next server start. Undo: 29_spell_interrupts_and_stacks_undo.sql.

UPDATE `spell_dbc` SET `InterruptFlags` = 9 WHERE
  `ID` IN (91099, 91213, 91220, 91324, 91622, 91624, 93468, 93520, 93581, 93605, 93629, 93687, 93705, 93712, 93720,
  93757, 93761, 93857, 93863, 93952, 94199);
UPDATE `spell_dbc` SET `InterruptFlags` = 15 WHERE `ID` IN (91291, 91623, 91678, 93505, 93697, 93931, 95300);
UPDATE `spell_dbc` SET `InterruptFlags` = 31 WHERE `ID` IN (93956);
UPDATE `spell_dbc` SET `InterruptFlags` = 41 WHERE `ID` IN (93562, 93693, 93722);
UPDATE `spell_dbc` SET `InterruptFlags` = 47 WHERE `ID` IN (93844);
UPDATE `spell_dbc` SET `InterruptFlags` = 59 WHERE `ID` IN (93930);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 8 WHERE `ID` IN (93562, 93564, 93707);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 12 WHERE `ID` IN (93527, 93543);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 24 WHERE `ID` IN (93520);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 4104 WHERE `ID` IN (93863, 93930);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 4108 WHERE `ID` IN (91419, 93423, 93581, 93705, 93712, 93812);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 4124 WHERE `ID` IN (93693, 93722);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 31788 WHERE `ID` IN (91291);
UPDATE `spell_dbc` SET `AuraInterruptFlags` = 524288 WHERE `ID` IN (91563, 91624);
UPDATE `spell_dbc` SET `AuraInterruptFlags` = 2147483648 WHERE `ID` IN (93931);
UPDATE `spell_dbc` SET `AuraInterruptFlags` = 2151677952 WHERE `ID` IN (93852);
UPDATE `spell_dbc` SET `AuraInterruptFlags` = 2152202240 WHERE `ID` IN (93720, 93810);
UPDATE `spell_dbc` SET `CumulativeAura` = 3 WHERE `ID` IN (93617, 93686, 93735);
UPDATE `spell_dbc` SET `CumulativeAura` = 5 WHERE `ID` IN (93931);
UPDATE `spell_dbc` SET `CumulativeAura` = 10 WHERE `ID` IN (93675);
UPDATE `spell_dbc` SET `CumulativeAura` = 15 WHERE `ID` IN (91348);
UPDATE `spell_dbc` SET `CumulativeAura` = 100 WHERE `ID` IN (93720, 93810);
