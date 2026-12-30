-- Deepholm (map 646): 165 living enemies are no longer marked as dead bodies
--
-- Twilight Soulreaper (42916, 87), Stone Trogg Geomancer (43234, 14), Needlerock Rider (43250, 25) and Needlerock Mystic (43995, 39) could not be
-- selected or hit. The Stone March (26829) needs 15 Soulreapers, so the way to the third pillar fragment was closed.
-- Run it together with 50.
-- Can be run again. Works from the next server start. Undo: 51_living_and_dead_revert.sql.

UPDATE `creature_template` SET `unit_flags` = 32768, `unit_flags2` = `unit_flags2` & ~1, `dynamicflags` = 0
WHERE `entry` IN (42916, 43234, 43250, 43995);
-- The balance passes skipped them: they would hit 5 to 6 times as hard as their neighbours and carry no money. Values of
-- 44680, 44619 and 47184 (same level and class).
UPDATE `creature_template` SET `HealthModifier` = 0.994018, `DamageModifier` = 0.865697, `mingold` = 12600, `maxgold` = 22680 WHERE `entry` = 42916;
UPDATE `creature_template` SET `HealthModifier` = 1.29958, `DamageModifier` = 0.924196, `mingold` = 12400, `maxgold` = 22320 WHERE `entry` IN (43234, 43250);
UPDATE `creature_template` SET `HealthModifier` = 1.24095, `DamageModifier` = 0.866025, `mingold` = 12600, `maxgold` = 22680 WHERE `entry` = 43995;
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` IN (42916, 43228, 43234, 43250, 43995, 44886) AND `auras` = '29266';
UPDATE `creature_template_addon` SET `auras` = '83004' WHERE `entry` = 44885 AND `auras` = '83004 29266';

-- 33 others of them are really bodies on the ground. They stay dead.
UPDATE `creature` SET `dynamicflags` = 32 WHERE `map` = 646 AND `id` = 42916 AND `unit_flags` = 536904448;
UPDATE `creature` SET `dynamicflags` = 32 WHERE `map` = 646 AND `id` IN (43250, 43995) AND `unit_flags` = 570458880;
DELETE FROM `creature_addon` WHERE `guid` = 9805229;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`)
VALUES (9805229, 0, 0, 0, 0, 0, 0, '29266');
UPDATE `creature_addon` a JOIN `creature` c ON c.`guid` = a.`guid` SET a.`bytes1` = (a.`bytes1` & ~255) | 7
WHERE c.`map` = 646 AND ((c.`id` = 42916 AND c.`unit_flags` = 536904448) OR (c.`id` IN (43250, 43995) AND c.`unit_flags` = 570458880));
