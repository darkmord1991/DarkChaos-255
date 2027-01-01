-- Uldum, Tanaris and Twilight Highlands (maps 752 and 753): 37 quests come after the quest that belongs before them (2026-12-31)
--
-- The Cataclysm data of TrinityCore does not hold the order of these quests, so they were all offered at once: the fall of Neferset City on the day
-- of arrival, or a daily quest beside its own first version. The order comes from QuestieDB.
-- Only quests whose forerunner is offered to the same side, close by, and is finished by bots in play. The first quests of each camp stay open, so
-- nobody who comes by teleporter or flight is locked out. Whoever has one of these quests in the log keeps it.
-- One step differs: The Defense of Nahom (28501) waits for Punish the Trespassers (28499) and not for The Cypher of Keset (28500), because only a
-- third of the bots manage the cypher and all of Neferset lies behind it.
-- Works from the next start of the server. Can be run again. Undo: 02_quest_order_752_753_revert.sql.

-- Tanaris: Megs Dreadshredder (Horde) and Kelsey Steelspark (Alliance)
UPDATE `quest_template_addon` SET `PrevQuestID` = 24927 WHERE `ID` = 25534 AND `PrevQuestID` = 0; -- Going Off-Task, after Dead Man's Chest
UPDATE `quest_template_addon` SET `PrevQuestID` = 24949 WHERE `ID` = 25541 AND `PrevQuestID` = 0; -- Filling Our Pockets, after Booty Duty
UPDATE `quest_template_addon` SET `PrevQuestID` = 25052 WHERE `ID` = 26886 AND `PrevQuestID` = 0; -- Going Off-Task, after Dead Man's Chest
UPDATE `quest_template_addon` SET `PrevQuestID` = 25054 WHERE `ID` = 26887 AND `PrevQuestID` = 0; -- Filling Our Pockets, after Lootin' Plunder

-- Uldum: Harrison Jones and Schnottz
UPDATE `quest_template_addon` SET `PrevQuestID` = 27141 WHERE `ID` = 27176 AND `PrevQuestID` = 0; -- Just the Tip, after Premature Explosionation
UPDATE `quest_template_addon` SET `PrevQuestID` = 27141 WHERE `ID` = 27179 AND `PrevQuestID` = 0; -- Field Work, after Premature Explosionation
UPDATE `quest_template_addon` SET `PrevQuestID` = 27511 WHERE `ID` = 27541 AND `PrevQuestID` = 0; -- Lessons From the Past, after The Thrill of Discovery

-- Uldum: the votes of the council
UPDATE `quest_template_addon` SET `PrevQuestID` = 27628 WHERE `ID` = 27630 AND `PrevQuestID` = 0; -- The High Priest's Vote, after Send Word to Phaoris
UPDATE `quest_template_addon` SET `PrevQuestID` = 27630 WHERE `ID` = 27836 AND `PrevQuestID` = 0; -- Stopping the Spread, after The High Priest's Vote
UPDATE `quest_template_addon` SET `PrevQuestID` = 27630 WHERE `ID` = 27837 AND `PrevQuestID` = 0; -- Trespassers in the Water, after The High Priest's Vote
UPDATE `quest_template_addon` SET `PrevQuestID` = 27837 WHERE `ID` = 28611 AND `PrevQuestID` = 0; -- The Defilers' Ritual, after Trespassers in the Water
UPDATE `quest_template_addon` SET `PrevQuestID` = 27631 WHERE `ID` = 28198 AND `PrevQuestID` = 0; -- The Weakest Link, after The High Commander's Vote
UPDATE `quest_template_addon` SET `PrevQuestID` = 27631 WHERE `ID` = 28200 AND `PrevQuestID` = 0; -- The Element of Supplies, after The High Commander's Vote
UPDATE `quest_template_addon` SET `PrevQuestID` = 27631 WHERE `ID` = 28201 AND `PrevQuestID` = 0; -- Ploughshares to Swords, after The High Commander's Vote

