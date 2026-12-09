-- DarkChaos: follow-up for the three 2026-11-14 quest ports that were applied late (written 2026-11-29)
--
-- Apply AFTER these three, in this order (all in Custom/Custom feature SQLs/worlddb/HyjalCata/):
--   1. rev_1794662427930924200  map 750 Winterspring / Hyjal port
--   2. rev_1794662456589305400  map 751 Eastern Plaguelands port
--   3. rev_1794662597564234900  map 751 Horde Silverpine port
-- Do NOT re-run rev_1794668561596110200: its part 1 is absolute and would put 42 EPL mob templates back to their
-- 11-14 modifiers, undoing the 11-15 retune (255balance/rev_1794755939491430800). Re-running
-- rev_1794668493771012400 is harmless but not needed. Section A does what both re-runs were for.
-- Every statement is absolute or guarded on the value the ports write: a second run changes nothing, and a run
-- before the ports changes nothing either. Apply to acore_world, then restart the worldserver.
--
-- A. Required
--   A1  Kel'Theril chain 28534 -> 28518 -> 28535 (as Cata). rev_1794668493771012400 set it on 11-14, when 28534
--       and 28535 did not exist yet; the 750 port creates them with its old shortcut 28534 -> 28535.
--   A2  Breadcrumb 751390 The Forsaken Front gets its turn-in, the Forsaken Front Sylvanas 4145617. The template
--       comes from the Silverpine port; rev_1794668561596110200 skipped the row because it was missing then.
--   A3  The 11-15 retune for the 15 normal EPL templates the EPL port relevels to 152-154. The retune scaled
--       every rank-0 map-751 mob by its 5-level bucket; at 150-154 that is health x0.745, damage x0.691. The port
--       writes untuned values, while its rev_1794668561596110200 neighbours of the same level are tuned
--       (153-154 normal: 0.678397 / 0.547963). Lord Raymond George becomes a rare and stays outside the retune.
--       dc_balance_mob_tune_backup already holds their pre-retune level-158 values (within 0.1% of the port's).
--
-- B. Optional: newer rules applied to rows the ports create. Delete this section to keep the ports' values.
--   B1  The same retune for the four new Silverpine mobs (bucket 135: health x0.560, damage x0.794). Untuned,
--       Ambermill Witchalok / Warder / Magister and 7th Legion Scout have 79% more health and 26% more damage
--       than every rank-0 Silverpine neighbour of their level. Their untuned values go into
--       dc_balance_mob_tune_backup first, so a re-run of the retune file does not tune them a second time.
--   B2  Winterspring MinLevel = minlevel of the highest kill target - 3, the rule of
--       HyjalCata/rev_1795543619483351800 (11-24), for the four quests the 750 port sets to 104:
--       28638 (Winterspring Owl 110), 28513 (Suffering Highborne 110), 28842 (Umbranse 110) -> 107,
--       28745 (Winterspring Screecher 112) -> 109.
--   B3  28524 Delivery for Donova: the port drops its start item 64446 (no item_template / Item.dbc row) but keeps
--       it as RequiredItemId1; the core logs an error at every start and zeroes the count anyway.

-- A1. Kel'Theril chain
UPDATE `quest_template` SET `RewardNextQuest` = 28518 WHERE `ID` = 28534;
UPDATE `quest_template_addon` SET `PrevQuestID` = 28518 WHERE `ID` = 28535;

-- A2. 751390 turn-in (no row while the template is missing)
DELETE FROM `creature_questender` WHERE `id` = 4145617 AND `quest` = 751390;
INSERT INTO `creature_questender` (`id`, `quest`)
SELECT 4145617, 751390 FROM `creature_template` WHERE `entry` = 4145617;

-- A3. 11-15 retune, bucket 150, on the EPL port's untuned values (guard: its level and modifiers)
UPDATE `creature_template` SET `HealthModifier` = 0.678397, `DamageModifier` = 0.547963
WHERE `entry` IN (3608519, 3608520, 3608531, 3608532, 3608538, 3608541, 3608542, 3608543, 3608545)
  AND `minlevel` = 153 AND `HealthModifier` BETWEEN 0.9105 AND 0.9107
  AND `DamageModifier` BETWEEN 0.7929 AND 0.7931;
UPDATE `creature_template` SET `HealthModifier` = 0.678397, `DamageModifier` = 0.537598
WHERE `entry` IN (3608525, 3608548)
  AND `minlevel` = 153 AND `HealthModifier` BETWEEN 0.9105 AND 0.9107
  AND `DamageModifier` BETWEEN 0.7779 AND 0.7781;
UPDATE `creature_template` SET `HealthModifier` = 0.846693, `DamageModifier` = 0.53974
WHERE `entry` IN (3608526, 3608528, 3608551)
  AND `minlevel` = 153 AND `HealthModifier` BETWEEN 1.1364 AND 1.1366
  AND `DamageModifier` BETWEEN 0.781 AND 0.7812;
UPDATE `creature_template` SET `HealthModifier` = 0.678248, `DamageModifier` = 0.547203
WHERE `entry` = 3608529
  AND `minlevel` = 152 AND `HealthModifier` BETWEEN 0.9103 AND 0.9105
  AND `DamageModifier` BETWEEN 0.7918 AND 0.792;

-- B1. 11-15 retune, bucket 135, for the Silverpine port's new mobs (backup first, untuned values only)
DELETE FROM `dc_balance_mob_tune_backup` WHERE `entry` = 0;
INSERT IGNORE INTO `dc_balance_mob_tune_backup` (`entry`, `HealthModifier`, `DamageModifier`)
SELECT `entry`, `HealthModifier`, `DamageModifier` FROM `creature_template`
WHERE `entry` IN (4101889, 4101913, 4101914, 4145883) AND `HealthModifier` BETWEEN 0.9076 AND 0.908;
UPDATE `creature_template` SET `HealthModifier` = 0.508312, `DamageModifier` = 0.60209
WHERE `entry` IN (4101889, 4101914)
  AND `minlevel` = 136 AND `HealthModifier` BETWEEN 0.9076 AND 0.9078
  AND `DamageModifier` BETWEEN 0.7582 AND 0.7584;
UPDATE `creature_template` SET `HealthModifier` = 0.508312, `DamageModifier` = 0.612571
WHERE `entry` = 4101913
  AND `minlevel` = 136 AND `HealthModifier` BETWEEN 0.9076 AND 0.9078
  AND `DamageModifier` BETWEEN 0.7714 AND 0.7716;
UPDATE `creature_template` SET `HealthModifier` = 0.508424, `DamageModifier` = 0.613762
WHERE `entry` = 4145883
  AND `minlevel` = 137 AND `HealthModifier` BETWEEN 0.9078 AND 0.908
  AND `DamageModifier` BETWEEN 0.7729 AND 0.7731;

-- B2. Winterspring MinLevel, 3 below the highest kill target (only where the port's 104 still stands)
UPDATE `quest_template` SET `MinLevel` = 107 WHERE `ID` IN (28513, 28638, 28842) AND `MinLevel` = 104;
UPDATE `quest_template` SET `MinLevel` = 109 WHERE `ID` = 28745 AND `MinLevel` = 104;

-- B3. 28524: no required item that does not exist
UPDATE `quest_template` SET `RequiredItemId1` = 0, `RequiredItemCount1` = 0
WHERE `ID` = 28524 AND `RequiredItemId1` = 64446;

-- Verify after apply + restart (expected values in brackets):
--   SELECT `RewardNextQuest` FROM `quest_template` WHERE `ID` = 28534;                              [28518]
--   SELECT `PrevQuestID` FROM `quest_template_addon` WHERE `ID` = 28535;                            [28518]
--   SELECT COUNT(*) FROM `creature_questender` WHERE `quest` = 751390 AND `id` = 4145617;           [1]
--   SELECT COUNT(*) FROM `creature_template` WHERE `entry` IN (3608519, 3608520, 3608525, 3608526,
--     3608528, 3608529, 3608531, 3608532, 3608538, 3608541, 3608542, 3608543, 3608545, 3608548, 3608551)
--     AND `HealthModifier` > 0.85;                                                                 [0]
--   SELECT COUNT(*) FROM `creature` WHERE `guid` BETWEEN 9030000 AND 9030010;                       [11]
--   SELECT COUNT(*) FROM `gameobject` WHERE `guid` BETWEEN 9032000 AND 9032002;                     [3]
--   SELECT COUNT(*) FROM `creature` WHERE `guid` BETWEEN 9034000 AND 9034066;                       [55]
