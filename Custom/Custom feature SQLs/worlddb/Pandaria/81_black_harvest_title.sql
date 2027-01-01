-- Pandaria 81: the title "of the Black Harvest" (in place of file 80, whose title number was too big for the column)
-- The warlocks' own quest "A Seventh Seat" (306141, beat Kanrethad Ebonlocke, once per character) also gives the title.
-- Needs title 88 in the server's CharTitles.dbc. Without it the server ignores the value and writes one error line.
-- Active from the next start of the server. Undo: 81_black_harvest_title_revert.sql

UPDATE `quest_template` SET `RewardTitle` = 88 WHERE `ID` = 306141 AND `RewardTitle` = 0;
