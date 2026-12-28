-- Undo of 71_casts_and_races.sql

UPDATE `smart_scripts` SET `event_flags` = 2 WHERE `source_type` = 0 AND `event_flags` = 0 AND `event_type` = 9 AND `id` = 1
    AND `entryorguid` IN (62285, 62293, 62448, 62457, 62515, 62520, 62559, 62595, 63693, 63696, 66476, 66514, 2366476);
UPDATE `smart_scripts` SET `event_flags` = 2 WHERE `source_type` = 0 AND `event_flags` = 0 AND `event_type` = 0 AND `id` = 3
    AND `entryorguid` IN (62595, 63696);
UPDATE `smart_scripts` SET `event_flags` = 2 WHERE `source_type` = 0 AND `event_flags` = 0 AND `event_type` = 9 AND `id` = 0
    AND `entryorguid` = 8482300;

UPDATE `spell_area` SET `racemask` = 2100301 WHERE `racemask` = 908069965 AND (`spell`, `area`, `quest_start`) IN (
    (49416, 6095, 0), (49417, 6095, 30650), (94566, 6095, 30514), (94567, 6415, 0), (128943, 6484, 0),
    (49416, 6498, 31512), (65497, 6507, 0), (65497, 6576, 0), (65497, 6578, 0), (65497, 6579, 0),
    (65497, 6580, 0), (138364, 6580, 32606), (65497, 6586, 0), (65497, 6587, 0), (111765, 11063, 0));
UPDATE `spell_area` SET `racemask` = 4195250 WHERE `racemask` = 1237320626 AND (`spell`, `area`, `quest_start`) IN (
    (49416, 6094, 0), (49417, 6094, 30655), (94566, 6094, 30515), (94567, 6415, 0), (49416, 6498, 31511),
    (65053, 6507, 0), (131526, 6519, 0), (65053, 6576, 0), (65053, 6578, 0), (65053, 6579, 0), (65053, 6580, 0),
    (138364, 6580, 32605), (65053, 6586, 0), (65053, 6587, 0));

UPDATE `quest_template` SET `AllowableRaces` = 8388607 WHERE `ID` IN (28521, 28522, 28629) AND `AllowableRaces` = 2145390591;
