-- Takes back 45_traps_and_phases.sql. Works from the next server start.
UPDATE `gameobject_template` SET `Data2` = 5 WHERE `entry` = 211687 AND `type` = 6 AND `Data2` = 0 AND `Data3` = 119421;
UPDATE `gameobject_template` SET `Data2` = 5 WHERE `entry` = 213303 AND `type` = 6 AND `Data2` = 0 AND `Data3` = 124308;
UPDATE `gameobject_template` SET `Data4` = 2 WHERE `entry` = 211428 AND `type` = 6 AND `Data3` = 116474 AND `Data4` = 1;
UPDATE `spell_dbc` SET `EffectMiscValue_2` = 35 WHERE `ID` = 116500 AND `Effect_2` = 86 AND `EffectMiscValue_2` = 5;
UPDATE `spell_dbc` SET `Effect_2` = 86 WHERE `ID` = 116474 AND `Effect_2` = 0 AND `EffectMiscValue_2` = 36;
DELETE FROM `dc_quest_phase` WHERE `map` = 870 AND `team` = 1 AND (`phase_mask`, `quest`, `quest_status_mask`, `quest2`, `quest2_status_mask`) IN ((2, 31737, 8, 0, 0), (4, 30274, 8, 0, 0));
