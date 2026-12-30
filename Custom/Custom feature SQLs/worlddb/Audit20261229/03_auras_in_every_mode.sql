-- Cataclysm dungeons and raids (644, 645, 670, 671, 754, 755): creatures keep their permanent auras in the higher modes too
--
-- The server reads the addon row of the mode's own creature entry. Those rows were empty, so the auras were missing in heroic, Mythic
-- and 25 player modes: the Conflagration burned nobody, the Azureborne Seer had no Twisted Arcane, the Void Lord no Void Infusion,
-- the Myrmidon no spiked shield, Al'Akir no Fixate. Some rows are looks only. The values are those of the normal mode.
-- Not in here: Sinestra (her script casts Drained) and Evolved Drakonaar (Blade Tempest is an attack of 4 seconds, no state).
-- Heroic groups take a little more damage than before, as meant.
-- Can be run again. Works from the next server start. Undo: 03_auras_in_every_mode_revert.sql.

-- Halls of Origination (644)
UPDATE `creature_template_addon` SET `auras` = '74780' WHERE `entry` = 49292; -- Star Shard
UPDATE `creature_template_addon` SET `auras` = '74869 74880 72242' WHERE `entry` = 49293; -- Spatial Anomaly
UPDATE `creature_template_addon` SET `auras` = '75864' WHERE `entry` = 49299; -- Living Vine
UPDATE `creature_template_addon` SET `auras` = '77458 77470 77591' WHERE `entry` = 49303; -- Void Lord

-- Blackrock Caverns (645)
UPDATE `creature_template_addon` SET `auras` = '74911' WHERE `entry` = 39709; -- Twilight Flame Caller
UPDATE `creature_template_addon` SET `auras` = '18950' WHERE `entry` = 39988; -- Evolved Twilight Zealot
UPDATE `creature_template_addon` SET `auras` = '75083 75077' WHERE `entry` = 39995; -- Conflagration

-- Grim Batol (670)
UPDATE `creature_template_addon` SET `auras` = '8876' WHERE `entry` = 48676; -- Ascended Windwalker
UPDATE `creature_template_addon` SET `auras` = '79446' WHERE `entry` = 48745; -- Azureborne Seer
UPDATE `creature_template_addon` SET `auras` = '79446 76340' WHERE `entry` = 48746; -- Azureborne Seer

-- The Bastion of Twilight (671), 25 players and heroic
UPDATE `creature_template_addon` SET `auras` = '88648 73878' WHERE `entry` = 50131; -- Cho'gall
UPDATE `creature_template_addon` SET `auras` = '88648 73878' WHERE `entry` = 50132; -- Cho'gall
UPDATE `creature_template_addon` SET `auras` = '88648 73878' WHERE `entry` = 50133; -- Cho'gall
UPDATE `creature_template_addon` SET `auras` = '86360 88520' WHERE `entry` = 49897; -- Valiona
UPDATE `creature_template_addon` SET `auras` = '86360 88520' WHERE `entry` = 49898; -- Valiona
UPDATE `creature_template_addon` SET `auras` = '86360 88520' WHERE `entry` = 49899; -- Valiona
UPDATE `creature_template_addon` SET `auras` = '86360 88520' WHERE `entry` = 49903; -- Theralion
UPDATE `creature_template_addon` SET `auras` = '86360 88520' WHERE `entry` = 49904; -- Theralion
UPDATE `creature_template_addon` SET `auras` = '86360 88520' WHERE `entry` = 49905; -- Theralion

-- Throne of the Four Winds (754), 25 players and heroic
UPDATE `creature_template_addon` SET `auras` = '92039' WHERE `entry` = 50203; -- Al'Akir
UPDATE `creature_template_addon` SET `auras` = '92039' WHERE `entry` = 50217; -- Al'Akir
UPDATE `creature_template_addon` SET `auras` = '92039' WHERE `entry` = 50231; -- Al'Akir

-- Lost City of the Tol'vir (755)
UPDATE `creature_template_addon` SET `auras` = '82671' WHERE `entry` = 49321; -- Oathsworn Myrmidon

-- Two Conflagrations on patrol: the row for their path hid the aura in every mode.
UPDATE `creature_addon` SET `auras` = '75083 75077' WHERE `guid` IN (9645121, 9645122);
