-- Takes 2026_12_27_01_ammo_and_quivers.sql back. For the database acore_world.
-- Characters lose these arrows, bullets, quivers and recipes at their next login.

DELETE FROM `npc_vendor` WHERE `entry` = 601572 AND `item` BETWEEN 380700 AND 380733;
DELETE FROM `trainer_spell` WHERE `TrainerId` IN (95004, 410407, 95008, 410056) AND `SpellId` BETWEEN 362700 AND 362741;
DELETE FROM `skilllineability_dbc` WHERE `ID` BETWEEN 64400 AND 64441;
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 362700 AND 362741;
DELETE FROM `item_dbc` WHERE `ID` BETWEEN 380700 AND 380741;
DELETE FROM `item_template` WHERE `entry` BETWEEN 380700 AND 380741;
