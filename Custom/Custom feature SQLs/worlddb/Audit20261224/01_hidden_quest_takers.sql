-- Three places where a quest could be taken but not finished, because somebody stands in a story phase that the quest
-- does not need. Found by testing every quest of the custom maps against its phase rules. Works from the next start.

-- 1. Uldum: Salhet (48237) takes Salhet's Secret (28276) and gives Salhet the Tactician and Return to Camp. He was
--    visible only between Send Word to Phaoris (27628) and The High Council's Decision (28533), which none of the three
--    needs: 33 of the 53 characters who are done with 28276 cannot see him. He and his lions stand there for everybody,
--    as in both source databases.
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` = 48237 AND `guid` = 7734615 AND `phaseMask` = 8;
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` = 48168 AND `guid` IN (7733519, 7733522, 7759176) AND `phaseMask` = 8;

-- 2. Molten Front: Ricket gives daily quests that Damek Bloombeard takes back, but he comes only with stage 2. Ricket
--    comes together with him now (phase 16), like the third Ricket already does.
UPDATE `creature` SET `phaseMask` = 16 WHERE `id` = 3653196 AND `guid` = 15350101 AND `phaseMask` = 1;
UPDATE `creature` SET `phaseMask` = 16 WHERE `id` = 3654163 AND `guid` = 15350102 AND `phaseMask` = 1;
--    Well Armed (29282, given on Hyjal, taken by Ricket) comes after Additional Armaments (29281, given by Damek), as in
--    Questie's data, so that nobody gets it before Ricket is there.
UPDATE `quest_template_addon` SET `PrevQuestID` = 29281 WHERE `ID` = 29282 AND `PrevQuestID` = 0;

-- 3. Twilight Highlands: You Say You Want a Revolution (26619) comes after Negotiations Terminated (26608), as in the
--    5.4.8 data. Without that, the enemies of the next quest, Insurrection (26621), never appear.
UPDATE `quest_template_addon` SET `PrevQuestID` = 26608 WHERE `ID` = 26619 AND `PrevQuestID` = 0;
