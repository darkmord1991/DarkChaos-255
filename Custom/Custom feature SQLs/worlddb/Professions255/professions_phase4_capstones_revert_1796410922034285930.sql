-- DarkChaos professions phase 4.4d (capstone quests): undo
-- Apply to acore_world, then restart the worldserver.

-- The capstones come off the trainers, which are no quest givers again (the quest templates stay,
-- unreachable)
DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 303040 AND 303043;
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 303040 AND 303043;
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~2 WHERE `entry` IN (95002, 95004, 95008, 95011);
-- The bosses stop dropping the quest items; the tools are no kit pieces; the overlay rows go (the item
-- templates stay)
DELETE FROM `creature_loot_template` WHERE `Item` IN (380147, 380149, 380151, 380153);
DELETE FROM `dc_profession_kit` WHERE `item` IN (380148, 380150, 380152, 380154);
DELETE FROM `item_dbc` WHERE `ID` IN (380147, 380148, 380149, 380150, 380151, 380152, 380153, 380154);
