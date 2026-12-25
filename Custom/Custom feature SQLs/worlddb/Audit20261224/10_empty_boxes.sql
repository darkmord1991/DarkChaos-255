-- Boxes that were empty when a player opened them, and quest spells that called creatures we do not have
-- (database: acore_world, 2026-12-24)
--
-- Axis of Awful (26868, Twilight Highlands): Cannary's Cache holds the two things the quest needs, the plant disguise and
-- the murloc pheromones. It was empty, so nobody could finish the quest. The scene itself was complete. Whoever has the
-- quest already has to drop it and take it again to get a new box.
-- Moat Monster! (29361, daily, map 751): the feeding kit was empty as well. The decoy also needs a target entry, without
-- it the spell finds none of the nine places in the moat.
-- Bag of Shiny Things (daily Fish Head, 29317), Flame-Scarred Junkbox (six creatures of Hyjal) and Glinting Pile of Stone
-- (Eroded Cliffdweller, Timeless Isle): contents. The bag is the original list without the items we do not have. The
-- junkbox has one thing each time, no gems and no epic weapons. For the pile of stone no source has a list: coins.
-- Wisp Away (29143, Molten Front): the wisp comes as our own creature 3653083 now, the spell called one that is missing.
-- Four Pandaria quests (29984, 29988, 30074, 30671) cast a spell at the end that calls a camera or a stage helper for a
-- short film. Our client has no such films: the spell only wrote an error into the log.
--
-- Active after a restart of the worldserver. Can be run twice. Way back: 10_empty_boxes.revert.sql

DELETE FROM `item_loot_template` WHERE `Entry` IN (60681, 63349, 67414, 69999, 104263);
INSERT INTO `item_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(60681, 2596, 0, 100, 0, 1, 0, 1, 1, 'Cannary''s Cache - Skin of Dwarven Stout'),
(60681, 60502, 0, 100, 0, 1, 0, 1, 1, 'Cannary''s Cache - Clever Plant Disguise Kit'),
(60681, 60503, 0, 100, 0, 1, 0, 1, 1, 'Cannary''s Cache - Potent Murloc Pheromones'),
(69999, 69995, 0, 100, 0, 1, 0, 1, 1, 'Moat Monster Feeding Kit - Bloated Frog'),
(69999, 69998, 0, 100, 0, 1, 0, 1, 1, 'Moat Monster Feeding Kit - Alliance Decoy Kit'),
(63349, 63300, 0, 40, 0, 1, 1, 1, 2, 'Flame-Scarred Junkbox - Rogue''s Draught'),
(63349, 62323, 0, 12, 0, 1, 1, 1, 1, 'Flame-Scarred Junkbox - Deathwing Scale Fragment'),
(63349, 67319, 0, 12, 0, 1, 1, 1, 1, 'Flame-Scarred Junkbox - Preserved Ogre Eye'),
(63349, 67335, 0, 12, 0, 1, 1, 1, 1, 'Flame-Scarred Junkbox - Silver Charm Bracelet'),
(63349, 67348, 0, 12, 0, 1, 1, 1, 1, 'Flame-Scarred Junkbox - Bleached Jawbone'),
(63349, 68047, 0, 12, 0, 1, 1, 1, 1, 'Flame-Scarred Junkbox - Scavenged Dragon Horn'),
(67414, 6532, 0, 100, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Bright Baubles'),
(67414, 929, 0, 2.3, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Healing Potion'),
(67414, 2459, 0, 14, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Swiftness Potion'),
(67414, 3820, 0, 14, 0, 1, 0, 2, 3, 'Bag of Shiny Things - Stranglekelp'),
(67414, 6372, 0, 14, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Swim Speed Potion'),
(67414, 8827, 0, 14, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Elixir of Water Walking'),
(67414, 33820, 0, 1, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Weather-Beaten Fishing Hat'),
(67414, 34109, 0, 5, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Weather-Beaten Journal'),
(67414, 34834, 0, 0.7, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Recipe: Captain Rumsey''s Lager'),
(67414, 44983, 0, 1, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Strand Crawler'),
(67414, 45991, 0, 0.4, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Bone Fishing Pole'),
(67414, 45992, 0, 0.4, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Jeweled Fishing Pole'),
(67414, 67391, 0, 5, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Polished Skull'),
(67414, 67403, 0, 5, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Ivory Fisherman''s Pipe'),
(67414, 67406, 0, 5, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Broken Whale Statue'),
(67414, 67409, 0, 5, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Frogsticker Spearhead'),
(67414, 67410, 0, 5, 0, 1, 0, 1, 1, 'Bag of Shiny Things - Very Unlucky Rock'),
(104263, 101426, 0, 100, 0, 1, 0, 20, 40, 'Glinting Pile of Stone - Timeless Coin');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 99511 AND `SourceId` = 0 AND `ElseGroup` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 99511, 0, 0, 31, 0, 3, 4153591, 0, 0, 0, 0, '', 'Simulate Alliance Presence - Target Moat Monster Spawn Loc');

UPDATE `smart_scripts` SET `action_type` = 12, `action_param1` = 3653083, `action_param2` = 3, `action_param3` = 600000, `action_param6` = 2, `comment` = 'Rayne Feathersong - On Quest ''Wisp Away'' Taken - Summon Creature ''Hyjal Wisp''' WHERE `entryorguid` = 3652467 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 19 AND `event_param1` = 29143;

UPDATE `quest_template` SET `RewardSpell` = 0 WHERE `ID` IN (29984, 29988, 30074, 30671);
