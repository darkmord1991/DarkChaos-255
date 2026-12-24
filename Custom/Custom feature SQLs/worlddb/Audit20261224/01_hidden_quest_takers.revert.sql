-- Takes back 01_hidden_quest_takers.sql. Works from the next start.
UPDATE `creature` SET `phaseMask` = 8 WHERE `id` = 48237 AND `guid` = 7734615 AND `phaseMask` = 1;
UPDATE `creature` SET `phaseMask` = 8 WHERE `id` = 48168 AND `guid` IN (7733519, 7733522, 7759176) AND `phaseMask` = 1;
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` = 3653196 AND `guid` = 15350101 AND `phaseMask` = 16;
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` = 3654163 AND `guid` = 15350102 AND `phaseMask` = 16;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 29282 AND `PrevQuestID` = 29281;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 26619 AND `PrevQuestID` = 26608;
