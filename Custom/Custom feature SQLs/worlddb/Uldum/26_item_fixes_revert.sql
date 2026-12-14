-- DarkChaos: revert of 26_item_fixes.sql (2026-12-13). Restores the values the live DB held before it.

UPDATE `item_template` SET `Flags` = 64, `spellid_1` = 73500 WHERE `entry` = 52340 AND `spellid_1` = 0;
DELETE FROM `item_loot_template` WHERE `Entry` = 52340 AND `Item` = 62791;

UPDATE `item_template` SET `spellid_1` = 80166 WHERE `entry` = 59029 AND `spellid_1` = 920005;

DELETE FROM `npc_vendor` WHERE `entry` IN (49702, 50460) AND `item` = 68660;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(49702, 9, 68660, 0, 0, 989, 15595),
(50460, 9, 68660, 0, 0, 989, 15595);
UPDATE `item_template` SET `GemProperties` = 1854 WHERE `entry` = 68660 AND `GemProperties` = 0;
