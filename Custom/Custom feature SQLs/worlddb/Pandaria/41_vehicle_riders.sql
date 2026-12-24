-- Pandaria and Isle of Thunder: riders for mounts, war wagons and prisoner bindings that stood or flew empty
--
-- The import took over the vehicles but not the source's list of who sits on them. 50 of them get their riders back:
-- the goblin crews of the 9 Horde War Wagons, the 11 prisoners of "The Snackrifice" (30608) and the Zandalari on 30
-- mounts of the Isle of Thunder, among them two more Loa Speakers for "Loa-saur" (32283, 32552).
-- Left out on purpose: vehicles whose rider already stands on them, and riders who would hang out of reach (the
-- Hozen Swings, the untouchable high-flying Skyscreamers 69156, the Grave Guardians in their statues).
-- Dead riders stay for 60 seconds instead of the source's 0.3, so they can be looted.
-- Read at the server start. Can be run twice. Undo: 41_vehicle_riders_revert.sql

DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (60027, 66339, 69142, 69148, 69306, 69411, 69772, 71297);
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`) VALUES
(60027, 60012, 0, 0, 'Prisoner Bindings - Imprisoned Grummle', 6, 30000),
(66339, 66341, 0, 1, 'Horde War Wagon - Garrosh''ar Gear-Greaser', 5, 0),
(66339, 66341, 1, 1, 'Horde War Wagon - Garrosh''ar Gear-Greaser', 5, 0),
(69142, 69376, 0, 0, 'Horned Battlebeast - Disciple of Jalak', 6, 60000),
(69148, 69144, 0, 0, 'Bloodrender Devilsaur - Zandalari Beastlord', 6, 60000),
(69306, 69302, 0, 0, 'Loa-Infused Bladetalon - Loa Speaker', 6, 60000),
(69411, 69412, 0, 0, 'Zandalari Skyscreamer - Zandalari Beastcaller', 6, 60000),
(69772, 69780, 0, 0, 'Zandalari Skyscreamer - Zandalari Beastcaller', 6, 60000),
(71297, 71298, 0, 0, 'Tamed Bladetalon - Zandalari Beastlord', 6, 60000);

-- Tamed Bladetalon 69180: by spawn, because the ninth one (4467832) already has a Beastlord placed at its side
DELETE FROM `vehicle_accessory` WHERE `guid` IN (4467368, 4467682, 4467685, 4467839, 4467941, 4468191, 4468248, 4468280);
INSERT INTO `vehicle_accessory` (`guid`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`) VALUES
(4467368, 69144, 0, 0, 'Tamed Bladetalon - Zandalari Beastlord', 6, 60000),
(4467682, 69144, 0, 0, 'Tamed Bladetalon - Zandalari Beastlord', 6, 60000),
(4467685, 69144, 0, 0, 'Tamed Bladetalon - Zandalari Beastlord', 6, 60000),
(4467839, 69144, 0, 0, 'Tamed Bladetalon - Zandalari Beastlord', 6, 60000),
(4467941, 69144, 0, 0, 'Tamed Bladetalon - Zandalari Beastlord', 6, 60000),
(4468191, 69144, 0, 0, 'Tamed Bladetalon - Zandalari Beastlord', 6, 60000),
(4468248, 69144, 0, 0, 'Tamed Bladetalon - Zandalari Beastlord', 6, 60000),
(4468280, 69144, 0, 0, 'Tamed Bladetalon - Zandalari Beastlord', 6, 60000);
