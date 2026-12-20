-- Throne of the Four Winds (map 754): the Heart of Wind chest holds Al'Akir's loot
--
-- In Cata Al'Akir's death summons the Heart of Wind (spell 95386 -> GO 207891 / 207892 / 207893 / 207894 for
-- 10N / 25N / 10H / 25H) and the loot is the chest's. 95386 is not in this client: boss_alakir summons the chest for
-- the difficulty itself (needs the worldserver built with that change). Until then, applying this file leaves the
-- kill without loot: apply it together with that build.
--   * gameobject_template: Cata's rows (type 3, lock 57, consumable) with this client's G_JewelBlue display 2770
--     (Cata's 10401 is g_jewelblue_centered, which 3.3.5 does not have), size 2 instead of 5 for that model, the
--     looted event -1 dropped and group loot rules (Data15) on for all four.
--   * gameobject_loot_template 35876 / 36330 / 35880 / 36328 (Cata's chest loot ids): one reference row each
--     (34412 normal, 34413 heroic; 2 rolls on 10-man, 9 on 25-man) plus 300637 Reins of the Drake of the South
--     Wind (11_) at Cata's 0.5 % / 0.7 % in group 1. The references stay references: 15_raid_band_loot.sql puts
--     the T11 helm / shoulder pieces into 34412 / 34413.
--   * Al'Akir's corpse (46753 / 50203 / 50217 / 50231) loses those rows and its lootid, so nothing drops twice. 06_,
--     11_ and 03_ put them back when re-run: re-run this file after them.
-- Undo: 14_heart_of_wind_chest_revert.sql.

DELETE FROM `gameobject_template` WHERE `entry` IN (207891,207892,207893,207894);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`,
    `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`,
    `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`,
    `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(207891, 3, 2770, 'Heart of Wind', '', '', '', 2, 57, 35876, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(207892, 3, 2770, 'Heart of Wind', '', '', '', 2, 57, 36330, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(207893, 3, 2770, 'Heart of Wind', '', '', '', 2, 57, 35880, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0, '', '', 0),
(207894, 3, 2770, 'Heart of Wind', '', '', '', 2, 57, 36328, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0, '', '', 0);

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (207891,207892,207893,207894);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`,
    `artkit2`, `artkit3`) VALUES
(207891, 94, 0, 0, 0, 0, 0, 0, 0),
(207892, 94, 0, 0, 0, 0, 0, 0, 0),
(207893, 94, 0, 0, 0, 0, 0, 0, 0),
(207894, 94, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (35876,36330,35880,36328);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(35876, 1, 34412, 100, 0, 1, 0, 2, 2, 'Heart of Wind (10) - Al''Akir normal loot (ref 34412)'),
(35876, 300637, 0, 0.5, 0, 1, 1, 1, 1, 'Heart of Wind (10) - Reins of the Drake of the South Wind'),
(36330, 1, 34412, 100, 0, 1, 0, 9, 9, 'Heart of Wind (25) - Al''Akir normal loot (ref 34412)'),
(36330, 300637, 0, 0.5, 0, 1, 1, 1, 1, 'Heart of Wind (25) - Reins of the Drake of the South Wind'),
(35880, 1, 34413, 100, 0, 1, 0, 2, 2, 'Heart of Wind (10 heroic) - Al''Akir heroic loot (ref 34413)'),
(35880, 300637, 0, 0.7, 0, 1, 1, 1, 1, 'Heart of Wind (10 heroic) - Reins of the Drake of the South Wind'),
(36328, 1, 34413, 100, 0, 1, 0, 9, 9, 'Heart of Wind (25 heroic) - Al''Akir heroic loot (ref 34413)'),
(36328, 300637, 0, 0.7, 0, 1, 1, 1, 1, 'Heart of Wind (25 heroic) - Reins of the Drake of the South Wind');

DELETE FROM `creature_loot_template` WHERE `Entry` IN (46753,50203,50217,50231);
UPDATE `creature_template` SET `lootid` = 0 WHERE `entry` IN (46753,50203,50217,50231);
