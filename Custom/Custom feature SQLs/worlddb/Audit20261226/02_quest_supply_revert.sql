-- Way back for 02_quest_supply.sql (values of 2026-12-26)

UPDATE `gameobject` SET `phaseMask` = 1024 WHERE `id` = 207124 AND `guid` BETWEEN 7620755 AND 7620765;
UPDATE `quest_template_addon` SET `ExclusiveGroup` = 0 WHERE `ID` IN (28271, 28272);
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` = 3748457 AND `guid` BETWEEN 15830311 AND 15830332;
UPDATE `creature` SET `spawntimesecs` = 500 WHERE `id` = 38202 AND `guid` BETWEEN 10185333 AND 10185349;
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 300 WHERE `ID` = 65426;
UPDATE `smart_scripts` SET `action_type` = 36 WHERE `entryorguid` = 46654 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((469, 26735), (469, 26736), (469, 26737), (2464, 26278), (4202, 25729), (5636, 28505), (8582, 13618), (10837, 26920), (10837, 26930), (10837, 26979), (10839, 26952));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(469, 26735),
(469, 26736),
(469, 26737),
(2464, 26278),
(4202, 25729),
(5636, 28505),
(8582, 13618),
(10837, 26920),
(10837, 26930),
(10837, 26979),
(10839, 26952);
DELETE FROM `spell_dbc` WHERE `ID` = 90139;
