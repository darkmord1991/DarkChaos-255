-- Set Them Ablaze! (28029, Searing Gorge on the new map): players could not light the braziers (2026-12-26)
--
-- Run any time, works from the next server start. Can be run twice. Way back: 14_sentry_braziers_revert.sql

-- Set Them Ablaze! (28029): braziers of their own for the new map, tied to this quest instead of the old one (3463)
DELETE FROM `gameobject_template` WHERE `entry` IN (4449025, 4449030, 4449031, 4449032);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(4449025, 10, 524, 'Sentry Brazier', '', '', '', 1, 559, 28029, 0, 3000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 12340),
(4449030, 10, 524, 'Sentry Brazier', '', '', '', 1, 559, 28029, 0, 3000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 12340),
(4449031, 10, 524, 'Sentry Brazier', '', '', '', 1, 559, 28029, 0, 3000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 12340),
(4449032, 10, 524, 'Sentry Brazier', '', '', '', 1, 559, 28029, 0, 3000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', 12340);
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (4449025, 4449030, 4449031, 4449032);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`) VALUES
(4449025, 0, 4, 0, 0, 0, 0, 0, 0),
(4449030, 0, 4, 0, 0, 0, 0, 0, 0),
(4449031, 0, 4, 0, 0, 0, 0, 0, 0),
(4449032, 0, 4, 0, 0, 0, 0, 0, 0);
UPDATE `gameobject` SET `id` = 4449025 WHERE `guid` = 14033434 AND `id` = 149025;
UPDATE `gameobject` SET `id` = 4449030 WHERE `guid` = 14033439 AND `id` = 149030;
UPDATE `gameobject` SET `id` = 4449031 WHERE `guid` = 14033440 AND `id` = 149031;
UPDATE `gameobject` SET `id` = 4449032 WHERE `guid` = 14033441 AND `id` = 149032;
UPDATE `quest_template` SET `RequiredNpcOrGo1` = -4449032, `RequiredNpcOrGo2` = -4449025, `RequiredNpcOrGo3` = -4449030, `RequiredNpcOrGo4` = -4449031 WHERE `ID` = 28029;

-- Clients keep quests and objects in their cache: they ask again after this
UPDATE `version` SET `cache_id` = `cache_id` + 1;
