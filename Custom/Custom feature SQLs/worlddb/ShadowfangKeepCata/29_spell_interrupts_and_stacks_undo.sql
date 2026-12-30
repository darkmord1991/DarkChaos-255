-- Shadowfang Keep (map 825): takes 29_spell_interrupts_and_stacks.sql back. All four fields were 0 in all 49 rows.

UPDATE `spell_dbc` SET `InterruptFlags` = 0, `ChannelInterruptFlags` = 0, `AuraInterruptFlags` = 0, `CumulativeAura` = 0 WHERE
  `ID` IN (91099, 91213, 91220, 91291, 91324, 91348, 91419, 91563, 91622, 91623, 91624, 91678, 93423, 93468, 93505,
  93520, 93527, 93543, 93562, 93564, 93581, 93605, 93617, 93629, 93675, 93686, 93687, 93693, 93697, 93705, 93707,
  93712, 93720, 93722, 93735, 93757, 93761, 93810, 93812, 93844, 93852, 93857, 93863, 93930, 93931, 93952, 93956,
  94199, 95300);
