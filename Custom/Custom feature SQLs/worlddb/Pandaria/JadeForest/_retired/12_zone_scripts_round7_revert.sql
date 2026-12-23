-- DarkChaos: revert of 12_zone_scripts_round7.sql (Pandaria zone scripts round 7, The Jade Forest).
-- Puts back the values JadeForest/02-11 write. Re-runnable. Restart the worldserver after it. Run
-- 13_zone_scripts_round7_spellclick_revert.sql with it.
--
-- What it reverts: Data0 of the gameobject 209615; the npcflag of 55378; the npcflag and AIName of 55380; the AIName
-- of 55283; the AIName and Data10 of the gameobjects 209885, 209888, 209889 and 209890; the npcflag and AIName of the
-- Playful Serpents 56850-56853; the smart_scripts rows of 55283, 55380, 56850-56853, 209885, 209888, 209889 and
-- 209890; the creature 3871001 (55380); the loot row 56441 / 79875.
--
-- What it leaves (trimmed 2026-12-21 CET): the ScriptNames of 54894, 56434, 56485, 56467, 63217 and 63307, and the
-- spell_script_names rows 104737 and 105583. Since round 7 of the generator, JadeForest/02_templates.sql and
-- 08_smartai.sql write them from tools/data/ported_scripts.json, so reverting 12 must not remove them.

UPDATE `gameobject_template` SET `Data0` = 1818 WHERE `entry` = 209615;
UPDATE `creature_template` SET `npcflag` = 0 WHERE `entry` = 55378;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 55380;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 55283;
UPDATE `gameobject_template` SET `AIName` = '', `Data10` = 106063 WHERE `entry` = 209885;
UPDATE `gameobject_template` SET `AIName` = '', `Data10` = 106064 WHERE `entry` = 209888;
UPDATE `gameobject_template` SET `AIName` = '', `Data10` = 106065 WHERE `entry` = 209889;
UPDATE `gameobject_template` SET `AIName` = '', `Data10` = 106066 WHERE `entry` = 209890;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` IN (56850, 56851, 56852, 56853);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (55283, 55380, 56850, 56851, 56852, 56853);
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND `entryorguid` IN (209885, 209888, 209889, 209890);
DELETE FROM `creature` WHERE `guid` = 3871001 AND `id` = 55380;
DELETE FROM `creature_loot_template` WHERE `Entry` = 56441 AND `Item` = 79875;
