-- Takes 14_highbank_battle.sql back.

DELETE FROM `dc_quest_phase` WHERE `map` = 753 AND `quest` = 28591;

DELETE FROM `creature` WHERE `guid` BETWEEN 3889660 AND 3889709 AND `id` IN (49025, 49060, 49124) AND `map` = 753;
