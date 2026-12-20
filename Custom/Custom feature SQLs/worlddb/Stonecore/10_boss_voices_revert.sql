-- Revert of 10_boss_voices.sql (The Stonecore (map 725)): the boss lines back to Sound 0. Guarded: only lines
-- that still carry the id 10_ wrote change. Then `.reload creature_text` or a restart.

-- 42188 Ozruk
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 42188 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 21919;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 42188 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 21921;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 42188 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 21922;
-- 42333 High Priestess Azil
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 42333 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 21634;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 42333 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 21628;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 42333 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 21633;
-- 43391 Millhouse Manastorm
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43391 AND `GroupID` = 0 AND `ID` = 1 AND `Sound` = 21783;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43391 AND `GroupID` = 0 AND `ID` = 2 AND `Sound` = 21784;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43391 AND `GroupID` = 0 AND `ID` = 3 AND `Sound` = 21785;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43391 AND `GroupID` = 0 AND `ID` = 4 AND `Sound` = 21786;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43391 AND `GroupID` = 1 AND `ID` = 1 AND `Sound` = 21787;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43391 AND `GroupID` = 1 AND `ID` = 2 AND `Sound` = 21788;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43391 AND `GroupID` = 1 AND `ID` = 3 AND `Sound` = 21789;
