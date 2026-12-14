-- DarkChaos professions phase 8.4m: undo (generated with the forward files; values as they were then).
-- Apply to acore_world, then restart the worldserver. New item, creature, object and quest templates
-- stay: nothing summons, gives or sells them after this file.

-- devices: spells, overlay rows, quest givers, loot and toys gone (creature, object, quest and item
-- templates stay: nothing summons, gives or sells them after this file)
DELETE FROM `spell_dbc` WHERE `ID` IN (362542, 362543);
DELETE FROM `creaturemodeldata_dbc` WHERE `ID` IN (508400, 508401, 508402, 508403);
DELETE FROM `creaturedisplayinfo_dbc` WHERE `ID` IN (509400, 509401, 509402, 509403, 509404, 509405);
DELETE FROM `gameobjectdisplayinfo_dbc` WHERE `ID` IN (200140);
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (509400, 509401, 509402, 509403, 509404, 509405);
DELETE FROM `creature_queststarter` WHERE `quest` IN (304000, 304001);
DELETE FROM `creature_questender` WHERE `quest` IN (304000, 304001);
DELETE FROM `item_loot_template` WHERE `Entry` IN (113258, 168740);
DELETE FROM `item_dbc` WHERE `ID` IN (113258, 168740);

-- products: spells, stacking rows, feast objects and loot gone (item and object templates stay)
DELETE FROM `spell_dbc` WHERE `ID` IN (161414, 199109, 199115, 200271, 223297, 255473, 298926);
DELETE FROM `item_dbc` WHERE `ID` IN (111821, 128536, 132509, 132514, 132515, 153510, 168667);

DELETE FROM `dc_toy_definitions` WHERE `item_id` IN (111821, 128536, 168667);
DELETE FROM `itemdisplayinfo_dbc` WHERE `ID` IN (8133015, 8134141, 8134144, 8425951, 9405803, 9405805, 9405806, 10115316);
DELETE FROM `npc_vendor` WHERE `entry` = 360000 AND `item` IN (118490, 168660);
DELETE FROM `npc_vendor` WHERE `entry` = 360000 AND `item` IN (128625);
-- recipes: spells, skill rows, trainer rows and vendor rows gone
DELETE FROM `trainer_spell` WHERE `SpellId` IN (198972, 198976, 198977, 256080);
DELETE FROM `spell_dbc` WHERE `ID` IN (162218, 191078, 198972, 198976, 198977, 256080, 298930);
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (64334, 64335, 64336, 64337, 64338, 64339, 64340);

DELETE FROM `item_dbc` WHERE `ID` IN (118490, 128625, 168660);
