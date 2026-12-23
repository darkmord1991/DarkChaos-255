-- Kun-Lai Summit: 21 items that only monks can use, and the skill of one recipe. Both made error lines at the server start of 17:12
-- on 2026-12-22. There is no monk class here, so nobody could buy or use these items. Master Chang (66353) and Master Tan (66359)
-- sell nothing else: Chang keeps his gossip, Tan his repairs. Tablet of Ren Yun (86393) asked for a profession that does not exist.
-- Takes effect with the next restart. Undo: 20_kunlai_monk_items_revert.sql

DELETE FROM `npc_vendor` WHERE `entry` IN (66353, 66359) AND `item` IN (89566, 89570, 89571, 89572, 89573, 89574, 89575, 89588, 89589, 89590, 89591, 89592,
    89593, 89594, 89595, 89596, 89597, 89598, 89599, 89600, 89601);

UPDATE `creature_template` SET `npcflag` = 1 WHERE `entry` = 66353 AND `npcflag` = 641;
UPDATE `creature_template` SET `npcflag` = 4096 WHERE `entry` = 66359 AND `npcflag` = 4224;

DELETE FROM `item_template` WHERE `entry` IN (89566, 89570, 89571, 89572, 89573, 89574, 89575, 89588, 89589, 89590, 89591, 89592,
    89593, 89594, 89595, 89596, 89597, 89598, 89599, 89600, 89601) AND `AllowableClass` IN (512, -1536);

UPDATE `item_template` SET `RequiredSkill` = 0, `RequiredSkillRank` = 0 WHERE `entry` = 86393 AND `RequiredSkill` = 980;
