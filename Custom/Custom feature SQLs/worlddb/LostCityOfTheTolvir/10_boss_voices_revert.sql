-- Revert of 10_boss_voices.sql (Lost City of the Tol'vir (map 755)): the boss lines back to Sound 0. Guarded: only lines
-- that still carry the id 10_ wrote change. Then `.reload creature_text` or a restart.

-- 43612 High Prophet Barim
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43612 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 19735;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43612 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 19738;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43612 AND `GroupID` = 1 AND `ID` = 1 AND `Sound` = 19736;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43612 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 19737;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43612 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 19733;
-- 44577 General Husam
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 44577 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 21886;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 44577 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 21889;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 44577 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 21888;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 44577 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 21887;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 44577 AND `GroupID` = 5 AND `ID` = 0 AND `Sound` = 21885;
-- 44819 Siamat
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 44819 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 20231;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 44819 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 20227;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 44819 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 20228;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 44819 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 20232;
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 44819 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 20226;
