-- Revert of 03_trainers.sql: these entries had no creature_default_trainer row before (2026-12-18).

DELETE FROM `creature_default_trainer` WHERE `CreatureId` IN (49781, 49782, 49784, 49786, 49791, 49793, 49806, 49808, 3629194, 3629195, 3629196, 4102818, 4106707, 4208126, 4208128, 4208736, 4301470, 4301473, 4301681, 4301683, 4303290, 4307867, 4307868, 4310930);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12524 AND `OptionID` = 0 AND `OptionType` = 5;
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12525 AND `OptionID` = 0 AND `OptionType` = 5;
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12526 AND `OptionID` = 0 AND `OptionType` = 5;
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12528 AND `OptionID` = 0 AND `OptionType` = 5;
