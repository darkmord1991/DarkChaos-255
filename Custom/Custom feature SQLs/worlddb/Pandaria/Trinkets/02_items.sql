-- Pandaria: the effects of 35 items that are in the game without them.
-- 1. Six Jade Forest items (81661-81665, 86198): their spells are live since release 3, the item rows never got them (JadeForest/16_band_loot_items.sql
--    was not in that release's combined file).
-- 2. 29 trinkets of Jade Forest, Four Winds, Krasarang, Dread Wastes and the five-mans: spells of 01_spell_dbc.sql, which has to run first.
-- Left as plain stats: 82984 Jade Raccoon, 86529 Manipulator's Talisman, the second use of 88376. A row is only touched while it has no effect. Undo: 02_items_revert.sql
UPDATE `item_template` SET `spellid_1` = 118762, `spelltrigger_1` = 1 WHERE `entry` = 81661 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118763, `spelltrigger_1` = 1 WHERE `entry` = 81662 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118764, `spelltrigger_1` = 1 WHERE `entry` = 81663 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118765, `spelltrigger_1` = 1 WHERE `entry` = 81664 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118766, `spelltrigger_1` = 1 WHERE `entry` = 81665 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 126207, `spelltrigger_1` = 1 WHERE `entry` = 86198 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 117652, `spelltrigger_1` = 1 WHERE `entry` = 80773 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 117653, `spelltrigger_1` = 1 WHERE `entry` = 80774 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 117654, `spelltrigger_1` = 1 WHERE `entry` = 80775 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 117655, `spelltrigger_1` = 1 WHERE `entry` = 80776 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 117656, `spelltrigger_1` = 1 WHERE `entry` = 80777 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 117657, `spelltrigger_1` = 1 WHERE `entry` = 80778 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 117658, `spelltrigger_1` = 1 WHERE `entry` = 80779 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 117659, `spelltrigger_1` = 1 WHERE `entry` = 80780 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 117660, `spelltrigger_1` = 1 WHERE `entry` = 80781 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 117661, `spelltrigger_1` = 1 WHERE `entry` = 80782 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 126484, `spelltrigger_1` = 0, `spellcooldown_1` = 90000, `spellcategory_1` = 1141, `spellcategorycooldown_1` = 20000 WHERE `entry` = 81265 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 126468, `spelltrigger_1` = 1 WHERE `entry` = 81266 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 126490, `spelltrigger_1` = 1 WHERE `entry` = 81267 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 126519, `spelltrigger_1` = 0, `spellcooldown_1` = 120000, `spellcategory_1` = 1141, `spellcategorycooldown_1` = 20000 WHERE `entry` = 81268 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118621, `spelltrigger_1` = 1 WHERE `entry` = 81532 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118623, `spelltrigger_1` = 1 WHERE `entry` = 81534 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118624, `spelltrigger_1` = 1 WHERE `entry` = 81535 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118625, `spelltrigger_1` = 1 WHERE `entry` = 81536 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118881, `spelltrigger_1` = 1 WHERE `entry` = 81834 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118882, `spelltrigger_1` = 1 WHERE `entry` = 81835 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118883, `spelltrigger_1` = 1 WHERE `entry` = 81836 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118884, `spelltrigger_1` = 1 WHERE `entry` = 81837 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 118885, `spelltrigger_1` = 1 WHERE `entry` = 81838 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 126237, `spelltrigger_1` = 1 WHERE `entry` = 85181 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 128896, `spelltrigger_1` = 1 WHERE `entry` = 86525 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 128520, `spelltrigger_1` = 1, `spellid_2` = 127721, `spelltrigger_2` = 0, `spellcooldown_2` = 300000, `spellcategory_2` = 0, `spellcategorycooldown_2` = -1 WHERE `entry` = 88371 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 128522, `spelltrigger_1` = 1 WHERE `entry` = 88376 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 126478, `spelltrigger_1` = 0, `spellcooldown_1` = 150000, `spellcategory_1` = 1141, `spellcategorycooldown_1` = 20000 WHERE `entry` = 100951 AND `spellid_1` = 0;
UPDATE `item_template` SET `spellid_1` = 126270, `spelltrigger_1` = 0, `spellcooldown_1` = 120000, `spellcategory_1` = 1141, `spellcategorycooldown_1` = 20000 WHERE `entry` = 100963 AND `spellid_1` = 0;
-- 3. The Faded Forest buffs (1,864) were stronger than those of trinkets 48 item levels higher: 1.29 x the item's main stat, as the others
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1504 WHERE `ID` IN (118750,118751,118752,118753,118754) AND `EffectBasePoints_1` = 1864;

DELETE FROM `spell_proc` WHERE `SpellId` IN (117652,117653,117654,117655,117656,117657,117658,117659,117660,117661,118621,118623,118624,118625,118881,118882,118883,118884,118885,126237,126468,126490,128520,128522,128896);
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(117652,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(117653,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(117654,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(117655,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(117656,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(117657,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(117658,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(117659,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(117660,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(117661,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118621,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118623,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118624,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118625,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118881,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118882,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118883,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118884,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(118885,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(126237,0,0,0,0,0,0,0,2,0,0,0,0,0,55000,0),
(126468,0,0,0,0,0,0,2,2,0,0,0,0,0,55000,0),
(126490,0,0,0,0,0,0,0,2,2,0,0,0,0,85000,0),
(128520,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(128522,0,0,0,0,0,0,0,2,0,0,0,0,0,50000,0),
(128896,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0);
