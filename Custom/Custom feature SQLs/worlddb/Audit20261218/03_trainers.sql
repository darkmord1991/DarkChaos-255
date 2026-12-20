-- DarkChaos audit 2026-12-18: trainers on the downported maps whose trainer window was empty (npcflag 16, no
-- creature_default_trainer row). Each gets the trainer list of a stock NPC with the same name, or for the Highbank
-- class trainers (no stock twin) the class list most stock trainers of that class use.
-- None of these entries had a creature_default_trainer row on 2026-12-18. Re-runnable.
-- Revert: 03_trainers.revert.sql.

-- 1. Highbank trainer menus with no options at all (their own Cata menus, used by one NPC each): add the
--    training option (type 5, npcflag 16).
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12524 AND `OptionID` = 0;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`,
    `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`,
    `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(12524, 0, 3, 'I require rogue training.', 0, 5, 16, 0, 0, 0, 0, '', 0, 0); -- 49782 Rogue Trainer
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12525 AND `OptionID` = 0;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`,
    `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`,
    `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(12525, 0, 3, 'I require mage training.', 0, 5, 16, 0, 0, 0, 0, '', 0, 0); -- 49786 Mage Trainer
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12526 AND `OptionID` = 0;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`,
    `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`,
    `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(12526, 0, 3, 'I require warlock training.', 0, 5, 16, 0, 0, 0, 0, '', 0, 0); -- 49791 Warlock Trainer
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 12528 AND `OptionID` = 0;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`,
    `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`,
    `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(12528, 0, 3, 'I require hunter training.', 0, 5, 16, 0, 0, 0, 0, '', 0, 0); -- 49806 Hunter Trainer

-- 2. Trainer lists.
DELETE FROM `creature_default_trainer` WHERE `CreatureId` IN (49781, 49782, 49784, 49786, 49791, 49793, 49806, 49808, 3629194, 3629195, 3629196, 4102818, 4106707, 4208126, 4208128, 4208736, 4301470, 4301473, 4301681, 4301683, 4303290, 4307867, 4307868, 4310930);
INSERT INTO `creature_default_trainer` (`CreatureId`, `TrainerId`) VALUES
(49781, 1),
(49782, 9),
(49784, 11),
(49786, 16),
(49791, 31),
(49793, 3),
(49806, 7),
(49808, 14),
(3629194, 13),
(3629195, 13),
(3629196, 13),
(4102818, 93),
(4106707, 9),
(4208126, 103),
(4208128, 80),
(4208736, 92),
(4301470, 67),
(4301473, 69),
(4301681, 80),
(4301683, 98),
(4303290, 92),
(4307867, 105),
(4307868, 107),
(4310930, 7);

-- Picks:
--   49781 Grendin Swiftaxe <Warrior Trainer> -> trainer 1 (type 0, req. 1): list of most Warrior trainers
--   49782 Galda Bronzeblade <Rogue Trainer> -> trainer 9 (type 0, req. 4): list of most Rogue trainers
--   49784 Priestess Baerla <Priest Trainer> -> trainer 11 (type 0, req. 5): list of most Priest trainers
--   49786 Gindle the Green <Mage Trainer> -> trainer 16 (type 0, req. 8): list of most Mage trainers
--   49791 Solbin Shadowcog <Warlock Trainer> -> trainer 31 (type 0, req. 9): list of most Warlock trainers
--   49793 Faldoc Stonefaith <Paladin Trainer> -> trainer 3 (type 0, req. 2): list of most Paladin trainers
--   49806 Belda Wildheart <Hunter Trainer> -> trainer 7 (type 0, req. 3): list of most Hunter trainers
--   49808 Grenhild Darktalon <Shaman Trainer> -> trainer 14 (type 0, req. 7): list of most Shaman trainers
--   3629194 Amal'thazad <> -> trainer 13 (type 0, req. 6): same-name trainer 28474, 29194
--   3629195 Lady Alistra <> -> trainer 13 (type 0, req. 6): same-name trainer 28471, 29195
--   3629196 Lord Thorval <> -> trainer 13 (type 0, req. 6): same-name trainer 28472, 29196
--   4102818 Slagg <Superior Butcher> -> trainer 93 (type 2, req. 0): same-name trainer 2818
--   4106707 Fahrad <Grand Master Rogue> -> trainer 9 (type 0, req. 4): same-name trainer 6707
--   4208126 Nixx Sprocketspring <Goblin Engineering Trainer> -> trainer 103 (type 2, req. 0): same-name trainer 8126
--   4208128 Pikkle <Mining Trainer> -> trainer 80 (type 2, req. 0): same-name trainer 8128
--   4208736 Buzzek Bracketswing <Engineering Trainer> -> trainer 92 (type 2, req. 0): same-name trainer 8736
--   4301470 Ghak Healtouch <Alchemy Trainer> -> trainer 67 (type 2, req. 0): same-name trainer 1470
--   4301473 Kali Healtouch <Herbalism Trainer> -> trainer 69 (type 2, req. 0): same-name trainer 1473
--   4301681 Brock Stoneseeker <Mining Trainer> -> trainer 80 (type 2, req. 0): same-name trainer 1681
--   4301683 Warg Deepwater <Fishing Trainer> -> trainer 98 (type 2, req. 0): same-name trainer 1683
--   4303290 Deek Fizzlebizz <Engineering Trainer> -> trainer 92 (type 2, req. 0): same-name trainer 3290
--   4307867 Thorkaf Dragoneye <Leatherworking Trainer> -> trainer 105 (type 2, req. 0): same-name trainer 7867
--   4307868 Sarah Tanner <Leatherworking Trainer> -> trainer 107 (type 2, req. 0): same-name trainer 7868
--   4310930 Dargh Trueaim <Hunter Trainer> -> trainer 7 (type 0, req. 3): same-name trainer 10930
