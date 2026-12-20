-- Revert of 10_boss_voices.sql (Grim Batol (map 670)): the boss lines back to Sound 0. Guarded: only lines
-- that still carry the id 10_ wrote change. Then `.reload creature_text` or a restart.

-- 39625 General Umbriss
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39625 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 18537;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39625 AND `GroupID` = 0 AND `ID` = 1 AND `Sound` = 18536;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39625 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 18530;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39625 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 18535;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39625 AND `GroupID` = 2 AND `ID` = 1 AND `Sound` = 18531;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 39625 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 18532;
-- 40177 Forgemaster Throngus
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40177 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 18943;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40177 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 18947;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40177 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 18949;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40177 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 18948;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40177 AND `GroupID` = 8 AND `ID` = 0 AND `Sound` = 18944;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40177 AND `GroupID` = 8 AND `ID` = 1 AND `Sound` = 18945;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40177 AND `GroupID` = 9 AND `ID` = 0 AND `Sound` = 18946;
-- 40319 Drahga Shadowburner
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40319 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 18610;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40319 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 18619;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40319 AND `GroupID` = 3 AND `ID` = 1 AND `Sound` = 18616;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40319 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 18621;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40319 AND `GroupID` = 5 AND `ID` = 0 AND `Sound` = 18612;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40319 AND `GroupID` = 5 AND `ID` = 1 AND `Sound` = 18611;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40319 AND `GroupID` = 6 AND `ID` = 0 AND `Sound` = 18614;
-- 40320 Valiona
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40320 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 18523;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40320 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 18524;
-- 40484 Erudax
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40484 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 18638;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40484 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 18644;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40484 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 18646;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40484 AND `GroupID` = 6 AND `ID` = 0 AND `Sound` = 18640;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40484 AND `GroupID` = 6 AND `ID` = 1 AND `Sound` = 18639;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 40484 AND `GroupID` = 7 AND `ID` = 0 AND `Sound` = 18641;
