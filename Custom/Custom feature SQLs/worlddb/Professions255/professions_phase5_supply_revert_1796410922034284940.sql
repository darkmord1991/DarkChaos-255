-- DarkChaos professions phase 5.8 (map 751 supply lines): undo
-- Apply to acore_world, then restart the worldserver.

-- The supply-line quests come off their givers (the quest templates stay, unreachable)
DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 303100 AND 303150;
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 303100 AND 303150;
-- Quest-giver flag off again where the forward file set it
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~2 WHERE `entry` IN (830309, 830330, 3647286, 3647757, 3647758, 4102480, 4102688, 4102810, 4102821, 4103536, 4103548, 4103556, 4112958, 4145484);
