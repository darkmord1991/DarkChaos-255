-- Takes 06_shade_of_shadumbra.sql back.

UPDATE `creature_template` SET `gossip_menu_id` = 0, `AIName` = '' WHERE `entry` = 3634377;
DELETE FROM `spell_dbc` WHERE `ID` IN (61872, 65458);
DELETE FROM `creature_template` WHERE `entry` = 3603831;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 3603831;
DELETE FROM `creature_template_spell` WHERE `CreatureID` = 3603831;
DELETE FROM `creature_text` WHERE `CreatureID` = 3603831;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3603831;
DELETE FROM `npc_text` WHERE `ID` = 8470300;
DELETE FROM `gossip_menu` WHERE `MenuID` = 8470300;
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 8470300;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3634377;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8470300;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 3603831;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 65458;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 52331 AND `ElseGroup` IN (10, 11, 12, 13);
