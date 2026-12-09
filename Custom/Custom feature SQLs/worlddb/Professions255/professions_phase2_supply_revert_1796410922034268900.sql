-- DarkChaos professions phase 2 (zone supply lines): undo
-- Apply to acore_world, then restart the worldserver.

-- The supply-line quests come off their givers (the quest templates stay, unreachable)
DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 303000 AND 303029;
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 303000 AND 303029;
-- Quest-giver flag off again where the forward file set it
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~2 WHERE `entry` IN (832002, 832003, 3643410, 3643554);