-- Uldum: Nahom and Neferset
UPDATE `quest_template_addon` SET `PrevQuestID` = 28561 WHERE `ID` = 28498 AND `PrevQuestID` = 0; -- The Secret of Nahom, after Nahom Must Hold
UPDATE `quest_template_addon` SET `PrevQuestID` = 28561 WHERE `ID` = 28499 AND `PrevQuestID` = 0; -- Punish the Trespassers, after Nahom Must Hold
UPDATE `quest_template_addon` SET `PrevQuestID` = 28499 WHERE `ID` = 28500 AND `PrevQuestID` = 0; -- The Cypher of Keset, after Punish the Trespassers
UPDATE `quest_template_addon` SET `PrevQuestID` = 28499 WHERE `ID` = 28501 AND `PrevQuestID` = 0; -- The Defense of Nahom, after Punish the Trespassers
UPDATE `quest_template_addon` SET `PrevQuestID` = 28623 WHERE `ID` = 28480 AND `PrevQuestID` = 0; -- Lieutenants of Darkness, after The Push Westward
UPDATE `quest_template_addon` SET `PrevQuestID` = 28623 WHERE `ID` = 28483 AND `PrevQuestID` = 0; -- Bleeding the Enemy, after The Push Westward
UPDATE `quest_template_addon` SET `PrevQuestID` = 28483 WHERE `ID` = 28486 AND `PrevQuestID` = 0; -- Salhet's Gambit, after Bleeding the Enemy
UPDATE `quest_template_addon` SET `PrevQuestID` = 28486 WHERE `ID` = 28520 AND `PrevQuestID` = 0; -- The Fall of Neferset City, after Salhet's Gambit

-- Twilight Highlands: Dragonmaw (Horde)
UPDATE `quest_template_addon` SET `PrevQuestID` = 27607 WHERE `ID` = 27610 AND `PrevQuestID` = 0; -- Scouting the Shore, after The Southern Flank
UPDATE `quest_template_addon` SET `PrevQuestID` = 27607 WHERE `ID` = 27611 AND `PrevQuestID` = 0; -- Blood on the Sand, after The Southern Flank
UPDATE `quest_template_addon` SET `PrevQuestID` = 27610 WHERE `ID` = 27622 AND `PrevQuestID` = 0; -- Mo' Better Shredder, after Scouting the Shore
UPDATE `quest_template_addon` SET `PrevQuestID` = 27610 WHERE `ID` = 28584 AND `PrevQuestID` = 0; -- Quality Construction, after Scouting the Shore
UPDATE `quest_template_addon` SET `PrevQuestID` = 27611 WHERE `ID` = 28586 AND `PrevQuestID` = 0; -- Pool Pony Rescue, after Blood on the Sand
UPDATE `quest_template_addon` SET `PrevQuestID` = 27576 WHERE `ID` = 28090 AND `PrevQuestID` = 0; -- Precious Goods, after Patchwork Command
UPDATE `quest_template_addon` SET `PrevQuestID` = 27576 WHERE `ID` = 28091 AND `PrevQuestID` = 0; -- Easy Pickings, after Patchwork Command

-- Twilight Highlands: Wildhammer (Alliance)
UPDATE `quest_template_addon` SET `PrevQuestID` = 27645 WHERE `ID` = 27648 AND `PrevQuestID` = 0; -- Once More Into The Fire, after Cayden Dunwald
UPDATE `quest_template_addon` SET `PrevQuestID` = 27809 WHERE `ID` = 27813 AND `PrevQuestID` = 0; -- Death Worthy of a Dragonmaw, after Firebeard Bellows
UPDATE `quest_template_addon` SET `PrevQuestID` = 27813 WHERE `ID` = 27815 AND `PrevQuestID` = 0; -- Somethin' for the Boys, after Death Worthy of a Dragonmaw

-- Twilight Highlands: the red dragons
UPDATE `quest_template_addon` SET `PrevQuestID` = 28191 WHERE `ID` = 28175 AND `PrevQuestID` = 0; -- Shining Through the Dark, after A Fitting End
UPDATE `quest_template_addon` SET `PrevQuestID` = 28712 WHERE `ID` = 28758 AND `PrevQuestID` = 0; -- Battle of Life and Death, after Enter the Dragon Queen

-- Twilight Highlands: daily quests open after the first time
UPDATE `quest_template_addon` SET `PrevQuestID` = 27747 WHERE `ID` = 28872 AND `PrevQuestID` = 0; -- Total War, after Total War
UPDATE `quest_template_addon` SET `PrevQuestID` = 27929 WHERE `ID` = 28874 AND `PrevQuestID` = 0; -- Hook 'em High, after Drag 'em Down
UPDATE `quest_template_addon` SET `PrevQuestID` = 27752 WHERE `ID` = 28861 AND `PrevQuestID` = 0; -- Fight Like a Wildhammer, after Fight Like a Wildhammer
