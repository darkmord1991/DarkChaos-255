-- Takes 01_small_repairs.sql (2026-12-29) back.

UPDATE `quest_template_addon` SET `ExclusiveGroup` = 0 WHERE `ID` IN (25617, 25618, 25623, 25624);

UPDATE `quest_template_addon` SET `PrevQuestID` = 25612 WHERE `ID` = 27874;

UPDATE `quest_template` SET `QuestLevel` = 81, `MinLevel` = 80 WHERE `ID` = 25303;
UPDATE `quest_template` SET `QuestLevel` = 116, `MinLevel` = 80 WHERE `ID` = 25312;
UPDATE `quest_template` SET `QuestLevel` = 11, `MinLevel` = 9 WHERE `ID` = 14192;

UPDATE `quest_template` SET `RequiredNpcOrGo1` = 3644955, `ObjectiveText1` = 'Ebon Gargoyle released',
`LogDescription` = 'Use the Ebon Gargoyle Collar on 6 Provincial Militiamen within Andorhal.' WHERE `ID` = 27084;

UPDATE `gameobject` SET `position_z` = 87.059 WHERE `guid` = 9010201 AND `id` = 3802751;
