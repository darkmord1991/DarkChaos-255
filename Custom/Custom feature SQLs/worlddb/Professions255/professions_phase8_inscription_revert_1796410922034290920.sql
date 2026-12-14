-- DarkChaos professions phase 8.4c: undo rev_1796410922034290300.sql (generated with it; values as they were then).
-- Apply to acore_world, then restart the worldserver. New item and creature templates stay:
-- nothing references them after this file.

-- inscription: recipes, trainer rows, stacking groups and vendor reagents gone
DELETE FROM `npc_vendor` WHERE `entry` = 500048 AND `item` IN (158205);
DELETE FROM `trainer_spell` WHERE `SpellId` IN (178240, 178497, 182125, 264766, 264767, 264769, 264776, 264777, 264778, 286649, 287271, 298929);
DELETE FROM `spell_dbc` WHERE `ID` IN (178240, 178497, 182125, 264760, 264761, 264764, 264766, 264767, 264769, 264776, 264777, 264778, 286649, 287271, 298929);
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (63345, 63346, 63347, 63348, 63349, 63350, 63351, 63352, 63353, 63354, 63355, 63356);
DELETE FROM `spell_group` WHERE `spell_id` IN (264760, 264761, 264764);

DELETE FROM `itemdisplayinfo_dbc` WHERE `ID` IN (10178534, 10178827);
DELETE FROM `item_dbc` WHERE `ID` IN (158201, 158202, 158204);
