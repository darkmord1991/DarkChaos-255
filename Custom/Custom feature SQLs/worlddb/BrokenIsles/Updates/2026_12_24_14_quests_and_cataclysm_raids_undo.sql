-- Undo of 2026_12_24_14_quests_and_cataclysm_raids.sql: the values before it
-- For the database acore_world. Can be run again. Takes effect at the next restart.

UPDATE `quest_template_addon` SET `SpecialFlags` = 0 WHERE `ID` = 39775 AND `SpecialFlags` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107840 AND `source_type` = 0;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 107840 AND `AIName` = 'SmartAI';
UPDATE `smart_scripts` SET `target_type` = 7 WHERE `entryorguid` = 91570 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 1 AND `target_type` = 1;

UPDATE `creature_model_info` SET `BoundingRadius` = 0.6111, `CombatReach` = 1.5 WHERE `DisplayID` IN (32569, 32679, 32716, 34547);
UPDATE `creature_model_info` SET `BoundingRadius` = 0.6112, `CombatReach` = 1.5 WHERE `DisplayID` IN (32684, 32685, 32687, 32688, 33186, 33308);
UPDATE `creature_model_info` SET `BoundingRadius` = 0, `CombatReach` = 0 WHERE `DisplayID` IN (28949, 34627);
UPDATE `creature_model_info` SET `BoundingRadius` = 1.5, `CombatReach` = 3 WHERE `DisplayID` = 34825;

UPDATE `spell_dbc` SET `InterruptFlags` = 0, `ChannelInterruptFlags` = 0, `PreventionType` = 0 WHERE `ID` = 77569;
UPDATE `spell_dbc` SET `MaxTargets` = 0 WHERE `ID` = 77672;
UPDATE `spell_dbc` SET `EffectAuraPeriod_2` = 500 WHERE `ID` = 77826;
UPDATE `spell_dbc` SET `InterruptFlags` = 0, `ChannelInterruptFlags` = 0, `PreventionType` = 0 WHERE `ID` = 77896;
UPDATE `spell_dbc` SET `MaxTargets` = 0 WHERE `ID` = 78207;
UPDATE `spell_dbc` SET `MaxTargets` = 0 WHERE `ID` = 78621;
UPDATE `spell_dbc` SET `EffectAuraPeriod_1` = 1000 WHERE `ID` = 78949;
UPDATE `spell_dbc` SET `MaxTargets` = 0 WHERE `ID` = 79339;
UPDATE `spell_dbc` SET `MaxTargets` = 0 WHERE `ID` = 79589;
UPDATE `spell_dbc` SET `MaxTargets` = 0 WHERE `ID` = 79813;
UPDATE `spell_dbc` SET `InterruptFlags` = 0, `ChannelInterruptFlags` = 0, `PreventionType` = 0 WHERE `ID` = 80734;
UPDATE `spell_dbc` SET `MaxTargets` = 0 WHERE `ID` = 84856;
UPDATE `spell_dbc` SET `MaxTargets` = 0 WHERE `ID` = 85799;
UPDATE `spell_dbc` SET `MaxTargets` = 0 WHERE `ID` = 89668;
UPDATE `spell_dbc` SET `MaxTargets` = 0 WHERE `ID` = 92526;
UPDATE `spell_dbc` SET `EffectAuraPeriod_2` = 500 WHERE `ID` = 94124;
UPDATE `spell_dbc` SET `EffectAuraPeriod_2` = 500 WHERE `ID` = 94125;

DELETE FROM `spell_custom_attr` WHERE `spell_id` = 77679;
DELETE FROM `creature_template_addon` WHERE `entry` IN (41440, 41841);
