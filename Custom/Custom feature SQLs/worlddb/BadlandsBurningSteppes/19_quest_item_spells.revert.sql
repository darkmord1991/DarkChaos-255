-- DarkChaos: Loch Modan / Badlands / Searing Gorge / Burning Steppes (map 753) fix 19 - REVERT of the quest item
-- spells SQL (2026-12-18).
-- Removes the rows 19_quest_item_spells.sql adds and puts AIName / KillCredit2 back. Before the fix none of these
-- rows existed, 48085 and 48111 had AIName '' and 48201 had KillCredit2 0. The spells stay in Spell.dbc; they
-- just do nothing again. Run alone, then restart the worldserver.

UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (48085, 48111) AND `AIName` = 'SmartAI';
UPDATE `creature_template` SET `KillCredit2` = 0 WHERE `entry` = 48201 AND `KillCredit2` = 48210;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 44262 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47462 AND `source_type` = 0 AND `id` IN (4, 5);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48085 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4808500 AND `source_type` = 9 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48111 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4309697 AND `source_type` = 0 AND `id` = 1;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 5 AND `SourceEntry` = 47462 AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (82799, 88547, 89477);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (82799, 86425, 88418, 89562, 89776);
