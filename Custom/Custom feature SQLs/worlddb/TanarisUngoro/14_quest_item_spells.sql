-- DarkChaos: Tanaris / Un'Goro (map 752) fix 14 - the quest item spells (2026-12-18).
-- The Cata 4.3.4 quest-item spells of these zones were not in our Spell.dbc, so the items were inert and the
-- importer left out the SmartAI rows that react to them. The spells are now in Spell.dbc (client patch-4, server
-- data/dbc, Custom/CSV DBC/Spell.csv; Spell.dbc 0cc6028b). This file adds what makes the quests work:
--   * SmartAI rows the importer dropped (gen_tu_import.py emits them now that the spells exist; copied unchanged
--     except the three shack bunnies of "To The Ground!", which were NOT_REPEATABLE and would have credited only
--     the first player per server start);
--   * spell target conditions from Neltharion, plus hand-made ones (corpse-only tar scraping);
--   * corpse despawn after scraping a tar elemental, the coconut loot.
-- Quests: Carried on the Waves 24686, Repairing A-Me 01 24715, How to Make Meat Fresh Again 24697, Super Sticky
-- 24737, Gormashh the Glutinous 24699, To The Ground! 24928/25053, A Great Idea 24951, Un-Chartered 24955,
-- Maul 'Em With Kindness 24963, Scavengers Scavenged 25111, Butcherbot 25112, Blisterpaw Butchery 25115,
-- Poaching for Dummies 25501.
-- Re-run this file after any re-run of 02_templates.sql or 08_smartai.sql (they reset AIName and the SmartAI of
-- the same entries). Revert: 14_quest_item_spells.revert.sql. Restart the worldserver after applying.

-- AIName for the entries that get their first SmartAI rows here
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (38202, 38660, 38662, 38665, 4209163);

