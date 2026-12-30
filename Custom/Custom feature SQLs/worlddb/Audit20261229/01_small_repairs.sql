-- Quest repairs on the maps 750 and 751, one herb on 861 (2026-12-29)
--
-- 1. Into the Maw! exists four times. 25617 and 25624 both give the Fang of Lo'Gosh, 25618 and 25623 both the Fang of Goldrinn, and a character
--    can hold only one of each. So the second quest of a pair could not be handed in (329 times between 12-28 22:54 and 12-29 10:08).
--    Now only one of each pair can be taken, as in Cataclysm. A character who already holds both of a pair gives one up.
-- 2. Aviana's Legacy (27874) waited for a quest that nobody can take beside its twin. It follows Forgemaster Pyrendius (25600) now, as in Cataclysm.
-- 3. Elementary! (25303), Return to Duskwhisper (25312) and Prismbreak (14192) still had their old fixed levels (81, 116, 11), so
--    nobody went on after the quest before them. Now they grow with the character, like the rest of their line.
-- 4. The Farmers' Militia (27084, Andorhal): the collar does nothing here, so no player could finish it. Now six Provincial Minutemen have to die.
-- 5. A Twilight Jasmine on map 861 hung 13 yards in the air. It stands on the ground now.
-- Can be run again. Works from the next server start. Undo: 01_small_repairs_revert.sql.

UPDATE `quest_template_addon` SET `ExclusiveGroup` = 25617 WHERE `ID` IN (25617, 25624);
UPDATE `quest_template_addon` SET `ExclusiveGroup` = 25618 WHERE `ID` IN (25618, 25623);

UPDATE `quest_template_addon` SET `PrevQuestID` = 25600 WHERE `ID` = 27874;

UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 110 WHERE `ID` IN (25303, 25312);
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78 WHERE `ID` = 14192;

UPDATE `quest_template` SET `RequiredNpcOrGo1` = 3644944, `ObjectiveText1` = '', `LogDescription` = 'Kill 6 Provincial Minutemen within Andorhal.' WHERE `ID` = 27084;

UPDATE `gameobject` SET `position_z` = 73.7 WHERE `guid` = 9010201 AND `id` = 3802751;
