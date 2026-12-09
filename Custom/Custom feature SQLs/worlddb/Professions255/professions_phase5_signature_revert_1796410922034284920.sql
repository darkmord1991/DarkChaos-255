-- DarkChaos professions phase 5.6: undo (generated with the forward file).
-- Apply to acore_world, then restart the worldserver. The item templates stay: nothing drops them
-- after this file.

-- items: overlay rows (the item templates stay; nothing drops them after this file)
DELETE FROM `item_dbc` WHERE `ID` IN (380035, 380036, 380037, 380038);

DELETE FROM `creature_loot_template` WHERE `Item` = 380035 AND `Entry` IN (4136294, 4145301, 4157802, 4157805, 4157806, 4157810);
DELETE FROM `creature_loot_template` WHERE `Item` = 380035 AND `Entry` IN (4101531, 4101533, 4101910, 4101911, 4101936, 4110356, 4110357, 4110358, 4110359, 4112431, 4112433, 4146981, 4146992, 4147003, 4147008, 4147009, 4147012, 4147015, 4147023);
DELETE FROM `creature_loot_template` WHERE `Item` = 380036 AND `Entry` IN (3650089, 4102258, 4102452, 4102453, 4102600, 4102602, 4102603, 4102604, 4102605, 4102606, 4114221, 4114222, 4114223, 4114276, 4114278, 4114279, 4114280, 4114281, 4147010);
DELETE FROM `creature_loot_template` WHERE `Item` = 380037 AND `Entry` IN (3601837, 3601838, 3601839, 3601841, 3601847, 3601848, 3601849, 3601850, 3601851, 3601885, 4108210, 4108211, 4108212, 4108213, 4108215, 4108216, 4108217, 4108218, 4108219);
DELETE FROM `creature_loot_template` WHERE `Item` = 380038 AND `Entry` IN (3601843, 3601844, 3610817, 3610818, 3610819, 3610821, 3610822, 3610823, 3610825, 3610826, 3610827, 3610828, 3616184, 3645707);
DELETE FROM `gameobject_loot_template` WHERE `Item` = 380035 AND `Entry` IN (360030, 360031);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 4 AND `SourceGroup` IN (360030, 360031) AND `SourceEntry` = 380035;
DELETE FROM `gameobject_loot_template` WHERE `Item` = 380036 AND `Entry` IN (360020, 360021, 360022);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 4 AND `SourceGroup` IN (360020, 360021, 360022) AND `SourceEntry` = 380036;
DELETE FROM `fishing_loot_template` WHERE `Item` = 380037 AND `Entry` IN (4932, 4937);
DELETE FROM `gameobject_loot_template` WHERE `Item` = 380038 AND `Entry` IN (360034);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 4 AND `SourceGroup` IN (360034) AND `SourceEntry` = 380038;
DELETE FROM `gameobject_loot_template` WHERE `Item` = 380038 AND `Entry` IN (360035);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 4 AND `SourceGroup` IN (360035) AND `SourceEntry` = 380038;
DELETE FROM `dc_profession_zone_material` WHERE `zone` IN (4924, 4932, 4933, 4935, 4936, 4937, 4938, 4939);
