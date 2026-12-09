-- DarkChaos professions phase 3.5 (master's tasks): undo
-- Apply to acore_world, then restart the worldserver.

-- The master's tasks come off their givers (the quest templates stay, unreachable)
DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 303030 AND 303038;
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 303030 AND 303038;
-- Back on vendor 360001
DELETE FROM `npc_vendor` WHERE `entry` = 360001 AND `item` IN (62800);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(360001, 1, 62800, 0, 0, 0, 0);
