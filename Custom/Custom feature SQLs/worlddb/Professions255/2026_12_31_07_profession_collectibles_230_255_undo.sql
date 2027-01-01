-- Takes 2026_12_31_07_profession_collectibles_230_255.sql back. For the database acore_world.
-- Characters lose these patterns, recipes and the flute at their next login. Crafted hats and pets stay.

DELETE FROM `npc_vendor` WHERE `entry` = 360062 AND `item` IN (380850, 380851, 380852, 380853, 380854, 380855);
DELETE FROM `dc_toy_definitions` WHERE `item_id` = 380860;
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (64650, 64651, 64652, 64653, 64654, 64655);
DELETE FROM `spell_dbc` WHERE `ID` IN (363050, 363051, 363052, 363053, 363054, 363055, 363060);
DELETE FROM `item_dbc` WHERE `ID` IN (180751, 380850, 380851, 380852, 380853, 380854, 380855, 380860);
DELETE FROM `item_template` WHERE `entry` IN (380850, 380851, 380852, 380853, 380854, 380855, 380860);
UPDATE `item_template` SET `displayid` = 172480 WHERE `entry` = 180751;
DELETE FROM `npc_vendor` WHERE `entry` = 3461229 AND `item` = 302314;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(3461229, 733, 302314, 0, 0, 0, 0);
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302314;
