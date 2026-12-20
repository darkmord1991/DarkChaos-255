-- Revert of Audit20261219 05_small_fixes.sql (values as they were on 2026-12-19).

UPDATE `smart_scripts` SET `action_param1` = 2010200, `action_param2` = 2010201
    WHERE `entryorguid` = 3720102 AND `source_type` = 0 AND `id` = 13;
UPDATE `smart_scripts` SET `action_param1` = 2010202, `action_param2` = 2010203
    WHERE `entryorguid` = 3720102 AND `source_type` = 0 AND `id` = 14;
UPDATE `smart_scripts` SET `action_param1` = 2010204, `action_param2` = 2010205
    WHERE `entryorguid` = 3720102 AND `source_type` = 0 AND `id` = 15;
UPDATE `smart_scripts` SET `action_param1` = 2010207, `action_param2` = 2010208
    WHERE `entryorguid` = 3720102 AND `source_type` = 0 AND `id` = 17;
UPDATE `smart_scripts` SET `action_param1` = 2010209, `action_param2` = 2010210
    WHERE `entryorguid` = 3720102 AND `source_type` = 0 AND `id` = 18;
UPDATE `smart_scripts` SET `action_param1` = 1917800, `action_param2` = 1917801
    WHERE `entryorguid` = 4119178 AND `source_type` = 0 AND `id` = 13;
UPDATE `smart_scripts` SET `action_param1` = 1917802, `action_param2` = 1917803
    WHERE `entryorguid` = 4119178 AND `source_type` = 0 AND `id` = 14;
UPDATE `smart_scripts` SET `action_param1` = 1917804, `action_param2` = 1917805
    WHERE `entryorguid` = 4119178 AND `source_type` = 0 AND `id` = 15;
UPDATE `smart_scripts` SET `action_param1` = 1917807, `action_param2` = 1917808
    WHERE `entryorguid` = 4119178 AND `source_type` = 0 AND `id` = 17;
UPDATE `smart_scripts` SET `action_param1` = 1917809, `action_param2` = 1917810
    WHERE `entryorguid` = 4119178 AND `source_type` = 0 AND `id` = 18;
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (
    411917800, 411917801, 411917802, 411917803, 411917804, 411917805, 411917807, 411917808, 411917809, 411917810);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` IN (3720102, 4119178) AND `SourceId` = 0;

DELETE FROM `creature_text` WHERE `CreatureID` = 4209117;

UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 4302749 AND `Item` = 24041 AND `GroupId` = 1;

UPDATE `creature_template` SET `lootid` = 0 WHERE `entry` = 48713;
DELETE FROM `creature_loot_template` WHERE `Entry` = 48713;
UPDATE `creature_template` SET `lootid` = 0 WHERE `entry` = 43513;
DELETE FROM `creature_loot_template` WHERE `Entry` = 43513;
UPDATE `creature_template` SET `lootid` = 0 WHERE `entry` = 44078;
DELETE FROM `creature_loot_template` WHERE `Entry` = 44078;

UPDATE `creature_template` SET `minlevel` = 18, `maxlevel` = 18 WHERE `entry` = 3734316;
UPDATE `creature` SET `id` = 38916 WHERE `id` = 4238916 AND `guid` IN (7688066, 7688068, 7688070, 7688074);
UPDATE `creature` SET `id` = 39077 WHERE `id` = 4239077 AND `guid` IN (7689031, 7689032);