-- SmartAI: Bloodpetal Seed (Garl's Net 71349 -> the seed casts 71353, which puts the seed in the bag)
DELETE FROM `smart_scripts` WHERE `entryorguid` = 38202 AND `source_type` = 0 AND `id` IN (0, 1);
-- SmartAI: the three shack bunnies of "To The Ground!" (Throw Burning Rum 72520); event_flags 0 (repeatable)
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (38660, 38662, 38665) AND `source_type` = 0 AND `id` = 0;
-- SmartAI: Butcherbot 74175 on Glasshide Basilisk / Blisterpaw Hyena / Fire Roc corpses
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (4205419, 4205426, 4205429) AND `source_type` = 0 AND `id` IN (1, 2);
-- SmartAI: Throw Morsel 73068 on the Dunemaul ogres
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4205471 AND `source_type` = 0 AND `id` BETWEEN 2 AND 6;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4205472 AND `source_type` = 0 AND `id` BETWEEN 1 AND 5;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4205473 AND `source_type` = 0 AND `id` BETWEEN 13 AND 17;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4205474 AND `source_type` = 0 AND `id` BETWEEN 1 AND 5;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4205475 AND `source_type` = 0 AND `id` BETWEEN 12 AND 16;
-- SmartAI: Throw Meat 71775 on Diemetradon / Pterrordax
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (4209163, 4209166) AND `source_type` = 0 AND `id` IN (1, 2);
-- SmartAI: tar elemental corpses despawn once scraped (Scrape Sticky Tar 71969), so one corpse gives one tar
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (4206517, 4206518, 4206527) AND `source_type` = 0 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4206519 AND `source_type` = 0 AND `id` = 4;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(38202,0,0,1,8,0,100,1,71349,0,0,0,0,0,11,71353,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Get Credit'),
(38202,0,1,0,61,0,100,0,0,0,0,0,0,0,41,500,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Disapear'),
(38660,0,0,0,8,0,100,0,72520,0,0,0,0,0,33,38660,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Get Credit'),
(38662,0,0,0,8,0,100,0,72520,0,0,0,0,0,33,38662,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Get Credit'),
(38665,0,0,0,8,0,100,0,72520,0,0,0,0,0,33,38665,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Get Credit'),
(4205419,0,1,2,8,0,100,1,74175,0,0,0,0,0,33,39702,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Get Credit'),
(4205419,0,2,0,61,0,100,0,0,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Disapear'),
(4205426,0,1,2,8,0,100,1,74175,1,0,0,0,0,33,40509,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Get Credit'),
(4205426,0,2,0,61,0,100,0,0,0,0,0,0,0,41,1000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Disapear'),
(4205429,0,1,2,8,0,100,1,74175,0,0,0,0,0,33,40507,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Get Credit'),
(4205429,0,2,0,61,0,100,0,0,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Disapear'),
(4205471,0,2,3,8,0,100,0,73068,0,0,0,0,0,2,35,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'On spellhit friendly'),
(4205471,0,3,4,61,0,100,0,0,0,0,0,0,0,20,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stop Attack'),
(4205471,0,4,5,61,0,100,0,0,0,0,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Talk'),
(4205471,0,5,6,61,0,100,0,0,0,0,0,0,0,33,39073,0,0,0,0,0,18,20,0,0,0,0,0,0,0,'Quest credit'),
(4205471,0,6,0,61,0,100,0,0,0,0,0,0,0,41,5000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Despawn'),
(4205472,0,1,2,8,0,100,0,73068,0,0,0,0,0,2,35,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'On spellhit friendly'),
(4205472,0,2,3,61,0,100,0,0,0,0,0,0,0,20,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stop Attack'),
(4205472,0,3,4,61,0,100,0,0,0,0,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Talk'),
(4205472,0,4,5,61,0,100,0,0,0,0,0,0,0,33,39073,0,0,0,0,0,18,20,0,0,0,0,0,0,0,'Quest credit'),
(4205472,0,5,0,61,0,100,0,0,0,0,0,0,0,41,5000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Despawn'),
(4205473,0,13,14,8,0,100,0,73068,0,0,0,0,0,2,35,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'On spellhit friendly'),
(4205473,0,14,15,61,0,100,0,0,0,0,0,0,0,20,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stop Attack'),
(4205473,0,15,16,61,0,100,0,0,0,0,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Talk'),
(4205473,0,16,17,61,0,100,0,0,0,0,0,0,0,33,39073,0,0,0,0,0,18,20,0,0,0,0,0,0,0,'Quest credit'),
(4205473,0,17,18,61,0,100,0,0,0,0,0,0,0,41,5000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Despawn'),
(4205474,0,1,2,8,0,100,0,73068,0,0,0,0,0,2,35,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'On spellhit friendly'),
(4205474,0,2,3,61,0,100,0,0,0,0,0,0,0,20,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stop Attack'),
(4205474,0,3,4,61,0,100,0,0,0,0,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Talk'),
(4205474,0,4,5,61,0,100,0,0,0,0,0,0,0,33,39073,0,0,0,0,0,18,20,0,0,0,0,0,0,0,'Quest credit'),
(4205474,0,5,6,61,0,100,0,0,0,0,0,0,0,41,5000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Despawn'),
(4205475,0,12,13,8,0,100,0,73068,0,0,0,0,0,2,35,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'On spellhit friendly'),
(4205475,0,13,14,61,0,100,0,0,0,0,0,0,0,20,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Stop Attack'),
(4205475,0,14,15,61,0,100,0,0,0,0,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Talk'),
(4205475,0,15,16,61,0,100,0,0,0,0,0,0,0,33,39073,0,0,0,0,0,18,20,0,0,0,0,0,0,0,'Quest credit'),
(4205475,0,16,17,61,0,100,0,0,0,0,0,0,0,41,5000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Despawn'),
(4209163,0,1,2,8,0,100,1,71775,0,0,0,0,0,33,38355,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Get Credit'),
(4209163,0,2,0,61,0,100,0,0,0,0,0,0,0,41,1000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Disapear'),
(4209166,0,1,2,8,0,100,1,71775,0,0,0,0,0,33,38355,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Get Credit'),
(4209166,0,2,0,61,0,100,0,0,0,0,0,0,0,41,1000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Disapear'),
(4206517,0,3,0,8,0,100,0,71969,0,0,0,0,0,41,1000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Tar Beast - On Spellhit Scrape Sticky Tar - Despawn corpse'),
(4206518,0,3,0,8,0,100,0,71969,0,0,0,0,0,41,1000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Tar Lurker - On Spellhit Scrape Sticky Tar - Despawn corpse'),
(4206519,0,4,0,8,0,100,0,71969,0,0,0,0,0,41,1000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Tar Lord - On Spellhit Scrape Sticky Tar - Despawn corpse'),
(4206527,0,3,0,8,0,100,0,71969,0,0,0,0,0,41,1000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Tar Creeper - On Spellhit Scrape Sticky Tar - Despawn corpse');

-- Conditions on the Butcherbot events: the animal must be dead (SourceGroup = event id + 1)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceId` = 0
    AND `SourceEntry` IN (4205419, 4205426, 4205429);
-- Spell implicit targets (13): Garl's Net hits Bloodpetal Seeds; Burning Rum needs a shack bunny for all three
-- effects (effect 0 is a nearby-entry destination: without a condition AC fails the cast)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (71349, 72520);
-- Spell explicit target (17): the tar scrapers only work on the corpse of a tar elemental / Gormashh
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (71969, 71978);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22,2,4205419,0,0,36,1,0,0,0,1,0,0,'','Glasshide Basilisk - Butcherbot only on a corpse'),
(22,2,4205426,0,0,36,1,0,0,0,1,0,0,'','Blisterpaw Hyena - Butcherbot only on a corpse'),
(22,2,4205429,0,0,36,1,0,0,0,1,0,0,'','Fire Roc - Butcherbot only on a corpse'),
(13,1,71349,0,0,31,0,3,38202,0,0,0,0,'','Capture Lasher Seed - target Bloodpetal Seed'),
(13,7,72520,0,1,31,0,3,38660,0,0,0,0,'','Throw Burning Rum - target Lost Rigger Building 01 Bunny'),
(13,7,72520,0,2,31,0,3,38662,0,0,0,0,'','Throw Burning Rum - target Lost Rigger Building 02 Bunny'),
(13,7,72520,0,3,31,0,3,38665,0,0,0,0,'','Throw Burning Rum - target Lost Rigger Building 03 Bunny'),
(17,0,71969,0,1,31,1,3,4206517,0,0,0,0,'','Scrape Sticky Tar - Tar Beast'),
(17,0,71969,0,1,36,1,0,0,0,1,0,0,'','Scrape Sticky Tar - Tar Beast must be dead'),
(17,0,71969,0,2,31,1,3,4206518,0,0,0,0,'','Scrape Sticky Tar - Tar Lurker'),
(17,0,71969,0,2,36,1,0,0,0,1,0,0,'','Scrape Sticky Tar - Tar Lurker must be dead'),
(17,0,71969,0,3,31,1,3,4206519,0,0,0,0,'','Scrape Sticky Tar - Tar Lord'),
(17,0,71969,0,3,36,1,0,0,0,1,0,0,'','Scrape Sticky Tar - Tar Lord must be dead'),
(17,0,71969,0,4,31,1,3,4206527,0,0,0,0,'','Scrape Sticky Tar - Tar Creeper'),
(17,0,71969,0,4,36,1,0,0,0,1,0,0,'','Scrape Sticky Tar - Tar Creeper must be dead'),
(17,0,71978,0,0,31,1,3,38307,0,0,0,0,'','Scrape Sticky Tar - Gormashh'),
(17,0,71978,0,0,36,1,0,0,0,1,0,0,'','Scrape Sticky Tar - Gormashh must be dead');

-- Cracked Un'Goro Coconut (made by Crack Coconut 71421 at the Sturdy Rock) opens to the coconut milk
DELETE FROM `item_loot_template` WHERE `Entry` = 50238 AND `Item` = 50236;
INSERT INTO `item_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(50238, 50236, 0, 100.0, 0, 1, 0, 1, 1, 'Cracked Un''Goro Coconut - High Viscosity Coconut Milk');
