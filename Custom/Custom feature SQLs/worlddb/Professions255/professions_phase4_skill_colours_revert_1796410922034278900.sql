-- DarkChaos professions, phase 4: restores the mapped Cata skill colours changed by rev_1796410922034273000.sql.
-- Apply to acore_world, then restart the worldserver.

UPDATE `skilllineability_dbc` SET `TrivialSkillLineRankHigh` = 585, `TrivialSkillLineRankLow` = 578
WHERE `ID` IN (60830, 60831, 60832, 60833, 60854, 60855) AND `Spell` IN (76261, 76269, 76270, 76289, 78438, 78439);
UPDATE `skilllineability_dbc` SET `TrivialSkillLineRankHigh` = 548, `TrivialSkillLineRankLow` = 540
WHERE `ID` IN (60930, 60931) AND `Spell` IN (86616, 86640);
