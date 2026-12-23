-- Undo of 03_quest_items.sql

DELETE FROM `creature_loot_template` WHERE (`Item` = 45071 AND `Entry` IN (3603928)) OR (`Item` = 46392 AND `Entry` IN (3703816, 3603816)) OR (`Item` = 46695 AND `Entry` IN (3734398)) OR (`Item` = 49068 AND `Entry` IN (3606375, 3606377)) OR (`Item` = 55210 AND `Entry` IN (3641084)) OR (`Item` = 58120 AND `Entry` IN (4142689)) OR (`Item` = 60760 AND `Entry` IN (3601824)) OR (`Item` = 60761 AND `Entry` IN (3601822)) OR (`Item` = 60763 AND `Entry` IN (3601817)) OR (`Item` = 61372 AND `Entry` IN (3608524, 3608523)) OR (`Item` = 63695 AND `Entry` IN (3709462)) OR (`Item` = 64662 AND `Entry` IN (3649233, 3749233));
UPDATE `creature_template` SET `lootid` = 0 WHERE `entry` IN (3649233, 3749233);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (3633347, 3633348, 3636756, 3734306, 4142689, 4142857, 3645650, 3645655, 3645657, 4147203, 4153526);
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~16777216 WHERE `entry` IN (3633347, 3633348, 3636756, 3734306, 4142689, 4142857, 3645650, 3645655, 3645657, 4147203, 4153526);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3633347, 3633348, 3636756, 4142689, 4142857, 3645650, 3645655, 3645657, 4147203);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` IN (3633347, 3633348, 3636756, 3734306, 4142689, 4142857, 3645650, 3645655, 3645657, 4147203, 4153526);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` = 3633347 AND `id` IN (0)) OR (`entryorguid` = 3633348 AND `id` IN (0)) OR (`entryorguid` = 3636756 AND `id` IN (0, 1)) OR (`entryorguid` = 3734306 AND `id` IN (2, 3, 4)) OR (`entryorguid` = 4142689 AND `id` IN (0, 1)) OR (`entryorguid` = 4142857 AND `id` IN (0, 1)) OR (`entryorguid` = 3645650 AND `id` IN (0, 1)) OR (`entryorguid` = 3645655 AND `id` IN (0, 1)) OR (`entryorguid` = 3645657 AND `id` IN (0, 1)) OR (`entryorguid` = 4147203 AND `id` IN (0, 1)) OR (`entryorguid` = 4153526 AND `id` IN (1, 2)) OR (`entryorguid` = 3601815 AND `id` IN (2)));
DELETE FROM `gameobject` WHERE `guid` BETWEEN 16575601 AND 16575623 AND `id` IN (194349, 194549, 194566, 195602, 205060);
DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (194349, 194549, 194566, 195602, 205060) OR (`Item` = 49207 AND `Entry` IN (9819, 9820, 9676));
DELETE FROM `gameobject_template` WHERE `entry` IN (194349, 194549, 194566, 195602, 205060);
DELETE FROM `creature` WHERE `guid` IN (16751401, 16751402) AND `id` IN (3734398, 3641084);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3734398, 3641084);
DELETE FROM `creature_template` WHERE `entry` IN (3734398, 3641084);
