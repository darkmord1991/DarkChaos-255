-- Undo of 05_shops_and_loot.sql

DELETE FROM `npc_vendor` WHERE `entry` IN (38561, 3634624, 3643380, 3643493, 3643495, 3643547, 3643550, 3643551, 3643554, 3643565);
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~128 WHERE `entry` IN (38561, 3634624, 3643380, 3643493, 3643495, 3643547, 3643550, 3643551, 3643554, 3643565);
DELETE FROM `creature_loot_template` WHERE `Entry` = 3652662;
UPDATE `creature_template` SET `lootid` = 0, `mingold` = 0, `maxgold` = 0 WHERE `entry` IN (40561, 40974, 3652662, 3748311);
