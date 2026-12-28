-- Beasts and dragonkin that could not be skinned (12-28)
--
-- 67 kinds (1647 spawns) on the maps 750, 751, 752 and 753 are skinnable in the original data, but had no skinning loot here.
-- They get the leather table that the other beasts of their map and level already use. Spiders, snails, birds and others that
-- the original data does not allow to be skinned stay as they are.
-- Active from the next server start. Undo: 06_skinning_revert.sql

-- Hyjal map, below level 100: Savage Leather
UPDATE `creature_template` SET `skinloot` = 360000 WHERE `skinloot` = 0 AND `entry` IN (
    3634350, 3635096, 3635245, 3636147, 3636304, 3637740, 3637741);
-- Hyjal map, level 100-114
UPDATE `creature_template` SET `skinloot` = 360001 WHERE `skinloot` = 0 AND `entry` IN (
    3639588, 3640819, 3646910, 3647263);
-- Hyjal map, from level 115
UPDATE `creature_template` SET `skinloot` = 360002 WHERE `skinloot` = 0 AND `entry` IN (
    3639348, 3639658, 3640340, 3640403, 3641614, 3650058);
-- Hyjal map, dragonkin: scales
UPDATE `creature_template` SET `skinloot` = 360003 WHERE `skinloot` = 0 AND `entry` IN (
    3636639, 3636640, 3640687, 3641029, 3641030, 3641031);
-- Eastern Kingdoms map, up to level 141: Exotic Leather
UPDATE `creature_template` SET `skinloot` = 360004 WHERE `skinloot` = 0 AND `entry` IN (
    4101512, 4139049, 4145335, 4145367, 4145750, 4146575, 4147204, 4148184, 4149249, 4151961);
-- Eastern Kingdoms map, level 142-150
UPDATE `creature_template` SET `skinloot` = 360005 WHERE `skinloot` = 0 AND `entry` IN (
    3644473, 3644474, 3644476, 3644482, 3644551, 4144110, 4148180);
-- Eastern Kingdoms map, from level 151
UPDATE `creature_template` SET `skinloot` = 360006 WHERE `skinloot` = 0 AND `entry` IN (
    3645450, 3645453, 3645664);
-- Eastern Kingdoms map, crocolisks and dragonkin: scales
UPDATE `creature_template` SET `skinloot` = 360007 WHERE `skinloot` = 0 AND `entry` IN (
    4145896, 4147010);
-- Uldum, Tanaris, Un'Goro and the zones up to level 179: Raw Beast Hide
UPDATE `creature_template` SET `skinloot` = 360079 WHERE `skinloot` = 0 AND `entry` IN (
    44573, 44694, 45202, 45204, 45859, 46859, 46860, 46861, 46871, 46915, 46916, 46917, 46938, 47190, 47283, 47720,
    47726, 47803, 51193, 51671, 51673);
-- From level 180: Stonehide Leather, Stormscale
UPDATE `creature_template` SET `skinloot` = 360091 WHERE `skinloot` = 0 AND `entry` IN (
    46141);
