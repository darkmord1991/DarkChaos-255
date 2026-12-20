-- Revert of 10_boss_voices.sql (Halls of Origination (map 644)): the boss lines back to Sound 0. Guarded: only lines
-- that still carry the id 10_ wrote change. Then `.reload creature_text` or a restart.

-- 39378 Rajh
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39378 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 18911;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39378 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 18912;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39378 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 18913;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39378 AND `GroupID` = 2 AND `ID` = 1 AND `Sound` = 18914;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39378 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 18910;
-- 39425 Temple Guardian Anhuur
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39425 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 18580;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39425 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 18581;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39425 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 18582;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39425 AND `GroupID` = 5 AND `ID` = 0 AND `Sound` = 18579;
-- 39428 Earthrager Ptah
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39428 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 18905;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39428 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 18906;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39428 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 18907;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39428 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 18908;
-- 39587 Isiset
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39587 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 18843;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39587 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 18845;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39587 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 18847;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39587 AND `GroupID` = 2 AND `ID` = 1 AND `Sound` = 18846;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39587 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 18842;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39587 AND `GroupID` = 3 AND `ID` = 1 AND `Sound` = 18844;
-- 39731 Ammunae
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39731 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 18571;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39731 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 18572;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39731 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 18569;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39731 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 18573;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39731 AND `GroupID` = 3 AND `ID` = 1 AND `Sound` = 18574;
-- 39732 Setesh
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39732 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 18553;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39732 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 18554;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39732 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 18556;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39732 AND `GroupID` = 2 AND `ID` = 1 AND `Sound` = 18555;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39732 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 18552;
-- 39788 Anraphet
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39788 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 20857;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39788 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 20862;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39788 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 20861;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39788 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 20859;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39788 AND `GroupID` = 3 AND `ID` = 1 AND `Sound` = 20858;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39788 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 20856;
-- 39908 Brann Bronzebeard
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 20897;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 20898;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 20899;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 20900;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 20902;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 5 AND `ID` = 0 AND `Sound` = 20901;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 6 AND `ID` = 0 AND `Sound` = 20903;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 7 AND `ID` = 0 AND `Sound` = 20904;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 8 AND `ID` = 0 AND `Sound` = 20905;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 9 AND `ID` = 0 AND `Sound` = 20906;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 10 AND `ID` = 0 AND `Sound` = 20907;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 11 AND `ID` = 0 AND `Sound` = 23709;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39908 AND `GroupID` = 12 AND `ID` = 0 AND `Sound` = 23710;
