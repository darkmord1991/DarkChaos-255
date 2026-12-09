-- DarkChaos professions phase 5.9 (map 751 master's tasks): undo
-- Apply to acore_world, then restart the worldserver.

-- The master's tasks come off their givers (the quest templates stay, unreachable)
DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 303160 AND 303172;
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 303160 AND 303172;
-- Back on vendor 360008
DELETE FROM `npc_vendor` WHERE `entry` = 360008 AND `item` IN (75017);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(360008, 3, 75017, 0, 0, 0, 0);
