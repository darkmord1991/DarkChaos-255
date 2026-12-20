-- Revert of 02_vendors.sql: the vendors had no npc_vendor rows before (2026-12-18), so all their rows go.

UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0
    WHERE `MenuID` = 11920 AND `OptionID` = 0 AND `OptionType` = 3;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0
    WHERE `MenuID` = 12602 AND `OptionID` = 0 AND `OptionType` = 3;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0
    WHERE `MenuID` = 12607 AND `OptionID` = 0 AND `OptionType` = 3;
DELETE FROM `npc_vendor` WHERE `entry` IN (38847, 43405, 43972, 43980, 48064, 48122, 48123, 48125, 48856, 48860, 48861, 48884, 49386, 49387, 49575, 49578, 49579, 49581, 49592, 49594, 49595, 49596, 49599, 49605, 49686, 49688, 49751, 49754, 49763, 49765, 49766, 49768, 49775, 49785, 49788, 49802, 49805, 49920, 50456, 4144040, 4147712, 4149401, 4149403, 4149404, 4149433, 4149434, 4152588);
