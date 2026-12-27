-- Way back for 14_sentry_braziers.sql

-- Set Them Ablaze! (28029): braziers of their own for the new map, tied to this quest instead of the old one (3463)
DELETE FROM `gameobject_template` WHERE `entry` IN (4449025, 4449030, 4449031, 4449032);
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (4449025, 4449030, 4449031, 4449032);
UPDATE `gameobject` SET `id` = 149025 WHERE `guid` = 14033434 AND `id` = 4449025;
UPDATE `gameobject` SET `id` = 149030 WHERE `guid` = 14033439 AND `id` = 4449030;
UPDATE `gameobject` SET `id` = 149031 WHERE `guid` = 14033440 AND `id` = 4449031;
UPDATE `gameobject` SET `id` = 149032 WHERE `guid` = 14033441 AND `id` = 4449032;
UPDATE `quest_template` SET `RequiredNpcOrGo1` = -149032, `RequiredNpcOrGo2` = -149025, `RequiredNpcOrGo3` = -149030, `RequiredNpcOrGo4` = -149031 WHERE `ID` = 28029;

-- Clients keep quests and objects in their cache: they ask again after this
UPDATE `version` SET `cache_id` = `cache_id` + 1;
