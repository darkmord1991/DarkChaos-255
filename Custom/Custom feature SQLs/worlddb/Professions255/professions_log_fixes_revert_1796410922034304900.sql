-- Reverts rev_1796410922034304100.sql: Electrified Ether back to skill 480 / 35000 copper, Heavy Embersilk Bandage
-- back to 525 / 57500, the Blingtron dailies back to the Engineering header (-201). The stored files 269100, 272300
-- and 300300 keep the new values: a later re-run of one of them brings its part back.

UPDATE `trainer_spell` SET `ReqSkillRank` = 480, `MoneyCost` = 35000 WHERE `SpellId` = 94748 AND `ReqSkillLine` = 202;
UPDATE `trainer_spell` SET `ReqSkillRank` = 525, `MoneyCost` = 57500 WHERE `SpellId` = 74557 AND `ReqSkillLine` = 129;
UPDATE `quest_template` SET `QuestSortID` = -201 WHERE `ID` IN (304000, 304001);
