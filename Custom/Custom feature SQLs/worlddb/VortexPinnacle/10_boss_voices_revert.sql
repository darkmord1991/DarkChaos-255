-- Revert of 10_boss_voices.sql (The Vortex Pinnacle (map 657)): the boss lines back to Sound 0. Guarded: only lines
-- that still carry the id 10_ wrote change. Then `.reload creature_text` or a restart.

-- 43875 Asaad
UPDATE `creature_text` SET `Sound` = 0 WHERE `CreatureID` = 43875 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 20869;
