-- Crescent Grove (map 823): weaker swings of the bosses
--
-- The damage was set for level 96. At level 130 (heroic, Mythic, keys) a boss swung for 47,000 to 69,000, Master Raxxieth for up to
-- 104,000 in Mythic (before armour), against about 75,000 health of a tank: more than a boss of the raid Timbermaw Hold.
-- 24 of 25 key runs failed; in the last one all 12 deaths came from A'lathea. Bosses go from 12 to 5, Raxxieth from 15 to 6, the
-- two elders from 8 to 4. That is about 20,000 to 29,000 per swing at level 130, still two to three times Stonecore's bosses.
-- Normal mode gets easier by the same share. After a new run of 05_templates.sql run this file again.
-- Can be run again. Works from the next server start. Undo: 25_boss_swings_undo.sql.

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` IN (4020001, 4020002, 4020005, 4020006);
UPDATE `creature_template` SET `DamageModifier` = 6 WHERE `entry` = 4020007;
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` IN (4020003, 4020004);
