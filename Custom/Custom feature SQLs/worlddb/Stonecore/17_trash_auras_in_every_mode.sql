-- The Stonecore (map 725): Bruisers and Earth Ragers get their permanent auras, also in heroic and Mythic
--
-- Beat Down (80222): each hit of a Stonecore Bruiser adds 5 % damage taken, up to 20 times. Fracture (81710): each hit of an Unbound
-- Earth Rager takes 5 % armour. The server reads one addon row only, that of the spawn or else that of the mode. So the auras
-- were missing on 4 of the 5 Bruisers in every mode (their patrol row hid them) and on all of them in heroic, Mythic and keys.
-- The Earth Ragers had a timer that cast Fracture as a stopgap. It would count double now, so it goes.
-- Tanks take more damage from these two than before, as meant.
-- Can be run again. Works from the next server start. Undo: 17_trash_auras_in_every_mode_revert.sql.

UPDATE `creature_addon` SET `auras` = '80222' WHERE `guid` = 340678;
UPDATE `creature_addon` SET `auras` = '80222' WHERE `guid` = 340693;
UPDATE `creature_addon` SET `auras` = '80222' WHERE `guid` = 340719;
UPDATE `creature_addon` SET `auras` = '80222' WHERE `guid` = 340732;
UPDATE `creature_addon` SET `auras` = '81710' WHERE `guid` = 340450;

UPDATE `creature_template_addon` SET `auras` = '80222' WHERE `entry` = 49661; -- Stonecore Bruiser
UPDATE `creature_template_addon` SET `auras` = '81710' WHERE `entry` = 49669; -- Unbound Earth Rager
UPDATE `creature_template_addon` SET `auras` = '85654' WHERE `entry` = 49624; -- High Priestess Azil, look only
UPDATE `creature_template_addon` SET `auras` = '81237' WHERE `entry` = 49642; -- Corborus, look only

UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 43662;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 43662 AND `source_type` = 0;
