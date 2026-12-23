-- Pandaria, daily hubs of 230: the Klaxxi (Dread Wastes): takes back 10_klaxxi_templates.sql

DELETE FROM `gameobject_template` WHERE `entry` IN (213319,214341);

DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry`, `spell_id`) IN ((63740,124364));

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (63869,65242);

DELETE FROM `creature_template` WHERE `entry` IN (63869,65242);

UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 63725;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 63726;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 63729;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 63740;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 63765;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 63827;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 63833;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 67030;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 67034;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 67035;

UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` = 214543;
UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 215700;
UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 215703;
UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 215761;
UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 215762;
