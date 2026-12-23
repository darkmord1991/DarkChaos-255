-- Undo 17_spell_amounts.sql

UPDATE `spell_dbc` SET `Attributes` = 786432, `EffectBasePoints_1` = 406, `EffectDieSides_1` = 67 WHERE `ID` = 112930;
UPDATE `spell_dbc` SET `Attributes` = 524288 WHERE `ID` = 116845;
UPDATE `spell_dbc` SET `Attributes` = 589840 WHERE `ID` = 118601;
UPDATE `spell_dbc` SET `Attributes` = 589824, `EffectBasePoints_1` = 238, `EffectDieSides_1` = 40 WHERE `ID` = 122543;
UPDATE `spell_dbc` SET `Attributes` = 589824, `EffectBasePoints_1` = 318, `EffectDieSides_1` = 52 WHERE `ID` = 122803;
UPDATE `spell_dbc` SET `Attributes` = 589824, `EffectBasePoints_1` = 230, `EffectDieSides_1` = 38 WHERE `ID` = 129084;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 341, `EffectDieSides_1` = 56 WHERE `ID` = 136905;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_2` = 352 WHERE `ID` = 137132;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_2` = 1100 WHERE `ID` = 137142;
UPDATE `spell_dbc` SET `Attributes` = 151519232, `EffectBasePoints_1` = 1098 WHERE `ID` = 137463;
UPDATE `spell_dbc` SET `Attributes` = 2148007936, `EffectBasePoints_1` = 720, `EffectDieSides_1` = 118 WHERE `ID` = 138044;
UPDATE `spell_dbc` SET `Attributes` = 151519232, `EffectBasePoints_1` = 576, `EffectDieSides_1` = 94 WHERE `ID` = 138107;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 813, `EffectDieSides_1` = 133 WHERE `ID` = 138773;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 813, `EffectDieSides_1` = 133 WHERE `ID` = 138774;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 431, `EffectDieSides_1` = 72 WHERE `ID` = 139016;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 287, `EffectDieSides_1` = 48 WHERE `ID` = 139182;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 1248 WHERE `ID` = 139250;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 576, `EffectDieSides_1` = 94 WHERE `ID` = 139262;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 431, `EffectDieSides_1` = 72 WHERE `ID` = 139275;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 417, `EffectDieSides_1` = 45 WHERE `ID` = 140202;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 730, `EffectDieSides_1` = 78 WHERE `ID` = 140221;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 228, `EffectDieSides_1` = 26 WHERE `ID` = 140278;
UPDATE `spell_dbc` SET `Attributes` = 786432, `EffectBasePoints_1` = 406, `EffectDieSides_1` = 67 WHERE `ID` = 140377;
UPDATE `spell_dbc` SET `Attributes` = 786432, `EffectBasePoints_1` = 406, `EffectDieSides_1` = 67 WHERE `ID` = 140378;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_2` = 264 WHERE `ID` = 140408;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 688, `EffectDieSides_1` = 74, `EffectBasePoints_2` = 688, `EffectDieSides_2` = 73 WHERE `ID` = 140424;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 264 WHERE `ID` = 144039;
UPDATE `spell_dbc` SET `Attributes` = 524288, `EffectBasePoints_1` = 248, `EffectDieSides_1` = 42 WHERE `ID` = 147344;

UPDATE `creature_formations` SET `groupAI` = 2 WHERE `leaderGUID` = 4410546 AND `groupAI` = 514;
UPDATE `spell_proc` SET `SpellPhaseMask` = 2 WHERE `SpellId` = 148558 AND `SpellPhaseMask` = 0;
