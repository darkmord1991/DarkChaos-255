-- DarkChaos professions: fixes for the two load warnings of the phase 2-3.4 SQL (2026-12-05)
-- Apply to acore_world after every earlier Professions255 file, then restart the worldserver.
-- Re-running gives the same result. No DBC, client patch or WDB change: the server already used the
-- Item.dbc values below, and only the database rows were out of step.
-- The generators make the same rows now (gen_recipes / gen_enhancements: template fields from the Item.dbc
-- row; gen_gathering: reference ranges as extra rolls), so a regenerated forward file needs no fix.

-- 1. item_template fields that ObjectMgr::LoadItemTemplates compares with Item.dbc. These items were cloned
--    from a WotLK template and kept its sheath or SoundOverrideSubclass; the server logged each one and kept
--    the Item.dbc value. 52255 Bold Chimera's Eye; 52723 Runed Elementium Rod, 65358 Elementium Rod;
--    62251 Runescroll of Fortitude II, 63305 Scroll of Intellect IX; 62289 / 62290 Cata feasts.
UPDATE `item_template` SET `SoundOverrideSubclass` = -1 WHERE `entry` = 52255;
UPDATE `item_template` SET `sheath` = 0 WHERE `entry` IN (52723, 62251, 63305, 65358);
UPDATE `item_template` SET `SoundOverrideSubclass` = 0 WHERE `entry` IN (62289, 62290);

-- 2. Prospecting of Obsidium (53038), Elementium (52185) and Pyrite (52183). A reference row rolls its
--    reference MaxCount times and ignores MinCount, so "1-2 uncommon gems" always gave 2 (Pyrite "2-3" gave 3).
--    As in stock Adamantite (23425: reference 13001 at 100% and again at 15%), the range is now a guaranteed
--    roll plus a 50% extra roll under its own Item key: 1.5 uncommon gems per prospect on average (Pyrite
--    2.5). Rare gems unchanged.
DELETE FROM `prospecting_loot_template` WHERE `Entry` IN (52183, 52185, 53038);
INSERT INTO `prospecting_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(53038, 752240, 752240, 100.0, 0, 1, 0, 1, 1, 'uncommon Cata gem'),
(53038, 1, 752240, 50.0, 0, 1, 0, 1, 1, 'uncommon Cata gem, extra roll'),
(53038, 752241, 752241, 8.0, 0, 1, 0, 1, 1, 'rare Cata gem'),
(52185, 752240, 752240, 100.0, 0, 1, 0, 1, 1, 'uncommon Cata gem'),
(52185, 1, 752240, 50.0, 0, 1, 0, 1, 1, 'uncommon Cata gem, extra roll'),
(52185, 752241, 752241, 16.0, 0, 1, 0, 1, 1, 'rare Cata gem'),
(52183, 752240, 752240, 100.0, 0, 1, 0, 2, 2, 'uncommon Cata gem'),
(52183, 1, 752240, 50.0, 0, 1, 0, 1, 1, 'uncommon Cata gem, extra roll'),
(52183, 752241, 752241, 30.0, 0, 1, 0, 1, 1, 'rare Cata gem'),
(52183, 52327, 0, 100.0, 0, 1, 0, 1, 2, 'Volatile Earth');
