-- Pandaria 71: abilities that never ran, and story scenes closed to the newer races (12-28)
--
-- 1. A SmartAI row with a difficulty bit is only loaded inside a dungeon or raid (SmartScript::FillScript). These
--    creatures stand on the open map 870, so the second ability of 13 kinds (266 spawns) and of one world quest creature
--    (14 spawns) never ran. The bit is cleared, everything else stays.
--    Left out on purpose: Shan'ze Illusionist 62440 (would call three more fighters every 12 seconds), Sra'thik
--    Hivelord 63694 (its spell does nothing here), and the rows of the heroic difficulty.
-- 2. 29 rows of `spell_area` still had the race masks of the 5.4.8 data. Races 24-31 were missing, so these players never
--    saw Anduin or Sunwalker Dezco for "A Witness to History" (31511, 31512) and missed the other story scenes
--    behind these rows. They get the masks our quests use (Alliance 908069965, Horde 1237320626).
-- 3. Three quests in Felwood and Winterspring (28521, 28522, 28629; both factions) shut out races 24-31.
--
-- Active from the next server start. Undo: 71_casts_and_races_revert.sql

UPDATE `smart_scripts` SET `event_flags` = 0 WHERE `source_type` = 0 AND `event_flags` = 2 AND `event_type` = 9 AND `id` = 1
    AND `entryorguid` IN (62285, 62293, 62448, 62457, 62515, 62520, 62559, 62595, 63693, 63696, 66476, 66514, 2366476);
UPDATE `smart_scripts` SET `event_flags` = 0 WHERE `source_type` = 0 AND `event_flags` = 2 AND `event_type` = 0 AND `id` = 3
    AND `entryorguid` IN (62595, 63696);
UPDATE `smart_scripts` SET `event_flags` = 0 WHERE `source_type` = 0 AND `event_flags` = 2 AND `event_type` = 9 AND `id` = 0
    AND `entryorguid` = 8482300;

UPDATE `spell_area` SET `racemask` = 908069965 WHERE `racemask` = 2100301 AND (`spell`, `area`, `quest_start`) IN (
    (49416, 6095, 0), (49417, 6095, 30650), (94566, 6095, 30514), (94567, 6415, 0), (128943, 6484, 0),
    (49416, 6498, 31512), (65497, 6507, 0), (65497, 6576, 0), (65497, 6578, 0), (65497, 6579, 0),
    (65497, 6580, 0), (138364, 6580, 32606), (65497, 6586, 0), (65497, 6587, 0), (111765, 11063, 0));
UPDATE `spell_area` SET `racemask` = 1237320626 WHERE `racemask` = 4195250 AND (`spell`, `area`, `quest_start`) IN (
    (49416, 6094, 0), (49417, 6094, 30655), (94566, 6094, 30515), (94567, 6415, 0), (49416, 6498, 31511),
    (65053, 6507, 0), (131526, 6519, 0), (65053, 6576, 0), (65053, 6578, 0), (65053, 6579, 0), (65053, 6580, 0),
    (138364, 6580, 32605), (65053, 6586, 0), (65053, 6587, 0));

UPDATE `quest_template` SET `AllowableRaces` = 2145390591 WHERE `ID` IN (28521, 28522, 28629) AND `AllowableRaces` = 8388607;
