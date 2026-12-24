-- Broken Isles: small faults from the log of the second start (2026-12-24 14:47 CET), found by ".dca maptest on 1220".
-- For acore_world; needs the release. Active after a restart. A second run changes nothing.

-- 1. Two creatures ask the attacker to speak a text that no source has.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `id` = 2 AND `event_type` = 4 AND `action_type` = 1
    AND `entryorguid` IN (95866, 108283);

-- 2. Object types above 35 (garrison orders, treasure of a kind that 3.3.5 does not know) are never created.
DELETE g FROM `gameobject` g JOIN `gameobject_template` t ON t.`entry` = g.`id`
    WHERE t.`type` > 35 AND g.`map` IN (1220, 1677) AND g.`guid` BETWEEN 5715950 AND 6900000;

-- 3. Gilnean Feralheart: the cat form (spell 48629) brings aura 3025 by itself, the list named it once more.
UPDATE `creature_addon` a JOIN `creature` c ON c.`guid` = a.`guid`
    SET a.`auras` = REPLACE(a.`auras`, '203864 3025 48629', '203864 48629')
    WHERE c.`id` = 102877 AND a.`auras` LIKE '%203864 3025 48629%';

-- 4. The look that aura 192257 gives: an invisible stalker. Without the template every use logs "unknown creature id = 97462".
DROP TEMPORARY TABLE IF EXISTS `dc_tmp_stalker`;
CREATE TEMPORARY TABLE `dc_tmp_stalker` SELECT * FROM `creature_template` WHERE `entry` = 113939;
UPDATE `dc_tmp_stalker` SET `entry` = 97462, `name` = 'Invisible Stalker', `subname` = NULL, `minlevel` = 1, `maxlevel` = 1,
    `lootid` = 0, `AIName` = '', `ScriptName` = '';
DELETE FROM `creature_template` WHERE `entry` = 97462;
INSERT INTO `creature_template` SELECT * FROM `dc_tmp_stalker`;
DROP TEMPORARY TABLE `dc_tmp_stalker`;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97462;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(97462, 0, 1126, 1, 1);
