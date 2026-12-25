-- Undo of 2026_12_24_01_professions_rank14.sql
-- For the database acore_world. Only the rows that differ from the live tables of 2026-12-24 17:58 CET. Can be run again.
-- Only as long as nobody changed the same rows later.

SET NAMES utf8mb4 COLLATE utf8mb4_unicode_ci;

-- creature: 2 rows, 0 of them stay
DELETE FROM `creature` WHERE `guid` IN (9010600, 9010601) AND `id` IN (360062, 360063);

-- creature_default_trainer: 13 rows, 0 of them stay
DELETE FROM `creature_default_trainer` WHERE `CreatureId` IN (92242, 92243, 92264, 93691, 98017, 98135, 98720, 98721, 98791, 98948, 98964, 98969, 99903);

-- creature_loot_template: 2877 rows, 1032 of them stay
DELETE FROM `creature_loot_template` WHERE `Entry` = 86535 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 88084 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 88086 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 88087 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 88089 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 88090 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 88094 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 88099 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 88100 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 88101 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 88855 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 88888 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89014 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89024 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89025 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89050 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89053 AND (`Item`, `Reference`, `GroupId`) IN ((123918, 0, 0), (171828, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89097 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89101 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89283 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89284 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89288 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89350 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89385 AND (`Item`, `Reference`, `GroupId`) IN ((124113, 0, 0), (124117, 0, 0), (172089, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89386 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (124118, 0, 0), (124120, 0, 0), (172052, 0, 0), (172053, 0, 0), (172092, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89391 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89393 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89650 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89652 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89653 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89696 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89801 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89802 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89803 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89811 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89816 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89829 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89846 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89865 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89884 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 89891 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90057 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90109 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90134 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90164 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90217 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90313 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90318 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90377 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90379 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90380 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90389 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90390 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90480 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90616 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90621 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90661 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90662 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90663 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90734 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90747 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90803 AND (`Item`, `Reference`, `GroupId`) IN ((123919, 0, 0), (171828, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90899 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90901 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90902 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90903 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 90985 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91044 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91045 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91069 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91100 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91118 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91121 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91122 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91128 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91130 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91157 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91184 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91202 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91204 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (124437, 0, 0), (172053, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91205 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91240 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91244 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91265 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91269 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124121, 0, 0), (172054, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91288 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91318 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91414 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91417 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (124437, 0, 0), (172053, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91423 AND (`Item`, `Reference`, `GroupId`) IN ((124113, 0, 0), (124117, 0, 0), (172089, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91459 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91460 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91468 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91486 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91517 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91535 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91563 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91566 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91569 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91571 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (124437, 0, 0), (172052, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91579 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91581 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91598 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91693 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91715 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91717 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91737 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91759 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91795 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91799 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91800 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91803 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91824 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91860 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91892 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91893 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91894 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91895 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91920 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91954 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 91956 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92117 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92180 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92224 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92321 AND (`Item`, `Reference`, `GroupId`) IN ((124102, 0, 0), (170554, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92335 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92415 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92419 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92590 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92591 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92604 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92609 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92611 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92613 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92626 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92633 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92634 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92685 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92707 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92764 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92788 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92789 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92802 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92918 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92951 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92954 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92956 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92963 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92966 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92971 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 92989 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93021 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93031 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93066 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93070 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93071 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93095 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93111 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93166 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93205 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93313 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93314 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93316 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93318 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93319 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93327 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93328 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124118, 0, 0), (172053, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93329 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93330 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124118, 0, 0), (172053, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93333 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93371 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93401 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93513 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93577 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93578 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93584 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (124437, 0, 0), (172053, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93612 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93622 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93654 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93679 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93714 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93856 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93860 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 93987 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94006 AND (`Item`, `Reference`, `GroupId`) IN ((172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94046 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94051 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94085 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94097 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94098 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94149 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94151 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94152 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124119, 0, 0), (124437, 0, 0), (172053, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94153 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124119, 0, 0), (124437, 0, 0), (172053, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94180 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94196 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124119, 0, 0), (172053, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94198 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124119, 0, 0), (172053, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94207 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94208 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94238 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94261 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94282 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94337 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94338 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94347 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94366 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94386 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124119, 0, 0), (172053, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94413 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94414 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94507 AND (`Item`, `Reference`, `GroupId`) IN ((123918, 0, 0), (171828, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94614 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94624 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94687 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172092, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94691 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172092, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94694 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94825 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94856 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94974 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94983 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94984 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 94986 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95013 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95073 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95083 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95123 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95138 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95152 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95153 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95174 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95194 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95195 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95196 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95221 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95247 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95265 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95266 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95268 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95270 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (124437, 0, 0), (172053, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95277 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95290 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95310 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (124437, 0, 0), (172053, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95311 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (124119, 0, 0), (124437, 0, 0), (172053, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95318 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95319 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95320 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95399 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95430 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95693 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95726 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95727 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95753 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95762 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124121, 0, 0), (172054, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95780 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95787 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95866 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95872 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95881 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95916 AND (`Item`, `Reference`, `GroupId`) IN ((123918, 0, 0), (171828, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95935 AND (`Item`, `Reference`, `GroupId`) IN ((124109, 0, 0), (124437, 0, 0), (173036, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95937 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 95951 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96021 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96121 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96124 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96129 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96135 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96146 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96215 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96229 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96236 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96265 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96266 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96267 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96268 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96287 AND (`Item`, `Reference`, `GroupId`) IN ((172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96307 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96410 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96423 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96590 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96591 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96621 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96690 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96691 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96774 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96800 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96853 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96878 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96928 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 96986 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97030 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97064 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97091 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97093 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97103 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97124 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97184 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97203 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97326 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97345 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97449 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97454 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97494 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97504 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97516 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97546 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97661 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97755 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97793 AND (`Item`, `Reference`, `GroupId`) IN ((124109, 0, 0), (173036, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97809 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97812 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97813 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97828 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97890 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97895 AND (`Item`, `Reference`, `GroupId`) IN ((172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97919 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97920 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97926 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97928 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97957 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97976 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 97999 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98003 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98014 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98016 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98018 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98141 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98188 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98189 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98268 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98273 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98306 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98356 AND (`Item`, `Reference`, `GroupId`) IN ((172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98411 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98412 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (124437, 0, 0), (172053, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98421 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98498 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98500 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98501 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98502 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98503 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98555 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98653 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98743 AND (`Item`, `Reference`, `GroupId`) IN ((172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98805 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98808 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98884 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (124437, 0, 0), (172053, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98890 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98955 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98957 AND (`Item`, `Reference`, `GroupId`) IN ((123918, 0, 0), (171828, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 98979 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99070 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99075 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99122 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99213 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99223 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99224 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99267 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99304 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99379 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99481 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99485 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99504 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99571 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99581 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99585 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99588 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99589 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99593 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99598 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99610 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99636 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99647 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99720 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99749 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99755 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99762 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99764 AND (`Item`, `Reference`, `GroupId`) IN ((123919, 0, 0), (171828, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99765 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99770 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99779 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172053, 0, 0), (172092, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99791 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 99792 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100014 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100019 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100047 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100058 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100100 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100237 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100409 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100411 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100430 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100433 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100435 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100439 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100446 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100496 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124118, 0, 0), (124121, 0, 0), (172053, 0, 0), (172054, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100595 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100778 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (124437, 0, 0), (172052, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100780 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100838 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100864 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100888 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100889 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100890 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100891 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100947 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100948 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100949 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100950 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100998 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 100999 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101077 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101110 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101554 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101580 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101644 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101645 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101682 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101683 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101684 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101685 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101686 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101688 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101700 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101783 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101784 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101785 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101793 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101794 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101808 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101812 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101813 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101821 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101823 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101825 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101832 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101833 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101868 AND (`Item`, `Reference`, `GroupId`) IN ((123919, 0, 0), (171828, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101870 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101878 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 101967 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102016 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102038 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102059 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102088 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102106 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172053, 0, 0), (172092, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102107 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102123 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102166 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102204 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102218 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102242 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102243 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (124437, 0, 0), (172052, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102274 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102283 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102284 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102297 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102303 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102513 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102515 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102516 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102551 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102575 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102591 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102622 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102623 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102660 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102670 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102685 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102729 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102738 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102739 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102741 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102747 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102748 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (124437, 0, 0), (172052, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102819 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102828 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102840 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102841 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102844 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102862 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102864 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102865 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102866 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102867 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102868 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102869 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102871 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102872 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102873 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102874 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102875 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102876 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102877 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102878 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102886 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102898 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102913 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102960 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 102969 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (124437, 0, 0), (172052, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103067 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103089 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103090 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103162 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103180 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103183 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103208 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103210 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103215 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103218 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103222 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103223 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103245 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103307 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103326 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (124437, 0, 0), (172052, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103446 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103449 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103453 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103514 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103527 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103540 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124121, 0, 0), (172054, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103575 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103592 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103616 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103631 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103639 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103653 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103729 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103785 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103805 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103807 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103808 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103827 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103841 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103851 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (172052, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103876 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103886 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103972 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 103975 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104147 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104220 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104224 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104226 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104294 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104323 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (124437, 0, 0), (172053, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104328 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104344 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104359 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104404 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (124437, 0, 0), (172052, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104454 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104459 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104519 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104521 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104522 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104523 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104576 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172092, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104638 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104844 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 104845 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105104 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105216 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105292 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105360 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105361 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105362 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105372 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105486 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105525 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105526 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105554 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105613 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105623 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105625 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105632 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105640 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105644 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124121, 0, 0), (172054, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105646 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105654 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105655 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105656 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105685 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105686 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105728 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105739 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105746 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105748 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105749 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105750 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105751 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105752 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105753 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105759 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105785 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105838 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105884 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105885 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105897 AND (`Item`, `Reference`, `GroupId`) IN ((123918, 0, 0), (124437, 0, 0), (171828, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 105899 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106032 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106055 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106109 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106111 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106195 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106275 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (124437, 0, 0), (172052, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106288 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106339 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106340 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (124437, 0, 0), (172053, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106348 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106351 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106467 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106526 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106532 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106582 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106583 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106609 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106629 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106630 AND (`Item`, `Reference`, `GroupId`) IN ((123918, 0, 0), (171828, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106648 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106654 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106695 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106752 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106753 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106764 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106782 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106788 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106804 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106837 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106839 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106920 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 106990 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107023 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107098 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107105 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107113 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107136 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107217 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107251 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107258 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172052, 0, 0), (172092, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107266 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107269 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107327 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107333 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107342 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107362 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107363 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107367 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107368 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107400 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107401 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107403 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107437 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107439 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107449 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107455 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107463 AND (`Item`, `Reference`, `GroupId`) IN ((179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107469 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107487 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107503 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107521 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107567 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107588 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107667 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172092, 0, 0), (179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107717 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107720 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107727 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107753 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107755 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107758 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107803 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107805 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (124121, 0, 0), (172053, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107808 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107846 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107850 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (124121, 0, 0), (172053, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107852 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107881 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107883 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (124121, 0, 0), (172053, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107928 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (124121, 0, 0), (172053, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 107959 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108009 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108014 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172092, 0, 0), (179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108029 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108030 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108032 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108096 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108133 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108136 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108146 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108153 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108163 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108185 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172092, 0, 0), (179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108188 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108190 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108263 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108283 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108289 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108306 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108313 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108322 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108489 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108490 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108491 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108499 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108521 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108526 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (124437, 0, 0), (172053, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108528 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108529 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108530 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108538 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108552 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108678 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108871 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108875 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108876 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108890 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124121, 0, 0), (172054, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108891 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108927 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108935 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108939 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108941 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108942 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108955 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 108978 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109025 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109054 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109083 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109125 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109133 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109138 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109154 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109159 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109174 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109180 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109188 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109189 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109281 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109326 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109351 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109452 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109463 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109473 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109509 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109521 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109575 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109584 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109594 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109633 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109635 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109639 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109640 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109647 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109648 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109650 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109652 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109653 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109670 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109677 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109692 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109694 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109702 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109714 AND (`Item`, `Reference`, `GroupId`) IN ((124118, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109803 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172092, 0, 0), (179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109807 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109809 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109819 AND (`Item`, `Reference`, `GroupId`) IN ((124113, 0, 0), (172089, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109826 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109954 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 109990 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110024 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110042 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110043 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110050 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110073 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110110 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110111 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110253 AND (`Item`, `Reference`, `GroupId`) IN ((124113, 0, 0), (172089, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110258 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110340 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110342 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110347 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110354 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110365 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110415 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110418 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110436 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110438 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110501 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110562 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110577 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110656 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110667 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110726 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110728 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110797 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110805 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110824 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110832 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110838 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110839 AND (`Item`, `Reference`, `GroupId`) IN ((172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110846 AND (`Item`, `Reference`, `GroupId`) IN ((124113, 0, 0), (124121, 0, 0), (172054, 0, 0), (172089, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110870 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 110949 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111007 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111206 AND (`Item`, `Reference`, `GroupId`) IN ((124113, 0, 0), (124117, 0, 0), (172089, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111273 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111329 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111376 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172092, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111383 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172092, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111387 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172092, 0, 0), (179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111388 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111404 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111434 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111442 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111445 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111446 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111447 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111459 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111460 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111463 AND (`Item`, `Reference`, `GroupId`) IN ((179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111472 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111473 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111474 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111479 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111484 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111485 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111489 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111490 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111523 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111527 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (124437, 0, 0), (172052, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111530 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (124437, 0, 0), (172052, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111557 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111558 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111570 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111571 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111612 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111618 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111620 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111621 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111632 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111633 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (172053, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111635 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111636 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111637 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111638 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111643 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111645 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111646 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111647 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111649 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111651 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111653 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111685 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111730 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111731 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111747 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111749 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111750 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111752 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111766 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111767 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111768 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111769 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111821 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111823 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111869 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111871 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111872 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111921 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 111939 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112016 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112021 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112068 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112090 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112140 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (124437, 0, 0), (172055, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112319 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112321 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112336 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112340 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112341 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112345 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112370 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112444 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112479 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112480 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112481 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112489 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112497 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112530 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112531 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112727 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112756 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112757 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112758 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112760 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112789 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112796 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112802 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112821 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112822 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112825 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112827 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112905 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112909 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112910 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112948 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 112972 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113122 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (124121, 0, 0), (172053, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113123 AND (`Item`, `Reference`, `GroupId`) IN ((124119, 0, 0), (172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113124 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113125 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113126 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113127 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113162 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113184 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113189 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113190 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113198 AND (`Item`, `Reference`, `GroupId`) IN ((124113, 0, 0), (172089, 0, 0), (179315, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113201 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113205 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113387 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113388 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113408 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113417 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113568 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (124437, 0, 0), (172052, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113571 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113572 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113573 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113597 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113618 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113619 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113633 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113634 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113675 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113679 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113694 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (172052, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113706 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113707 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113738 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113848 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113849 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 113850 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114113 AND (`Item`, `Reference`, `GroupId`) IN ((172053, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114255 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114442 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114468 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114470 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114472 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114474 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114480 AND (`Item`, `Reference`, `GroupId`) IN ((124120, 0, 0), (124121, 0, 0), (124437, 0, 0), (172052, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114676 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114717 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114793 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114869 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114873 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114874 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114875 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114876 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114904 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114924 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114927 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114929 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114958 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114959 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 114998 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115014 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115272 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115273 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115291 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115526 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115594 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115595 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115607 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115665 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115669 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115670 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115674 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115675 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115677 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115679 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115690 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115691 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115692 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115724 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115738 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115755 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115806 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115924 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115927 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (172054, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 115954 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116050 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116068 AND (`Item`, `Reference`, `GroupId`) IN ((124117, 0, 0), (172055, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116115 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116116 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116117 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116118 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116119 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116206 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116218 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116223 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116360 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116421 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116434 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116554 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 116555 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 117355 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 117412 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 5108521 AND (`Item`, `Reference`, `GroupId`) IN ((124121, 0, 0), (124437, 0, 0), (172054, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 5403218 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 5403245 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 5403446 AND (`Item`, `Reference`, `GroupId`) IN ((124437, 0, 0), (380380, 0, 0), (380381, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 5561387 AND (`Item`, `Reference`, `GroupId`) IN ((124115, 0, 0), (172092, 0, 0), (179314, 0, 0));
DELETE FROM `creature_loot_template` WHERE `Entry` = 5710824 AND (`Item`, `Reference`, `GroupId`) IN ((179314, 0, 0));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(86535, 124437, 0, 8.46511, 0, 1, 0, 1, 3, NULL),
(88084, 124437, 0, 56.8306, 0, 1, 0, 1, 3, NULL),
(88086, 124437, 0, 43.5518, 0, 1, 0, 1, 3, NULL),
(88087, 124437, 0, 42.0, 0, 1, 0, 1, 3, NULL),
(88089, 124437, 0, 66.2188, 0, 1, 0, 1, 3, NULL),
(88090, 124437, 0, 20.8248, 0, 1, 0, 1, 3, NULL),
(88094, 124437, 0, 47.2041, 0, 1, 0, 1, 3, NULL),
(88099, 124437, 0, 14.1191, 0, 1, 0, 1, 3, NULL),
(88100, 124437, 0, 65.0, 0, 1, 0, 1, 3, NULL),
(88101, 124437, 0, 14.1502, 0, 1, 0, 1, 3, NULL),
(88855, 124437, 0, 69.7336, 0, 1, 0, 1, 3, NULL),
(88888, 124437, 0, 32.5203, 0, 1, 0, 1, 3, NULL),
(89014, 124121, 0, 77.6398, 0, 1, 0, 1, 2, NULL),
(89024, 124437, 0, 50.3926, 0, 1, 0, 1, 3, NULL),
(89025, 124437, 0, 51.5399, 0, 1, 0, 1, 3, NULL),
(89050, 124437, 0, 69.0, 0, 1, 0, 1, 3, NULL),
(89053, 123918, 0, 0.0148718, 0, 1, 0, 10, 10, NULL),
(89097, 124437, 0, 43.12, 0, 1, 0, 1, 3, NULL),
(89101, 124437, 0, 51.0, 0, 1, 0, 1, 3, NULL),
(89283, 124437, 0, 60.659, 0, 1, 0, 1, 3, NULL),
(89284, 124437, 0, 56.4785, 0, 1, 0, 1, 3, NULL),
(89350, 124437, 0, 7.34283, 0, 1, 0, 1, 3, NULL),
(89385, 124113, 0, 4.68002, 0, 1, 0, 1, 1, NULL),
(89385, 124117, 0, 61.2988, 0, 1, 0, 1, 2, NULL),
(89386, 124115, 0, 0.764237, 0, 1, 0, 1, 2, NULL),
(89386, 124118, 0, 1.64389, 0, 1, 0, 1, 2, NULL),
(89386, 124120, 0, 76.0, 0, 1, 0, 2, 4, NULL),
(89391, 124121, 0, 71.8623, 0, 1, 0, 1, 2, NULL),
(89393, 124120, 0, 81.7947, 0, 1, 0, 2, 4, NULL),
(89650, 124437, 0, 21.0, 0, 1, 0, 1, 3, NULL),
(89652, 124121, 0, 75.7869, 0, 1, 0, 1, 2, NULL),
(89653, 124437, 0, 1.42838, 0, 1, 0, 1, 3, NULL),
(89801, 124437, 0, 11.3603, 0, 1, 0, 1, 3, NULL),
(89802, 124437, 0, 50.8834, 0, 1, 0, 1, 3, NULL),
(89803, 124437, 0, 8.18125, 0, 1, 0, 1, 3, NULL),
(89811, 124437, 0, 69.0, 0, 1, 0, 1, 3, NULL),
(89816, 124437, 0, 14.4867, 0, 1, 0, 1, 3, NULL),
(89829, 124121, 0, 74.2079, 0, 1, 0, 1, 2, NULL),
(89846, 124437, 0, 12.441, 0, 1, 0, 1, 3, NULL),
(89865, 124437, 0, 14.5062, 0, 1, 0, 1, 3, NULL),
(89884, 124437, 0, 14.3527, 0, 1, 0, 1, 3, NULL),
(90057, 124120, 0, 75.1841, 0, 1, 0, 1, 4, NULL),
(90109, 124437, 0, 59.6126, 0, 1, 0, 1, 3, NULL),
(90134, 124118, 0, 71.8134, 0, 1, 0, 1, 4, NULL),
(90164, 124437, 0, 9.4671, 0, 1, 0, 1, 3, NULL),
(90217, 124437, 0, 28.437, 0, 1, 0, 1, 3, NULL),
(90313, 124117, 0, 74.6136, 0, 1, 0, 1, 4, NULL),
(90318, 124437, 0, 11.2777, 0, 1, 0, 1, 3, NULL),
(90377, 124437, 0, 10.6745, 0, 1, 0, 1, 3, NULL),
(90379, 124437, 0, 10.8797, 0, 1, 0, 1, 3, NULL),
(90380, 124437, 0, 11.5631, 0, 1, 0, 1, 3, NULL),
(90389, 124437, 0, 36.4484, 0, 1, 0, 1, 3, NULL),
(90390, 124437, 0, 31.8477, 0, 1, 0, 1, 3, NULL),
(90480, 124120, 0, 75.4968, 0, 1, 0, 1, 4, NULL),
(90616, 124437, 0, 40.8159, 0, 1, 0, 1, 3, NULL),
(90621, 124437, 0, 57.7485, 0, 1, 0, 1, 3, NULL),
(90661, 124437, 0, 10.4445, 0, 1, 0, 1, 3, NULL),
(90662, 124437, 0, 5.40541, 0, 1, 0, 1, 3, NULL),
(90663, 124437, 0, 6.37097, 0, 1, 0, 1, 3, NULL),
(90734, 124121, 0, 1.0, 0, 1, 0, 1, 2, NULL),
(90734, 124437, 0, 9.32845, 0, 1, 0, 1, 3, NULL),
(90747, 124437, 0, 11.4242, 0, 1, 0, 1, 3, NULL),
(90803, 123919, 0, 0.319744, 0, 1, 0, 1, 1, NULL),
(90899, 124437, 0, 54.0, 0, 1, 0, 1, 3, NULL),
(90901, 124117, 0, 78.1705, 0, 1, 0, 1, 2, NULL),
(90902, 124437, 0, 10.7505, 0, 1, 0, 1, 3, NULL),
(90985, 124120, 0, 1.0, 0, 1, 0, 2, 4, NULL),
(91044, 124437, 0, 10.2019, 0, 1, 0, 1, 3, NULL),
(91045, 124437, 0, 10.4146, 0, 1, 0, 1, 3, NULL),
(91069, 124437, 0, 1.48291, 0, 1, 0, 1, 3, NULL),
(91100, 124437, 0, 10.1425, 0, 1, 0, 1, 3, NULL),
(91121, 124437, 0, 57.4744, 0, 1, 0, 1, 3, NULL),
(91122, 124437, 0, 60.0, 0, 1, 0, 1, 3, NULL),
(91128, 124121, 0, 1.75354, 0, 1, 0, 1, 2, NULL),
(91130, 124437, 0, 68.5059, 0, 1, 0, 1, 3, NULL),
(91157, 124437, 0, 11.3643, 0, 1, 0, 1, 3, NULL),
(91184, 124437, 0, 7.315, 0, 1, 0, 1, 3, NULL),
(91204, 124119, 0, 1.53069, 0, 1, 0, 1, 2, NULL),
(91204, 124437, 0, 54.1812, 0, 1, 0, 1, 3, NULL),
(91205, 124437, 0, 56.0, 0, 1, 0, 1, 3, NULL),
(91240, 124117, 0, 2.76369, 0, 1, 0, 1, 2, NULL),
(91240, 124437, 0, 59.3843, 0, 1, 0, 1, 3, NULL),
(91244, 124437, 0, 59.4061, 0, 1, 0, 1, 3, NULL),
(91265, 124117, 0, 66.0, 0, 1, 0, 1, 2, NULL),
(91269, 124117, 0, 1.80897, 0, 1, 0, 1, 2, NULL),
(91269, 124121, 0, 74.0, 0, 1, 0, 1, 2, NULL),
(91288, 124437, 0, 65.0, 0, 1, 0, 1, 3, NULL),
(91318, 124437, 0, 7.59503, 0, 1, 0, 1, 3, NULL),
(91414, 124121, 0, 6.46752, 0, 1, 0, 1, 2, NULL),
(91414, 124437, 0, 60.1943, 0, 1, 0, 1, 3, NULL),
(91417, 124119, 0, 5.24384, 0, 1, 0, 1, 2, NULL),
(91417, 124437, 0, 3.71606, 0, 1, 0, 1, 3, NULL),
(91423, 124113, 0, 2.19427, 0, 1, 0, 1, 2, NULL),
(91423, 124117, 0, 68.3411, 0, 1, 0, 1, 2, NULL),
(91459, 124437, 0, 4.0, 0, 1, 0, 1, 3, NULL),
(91460, 124121, 0, 2.0, 0, 1, 0, 1, 2, NULL),
(91460, 124437, 0, 48.2525, 0, 1, 0, 1, 3, NULL),
(91468, 124121, 0, 2.0, 0, 1, 0, 1, 2, NULL),
(91468, 124437, 0, 58.4189, 0, 1, 0, 1, 3, NULL),
(91486, 124437, 0, 1.58933, 0, 1, 0, 1, 3, NULL),
(91517, 124437, 0, 12.0, 0, 1, 0, 1, 3, NULL),
(91535, 124437, 0, 100.0, 0, 1, 0, 3, 3, NULL),
(91563, 124437, 0, 11.8403, 0, 1, 0, 1, 3, NULL),
(91566, 124437, 0, 58.1049, 0, 1, 0, 1, 3, NULL),
(91569, 124118, 0, 73.397, 0, 1, 0, 1, 2, NULL),
(91571, 124120, 0, 7.86424, 0, 1, 0, 2, 4, NULL),
(91571, 124437, 0, 14.5698, 0, 1, 0, 1, 3, NULL),
(91579, 124121, 0, 2.13451, 0, 1, 0, 1, 2, NULL),
(91579, 124437, 0, 11.4943, 0, 1, 0, 1, 3, NULL),
(91581, 124121, 0, 5.76111, 0, 1, 0, 1, 2, NULL),
(91581, 124437, 0, 61.5411, 0, 1, 0, 1, 3, NULL),
(91598, 124437, 0, 61.3253, 0, 1, 0, 1, 3, NULL),
(91693, 124437, 0, 25.0, 0, 1, 0, 3, 3, NULL),
(91715, 124121, 0, 65.0, 0, 1, 0, 1, 2, NULL),
(91717, 124121, 0, 79.259, 0, 1, 0, 1, 2, NULL),
(91737, 124437, 0, 13.2172, 0, 1, 0, 1, 3, NULL),
(91759, 124437, 0, 11.5576, 0, 1, 0, 1, 3, NULL),
(91824, 124119, 0, 72.1068, 0, 1, 0, 1, 2, NULL),
(91860, 124437, 0, 10.8761, 0, 1, 0, 1, 3, NULL),
(91892, 124437, 0, 23.6002, 0, 1, 0, 1, 3, NULL),
(91893, 124437, 0, 67.2773, 0, 1, 0, 1, 3, NULL),
(91894, 124437, 0, 50.16, 0, 1, 0, 1, 3, NULL),
(91895, 124437, 0, 39.2063, 0, 1, 0, 1, 3, NULL),
(91954, 124120, 0, 76.1864, 0, 1, 0, 2, 4, NULL),
(91956, 124120, 0, 79.6436, 0, 1, 0, 2, 4, NULL),
(92117, 124121, 0, 78.1476, 0, 1, 0, 1, 2, NULL),
(92180, 124437, 0, 21.6697, 0, 1, 0, 1, 3, NULL),
(92224, 124437, 0, 60.4321, 0, 1, 0, 1, 3, NULL),
(92321, 124102, 0, 0.103781, 0, 1, 0, 1, 2, NULL),
(92335, 124437, 0, 57.0, 0, 1, 0, 1, 3, NULL),
(92419, 124437, 0, 7.49914, 0, 1, 0, 1, 3, NULL),
(92590, 124437, 0, 13.2564, 0, 1, 0, 1, 3, NULL),
(92591, 124437, 0, 11.5456, 0, 1, 0, 1, 3, NULL),
(92604, 124437, 0, 13.0, 0, 1, 0, 1, 3, NULL),
(92609, 124437, 0, 57.5835, 0, 1, 0, 1, 3, NULL),
(92611, 124117, 0, 3.17647, 0, 1, 0, 1, 2, NULL),
(92611, 124437, 0, 70.5882, 0, 1, 0, 1, 3, NULL),
(92613, 124437, 0, 51.6802, 0, 1, 0, 1, 3, NULL),
(92626, 124437, 0, 19.381, 0, 1, 0, 1, 3, NULL),
(92633, 124437, 0, 47.3993, 0, 1, 0, 1, 3, NULL),
(92634, 124437, 0, 52.3546, 0, 1, 0, 1, 3, NULL),
(92685, 124437, 0, 39.6525, 0, 1, 0, 1, 3, NULL),
(92707, 124119, 0, 75.2628, 0, 1, 0, 1, 2, NULL),
(92764, 124437, 0, 63.0, 0, 1, 0, 1, 3, NULL),
(92788, 124437, 0, 9.0, 0, 1, 0, 1, 3, NULL),
(92789, 124437, 0, 9.87527, 0, 1, 0, 1, 3, NULL),
(92802, 124437, 0, 9.43265, 0, 1, 0, 1, 3, NULL),
(92918, 124121, 0, 6.5337, 0, 1, 0, 1, 2, NULL),
(92918, 124437, 0, 57.4966, 0, 1, 0, 1, 3, NULL),
(92951, 124117, 0, 18.4781, 0, 1, 0, 1, 2, NULL),
(92951, 124437, 0, 21.3661, 0, 1, 0, 1, 3, NULL),
(92954, 124437, 0, 12.0, 0, 1, 0, 1, 3, NULL),
(92956, 124117, 0, 80.0, 0, 1, 0, 1, 2, NULL),
(92963, 124437, 0, 8.70513, 0, 1, 0, 1, 3, NULL),
(92966, 124437, 0, 11.884, 0, 1, 0, 1, 3, NULL),
(92971, 124437, 0, 10.2771, 0, 1, 0, 1, 3, NULL),
(92989, 124437, 0, 50.3459, 0, 1, 0, 1, 3, NULL),
(93021, 124437, 0, 13.6709, 0, 1, 0, 1, 3, NULL),
(93031, 124437, 0, 9.0, 0, 1, 0, 1, 3, NULL),
(93066, 124121, 0, 1.0, 0, 1, 0, 1, 2, NULL),
(93066, 124437, 0, 54.578, 0, 1, 0, 1, 3, NULL),
(93070, 124437, 0, 58.0, 0, 1, 0, 1, 3, NULL),
(93071, 124437, 0, 54.0, 0, 1, 0, 1, 3, NULL),
(93095, 124118, 0, 73.8623, 0, 1, 0, 1, 2, NULL),
(93111, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(93166, 124117, 0, 8.0, 0, 1, 0, 1, 2, NULL),
(93205, 124437, 0, 10.132, 0, 1, 0, 1, 3, NULL),
(93313, 124117, 0, 74.0, 0, 1, 0, 1, 2, NULL),
(93314, 124117, 0, 66.4984, 0, 1, 0, 1, 2, NULL),
(93316, 124117, 0, 68.6648, 0, 1, 0, 1, 2, NULL),
(93318, 124118, 0, 73.3195, 0, 1, 0, 1, 3, NULL),
(93319, 124118, 0, 77.0, 0, 1, 0, 1, 2, NULL),
(93327, 124117, 0, 76.483, 0, 1, 0, 1, 2, NULL),
(93328, 124117, 0, 82.0, 0, 1, 0, 1, 2, NULL),
(93328, 124118, 0, 16.7702, 0, 1, 0, 1, 2, NULL),
(93329, 124117, 0, 75.2642, 0, 1, 0, 1, 2, NULL),
(93330, 124117, 0, 8.74621, 0, 1, 0, 1, 2, NULL),
(93330, 124118, 0, 71.183, 0, 1, 0, 1, 2, NULL),
(93333, 124121, 0, 84.8408, 0, 1, 0, 1, 2, NULL),
(93371, 124118, 0, 81.0, 0, 1, 0, 1, 2, NULL),
(93401, 124437, 0, 16.0, 0, 1, 0, 1, 3, NULL),
(93513, 124437, 0, 64.0, 0, 1, 0, 1, 3, NULL),
(93577, 124117, 0, 1.0, 0, 1, 0, 1, 2, NULL),
(93577, 124437, 0, 62.1797, 0, 1, 0, 1, 3, NULL),
(93578, 124437, 0, 56.6072, 0, 1, 0, 1, 3, NULL),
(93584, 124118, 0, 2.0, 0, 1, 0, 1, 2, NULL),
(93584, 124437, 0, 58.0, 0, 1, 0, 1, 3, NULL),
(93612, 124437, 0, 50.1651, 0, 1, 0, 1, 3, NULL),
(93622, 124437, 0, 10.1441, 0, 1, 0, 1, 3, NULL),
(93654, 124437, 0, 12.8761, 0, 1, 0, 1, 3, NULL),
(93679, 124437, 0, 10.8401, 0, 1, 0, 1, 3, NULL),
(93714, 124437, 0, 2.42424, 0, 1, 0, 2, 3, NULL),
(93856, 124119, 0, 75.6258, 0, 1, 0, 1, 2, NULL),
(93860, 124437, 0, 64.0, 0, 1, 0, 1, 3, NULL),
(93987, 124121, 0, 4.87871, 0, 1, 0, 1, 2, NULL),
(93987, 124437, 0, 44.857, 0, 1, 0, 1, 3, NULL),
(94046, 124437, 0, 9.45997, 0, 1, 0, 1, 3, NULL),
(94051, 124437, 0, 37.6771, 0, 1, 0, 1, 3, NULL),
(94085, 124437, 0, 56.0, 0, 1, 0, 1, 3, NULL),
(94097, 124437, 0, 37.5076, 0, 1, 0, 1, 3, NULL);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(94098, 124117, 0, 75.0, 0, 1, 0, 1, 2, NULL),
(94149, 124117, 0, 71.7945, 0, 1, 0, 1, 4, NULL),
(94151, 124119, 0, 73.8471, 0, 1, 0, 1, 2, NULL),
(94152, 124117, 0, 10.8519, 0, 1, 0, 1, 2, NULL),
(94152, 124119, 0, 8.0, 0, 1, 0, 1, 2, NULL),
(94152, 124437, 0, 51.4826, 0, 1, 0, 1, 3, NULL),
(94153, 124117, 0, 11.5347, 0, 1, 0, 1, 2, NULL),
(94153, 124119, 0, 5.83632, 0, 1, 0, 1, 2, NULL),
(94153, 124437, 0, 46.6942, 0, 1, 0, 1, 3, NULL),
(94180, 124117, 0, 5.11316, 0, 1, 0, 1, 2, NULL),
(94180, 124437, 0, 3.0, 0, 1, 0, 2, 3, NULL),
(94196, 124117, 0, 70.6356, 0, 1, 0, 1, 4, NULL),
(94196, 124119, 0, 1.64798, 0, 1, 0, 1, 2, NULL),
(94198, 124117, 0, 1.59436, 0, 1, 0, 1, 2, NULL),
(94198, 124119, 0, 74.496, 0, 1, 0, 1, 2, NULL),
(94207, 124437, 0, 68.5105, 0, 1, 0, 1, 3, NULL),
(94208, 124437, 0, 59.1153, 0, 1, 0, 1, 3, NULL),
(94238, 124117, 0, 73.2334, 0, 1, 0, 1, 2, NULL),
(94261, 124437, 0, 57.2674, 0, 1, 0, 1, 3, NULL),
(94282, 124437, 0, 15.514, 0, 1, 0, 1, 3, NULL),
(94337, 124121, 0, 1.49884, 0, 1, 0, 1, 2, NULL),
(94337, 124437, 0, 58.1775, 0, 1, 0, 1, 3, NULL),
(94338, 124121, 0, 2.2023, 0, 1, 0, 1, 2, NULL),
(94338, 124437, 0, 53.0, 0, 1, 0, 1, 3, NULL),
(94347, 124121, 0, 1.50402, 0, 1, 0, 1, 2, NULL),
(94347, 124437, 0, 13.8452, 0, 1, 0, 1, 3, NULL),
(94366, 124437, 0, 10.451, 0, 1, 0, 1, 3, NULL),
(94386, 124117, 0, 3.6534, 0, 1, 0, 1, 2, NULL),
(94386, 124119, 0, 75.0, 0, 1, 0, 1, 2, NULL),
(94413, 124437, 0, 24.8925, 0, 1, 0, 1, 3, NULL),
(94414, 124437, 0, 9.0, 0, 1, 0, 1, 3, NULL),
(94507, 123918, 0, 0.0533028, 0, 1, 0, 1, 1, NULL),
(94614, 124437, 0, 63.794, 0, 1, 0, 1, 3, NULL),
(94624, 124437, 0, 46.0, 0, 1, 0, 1, 3, NULL),
(94687, 124115, 0, 0.0505411, 0, 1, 0, 1, 3, NULL),
(94691, 124115, 0, 0.0246464, 0, 1, 0, 1, 1, NULL),
(94694, 124119, 0, 76.0, 0, 1, 0, 1, 2, NULL),
(94825, 124437, 0, 76.7312, 0, 1, 0, 1, 3, NULL),
(94856, 124437, 0, 11.8496, 0, 1, 0, 1, 3, NULL),
(94974, 124437, 0, 54.3845, 0, 1, 0, 1, 3, NULL),
(94983, 124121, 0, 1.54404, 0, 1, 0, 1, 2, NULL),
(94983, 124437, 0, 58.1373, 0, 1, 0, 1, 3, NULL),
(94984, 124437, 0, 66.0, 0, 1, 0, 1, 3, NULL),
(94986, 124121, 0, 73.5147, 0, 1, 0, 1, 2, NULL),
(95013, 124437, 0, 47.5208, 0, 1, 0, 1, 3, NULL),
(95073, 124437, 0, 2.18375, 0, 1, 0, 1, 3, NULL),
(95083, 124437, 0, 67.0, 0, 1, 0, 1, 3, NULL),
(95123, 124437, 0, 16.0, 0, 1, 0, 1, 3, NULL),
(95138, 124437, 0, 25.5656, 0, 1, 0, 1, 3, NULL),
(95152, 124437, 0, 27.0, 0, 1, 0, 1, 3, NULL),
(95153, 124437, 0, 58.397, 0, 1, 0, 1, 3, NULL),
(95174, 124437, 0, 62.6623, 0, 1, 0, 1, 3, NULL),
(95194, 124437, 0, 63.0, 0, 1, 0, 1, 3, NULL),
(95195, 124437, 0, 69.4379, 0, 1, 0, 1, 3, NULL),
(95196, 124437, 0, 55.6627, 0, 1, 0, 1, 3, NULL),
(95221, 124437, 0, 10.6787, 0, 1, 0, 1, 3, NULL),
(95247, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(95265, 124437, 0, 69.2213, 0, 1, 0, 1, 3, NULL),
(95266, 124437, 0, 60.0, 0, 1, 0, 1, 3, NULL),
(95268, 124119, 0, 76.3054, 0, 1, 0, 1, 2, NULL),
(95270, 124118, 0, 72.6864, 0, 1, 0, 1, 2, NULL),
(95270, 124437, 0, 1.0, 0, 1, 0, 1, 3, NULL),
(95277, 124437, 0, 76.4951, 0, 1, 0, 1, 3, NULL),
(95290, 124437, 0, 58.8161, 0, 1, 0, 1, 3, NULL),
(95310, 124118, 0, 2.29118, 0, 1, 0, 1, 2, NULL),
(95310, 124437, 0, 21.7178, 0, 1, 0, 1, 3, NULL),
(95311, 124118, 0, 2.0, 0, 1, 0, 1, 2, NULL),
(95311, 124119, 0, 18.0, 0, 1, 0, 1, 2, NULL),
(95311, 124437, 0, 32.4546, 0, 1, 0, 1, 3, NULL),
(95318, 124437, 0, 13.8788, 0, 1, 0, 1, 3, NULL),
(95319, 124437, 0, 8.0, 0, 1, 0, 1, 3, NULL),
(95320, 124437, 0, 10.5773, 0, 1, 0, 1, 3, NULL),
(95399, 124437, 0, 57.7988, 0, 1, 0, 1, 3, NULL),
(95430, 124437, 0, 12.881, 0, 1, 0, 1, 3, NULL),
(95693, 124437, 0, 66.5434, 0, 1, 0, 1, 3, NULL),
(95726, 124437, 0, 10.6496, 0, 1, 0, 1, 3, NULL),
(95727, 124437, 0, 10.7195, 0, 1, 0, 1, 3, NULL),
(95753, 124437, 0, 82.1824, 0, 1, 0, 1, 3, NULL),
(95762, 124117, 0, 1.0, 0, 1, 0, 1, 2, NULL),
(95762, 124121, 0, 78.5869, 0, 1, 0, 1, 2, NULL),
(95780, 124437, 0, 61.495, 0, 1, 0, 1, 3, NULL),
(95787, 124437, 0, 66.2162, 0, 1, 0, 1, 3, NULL),
(95866, 124437, 0, 29.0, 0, 1, 0, 1, 3, NULL),
(95872, 124437, 0, 9.0, 0, 1, 0, 1, 3, NULL),
(95881, 124437, 0, 37.8763, 0, 1, 0, 1, 3, NULL),
(95916, 123918, 0, 0.105135, 0, 1, 0, 1, 1, NULL),
(95935, 124109, 0, 0.0327711, 0, 1, 0, 20, 20, NULL),
(95935, 124437, 0, 11.1269, 0, 1, 0, 1, 3, NULL),
(95937, 124117, 0, 1.30327, 0, 1, 0, 1, 2, NULL),
(95937, 124437, 0, 41.2459, 0, 1, 0, 1, 3, NULL),
(96121, 124437, 0, 12.5823, 0, 1, 0, 1, 3, NULL),
(96124, 124437, 0, 58.4248, 0, 1, 0, 1, 3, NULL),
(96129, 124437, 0, 45.0, 0, 1, 0, 1, 3, NULL),
(96135, 124437, 0, 61.5062, 0, 1, 0, 1, 3, NULL),
(96146, 124118, 0, 76.0, 0, 1, 0, 1, 2, NULL),
(96215, 124437, 0, 62.6174, 0, 1, 0, 1, 3, NULL),
(96229, 124437, 0, 28.0, 0, 1, 0, 1, 3, NULL),
(96236, 124437, 0, 33.5146, 0, 1, 0, 1, 3, NULL),
(96265, 124117, 0, 66.2235, 0, 1, 0, 1, 2, NULL),
(96266, 124119, 0, 88.3019, 0, 1, 0, 1, 2, NULL),
(96267, 124119, 0, 76.0, 0, 1, 0, 1, 2, NULL),
(96268, 124117, 0, 73.3486, 0, 1, 0, 1, 3, NULL),
(96307, 124437, 0, 80.0, 0, 1, 0, 1, 3, NULL),
(96410, 124119, 0, 71.5019, 0, 1, 0, 1, 2, NULL),
(96423, 124437, 0, 42.687, 0, 1, 0, 1, 3, NULL),
(96590, 124121, 0, 12.0, 0, 1, 0, 1, 2, NULL),
(96590, 124437, 0, 20.8646, 0, 1, 0, 1, 3, NULL),
(96591, 124437, 0, 61.3281, 0, 1, 0, 1, 3, NULL),
(96621, 124437, 0, 15.7895, 0, 1, 0, 1, 3, NULL),
(96690, 124437, 0, 35.0, 0, 1, 0, 1, 3, NULL),
(96691, 124437, 0, 65.1117, 0, 1, 0, 1, 3, NULL),
(96774, 124437, 0, 67.4555, 0, 1, 0, 1, 3, NULL),
(96800, 124437, 0, 11.6222, 0, 1, 0, 1, 3, NULL),
(96853, 124437, 0, 11.4408, 0, 1, 0, 1, 3, NULL),
(96928, 124437, 0, 66.6667, 0, 1, 0, 2, 2, NULL),
(96986, 124437, 0, 56.8644, 0, 1, 0, 1, 3, NULL),
(97064, 124437, 0, 33.6217, 0, 1, 0, 1, 3, NULL),
(97091, 124117, 0, 76.1072, 0, 1, 0, 1, 4, NULL),
(97093, 124437, 0, 28.2211, 0, 1, 0, 1, 3, NULL),
(97103, 124437, 0, 23.2687, 0, 1, 0, 1, 3, NULL),
(97124, 124121, 0, 84.1834, 0, 1, 0, 1, 2, NULL),
(97184, 124437, 0, 10.3623, 0, 1, 0, 1, 3, NULL),
(97203, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(97326, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(97345, 124121, 0, 74.6137, 0, 1, 0, 1, 2, NULL),
(97449, 124118, 0, 75.0, 0, 1, 0, 1, 2, NULL),
(97454, 124117, 0, 78.0, 0, 1, 0, 1, 2, NULL),
(97504, 124120, 0, 74.3755, 0, 1, 0, 2, 4, NULL),
(97516, 124117, 0, 71.4839, 0, 1, 0, 1, 2, NULL),
(97546, 124437, 0, 51.1511, 0, 1, 0, 1, 3, NULL),
(97661, 124437, 0, 16.8432, 0, 1, 0, 1, 3, NULL),
(97755, 124121, 0, 73.8023, 0, 1, 0, 1, 2, NULL),
(97793, 124109, 0, 65.0, 0, 1, 0, 20, 20, NULL),
(97809, 124121, 0, 74.0, 0, 1, 0, 1, 2, NULL),
(97812, 124437, 0, 8.75572, 0, 1, 0, 1, 3, NULL),
(97813, 124437, 0, 9.45106, 0, 1, 0, 1, 3, NULL),
(97828, 124119, 0, 73.0, 0, 1, 0, 1, 2, NULL),
(97890, 124437, 0, 9.1719, 0, 1, 0, 1, 3, NULL),
(97919, 124437, 0, 62.0, 0, 1, 0, 1, 3, NULL),
(97920, 124437, 0, 58.3869, 0, 1, 0, 1, 3, NULL),
(97926, 124121, 0, 1.0, 0, 1, 0, 1, 2, NULL),
(97957, 124117, 0, 76.855, 0, 1, 0, 1, 4, NULL),
(97976, 124121, 0, 74.4627, 0, 1, 0, 1, 2, NULL),
(97999, 124437, 0, 42.0, 0, 1, 0, 1, 3, NULL),
(98003, 124437, 0, 58.0, 0, 1, 0, 1, 3, NULL),
(98014, 124437, 0, 48.1226, 0, 1, 0, 1, 3, NULL),
(98016, 124437, 0, 55.8845, 0, 1, 0, 1, 3, NULL),
(98018, 124437, 0, 44.6694, 0, 1, 0, 1, 3, NULL),
(98141, 124437, 0, 1.0, 0, 1, 0, 1, 3, NULL),
(98188, 124437, 0, 16.3862, 0, 1, 0, 1, 3, NULL),
(98189, 124437, 0, 13.6902, 0, 1, 0, 1, 3, NULL),
(98268, 124437, 0, 10.3564, 0, 1, 0, 1, 3, NULL),
(98273, 124117, 0, 78.0, 0, 1, 0, 1, 2, NULL),
(98306, 124437, 0, 12.0, 0, 1, 0, 1, 3, NULL),
(98411, 124437, 0, 62.1019, 0, 1, 0, 1, 3, NULL),
(98412, 124118, 0, 3.74349, 0, 1, 0, 1, 2, NULL),
(98412, 124437, 0, 57.6587, 0, 1, 0, 1, 3, NULL),
(98421, 124437, 0, 13.2889, 0, 1, 0, 1, 3, NULL),
(98498, 124437, 0, 54.1469, 0, 1, 0, 1, 3, NULL),
(98500, 124437, 0, 46.3061, 0, 1, 0, 1, 3, NULL),
(98501, 124437, 0, 50.6097, 0, 1, 0, 1, 3, NULL),
(98502, 124437, 0, 45.3315, 0, 1, 0, 1, 3, NULL),
(98503, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(98555, 124437, 0, 14.5908, 0, 1, 0, 1, 3, NULL),
(98805, 124437, 0, 82.7586, 0, 1, 0, 1, 3, NULL),
(98808, 124119, 0, 74.8412, 0, 1, 0, 1, 2, NULL),
(98884, 124119, 0, 77.4061, 0, 1, 0, 1, 2, NULL),
(98884, 124437, 0, 1.15371, 0, 1, 0, 1, 3, NULL),
(98890, 124118, 0, 75.7368, 0, 1, 0, 1, 2, NULL),
(98955, 124118, 0, 75.829, 0, 1, 0, 1, 2, NULL),
(98957, 123918, 0, 0.203224, 0, 1, 0, 1, 10, NULL),
(98979, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(99070, 124437, 0, 11.1828, 0, 1, 0, 1, 3, NULL),
(99075, 124437, 0, 12.1087, 0, 1, 0, 1, 3, NULL),
(99122, 124437, 0, 16.4069, 0, 1, 0, 1, 3, NULL),
(99213, 124437, 0, 14.1661, 0, 1, 0, 1, 3, NULL),
(99267, 124437, 0, 13.2109, 0, 1, 0, 1, 3, NULL),
(99304, 124437, 0, 9.59809, 0, 1, 0, 1, 3, NULL),
(99379, 124437, 0, 67.8397, 0, 1, 0, 1, 3, NULL),
(99481, 124117, 0, 73.3021, 0, 1, 0, 1, 4, NULL),
(99485, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(99571, 124118, 0, 74.3948, 0, 1, 0, 1, 2, NULL),
(99581, 124437, 0, 10.282, 0, 1, 0, 1, 3, NULL),
(99585, 124437, 0, 51.805, 0, 1, 0, 1, 3, NULL),
(99588, 124437, 0, 56.2841, 0, 1, 0, 1, 3, NULL),
(99589, 124437, 0, 53.4935, 0, 1, 0, 1, 3, NULL),
(99593, 124437, 0, 15.5084, 0, 1, 0, 1, 3, NULL),
(99610, 124437, 0, 14.3042, 0, 1, 0, 1, 3, NULL),
(99636, 124119, 0, 75.2495, 0, 1, 0, 1, 2, NULL),
(99647, 124117, 0, 64.5099, 0, 1, 0, 1, 2, NULL),
(99749, 124120, 0, 78.1132, 0, 1, 0, 1, 4, NULL),
(99755, 124437, 0, 1.30428, 0, 1, 0, 1, 3, NULL),
(99762, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(99764, 123919, 0, 0.106069, 0, 1, 0, 1, 1, NULL),
(99765, 124437, 0, 12.0, 0, 1, 0, 1, 3, NULL),
(99770, 124437, 0, 11.5231, 0, 1, 0, 1, 3, NULL),
(99779, 124115, 0, 0.103685, 0, 1, 0, 1, 1, NULL),
(99791, 124437, 0, 16.5473, 0, 1, 0, 1, 3, NULL),
(99792, 124437, 0, 14.5013, 0, 1, 0, 1, 3, NULL),
(100014, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(100019, 124437, 0, 11.7326, 0, 1, 0, 1, 3, NULL),
(100047, 124437, 0, 11.775, 0, 1, 0, 1, 3, NULL),
(100058, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(100237, 124437, 0, 15.0, 0, 1, 0, 1, 3, NULL),
(100409, 124117, 0, 74.0, 0, 1, 0, 1, 4, NULL),
(100411, 124121, 0, 81.5574, 0, 1, 0, 1, 2, NULL),
(100430, 124437, 0, 67.2239, 0, 1, 0, 1, 3, NULL),
(100433, 124437, 0, 37.238, 0, 1, 0, 1, 3, NULL),
(100435, 124121, 0, 1.0, 0, 1, 0, 1, 2, NULL),
(100435, 124437, 0, 29.206, 0, 1, 0, 1, 3, NULL),
(100439, 124437, 0, 14.5228, 0, 1, 0, 1, 3, NULL),
(100446, 124117, 0, 1.28412, 0, 1, 0, 1, 2, NULL),
(100446, 124437, 0, 53.0, 0, 1, 0, 1, 3, NULL),
(100496, 124117, 0, 6.37255, 0, 1, 0, 1, 2, NULL),
(100496, 124118, 0, 5.39216, 0, 1, 0, 1, 2, NULL),
(100496, 124121, 0, 89.2157, 0, 1, 0, 1, 2, NULL),
(100595, 124437, 0, 23.0, 0, 1, 0, 1, 3, NULL),
(100778, 124120, 0, 2.16624, 0, 1, 0, 1, 4, NULL),
(100778, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL),
(100780, 124437, 0, 7.0, 0, 1, 0, 1, 3, NULL),
(100838, 124119, 0, 73.7156, 0, 1, 0, 1, 2, NULL),
(100864, 124437, 0, 15.8207, 0, 1, 0, 1, 3, NULL),
(100888, 124117, 0, 3.52669, 0, 1, 0, 1, 2, NULL),
(100888, 124437, 0, 23.1145, 0, 1, 0, 1, 3, NULL),
(100889, 124117, 0, 2.65981, 0, 1, 0, 1, 2, NULL),
(100889, 124437, 0, 18.5194, 0, 1, 0, 1, 3, NULL),
(100890, 124117, 0, 82.537, 0, 1, 0, 1, 2, NULL),
(100891, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL),
(100947, 124437, 0, 5.80695, 0, 1, 0, 1, 3, NULL),
(100948, 124117, 0, 8.19672, 0, 1, 0, 2, 2, NULL),
(100948, 124437, 0, 12.0, 0, 1, 0, 1, 2, NULL),
(100949, 124437, 0, 12.1905, 0, 1, 0, 1, 3, NULL),
(100950, 124437, 0, 15.5586, 0, 1, 0, 1, 3, NULL),
(100998, 124437, 0, 13.2228, 0, 1, 0, 1, 3, NULL),
(100999, 124437, 0, 14.7134, 0, 1, 0, 1, 3, NULL),
(101077, 124117, 0, 74.5224, 0, 1, 0, 1, 2, NULL),
(101110, 124120, 0, 80.8591, 0, 1, 0, 2, 4, NULL),
(101644, 124437, 0, 60.2447, 0, 1, 0, 1, 3, NULL),
(101645, 124437, 0, 56.5596, 0, 1, 0, 1, 3, NULL),
(101682, 124437, 0, 33.0, 0, 1, 0, 1, 3, NULL),
(101683, 124437, 0, 27.7487, 0, 1, 0, 1, 3, NULL),
(101684, 124437, 0, 63.7669, 0, 1, 0, 1, 3, NULL),
(101685, 124437, 0, 43.6647, 0, 1, 0, 1, 3, NULL),
(101686, 124437, 0, 63.2861, 0, 1, 0, 1, 3, NULL),
(101688, 124437, 0, 15.5026, 0, 1, 0, 1, 3, NULL),
(101700, 124437, 0, 49.2175, 0, 1, 0, 1, 3, NULL),
(101783, 124437, 0, 12.0, 0, 1, 0, 1, 3, NULL),
(101784, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL),
(101793, 124437, 0, 60.3884, 0, 1, 0, 1, 3, NULL),
(101794, 124437, 0, 58.0, 0, 1, 0, 1, 3, NULL),
(101808, 124437, 0, 37.0, 0, 1, 0, 1, 3, NULL),
(101812, 124437, 0, 66.0, 0, 1, 0, 1, 3, NULL),
(101813, 124437, 0, 62.226, 0, 1, 0, 1, 3, NULL),
(101821, 124437, 0, 15.5794, 0, 1, 0, 1, 3, NULL),
(101823, 124437, 0, 43.4374, 0, 1, 0, 1, 3, NULL),
(101825, 124437, 0, 14.5605, 0, 1, 0, 1, 3, NULL),
(101832, 124437, 0, 1.50526, 0, 1, 0, 1, 3, NULL),
(101833, 124437, 0, 1.63427, 0, 1, 0, 1, 3, NULL),
(101868, 123919, 0, 0.0446067, 0, 1, 0, 1, 11, NULL),
(101870, 124437, 0, 61.0, 0, 1, 0, 1, 3, NULL),
(101878, 124437, 0, 10.4518, 0, 1, 0, 1, 3, NULL),
(101967, 124437, 0, 54.2844, 0, 1, 0, 1, 3, NULL),
(102016, 124437, 0, 12.5596, 0, 1, 0, 1, 3, NULL),
(102038, 124437, 0, 45.0, 0, 1, 0, 1, 3, NULL),
(102059, 124437, 0, 61.2566, 0, 1, 0, 1, 3, NULL),
(102088, 124437, 0, 58.0, 0, 1, 0, 1, 3, NULL),
(102106, 124115, 0, 2.19095, 0, 1, 0, 1, 1, NULL),
(102107, 124437, 0, 67.1533, 0, 1, 0, 1, 3, NULL),
(102123, 124437, 0, 65.5624, 0, 1, 0, 1, 3, NULL),
(102166, 124437, 0, 52.0, 0, 1, 0, 1, 3, NULL),
(102204, 124437, 0, 12.4057, 0, 1, 0, 1, 3, NULL),
(102218, 124437, 0, 29.7868, 0, 1, 0, 1, 3, NULL),
(102242, 124437, 0, 13.8411, 0, 1, 0, 1, 3, NULL),
(102243, 124120, 0, 1.58088, 0, 1, 0, 2, 4, NULL),
(102243, 124437, 0, 1.13312, 0, 1, 0, 1, 3, NULL),
(102274, 124437, 0, 59.2703, 0, 1, 0, 1, 3, NULL),
(102283, 124437, 0, 45.1708, 0, 1, 0, 1, 3, NULL),
(102284, 124437, 0, 35.0, 0, 1, 0, 1, 3, NULL),
(102297, 124437, 0, 47.886, 0, 1, 0, 1, 3, NULL),
(102303, 124437, 0, 20.0, 0, 1, 0, 1, 3, NULL),
(102513, 124437, 0, 47.0, 0, 1, 0, 1, 3, NULL),
(102551, 124437, 0, 14.8883, 0, 1, 0, 1, 3, NULL),
(102575, 124437, 0, 6.79462, 0, 1, 0, 1, 3, NULL),
(102591, 124437, 0, 36.0, 0, 1, 0, 1, 3, NULL),
(102622, 124437, 0, 61.3296, 0, 1, 0, 1, 3, NULL),
(102623, 124437, 0, 37.8605, 0, 1, 0, 1, 3, NULL),
(102660, 124117, 0, 6.25, 0, 1, 0, 2, 2, NULL),
(102660, 124437, 0, 6.25, 0, 1, 0, 3, 3, NULL),
(102670, 124437, 0, 27.1186, 0, 1, 0, 1, 3, NULL),
(102685, 124437, 0, 12.0, 0, 1, 0, 1, 3, NULL),
(102729, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(102738, 124437, 0, 15.8839, 0, 1, 0, 1, 3, NULL),
(102739, 124117, 0, 1.89916, 0, 1, 0, 1, 2, NULL),
(102739, 124437, 0, 17.3465, 0, 1, 0, 1, 3, NULL),
(102741, 124121, 0, 84.1463, 0, 1, 0, 1, 2, NULL),
(102747, 124121, 0, 75.0, 0, 1, 0, 1, 2, NULL),
(102748, 124120, 0, 68.8997, 0, 1, 0, 1, 4, NULL),
(102748, 124437, 0, 1.0, 0, 1, 0, 1, 3, NULL),
(102828, 124437, 0, 12.0, 0, 1, 0, 1, 3, NULL),
(102840, 124437, 0, 9.737, 0, 1, 0, 1, 3, NULL),
(102841, 124437, 0, 10.3673, 0, 1, 0, 1, 3, NULL),
(102844, 124437, 0, 10.2038, 0, 1, 0, 1, 3, NULL),
(102862, 124437, 0, 25.8117, 0, 1, 0, 1, 3, NULL),
(102864, 124437, 0, 61.1826, 0, 1, 0, 1, 3, NULL),
(102865, 124437, 0, 47.7574, 0, 1, 0, 1, 3, NULL),
(102866, 124437, 0, 60.1952, 0, 1, 0, 1, 3, NULL),
(102867, 124437, 0, 47.527, 0, 1, 0, 1, 3, NULL),
(102868, 124437, 0, 60.4102, 0, 1, 0, 1, 3, NULL),
(102869, 124437, 0, 46.3918, 0, 1, 0, 1, 3, NULL),
(102871, 124437, 0, 58.3822, 0, 1, 0, 1, 3, NULL),
(102872, 124437, 0, 50.0, 0, 1, 0, 1, 3, NULL),
(102873, 124437, 0, 61.298, 0, 1, 0, 1, 3, NULL),
(102874, 124437, 0, 42.4679, 0, 1, 0, 1, 3, NULL),
(102875, 124437, 0, 59.0, 0, 1, 0, 1, 3, NULL),
(102876, 124437, 0, 47.1182, 0, 1, 0, 1, 3, NULL),
(102877, 124437, 0, 56.6758, 0, 1, 0, 1, 3, NULL),
(102878, 124437, 0, 46.1979, 0, 1, 0, 1, 3, NULL),
(102886, 124117, 0, 1.31339, 0, 1, 0, 1, 2, NULL),
(102886, 124437, 0, 45.0, 0, 1, 0, 1, 3, NULL),
(102898, 124437, 0, 10.1366, 0, 1, 0, 1, 3, NULL),
(102913, 124437, 0, 15.0, 0, 1, 0, 1, 3, NULL),
(102960, 124121, 0, 70.8553, 0, 1, 0, 1, 2, NULL),
(102969, 124120, 0, 3.53467, 0, 1, 0, 2, 4, NULL),
(102969, 124437, 0, 24.5886, 0, 1, 0, 1, 3, NULL),
(103067, 124437, 0, 56.5408, 0, 1, 0, 1, 3, NULL),
(103089, 124437, 0, 16.8095, 0, 1, 0, 1, 3, NULL),
(103090, 124437, 0, 68.8047, 0, 1, 0, 1, 3, NULL),
(103162, 124437, 0, 12.4865, 0, 1, 0, 1, 3, NULL),
(103180, 124437, 0, 13.4978, 0, 1, 0, 1, 3, NULL),
(103183, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(103208, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(103210, 124437, 0, 66.1737, 0, 1, 0, 1, 3, NULL),
(103215, 124437, 0, 54.0, 0, 1, 0, 1, 3, NULL),
(103218, 124437, 0, 69.5469, 0, 1, 0, 1, 3, NULL),
(103222, 124437, 0, 44.551, 0, 1, 0, 1, 3, NULL),
(103223, 124437, 0, 15.7036, 0, 1, 0, 1, 3, NULL),
(103245, 124437, 0, 69.0, 0, 1, 0, 1, 3, NULL),
(103307, 124437, 0, 47.3329, 0, 1, 0, 1, 3, NULL),
(103326, 124120, 0, 72.7405, 0, 1, 0, 2, 4, NULL),
(103326, 124437, 0, 1.16225, 0, 1, 0, 1, 3, NULL),
(103446, 124437, 0, 71.5106, 0, 1, 0, 1, 3, NULL),
(103449, 124437, 0, 53.683, 0, 1, 0, 1, 3, NULL),
(103453, 124437, 0, 68.5176, 0, 1, 0, 1, 3, NULL),
(103540, 124117, 0, 2.17659, 0, 1, 0, 1, 2, NULL),
(103540, 124121, 0, 84.4627, 0, 1, 0, 1, 2, NULL),
(103575, 124437, 0, 19.6407, 0, 1, 0, 1, 3, NULL),
(103592, 124121, 0, 74.0, 0, 1, 0, 1, 2, NULL),
(103616, 124117, 0, 74.3107, 0, 1, 0, 1, 4, NULL),
(103631, 124117, 0, 77.0, 0, 1, 0, 1, 1, NULL),
(103639, 124121, 0, 84.8697, 0, 1, 0, 1, 2, NULL),
(103653, 124437, 0, 51.604, 0, 1, 0, 1, 3, NULL),
(103729, 124437, 0, 69.0, 0, 1, 0, 1, 3, NULL),
(103785, 124118, 0, 73.687, 0, 1, 0, 1, 2, NULL),
(103805, 124117, 0, 75.2974, 0, 1, 0, 1, 2, NULL),
(103807, 124437, 0, 21.1673, 0, 1, 0, 1, 3, NULL),
(103827, 124437, 0, 16.7263, 0, 1, 0, 1, 3, NULL),
(103841, 124121, 0, 78.0, 0, 1, 0, 1, 2, NULL),
(103851, 124437, 0, 10.765, 0, 1, 0, 1, 3, NULL),
(103876, 124437, 0, 11.6455, 0, 1, 0, 1, 3, NULL),
(103886, 124437, 0, 13.3687, 0, 1, 0, 1, 3, NULL),
(103972, 124437, 0, 42.0, 0, 1, 0, 1, 3, NULL),
(103975, 124437, 0, 37.2566, 0, 1, 0, 1, 3, NULL),
(104147, 124118, 0, 73.7366, 0, 1, 0, 1, 2, NULL),
(104220, 124437, 0, 16.2062, 0, 1, 0, 1, 3, NULL),
(104224, 124117, 0, 74.745, 0, 1, 0, 1, 3, NULL),
(104226, 124117, 0, 75.1156, 0, 1, 0, 1, 2, NULL),
(104294, 124437, 0, 41.7427, 0, 1, 0, 1, 3, NULL),
(104323, 124119, 0, 3.0, 0, 1, 0, 1, 2, NULL),
(104323, 124437, 0, 45.3938, 0, 1, 0, 1, 3, NULL),
(104328, 124437, 0, 45.3941, 0, 1, 0, 1, 3, NULL),
(104344, 124437, 0, 12.4898, 0, 1, 0, 1, 3, NULL),
(104359, 124437, 0, 53.6676, 0, 1, 0, 1, 3, NULL),
(104404, 124120, 0, 75.0, 0, 1, 0, 1, 4, NULL),
(104404, 124437, 0, 1.0, 0, 1, 0, 1, 3, NULL),
(104454, 124437, 0, 7.83138, 0, 1, 0, 1, 3, NULL),
(104459, 124437, 0, 7.61027, 0, 1, 0, 1, 3, NULL),
(104519, 124437, 0, 12.2147, 0, 1, 0, 1, 3, NULL),
(104521, 124437, 0, 9.83261, 0, 1, 0, 1, 3, NULL),
(104522, 124437, 0, 12.5781, 0, 1, 0, 1, 3, NULL),
(104523, 124437, 0, 22.8847, 0, 1, 0, 1, 3, NULL),
(104576, 124115, 0, 0.21624, 0, 1, 0, 1, 1, NULL),
(104638, 124437, 0, 7.56418, 0, 1, 0, 1, 3, NULL),
(104844, 124118, 0, 14.7956, 0, 1, 0, 1, 2, NULL),
(104845, 124121, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(105104, 124119, 0, 74.5532, 0, 1, 0, 1, 2, NULL),
(105216, 124437, 0, 15.6681, 0, 1, 0, 1, 3, NULL),
(105292, 124437, 0, 9.49875, 0, 1, 0, 1, 3, NULL),
(105360, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL),
(105361, 124437, 0, 16.6069, 0, 1, 0, 1, 3, NULL),
(105362, 124437, 0, 13.8201, 0, 1, 0, 1, 3, NULL),
(105372, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL),
(105486, 124437, 0, 12.507, 0, 1, 0, 1, 3, NULL),
(105525, 124437, 0, 42.7804, 0, 1, 0, 1, 3, NULL),
(105526, 124437, 0, 53.8348, 0, 1, 0, 1, 3, NULL),
(105554, 124437, 0, 11.4397, 0, 1, 0, 1, 3, NULL),
(105623, 124437, 0, 13.0, 0, 1, 0, 1, 3, NULL),
(105625, 124437, 0, 12.4418, 0, 1, 0, 1, 3, NULL),
(105632, 124437, 0, 10.1233, 0, 1, 0, 1, 3, NULL),
(105640, 124119, 0, 70.0, 0, 1, 0, 1, 2, NULL),
(105644, 124117, 0, 100.0, 0, 1, 0, 1, 2, NULL);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(105644, 124121, 0, 10.5263, 0, 1, 0, 1, 1, NULL),
(105654, 124121, 0, 99.1581, 0, 1, 0, 1, 2, NULL),
(105655, 124121, 0, 79.3103, 0, 1, 0, 1, 2, NULL),
(105656, 124437, 0, 7.8125, 0, 1, 0, 1, 3, NULL),
(105685, 124437, 0, 13.8485, 0, 1, 0, 1, 3, NULL),
(105686, 124437, 0, 13.3845, 0, 1, 0, 1, 3, NULL),
(105728, 124437, 0, 11.5473, 0, 1, 0, 1, 3, NULL),
(105739, 124437, 0, 10.1683, 0, 1, 0, 1, 3, NULL),
(105746, 124437, 0, 30.0, 0, 1, 0, 1, 3, NULL),
(105748, 124437, 0, 31.0, 0, 1, 0, 1, 3, NULL),
(105749, 124437, 0, 36.7608, 0, 1, 0, 1, 3, NULL),
(105750, 124437, 0, 26.7531, 0, 1, 0, 1, 3, NULL),
(105751, 124437, 0, 40.2401, 0, 1, 0, 1, 3, NULL),
(105752, 124437, 0, 7.82419, 0, 1, 0, 1, 3, NULL),
(105753, 124437, 0, 13.1036, 0, 1, 0, 1, 3, NULL),
(105759, 124437, 0, 17.0, 0, 1, 0, 1, 3, NULL),
(105785, 124437, 0, 13.1625, 0, 1, 0, 1, 3, NULL),
(105838, 124121, 0, 49.0, 0, 1, 0, 1, 2, NULL),
(105884, 124120, 0, 72.5059, 0, 1, 0, 2, 4, NULL),
(105885, 124437, 0, 10.7707, 0, 1, 0, 1, 3, NULL),
(105897, 123918, 0, 0.0640156, 0, 1, 0, 9, 11, NULL),
(105897, 124437, 0, 9.0, 0, 1, 0, 1, 3, NULL),
(105899, 124437, 0, 18.6036, 0, 1, 0, 1, 3, NULL),
(106032, 124437, 0, 12.8846, 0, 1, 0, 1, 3, NULL),
(106055, 124437, 0, 19.8465, 0, 1, 0, 1, 3, NULL),
(106109, 124437, 0, 55.1273, 0, 1, 0, 1, 3, NULL),
(106111, 124437, 0, 66.2791, 0, 1, 0, 1, 3, NULL),
(106195, 124437, 0, 61.2066, 0, 1, 0, 1, 3, NULL),
(106275, 124120, 0, 1.55883, 0, 1, 0, 2, 4, NULL),
(106275, 124437, 0, 13.7621, 0, 1, 0, 1, 3, NULL),
(106288, 124118, 0, 68.6475, 0, 1, 0, 1, 2, NULL),
(106339, 124437, 0, 10.6094, 0, 1, 0, 1, 3, NULL),
(106340, 124118, 0, 1.22005, 0, 1, 0, 1, 2, NULL),
(106340, 124437, 0, 43.7549, 0, 1, 0, 1, 3, NULL),
(106348, 124437, 0, 13.7276, 0, 1, 0, 1, 3, NULL),
(106351, 124437, 0, 7.14028, 0, 1, 0, 1, 3, NULL),
(106467, 124118, 0, 73.2761, 0, 1, 0, 1, 2, NULL),
(106526, 124437, 0, 16.3402, 0, 1, 0, 1, 3, NULL),
(106532, 124437, 0, 9.0, 0, 1, 0, 1, 3, NULL),
(106582, 124437, 0, 11.2574, 0, 1, 0, 1, 3, NULL),
(106583, 124437, 0, 12.1461, 0, 1, 0, 1, 3, NULL),
(106629, 124437, 0, 7.52056, 0, 1, 0, 1, 3, NULL),
(106630, 123918, 0, 0.0296221, 0, 1, 0, 1, 1, NULL),
(106654, 124437, 0, 12.5818, 0, 1, 0, 1, 3, NULL),
(106695, 124437, 0, 44.2305, 0, 1, 0, 1, 3, NULL),
(106752, 124437, 0, 80.5982, 0, 1, 0, 1, 3, NULL),
(106753, 124437, 0, 49.4833, 0, 1, 0, 1, 3, NULL),
(106764, 124437, 0, 9.84633, 0, 1, 0, 1, 3, NULL),
(106782, 124437, 0, 46.0, 0, 1, 0, 1, 3, NULL),
(106788, 124437, 0, 1.40496, 0, 1, 0, 1, 3, NULL),
(106804, 124118, 0, 75.5876, 0, 1, 0, 1, 2, NULL),
(106837, 124117, 0, 81.1532, 0, 1, 0, 1, 2, NULL),
(106839, 124117, 0, 79.8586, 0, 1, 0, 1, 2, NULL),
(106920, 124117, 0, 89.3591, 0, 1, 0, 1, 3, NULL),
(106990, 124437, 0, 13.5821, 0, 1, 0, 1, 3, NULL),
(107098, 124120, 0, 75.0, 0, 1, 0, 1, 4, NULL),
(107105, 124437, 0, 15.6542, 0, 1, 0, 1, 3, NULL),
(107113, 124437, 0, 9.52167, 0, 1, 0, 1, 3, NULL),
(107136, 124437, 0, 7.23741, 0, 1, 0, 1, 3, NULL),
(107217, 124437, 0, 16.5067, 0, 1, 0, 1, 3, NULL),
(107251, 124437, 0, 65.1466, 0, 1, 0, 1, 3, NULL),
(107258, 124115, 0, 0.0256098, 0, 1, 0, 1, 1, NULL),
(107266, 124437, 0, 34.3923, 0, 1, 0, 1, 3, NULL),
(107269, 124437, 0, 12.6451, 0, 1, 0, 1, 3, NULL),
(107327, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(107333, 124437, 0, 39.6131, 0, 1, 0, 1, 3, NULL),
(107342, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(107362, 124437, 0, 13.3392, 0, 1, 0, 1, 3, NULL),
(107363, 124437, 0, 12.4778, 0, 1, 0, 1, 3, NULL),
(107367, 124121, 0, 3.11192, 0, 1, 0, 1, 2, NULL),
(107367, 124437, 0, 65.4019, 0, 1, 0, 1, 3, NULL),
(107368, 124437, 0, 11.2496, 0, 1, 0, 1, 3, NULL),
(107400, 124437, 0, 23.0, 0, 1, 0, 1, 3, NULL),
(107401, 124437, 0, 12.3324, 0, 1, 0, 1, 3, NULL),
(107403, 124437, 0, 31.4533, 0, 1, 0, 1, 3, NULL),
(107439, 124437, 0, 19.7114, 0, 1, 0, 1, 3, NULL),
(107449, 124437, 0, 13.23, 0, 1, 0, 1, 3, NULL),
(107487, 124117, 0, 78.6006, 0, 1, 0, 1, 2, NULL),
(107503, 124119, 0, 74.2771, 0, 1, 0, 1, 2, NULL),
(107521, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL),
(107567, 124437, 0, 4.84214, 0, 1, 0, 1, 3, NULL),
(107588, 124437, 0, 55.7223, 0, 1, 0, 1, 3, NULL),
(107667, 124115, 0, 0.777977, 0, 1, 0, 1, 1, NULL),
(107717, 124437, 0, 13.0, 0, 1, 0, 1, 3, NULL),
(107720, 124437, 0, 11.7567, 0, 1, 0, 1, 3, NULL),
(107727, 124437, 0, 10.1064, 0, 1, 0, 1, 3, NULL),
(107753, 124117, 0, 80.7433, 0, 1, 0, 1, 2, NULL),
(107755, 124117, 0, 78.5097, 0, 1, 0, 1, 2, NULL),
(107758, 124117, 0, 71.8674, 0, 1, 0, 1, 2, NULL),
(107803, 124119, 0, 77.3304, 0, 1, 0, 1, 2, NULL),
(107805, 124119, 0, 76.1328, 0, 1, 0, 1, 2, NULL),
(107805, 124121, 0, 1.0, 0, 1, 0, 1, 2, NULL),
(107808, 124119, 0, 75.0, 0, 1, 0, 1, 2, NULL),
(107850, 124119, 0, 13.4969, 0, 1, 0, 1, 2, NULL),
(107850, 124121, 0, 5.11247, 0, 1, 0, 1, 2, NULL),
(107852, 124119, 0, 72.7655, 0, 1, 0, 1, 2, NULL),
(107881, 124119, 0, 53.8461, 0, 1, 0, 1, 2, NULL),
(107883, 124119, 0, 32.2581, 0, 1, 0, 1, 2, NULL),
(107883, 124121, 0, 2.0, 0, 1, 0, 1, 2, NULL),
(107928, 124119, 0, 1.0, 0, 1, 0, 1, 2, NULL),
(107928, 124121, 0, 78.2718, 0, 1, 0, 1, 2, NULL),
(107959, 124437, 0, 8.82161, 0, 1, 0, 1, 3, NULL),
(108014, 124115, 0, 0.142521, 0, 1, 0, 1, 1, NULL),
(108029, 124437, 0, 32.5554, 0, 1, 0, 1, 3, NULL),
(108030, 124437, 0, 20.1957, 0, 1, 0, 1, 3, NULL),
(108032, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(108096, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(108133, 124437, 0, 74.4521, 0, 1, 0, 1, 3, NULL),
(108136, 124437, 0, 9.4308, 0, 1, 0, 1, 3, NULL),
(108146, 124437, 0, 77.2343, 0, 1, 0, 1, 3, NULL),
(108153, 124437, 0, 66.5138, 0, 1, 0, 1, 3, NULL),
(108185, 124115, 0, 0.0658955, 0, 1, 0, 1, 2, NULL),
(108188, 124437, 0, 14.1819, 0, 1, 0, 1, 3, NULL),
(108190, 124437, 0, 10.4698, 0, 1, 0, 1, 3, NULL),
(108263, 124437, 0, 41.0, 0, 1, 0, 1, 3, NULL),
(108283, 124121, 0, 1.29127, 0, 1, 0, 1, 2, NULL),
(108283, 124437, 0, 43.0, 0, 1, 0, 1, 3, NULL),
(108289, 124437, 0, 32.443, 0, 1, 0, 1, 3, NULL),
(108306, 124121, 0, 2.0, 0, 1, 0, 1, 2, NULL),
(108306, 124437, 0, 40.4804, 0, 1, 0, 1, 3, NULL),
(108313, 124117, 0, 86.3223, 0, 1, 0, 1, 2, NULL),
(108322, 124117, 0, 62.144, 0, 1, 0, 1, 2, NULL),
(108489, 124437, 0, 65.7802, 0, 1, 0, 1, 3, NULL),
(108490, 124437, 0, 51.0, 0, 1, 0, 1, 3, NULL),
(108491, 124437, 0, 57.7454, 0, 1, 0, 1, 3, NULL),
(108499, 124118, 0, 74.4595, 0, 1, 0, 1, 2, NULL),
(108521, 124121, 0, 5.18903, 0, 1, 0, 1, 2, NULL),
(108521, 124437, 0, 41.0, 0, 1, 0, 1, 3, NULL),
(108526, 124119, 0, 4.27922, 0, 1, 0, 1, 2, NULL),
(108526, 124437, 0, 3.81118, 0, 1, 0, 1, 3, NULL),
(108528, 124437, 0, 11.1181, 0, 1, 0, 1, 3, NULL),
(108530, 124437, 0, 43.7463, 0, 1, 0, 1, 3, NULL),
(108538, 124119, 0, 76.7056, 0, 1, 0, 1, 2, NULL),
(108552, 124121, 0, 57.1429, 0, 1, 0, 1, 1, NULL),
(108871, 124437, 0, 12.6179, 0, 1, 0, 1, 3, NULL),
(108875, 124437, 0, 16.5538, 0, 1, 0, 1, 3, NULL),
(108876, 124437, 0, 10.8564, 0, 1, 0, 1, 3, NULL),
(108890, 124117, 0, 82.2011, 0, 1, 0, 1, 2, NULL),
(108890, 124121, 0, 1.21312, 0, 1, 0, 1, 2, NULL),
(108891, 124117, 0, 80.1068, 0, 1, 0, 1, 2, NULL),
(108927, 124121, 0, 77.0, 0, 1, 0, 1, 2, NULL),
(108935, 124119, 0, 70.4612, 0, 1, 0, 1, 2, NULL),
(108939, 124121, 0, 4.82636, 0, 1, 0, 1, 2, NULL),
(108939, 124437, 0, 39.1601, 0, 1, 0, 1, 3, NULL),
(108941, 124437, 0, 14.7656, 0, 1, 0, 1, 3, NULL),
(108942, 124437, 0, 11.7977, 0, 1, 0, 1, 3, NULL),
(108955, 124437, 0, 22.6338, 0, 1, 0, 1, 3, NULL),
(108978, 124437, 0, 3.79147, 0, 1, 0, 2, 2, NULL),
(109054, 124437, 0, 11.5623, 0, 1, 0, 1, 3, NULL),
(109083, 124437, 0, 6.87285, 0, 1, 0, 1, 3, NULL),
(109125, 124121, 0, 2.2994, 0, 1, 0, 1, 2, NULL),
(109125, 124437, 0, 44.4656, 0, 1, 0, 1, 3, NULL),
(109133, 124437, 0, 12.4031, 0, 1, 0, 1, 3, NULL),
(109138, 124437, 0, 1.57068, 0, 1, 0, 1, 1, NULL),
(109154, 124437, 0, 12.0, 0, 1, 0, 1, 3, NULL),
(109159, 124437, 0, 7.73723, 0, 1, 0, 1, 3, NULL),
(109174, 124437, 0, 12.3506, 0, 1, 0, 1, 3, NULL),
(109188, 124437, 0, 10.2395, 0, 1, 0, 1, 3, NULL),
(109189, 124437, 0, 8.75539, 0, 1, 0, 1, 3, NULL),
(109281, 124437, 0, 17.6525, 0, 1, 0, 1, 3, NULL),
(109351, 124117, 0, 69.2508, 0, 1, 0, 1, 2, NULL),
(109452, 124437, 0, 37.5164, 0, 1, 0, 1, 3, NULL),
(109463, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL),
(109473, 124437, 0, 10.2876, 0, 1, 0, 1, 3, NULL),
(109509, 124437, 0, 10.8881, 0, 1, 0, 1, 3, NULL),
(109521, 124118, 0, 81.5663, 0, 1, 0, 1, 2, NULL),
(109575, 124117, 0, 1.13308, 0, 1, 0, 1, 2, NULL),
(109575, 124437, 0, 14.111, 0, 1, 0, 1, 3, NULL),
(109584, 124437, 0, 12.8926, 0, 1, 0, 1, 3, NULL),
(109594, 124120, 0, 71.7329, 0, 1, 0, 2, 4, NULL),
(109633, 124437, 0, 63.1103, 0, 1, 0, 1, 3, NULL),
(109635, 124437, 0, 63.0, 0, 1, 0, 1, 3, NULL),
(109639, 124121, 0, 2.0, 0, 1, 0, 1, 2, NULL),
(109639, 124437, 0, 41.7706, 0, 1, 0, 1, 3, NULL),
(109640, 124121, 0, 2.0, 0, 1, 0, 1, 2, NULL),
(109640, 124437, 0, 52.0, 0, 1, 0, 1, 3, NULL),
(109647, 124437, 0, 10.1217, 0, 1, 0, 1, 3, NULL),
(109648, 124437, 0, 10.3394, 0, 1, 0, 1, 3, NULL),
(109650, 124437, 0, 9.69841, 0, 1, 0, 1, 3, NULL),
(109652, 124437, 0, 12.2916, 0, 1, 0, 1, 3, NULL),
(109653, 124121, 0, 2.0, 0, 1, 0, 1, 2, NULL),
(109670, 124437, 0, 1.25548, 0, 1, 0, 1, 3, NULL),
(109677, 124437, 0, 20.3634, 0, 1, 0, 1, 3, NULL),
(109694, 124118, 0, 70.8142, 0, 1, 0, 1, 2, NULL),
(109714, 124118, 0, 1.0, 0, 1, 0, 1, 2, NULL),
(109803, 124115, 0, 0.0411799, 0, 1, 0, 1, 1, NULL),
(109807, 124117, 0, 73.5095, 0, 1, 0, 1, 2, NULL),
(109809, 124121, 0, 84.8467, 0, 1, 0, 1, 2, NULL),
(109819, 124113, 0, 2.36498, 0, 1, 0, 1, 1, NULL),
(109826, 124437, 0, 33.1913, 0, 1, 0, 1, 3, NULL),
(109954, 124437, 0, 23.2894, 0, 1, 0, 1, 3, NULL),
(109990, 124437, 0, 12.1938, 0, 1, 0, 1, 3, NULL),
(110024, 124437, 0, 14.59, 0, 1, 0, 1, 3, NULL),
(110042, 124117, 0, 76.0, 0, 1, 0, 1, 2, NULL),
(110043, 124117, 0, 79.2164, 0, 1, 0, 1, 2, NULL),
(110050, 124117, 0, 9.35257, 0, 1, 0, 1, 2, NULL),
(110073, 124437, 0, 16.2941, 0, 1, 0, 1, 3, NULL),
(110110, 124437, 0, 9.70377, 0, 1, 0, 1, 3, NULL),
(110111, 124437, 0, 47.3233, 0, 1, 0, 1, 3, NULL),
(110253, 124113, 0, 3.89745, 0, 1, 0, 1, 1, NULL);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(110258, 124437, 0, 42.2692, 0, 1, 0, 1, 3, NULL),
(110340, 124120, 0, 74.5232, 0, 1, 0, 1, 4, NULL),
(110342, 124437, 0, 7.65335, 0, 1, 0, 1, 3, NULL),
(110347, 124437, 0, 11.8858, 0, 1, 0, 1, 3, NULL),
(110354, 124437, 0, 95.4545, 0, 1, 0, 1, 3, NULL),
(110365, 124437, 0, 14.2786, 0, 1, 0, 1, 3, NULL),
(110415, 124437, 0, 56.5891, 0, 1, 0, 1, 3, NULL),
(110418, 124437, 0, 24.2867, 0, 1, 0, 1, 3, NULL),
(110436, 124437, 0, 12.1624, 0, 1, 0, 1, 3, NULL),
(110438, 124437, 0, 10.1141, 0, 1, 0, 1, 3, NULL),
(110501, 124117, 0, 76.5379, 0, 1, 0, 1, 2, NULL),
(110562, 124117, 0, 77.226, 0, 1, 0, 1, 2, NULL),
(110577, 124437, 0, 10.4512, 0, 1, 0, 1, 3, NULL),
(110656, 124437, 0, 10.2214, 0, 1, 0, 1, 3, NULL),
(110726, 124437, 0, 17.6244, 0, 1, 0, 1, 3, NULL),
(110728, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(110805, 124437, 0, 10.243, 0, 1, 0, 1, 3, NULL),
(110832, 124437, 0, 8.3612, 0, 1, 0, 1, 3, NULL),
(110846, 124113, 0, 2.58749, 0, 1, 0, 1, 1, NULL),
(110846, 124121, 0, 75.8306, 0, 1, 0, 1, 2, NULL),
(110870, 124121, 0, 2.77286, 0, 1, 0, 1, 2, NULL),
(110870, 124437, 0, 15.5107, 0, 1, 0, 1, 3, NULL),
(110949, 124437, 0, 13.5314, 0, 1, 0, 1, 3, NULL),
(111007, 124437, 0, 7.88707, 0, 1, 0, 1, 3, NULL),
(111206, 124113, 0, 1.48856, 0, 1, 0, 1, 1, NULL),
(111206, 124117, 0, 74.5262, 0, 1, 0, 1, 2, NULL),
(111273, 124120, 0, 3.77412, 0, 1, 0, 1, 4, NULL),
(111329, 124437, 0, 15.0, 0, 1, 0, 1, 3, NULL),
(111376, 124115, 0, 5.18518, 0, 1, 0, 1, 1, NULL),
(111383, 124115, 0, 0.0866971, 0, 1, 0, 1, 1, NULL),
(111387, 124115, 0, 0.329074, 0, 1, 0, 1, 1, NULL),
(111404, 124121, 0, 77.2976, 0, 1, 0, 1, 2, NULL),
(111434, 124437, 0, 17.0, 0, 1, 0, 1, 3, NULL),
(111442, 124437, 0, 24.4749, 0, 1, 0, 1, 3, NULL),
(111445, 124437, 0, 20.4709, 0, 1, 0, 1, 3, NULL),
(111446, 124437, 0, 12.4586, 0, 1, 0, 1, 3, NULL),
(111447, 124121, 0, 5.71429, 0, 1, 0, 2, 2, NULL),
(111447, 124437, 0, 20.4762, 0, 1, 0, 1, 3, NULL),
(111459, 124437, 0, 62.1602, 0, 1, 0, 1, 3, NULL),
(111460, 124437, 0, 59.0, 0, 1, 0, 1, 3, NULL),
(111472, 124437, 0, 11.8282, 0, 1, 0, 1, 3, NULL),
(111473, 124437, 0, 13.111, 0, 1, 0, 1, 3, NULL),
(111474, 124437, 0, 11.1107, 0, 1, 0, 1, 3, NULL),
(111479, 124437, 0, 12.8448, 0, 1, 0, 1, 3, NULL),
(111484, 124437, 0, 11.248, 0, 1, 0, 1, 3, NULL),
(111485, 124437, 0, 10.2419, 0, 1, 0, 1, 3, NULL),
(111489, 124437, 0, 11.6101, 0, 1, 0, 1, 3, NULL),
(111490, 124437, 0, 12.4215, 0, 1, 0, 1, 3, NULL),
(111523, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(111527, 124120, 0, 2.32934, 0, 1, 0, 2, 4, NULL),
(111527, 124437, 0, 9.65467, 0, 1, 0, 1, 3, NULL),
(111530, 124120, 0, 1.33718, 0, 1, 0, 2, 4, NULL),
(111530, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(111557, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(111558, 124437, 0, 19.0, 0, 1, 0, 1, 3, NULL),
(111570, 124121, 0, 78.0, 0, 1, 0, 1, 2, NULL),
(111612, 124437, 0, 12.236, 0, 1, 0, 1, 3, NULL),
(111618, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(111620, 124437, 0, 14.2662, 0, 1, 0, 1, 3, NULL),
(111621, 124437, 0, 14.3785, 0, 1, 0, 1, 3, NULL),
(111632, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL),
(111633, 124437, 0, 2.0, 0, 1, 0, 1, 3, NULL),
(111635, 124437, 0, 56.5359, 0, 1, 0, 1, 3, NULL),
(111636, 124437, 0, 40.3557, 0, 1, 0, 1, 3, NULL),
(111637, 124437, 0, 41.2407, 0, 1, 0, 1, 3, NULL),
(111638, 124437, 0, 52.5453, 0, 1, 0, 1, 3, NULL),
(111643, 124121, 0, 84.6154, 0, 1, 0, 1, 1, NULL),
(111645, 124437, 0, 55.5117, 0, 1, 0, 1, 3, NULL),
(111646, 124437, 0, 63.6086, 0, 1, 0, 1, 3, NULL),
(111649, 124437, 0, 15.0, 0, 1, 0, 1, 3, NULL),
(111651, 124437, 0, 7.72125, 0, 1, 0, 1, 3, NULL),
(111653, 124437, 0, 12.1454, 0, 1, 0, 1, 3, NULL),
(111685, 124437, 0, 13.0, 0, 1, 0, 1, 3, NULL),
(111730, 124437, 0, 11.4555, 0, 1, 0, 1, 3, NULL),
(111731, 124437, 0, 10.1871, 0, 1, 0, 1, 3, NULL),
(111747, 124437, 0, 8.59992, 0, 1, 0, 1, 3, NULL),
(111749, 124437, 0, 7.41332, 0, 1, 0, 1, 3, NULL),
(111750, 124437, 0, 9.2642, 0, 1, 0, 1, 3, NULL),
(111752, 124437, 0, 11.1457, 0, 1, 0, 1, 3, NULL),
(111766, 124437, 0, 11.4029, 0, 1, 0, 1, 3, NULL),
(111767, 124437, 0, 9.0, 0, 1, 0, 1, 3, NULL),
(111768, 124437, 0, 13.636, 0, 1, 0, 1, 3, NULL),
(111769, 124437, 0, 15.544, 0, 1, 0, 1, 3, NULL),
(111821, 124437, 0, 40.0, 0, 1, 0, 1, 3, NULL),
(111823, 124437, 0, 68.5055, 0, 1, 0, 1, 3, NULL),
(111869, 124437, 0, 12.5421, 0, 1, 0, 1, 3, NULL),
(111871, 124437, 0, 14.1182, 0, 1, 0, 1, 3, NULL),
(111872, 124437, 0, 13.7676, 0, 1, 0, 1, 3, NULL),
(111921, 124437, 0, 9.49123, 0, 1, 0, 1, 3, NULL),
(111939, 124437, 0, 26.0, 0, 1, 0, 1, 3, NULL),
(112016, 124437, 0, 12.0, 0, 1, 0, 1, 3, NULL),
(112021, 124437, 0, 47.2071, 0, 1, 0, 1, 3, NULL),
(112068, 124120, 0, 75.725, 0, 1, 0, 2, 4, NULL),
(112090, 124437, 0, 50.0, 0, 1, 0, 3, 3, NULL),
(112140, 124117, 0, 1.74064, 0, 1, 0, 1, 2, NULL),
(112140, 124437, 0, 11.1106, 0, 1, 0, 1, 3, NULL),
(112319, 124437, 0, 26.0, 0, 1, 0, 1, 3, NULL),
(112321, 124437, 0, 24.0, 0, 1, 0, 1, 3, NULL),
(112336, 124121, 0, 82.7197, 0, 1, 0, 1, 2, NULL),
(112336, 124437, 0, 1.0, 0, 1, 0, 1, 3, NULL),
(112340, 124437, 0, 20.7171, 0, 1, 0, 1, 3, NULL),
(112341, 124437, 0, 21.1539, 0, 1, 0, 1, 3, NULL),
(112345, 124437, 0, 27.7216, 0, 1, 0, 1, 3, NULL),
(112444, 124121, 0, 90.1141, 0, 1, 0, 1, 2, NULL),
(112479, 124437, 0, 69.1581, 0, 1, 0, 1, 3, NULL),
(112480, 124437, 0, 55.0, 0, 1, 0, 1, 3, NULL),
(112481, 124437, 0, 57.184, 0, 1, 0, 1, 3, NULL),
(112489, 124437, 0, 13.6563, 0, 1, 0, 1, 3, NULL),
(112497, 124117, 0, 80.8848, 0, 1, 0, 1, 2, NULL),
(112530, 124437, 0, 15.1507, 0, 1, 0, 1, 3, NULL),
(112531, 124437, 0, 12.0, 0, 1, 0, 1, 3, NULL),
(112727, 124437, 0, 71.2645, 0, 1, 0, 1, 3, NULL),
(112756, 124437, 0, 9.2075, 0, 1, 0, 1, 3, NULL),
(112757, 124437, 0, 14.3134, 0, 1, 0, 1, 3, NULL),
(112758, 124437, 0, 11.2329, 0, 1, 0, 1, 3, NULL),
(112760, 124437, 0, 13.6389, 0, 1, 0, 1, 3, NULL),
(112789, 124437, 0, 13.3578, 0, 1, 0, 1, 3, NULL),
(112796, 124437, 0, 17.1246, 0, 1, 0, 1, 3, NULL),
(112821, 124437, 0, 23.2919, 0, 1, 0, 1, 3, NULL),
(112822, 124121, 0, 2.19595, 0, 1, 0, 1, 2, NULL),
(112822, 124437, 0, 19.0, 0, 1, 0, 1, 3, NULL),
(112825, 124117, 0, 75.4508, 0, 1, 0, 1, 2, NULL),
(112827, 124117, 0, 82.8802, 0, 1, 0, 1, 2, NULL),
(112905, 124120, 0, 1.79289, 0, 1, 0, 2, 4, NULL),
(112909, 124120, 0, 82.8902, 0, 1, 0, 2, 4, NULL),
(112910, 124120, 0, 79.0, 0, 1, 0, 1, 4, NULL),
(112972, 124437, 0, 6.55933, 0, 1, 0, 1, 3, NULL),
(113122, 124119, 0, 75.8915, 0, 1, 0, 1, 2, NULL),
(113122, 124121, 0, 1.24393, 0, 1, 0, 1, 2, NULL),
(113123, 124119, 0, 86.2233, 0, 1, 0, 1, 2, NULL),
(113124, 124437, 0, 13.0, 0, 1, 0, 1, 3, NULL),
(113125, 124120, 0, 1.0, 0, 1, 0, 1, 4, NULL),
(113127, 124121, 0, 74.8772, 0, 1, 0, 1, 2, NULL),
(113162, 124437, 0, 15.2322, 0, 1, 0, 1, 3, NULL),
(113184, 124117, 0, 70.0, 0, 1, 0, 1, 2, NULL),
(113198, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(113201, 124120, 0, 67.419, 0, 1, 0, 2, 4, NULL),
(113205, 124117, 0, 80.3618, 0, 1, 0, 1, 2, NULL),
(113387, 124437, 0, 63.2545, 0, 1, 0, 1, 3, NULL),
(113388, 124437, 0, 43.3234, 0, 1, 0, 1, 3, NULL),
(113408, 124121, 0, 60.0, 0, 1, 0, 1, 2, NULL),
(113568, 124120, 0, 4.38279, 0, 1, 0, 2, 4, NULL),
(113568, 124437, 0, 13.0, 0, 1, 0, 1, 3, NULL),
(113571, 124437, 0, 8.22645, 0, 1, 0, 1, 3, NULL),
(113572, 124437, 0, 11.3698, 0, 1, 0, 1, 3, NULL),
(113573, 124437, 0, 13.4378, 0, 1, 0, 1, 3, NULL),
(113597, 124437, 0, 13.8544, 0, 1, 0, 1, 3, NULL),
(113618, 124437, 0, 14.3488, 0, 1, 0, 1, 3, NULL),
(113619, 124437, 0, 12.5892, 0, 1, 0, 1, 3, NULL),
(113633, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(113634, 124437, 0, 18.5809, 0, 1, 0, 1, 3, NULL),
(113675, 124437, 0, 10.8521, 0, 1, 0, 1, 3, NULL),
(113679, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(113694, 124120, 0, 83.4546, 0, 1, 0, 2, 4, NULL),
(113706, 124437, 0, 15.4433, 0, 1, 0, 1, 3, NULL),
(113707, 124437, 0, 12.1701, 0, 1, 0, 1, 3, NULL),
(113738, 124437, 0, 15.0, 0, 1, 0, 1, 3, NULL),
(113848, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL),
(113849, 124437, 0, 14.6497, 0, 1, 0, 1, 3, NULL),
(113850, 124437, 0, 10.1103, 0, 1, 0, 1, 3, NULL),
(114255, 124437, 0, 16.0, 0, 1, 0, 1, 3, NULL),
(114442, 124437, 0, 10.3153, 0, 1, 0, 1, 3, NULL),
(114468, 124437, 0, 13.2404, 0, 1, 0, 1, 3, NULL),
(114470, 124437, 0, 14.7358, 0, 1, 0, 1, 3, NULL),
(114472, 124437, 0, 13.799, 0, 1, 0, 1, 3, NULL),
(114474, 124437, 0, 14.6945, 0, 1, 0, 1, 3, NULL),
(114480, 124120, 0, 2.0, 0, 1, 0, 2, 4, NULL),
(114480, 124121, 0, 2.30253, 0, 1, 0, 1, 2, NULL),
(114480, 124437, 0, 10.6472, 0, 1, 0, 1, 3, NULL),
(114676, 124437, 0, 9.37244, 0, 1, 0, 1, 3, NULL),
(114717, 124437, 0, 67.2045, 0, 1, 0, 1, 3, NULL),
(114793, 124437, 0, 13.4038, 0, 1, 0, 1, 3, NULL),
(114869, 124437, 0, 10.1918, 0, 1, 0, 1, 3, NULL),
(114873, 124437, 0, 1.17318, 0, 1, 0, 1, 3, NULL),
(114874, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(114875, 124437, 0, 13.7811, 0, 1, 0, 1, 3, NULL),
(114876, 124437, 0, 12.0, 0, 1, 0, 1, 3, NULL),
(114904, 124437, 0, 11.7787, 0, 1, 0, 1, 3, NULL),
(114924, 124437, 0, 12.0, 0, 1, 0, 1, 3, NULL),
(114927, 124437, 0, 15.7519, 0, 1, 0, 1, 3, NULL),
(114929, 124437, 0, 11.0, 0, 1, 0, 1, 3, NULL),
(114958, 124437, 0, 11.6946, 0, 1, 0, 1, 3, NULL),
(114959, 124437, 0, 7.57, 0, 1, 0, 1, 3, NULL),
(114998, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL),
(115014, 124437, 0, 11.351, 0, 1, 0, 1, 3, NULL),
(115272, 124437, 0, 13.0, 0, 1, 0, 1, 3, NULL),
(115273, 124437, 0, 12.1164, 0, 1, 0, 1, 3, NULL),
(115291, 124437, 0, 62.6221, 0, 1, 0, 1, 3, NULL),
(115526, 124437, 0, 10.172, 0, 1, 0, 1, 3, NULL),
(115594, 124437, 0, 13.0, 0, 1, 0, 1, 3, NULL),
(115595, 124437, 0, 14.3594, 0, 1, 0, 1, 3, NULL),
(115607, 124437, 0, 11.1474, 0, 1, 0, 1, 3, NULL),
(115665, 124121, 0, 75.6252, 0, 1, 0, 1, 2, NULL),
(115669, 124121, 0, 75.8206, 0, 1, 0, 1, 2, NULL),
(115670, 124121, 0, 75.2266, 0, 1, 0, 1, 2, NULL),
(115674, 124121, 0, 77.0, 0, 1, 0, 1, 2, NULL),
(115675, 124121, 0, 75.1523, 0, 1, 0, 1, 2, NULL),
(115677, 124121, 0, 76.4146, 0, 1, 0, 1, 2, NULL),
(115679, 124121, 0, 74.4826, 0, 1, 0, 1, 2, NULL),
(115690, 124437, 0, 11.7986, 0, 1, 0, 1, 3, NULL);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(115691, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL),
(115692, 124437, 0, 9.26805, 0, 1, 0, 1, 3, NULL),
(115724, 124437, 0, 15.0, 0, 1, 0, 1, 3, NULL),
(115738, 124437, 0, 12.8824, 0, 1, 0, 1, 3, NULL),
(115755, 124437, 0, 11.3342, 0, 1, 0, 1, 3, NULL),
(115806, 124437, 0, 13.6771, 0, 1, 0, 1, 3, NULL),
(115924, 124437, 0, 16.7479, 0, 1, 0, 1, 3, NULL),
(115927, 124121, 0, 73.522, 0, 1, 0, 1, 2, NULL),
(115954, 124437, 0, 12.6799, 0, 1, 0, 1, 3, NULL),
(116050, 124437, 0, 18.5094, 0, 1, 0, 1, 3, NULL),
(116068, 124117, 0, 2.39137, 0, 1, 0, 1, 2, NULL),
(116115, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(116116, 124437, 0, 11.7547, 0, 1, 0, 1, 3, NULL),
(116117, 124437, 0, 13.2099, 0, 1, 0, 1, 3, NULL),
(116118, 124437, 0, 11.2983, 0, 1, 0, 1, 3, NULL),
(116119, 124437, 0, 12.199, 0, 1, 0, 1, 3, NULL),
(116206, 124437, 0, 14.3686, 0, 1, 0, 1, 3, NULL),
(116218, 124437, 0, 12.8718, 0, 1, 0, 1, 3, NULL),
(116223, 124437, 0, 13.2787, 0, 1, 0, 1, 3, NULL),
(116360, 124437, 0, 14.0, 0, 1, 0, 1, 3, NULL),
(116421, 124437, 0, 15.4509, 0, 1, 0, 1, 3, NULL),
(116434, 124437, 0, 10.0, 0, 1, 0, 1, 3, NULL),
(116554, 124437, 0, 11.5894, 0, 1, 0, 1, 3, NULL),
(116555, 124437, 0, 12.7019, 0, 1, 0, 1, 3, NULL),
(117355, 124437, 0, 42.2444, 0, 1, 0, 1, 3, NULL),
(117412, 124437, 0, 11.3385, 0, 1, 0, 1, 3, NULL),
(5108521, 124121, 0, 5.18903, 0, 1, 0, 1, 2, NULL),
(5108521, 124437, 0, 41.0, 0, 1, 0, 1, 3, NULL),
(5403218, 124437, 0, 69.5469, 0, 1, 0, 1, 3, NULL),
(5403245, 124437, 0, 69.0, 0, 1, 0, 1, 3, NULL),
(5403446, 124437, 0, 71.5106, 0, 1, 0, 1, 3, NULL),
(5561387, 124115, 0, 0.329074, 0, 1, 0, 1, 1, NULL);

-- creature_template: 15 rows, 13 of them stay, of these 13 only in single columns
UPDATE `creature_template` SET `npcflag` = 3 WHERE `entry` IN (92242, 92243, 92264, 93691, 98017, 98720, 98721, 98791, 98948, 98964);
UPDATE `creature_template` SET `npcflag` = 2 WHERE `entry` IN (98135);
UPDATE `creature_template` SET `npcflag` = 4227 WHERE `entry` IN (98969);
UPDATE `creature_template` SET `npcflag` = 131 WHERE `entry` IN (99903);
DELETE FROM `creature_template` WHERE `entry` IN (360062, 360063);

-- creature_template_model: 2 rows, 0 of them stay
DELETE FROM `creature_template_model` WHERE `CreatureID` = 360062 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 360063 AND `Idx` IN (0);

-- disenchant_loot_template: 4 rows, 0 of them stay
DELETE FROM `disenchant_loot_template` WHERE `Entry` = 3626 AND `Item` IN (172230, 172231);
DELETE FROM `disenchant_loot_template` WHERE `Entry` = 3627 AND `Item` IN (172231);
DELETE FROM `disenchant_loot_template` WHERE `Entry` = 3628 AND `Item` IN (172232);

-- fishing_loot_template: 20 rows, 10 of them stay
DELETE FROM `fishing_loot_template` WHERE `Entry` = 7334 AND `Item` IN (124107, 133607, 173032, 173033);
DELETE FROM `fishing_loot_template` WHERE `Entry` = 7503 AND `Item` IN (124109, 133607, 173032, 173036);
DELETE FROM `fishing_loot_template` WHERE `Entry` = 7541 AND `Item` IN (124110, 133607, 173032, 173035);
DELETE FROM `fishing_loot_template` WHERE `Entry` = 7558 AND `Item` IN (124108, 133607, 173032, 173034);
DELETE FROM `fishing_loot_template` WHERE `Entry` = 7637 AND `Item` IN (124111, 133607, 173032, 173037);
INSERT INTO `fishing_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(7334, 124107, 0, 20.0, 0, 1, 1, 3, 5, 'Azsuna: catch'),
(7334, 133607, 0, 80.0, 0, 1, 1, 3, 5, 'Azsuna: catch'),
(7503, 124109, 0, 20.0, 0, 1, 1, 3, 5, 'Highmountain: catch'),
(7503, 133607, 0, 80.0, 0, 1, 1, 3, 5, 'Highmountain: catch'),
(7541, 124110, 0, 20.0, 0, 1, 1, 3, 5, 'Stormheim: catch'),
(7541, 133607, 0, 80.0, 0, 1, 1, 3, 5, 'Stormheim: catch'),
(7558, 124108, 0, 20.0, 0, 1, 1, 3, 5, 'Val\'sharah: catch'),
(7558, 133607, 0, 80.0, 0, 1, 1, 3, 5, 'Val\'sharah: catch'),
(7637, 124111, 0, 20.0, 0, 1, 1, 3, 5, 'Suramar: catch'),
(7637, 133607, 0, 80.0, 0, 1, 1, 3, 5, 'Suramar: catch');

-- gameobject: 5054 rows, of these 5054 only in single columns
UPDATE `gameobject` SET `id` = 246493 WHERE `guid` IN (5720046, 5720119, 5720192, 5720410, 5720514, 5720519, 5721644, 5721695, 5721845, 5721848, 5721866, 5721871, 5721873, 5721876, 5721879, 5721904, 5723271, 5723327, 5723328, 5723471, 5723506, 5723512, 5723710, 5723945, 5724487, 5724496, 5724589, 5724673, 5724681, 5724699, 5724743, 5725001, 5725097, 5725099, 5725100, 5725240, 5725251, 5725755, 5725916, 5725917, 5725918, 5725919, 5725921, 5725927, 5726100, 5726119, 5726131, 5726132, 5726191, 5726421, 5726450, 5726628, 5726630, 5726632, 5726636, 5726637, 5726639, 5726641, 5726644, 5726645, 5726669, 5726670, 5726671, 5726672, 5726679) AND `id` IN (246493, 1220021);
UPDATE `gameobject` SET `id` = 246488 WHERE `guid` IN (5720055, 5720162, 5720167, 5720295, 5720356, 5720363, 5720367, 5720386, 5720404, 5720430, 5720486, 5720659, 5720664) AND `id` IN (246488, 1220022);
UPDATE `gameobject` SET `id` = 276621 WHERE `guid` IN (5720071, 5720104, 5720112, 5720123, 5720164, 5720198, 5720239, 5720275, 5720306, 5720338, 5720383, 5720388, 5720397, 5720421, 5720457, 5720485, 5720527, 5720577, 5720587, 5720612, 5720665, 5720692, 5720705, 5720721, 5720734, 5720744, 5721255, 5721293, 5721322, 5721367, 5721396, 5721458, 5721465, 5721554, 5721571, 5721574, 5721664, 5721677, 5721691, 5721697, 5721711, 5721714, 5721734, 5721738, 5721740, 5721749, 5721757, 5721787, 5721816, 5721867, 5721881, 5721929, 5721941, 5721961, 5722001, 5722024, 5722150, 5722151, 5722160, 5722171, 5722199, 5722211, 5722236, 5722298, 5722337, 5722404, 5722423, 5722457, 5722466, 5722526, 5722550, 5722558, 5722582, 5722600, 5722638, 5722653, 5722683, 5722713, 5722722, 5722732, 5722742, 5722791, 5723974, 5724028, 5724087, 5724152, 5724196, 5724225, 5724266, 5724330, 5724342, 5724343, 5724480, 5724491, 5724507, 5724618, 5724661, 5724700, 5724723, 5724735, 5724741, 5724772, 5724782, 5724810, 5724919, 5724944, 5724948, 5724997, 5725035, 5725036, 5725044, 5725103, 5725108, 5725140, 5725162, 5725202, 5725217, 5725241, 5725339, 5725391, 5725418, 5725447, 5725497, 5725537, 5725576, 5725652, 5725677, 5725686, 5725689, 5725706, 5725719, 5725724, 5725772, 5725847, 5725905, 5725911, 5725923, 5725930, 5725955, 5725963, 5725968, 5725978, 5725984, 5726002, 5726023, 5726027, 5726036, 5726083, 5726118, 5726133, 5726200, 5726420, 5726449, 5726640, 5726649, 5726718, 5726736, 5726750, 5726780, 5726786, 5726789, 5726793, 5761254, 5761256, 5761259, 5761261, 5761262, 5761266, 5761268, 5761270, 5761273, 5761276, 5761280, 5761283, 5761285, 5761286, 5761289, 5761291, 5761295, 5761298, 5761302, 5761304, 5761307, 5761309, 5761311, 5761316, 5761320, 5761323, 5761326, 5761329, 5761331, 5761334, 5761336, 5761337, 5761341, 5761343, 5761346, 5761350, 5761355, 5761357, 5761364, 5761368, 5761370, 5761375, 5761379, 5761381, 5761383, 5761387, 5761390, 5761398, 5761401, 5761402, 5761405, 5761410, 5761414, 5761415, 5761418, 5761419, 5761421, 5761429, 5761431, 5761432, 5761434, 5761440, 5761442, 5761446, 5761451, 5761452, 5761454, 5761457, 5761458, 5761462, 5761463, 5761464, 5761467, 5761469, 5761473, 5761476, 5761478, 5761480, 5761484, 5761485, 5761488, 5761492, 5761494, 5761496, 5761497, 5761498, 5761503, 5761507, 5761509, 5761511, 5761513, 5761517, 5761518, 5761519, 5761523, 5761529, 5761532, 5761534, 5761536, 5761538, 5761539, 5761542, 5761545, 5761547, 5761548, 5761551, 5761554, 5761558, 5761562, 5761565, 5761568, 5761570, 5761571, 5761576, 5761578, 5761579, 5761581, 5761584, 5761591, 5761593, 5761595, 5761597, 5761601, 5761604, 5761605, 5761606, 5761609, 5761613, 5761614, 5761618, 5761622, 5761626, 5761627, 5761630, 5761632, 5761633, 5761639, 5761640, 5761642, 5761644, 5761646, 5761649, 5761651, 5761654, 5761657, 5761661, 5761662, 5761663, 5761666, 5761673, 5761674, 5761675, 5761676, 5761681, 5761686, 5761689, 5761691, 5761694, 5761695, 5761698, 5761699, 5761705, 5761708, 5761710, 5761712, 5761715, 5761720, 5761721, 5761722, 5761725, 5761728, 5761730, 5761732, 5761733, 5761737, 5761738, 5761741, 5761746, 5761747, 5761748, 5761750, 5761753, 5761755, 5761761, 5761764, 5761768, 5761771, 5761774, 5761776, 5761778, 5761780, 5761781, 5761789, 5761791, 5761793, 5761794, 5761797, 5761799, 5761801, 5761805, 5761808, 5761811, 5761815, 5761819, 5761823, 5761825, 5761829, 5761830, 5761834, 5761835, 5761839, 5761844, 5761847, 5761848, 5761849, 5761852, 5761856, 5761861, 5761863, 5761865, 5761868, 5761869, 5761876, 5761879, 5761880, 5761887, 5761889, 5761891, 5761894, 5761899, 5761900, 5761902, 5761904, 5761906, 5761910, 5761912, 5761918, 5761921, 5761924, 5761927, 5761929, 5761934, 5761935, 5761940, 5761942, 5761945, 5761946, 5761953, 5761955, 5761956, 5761957, 5761961, 5761963, 5761965, 5761967, 5761973, 5761975, 5761979, 5761981, 5761985, 5761987, 5761992, 5761995, 5761997, 5762000, 5762002, 5762003, 5762007, 5762012, 5762015, 5762018, 5762019, 5762022, 5762027, 5762028, 5762031, 5762032, 5762034, 5762036, 5762040, 5762042, 5762044, 5762048, 5762051, 5762053, 5762054, 5762059, 5762065, 5762068, 5762069, 5762070, 5762074, 5762076, 5762082, 5762087, 5762088, 5762093, 5762096, 5762098, 5762099, 5762103, 5762105, 5762106, 5762110, 5762111, 5762114, 5762115, 5762116, 5762120, 5762122, 5762129, 5762138, 5762141, 5762144, 5762148, 5762149, 5762150, 5762154, 5762158, 5762161, 5762162, 5762164, 5762165, 5762167, 5762173, 5762174, 5762177, 5762179, 5762183, 5762184, 5762187, 5762189, 5762190, 5762193, 5762200, 5762202, 5762206, 5762207, 5762209, 5762212, 5762216, 5762218, 5762219, 5762223, 5762227, 5762232, 5762239, 5762240, 5762243, 5762244, 5762245, 5762246, 5762249, 5762252, 5762254, 5762256, 5762260, 5762263, 5762266, 5762268, 5762271, 5762273, 5762275, 5762278, 5762279, 5762281, 5762287, 5762289, 5762292, 5762294, 5762295, 5762297, 5762302, 5762304, 5762305, 5762310, 5762314, 5762317, 5762319, 5762321, 5762325, 5762326, 5762333, 5762335, 5762336, 5762338, 5762341, 5762342, 5762348, 5762349, 5762353, 5762358, 5762359, 5762366, 5762367, 5762369, 5762371, 5762373, 5762377, 5762378, 5762383, 5762385, 5762388, 5762389, 5762390, 5762397, 5762400, 5762404, 5762405, 5762407, 5762411, 5762412, 5762415, 5762418, 5762421, 5762424, 5762428, 5762430, 5762431, 5762436, 5762437, 5762439, 5762444, 5762447, 5762449, 5762454, 5762456, 5762458, 5762462, 5762466, 5762468, 5762469, 5762470, 5762472, 5762478, 5762479, 5762482, 5762485, 5762487, 5762490, 5762493, 5762495, 5762497, 5762502, 5762504, 5762505, 5762506, 5762511, 5762512, 5762516, 5762519, 5762521, 5762522, 5762524, 5762526, 5762529, 5762532, 5762534, 5762535, 5762537, 5762539, 5762541, 5762543, 5762546, 5762549, 5762551, 5762554, 5762557, 5762558, 5762561, 5762563, 5762564, 5762567, 5762568, 5762570, 5762573, 5762579, 5762581, 5762584, 5762585, 5762587, 5762591, 5762593, 5762594, 5762600, 5762601, 5762605, 5762607, 5762609, 5762610, 5762613, 5762614, 5762619, 5762620, 5762625, 5762626, 5762629, 5762630, 5762632, 5762634, 5762638, 5762639, 5762641, 5762645, 5762647, 5762649, 5762654, 5762656, 5762659, 5762663, 5762664, 5762666, 5762668, 5762671, 5762673, 5762674, 5762678, 5762680, 5762682, 5762684, 5762685, 5762691, 5762692, 5762695, 5762698, 5762699, 5762704, 5762707, 5762710, 5762711, 5762712, 5762713, 5762717, 5762719, 5762724, 5762725, 5762727, 5762730, 5762732, 5762734, 5762741, 5762742, 5762745, 5762747, 5762752, 5762753, 5762756, 5762757, 5762760, 5762762, 5762764, 5762766, 5762767, 5762769, 5762773, 5762775, 5762780, 5762781, 5762783, 5762786, 5762787, 5762788, 5762792, 5762794, 5762796, 5762800, 5762801, 5762804, 5762807, 5762809, 5762813, 5762817, 5762819, 5762822, 5762824, 5762826, 5762831, 5762832, 5762835, 5762837, 5762840, 5762842, 5762843, 5762848, 5762850, 5762851, 5762855, 5762857, 5762859, 5762862, 5762866, 5762867, 5762869, 5762872, 5762875, 5762876, 5762879, 5762881, 5762884, 5762886, 5762889, 5762893, 5762896, 5762898, 5762902, 5762904, 5762905, 5762908, 5762910, 5762912, 5762914, 5762918, 5762921, 5762924, 5762926, 5762928, 5762932, 5762934, 5762936, 5762938, 5762941, 5762943, 5762946, 5762948, 5762949, 5762954, 5762958, 5762960, 5762963, 5762967, 5762969, 5762972, 5762975, 5762976, 5762980, 5762985, 5762987, 5762990, 5762995, 5762997, 5763000, 5763003, 5763004, 5763009, 5763011, 5763014, 5763017, 5763023, 5763025, 5763029, 5763033, 5763034, 5763042, 5763046, 5763049, 5763051, 5763056, 5763059, 5763063, 5763066, 5763068, 5763072, 5763077, 5763079, 5763081, 5763087, 5763092, 5763104, 5763107, 5763110, 5763116, 5763118, 5763124, 5763128, 5763137, 5763139, 5763143, 5763146, 5763147, 5763158, 5763165, 5763170, 5763174, 5763178, 5763182, 5763186, 5763191, 5763195, 5763201, 5763203, 5763212, 5763216, 5763224, 5763231, 5763236, 5763238, 5763239, 5763247, 5763249, 5763255, 5763259, 5763264, 5763271, 5763277, 5763282, 5763284, 5763289, 5763292, 5763301, 5763304, 5763308, 5763311, 5763316, 5763319, 5763322, 5763329, 5763332, 5763335, 5763338, 5763342, 5763345, 5763348, 5763350, 5763351, 5763355, 5763357, 5763359, 5763361, 5763364, 5763366, 5763369, 5763371, 5763372, 5763375, 5763377, 5763379, 5763381, 5763384, 5763386, 5763389, 5763391, 5763392, 5763395, 5763397, 5763399, 5763401, 5763403, 5763406, 5763410, 5763413, 5763419, 5763420, 5763425, 5763429, 5763430, 5763434, 5763435, 5763438, 5763441, 5763445, 5763450, 5763452, 5763454, 5763457, 5763460, 5763461, 5763466, 5763467, 5763470, 5763473, 5763474, 5763476, 5763480, 5763483, 5763485, 5763490, 5763493, 5763494, 5763501, 5763507, 5763509, 5765560, 5765566, 5765568, 5765570, 5765582, 5765586, 5765589, 5765593, 5765600, 5765607, 5765610, 5765614, 5765616, 5765617, 5765621, 5765624, 5765631, 5765634, 5765635, 5765639, 5765646, 5765650, 5765653, 5765655, 5765658, 5765661, 5765665, 5765666, 5765674, 5765683, 5765687, 5765699, 5765707) AND `id` IN (276621, 1220001, 1220002);
UPDATE `gameobject` SET `id` = 276623 WHERE `guid` IN (5720073, 5720075, 5720076, 5720084, 5720122, 5720171, 5720206, 5720263, 5720370, 5720425, 5720445, 5720487, 5720611, 5720653, 5720657, 5720708, 5720733, 5720736, 5720738, 5720741, 5721284, 5721292, 5721320, 5721348, 5721363, 5721372, 5721400, 5721404, 5721461, 5721469, 5721489, 5721550, 5721567, 5721617, 5721633, 5721698, 5721717, 5721736, 5721748, 5721752, 5721760, 5721798, 5721841, 5721850, 5721883, 5721902, 5721935, 5721942, 5721991, 5722009, 5722021, 5722155, 5722194, 5722214, 5722218, 5722227, 5722317, 5722324, 5722453, 5722551, 5722586, 5722588, 5722599, 5722673, 5722676, 5722736, 5722753, 5722814, 5722836, 5723959, 5723968, 5723970, 5723972, 5723978, 5723992, 5724035, 5724210, 5724309, 5724370, 5724400, 5724418, 5724451, 5724454, 5724584, 5724658, 5724708, 5724736, 5724768, 5724774, 5724866, 5724935, 5724939, 5724992, 5725006, 5725017, 5725018, 5725042, 5725150, 5725153, 5725320, 5725328, 5725332, 5725399, 5725408, 5725448, 5725455, 5725532, 5725586, 5725610, 5725678, 5725692, 5725699, 5725712, 5725770, 5725791, 5725914, 5725920, 5725926, 5725933, 5725973, 5725976, 5726012, 5726030, 5726092, 5726201, 5726209, 5726418, 5726459, 5726493, 5726496, 5726646, 5726737, 5726747, 5726777, 5726791, 5760663, 5760666, 5760667, 5760668, 5760670, 5760671, 5760673, 5760674, 5760677, 5760678, 5760679, 5760681, 5760682, 5760684, 5760686, 5760688, 5760689, 5760691, 5760693, 5760694, 5760696, 5760697, 5760698, 5760700, 5760703, 5760704, 5760706, 5760707, 5760708, 5760709, 5760710, 5760711, 5760713, 5760715, 5760716, 5760717, 5760719, 5760720, 5760722, 5760723, 5760725, 5760729, 5760730, 5760731, 5760734, 5760737, 5760738, 5760741, 5760742, 5760743, 5760744, 5760745, 5760746, 5760747, 5760749, 5760750, 5760753, 5760754, 5760755, 5760757, 5760758, 5760760, 5760764, 5760765, 5760772, 5760775, 5760776, 5760778, 5760780, 5760781, 5760782, 5760786, 5760787, 5760790, 5760795, 5760798, 5760799, 5760800, 5760801, 5760805, 5760807, 5760809, 5760810, 5760811, 5760812, 5760815, 5760816, 5760817, 5760818, 5760820, 5760822, 5760825, 5760826, 5760827, 5760830, 5760833, 5760837, 5760838, 5760842, 5760844, 5760846, 5760847, 5760849, 5760851, 5760854, 5760855, 5760857, 5760859, 5760862, 5760863, 5760864, 5760865, 5760866, 5760868, 5760870, 5760871, 5760873, 5760874, 5760878, 5760879, 5760880, 5760882, 5760883, 5760885, 5760886, 5760888, 5760890, 5760891, 5760893, 5760894, 5760896, 5760897, 5760898, 5760901, 5760902, 5760905, 5760906, 5760907, 5760910, 5760911, 5760912, 5760915, 5760916, 5760920, 5760921, 5760922, 5760924, 5760925, 5760928, 5760930, 5760931, 5760932, 5760933, 5760934, 5760936, 5760938, 5760939, 5760941, 5760943, 5760945, 5760950, 5760952, 5760953, 5760954, 5760955, 5760957, 5760959, 5760960, 5760962, 5760963, 5760964, 5760967, 5760968, 5760969, 5760970, 5760973, 5760974, 5760975, 5760976, 5760977, 5760979, 5760981, 5760982, 5760984, 5760985, 5760987, 5760991, 5760993, 5760994, 5760995, 5760997, 5760998, 5761000, 5761001, 5761002, 5761003, 5761006, 5761007, 5761008, 5761011, 5761012, 5761018, 5761019, 5761020, 5761021, 5761024, 5761026, 5761027, 5761028, 5761030, 5761031, 5761032, 5761034, 5761035, 5761036, 5761041, 5761042, 5761043, 5761045, 5761046, 5761047, 5761050, 5761051, 5761053, 5761055, 5761057, 5761058, 5761060, 5761063, 5761064, 5761065, 5761066, 5761067, 5761068, 5761070, 5761071, 5761073, 5761075, 5761076, 5761078, 5761079, 5761080, 5761085, 5761087, 5761088, 5761089, 5761090, 5761092, 5761093, 5761094, 5761097, 5761098, 5761100, 5761101, 5761102, 5761105, 5761106, 5761107, 5761109, 5761110, 5761111, 5761114, 5761115, 5761116, 5761118, 5761120, 5761123, 5761124, 5761126, 5761127, 5761128, 5761130, 5761131, 5761134, 5761135, 5761137, 5761138, 5761139, 5761142, 5761143, 5761145, 5761147, 5761149, 5761150, 5761152, 5761154, 5761157, 5761160, 5761162, 5761168, 5761170, 5761171, 5761177, 5761179, 5761183, 5761184, 5761189, 5761190, 5761191, 5761194, 5761197, 5761202, 5761204, 5761209, 5761211, 5761212, 5761215, 5761216, 5761221, 5761222, 5761225, 5761227, 5761230, 5761235, 5761237, 5761240, 5761241, 5761243, 5761244, 5761245, 5761247, 5761248, 5761251, 5761257, 5761265, 5761274, 5761281, 5761288, 5761299, 5761305, 5761315, 5761327, 5761332, 5761340, 5761353, 5761362, 5761373, 5761384, 5761393, 5761404, 5761409, 5761420, 5761427, 5761436, 5761444, 5761455, 5761461, 5761472, 5761481, 5761487, 5761490, 5761500, 5761504, 5761515, 5761526, 5761528, 5761543, 5761555, 5761559, 5761564, 5761574, 5761583, 5761585, 5761587, 5761598, 5761616, 5761617, 5761621, 5761634, 5761648, 5761652, 5761656, 5761664, 5761670, 5761684, 5761700, 5761701, 5761702, 5761711, 5761714, 5761731, 5761736, 5761744, 5761759, 5761762, 5761769, 5761782, 5761788, 5761803, 5761807, 5761813, 5761824, 5761827, 5761832, 5761842, 5761855, 5761858, 5761862, 5761881, 5761897, 5761903, 5761915, 5761916, 5761926, 5761933, 5761951, 5761959, 5761968, 5761976, 5761980, 5761982, 5762001, 5762011, 5762016, 5762021, 5762039, 5762046, 5762058, 5762060, 5762071, 5762078, 5762081, 5762084, 5762090, 5762102, 5762118, 5762124, 5762127, 5762146, 5762147, 5762153, 5762168, 5762172, 5762185, 5762195, 5762199, 5762201, 5762213, 5762224, 5762229, 5762233, 5762248, 5762258, 5762259, 5762267, 5762280, 5762283, 5762296, 5762300, 5762315, 5762329, 5762330, 5762331, 5762345, 5762355, 5762361, 5762370, 5762380, 5762382, 5762396, 5762414, 5762416, 5762422, 5762435, 5762445, 5762452, 5762455, 5762461, 5762464, 5762477, 5762489, 5762491, 5762499, 5762509, 5762523, 5762527, 5762530, 5762538, 5762547, 5762548, 5762555, 5762566, 5762576, 5762580, 5762588, 5762590, 5762599, 5762611, 5762617, 5762623, 5762635, 5762637, 5762650, 5762651, 5762660, 5762670, 5762677, 5762686, 5762693, 5762700, 5762703, 5762716, 5762718, 5762735, 5762736, 5762746, 5762748, 5762761, 5762770, 5762776, 5762779, 5762791, 5762795, 5762805, 5762814, 5762820, 5762825, 5762838, 5762845, 5762846, 5762854, 5762863, 5762870, 5762880, 5762894, 5762899, 5762907, 5762915, 5762922, 5762930, 5762939, 5762944, 5762952, 5762964, 5762970, 5762979, 5762992, 5762998, 5763008, 5763018, 5763027, 5763041, 5763054, 5763060, 5763071, 5763082, 5763100, 5763115, 5763129, 5763140, 5763157, 5763176, 5763183, 5763200, 5763220, 5763233, 5763245, 5763260, 5763272, 5763288, 5763306, 5763313, 5763326, 5763339, 5763346, 5763354, 5763362, 5763367, 5763374, 5763382, 5763387, 5763394, 5763414, 5763417, 5763426, 5763431, 5763439, 5763443, 5763456, 5763465, 5763469, 5763481, 5763487, 5763498, 5763511, 5763513, 5763514, 5763516, 5763517, 5763518, 5763520, 5763521, 5763523, 5763524, 5763526, 5763529, 5763530, 5763531, 5763532, 5763534, 5763535, 5763537, 5763542, 5763544, 5763545, 5763547, 5763549, 5763553, 5763554, 5763555, 5763557, 5763561, 5763562, 5763563, 5763564, 5763565, 5763567, 5763568, 5763570, 5763571, 5763575, 5763577, 5763578, 5763579, 5763582, 5763583, 5763584, 5763586, 5763588, 5763589, 5763590, 5763592, 5763595, 5763596, 5763597, 5763598, 5763599, 5763601, 5763603, 5763604, 5763606, 5763608, 5763609, 5763611, 5763613, 5763614, 5763616, 5763618, 5763624, 5763628, 5763632, 5763633, 5763634, 5765564, 5765581, 5765609, 5765618, 5765628, 5765644, 5765647, 5765667, 5765669, 5765684, 5765709, 5765710, 5765720, 5765721, 5765723, 5765726, 5765729, 5765730, 5765732, 5765733, 5765737, 5765738, 5765739, 5765745, 5765747, 5765748, 5765749, 5765752, 5765766) AND `id` IN (276623, 1220001, 1220002, 1220003, 1220007);
UPDATE `gameobject` SET `id` = 276622 WHERE `guid` IN (5720074, 5720082, 5720111, 5720114, 5720125, 5720188, 5720196, 5720205, 5720266, 5720289, 5720368, 5720387, 5720395, 5720405, 5720456, 5720477, 5720521, 5720560, 5720569, 5720608, 5720638, 5720689, 5720691, 5720694, 5720713, 5720729, 5720743, 5721285, 5721287, 5721302, 5721324, 5721371, 5721385, 5721415, 5721441, 5721460, 5721479, 5721548, 5721564, 5721593, 5721674, 5721685, 5721692, 5721710, 5721712, 5721720, 5721726, 5721737, 5721746, 5721754, 5721759, 5721777, 5721790, 5721834, 5721836, 5721875, 5721903, 5721905, 5721937, 5721953, 5721993, 5722006, 5722013, 5722026, 5722154, 5722168, 5722182, 5722202, 5722204, 5722223, 5722279, 5722320, 5722402, 5722435, 5722444, 5722465, 5722476, 5722549, 5722552, 5722567, 5722590, 5722603, 5722612, 5722667, 5722709, 5722721, 5722730, 5722737, 5722781, 5722813, 5723124, 5723967, 5723976, 5723991, 5724030, 5724147, 5724183, 5724213, 5724219, 5724265, 5724329, 5724339, 5724373, 5724448, 5724482, 5724502, 5724508, 5724660, 5724680, 5724684, 5724720, 5724733, 5724742, 5724773, 5724775, 5724796, 5724826, 5724942, 5724947, 5724993, 5724994, 5725027, 5725039, 5725057, 5725107, 5725114, 5725149, 5725158, 5725196, 5725211, 5725219, 5725265, 5725338, 5725362, 5725415, 5725426, 5725428, 5725520, 5725568, 5725574, 5725608, 5725662, 5725673, 5725681, 5725688, 5725702, 5725717, 5725757, 5725784, 5725793, 5725858, 5725910, 5725915, 5725928, 5725938, 5725957, 5725965, 5725971, 5725979, 5726021, 5726025, 5726032, 5726035, 5726099, 5726114, 5726122, 5726192, 5726391, 5726413, 5726448, 5726549, 5726626, 5726681, 5726717, 5726730, 5726749, 5726773, 5726781, 5726787, 5726792, 5760665, 5760669, 5760672, 5760676, 5760680, 5760683, 5760687, 5760692, 5760695, 5760699, 5760701, 5760705, 5760712, 5760714, 5760718, 5760721, 5760727, 5760728, 5760733, 5760736, 5760740, 5760748, 5760751, 5760752, 5760761, 5760763, 5760768, 5760774, 5760784, 5760789, 5760791, 5760796, 5760802, 5760803, 5760808, 5760813, 5760814, 5760821, 5760828, 5760829, 5760840, 5760843, 5760848, 5760850, 5760852, 5760856, 5760861, 5760869, 5760872, 5760875, 5760877, 5760881, 5760884, 5760889, 5760892, 5760900, 5760903, 5760904, 5760914, 5760918, 5760919, 5760923, 5760926, 5760927, 5760935, 5760937, 5760942, 5760944, 5760947, 5760956, 5760961, 5760965, 5760966, 5760971, 5760972, 5760978, 5760980, 5760983, 5760988, 5760992, 5760996, 5760999, 5761004, 5761009, 5761014, 5761017, 5761022, 5761023, 5761029, 5761033, 5761037, 5761039, 5761044, 5761049, 5761052, 5761056, 5761061, 5761062, 5761069, 5761072, 5761074, 5761077, 5761082, 5761086, 5761091, 5761096, 5761099, 5761103, 5761104, 5761108, 5761112, 5761113, 5761117, 5761121, 5761125, 5761129, 5761133, 5761136, 5761141, 5761144, 5761148, 5761153, 5761159, 5761163, 5761172, 5761181, 5761187, 5761193, 5761199, 5761208, 5761214, 5761218, 5761224, 5761232, 5761238, 5761242, 5761246, 5761249, 5761252, 5761255, 5761258, 5761260, 5761264, 5761267, 5761269, 5761271, 5761275, 5761279, 5761282, 5761284, 5761287, 5761290, 5761292, 5761297, 5761301, 5761303, 5761306, 5761308, 5761312, 5761318, 5761321, 5761325, 5761328, 5761330, 5761333, 5761335, 5761339, 5761342, 5761344, 5761348, 5761354, 5761356, 5761363, 5761367, 5761371, 5761376, 5761380, 5761382, 5761385, 5761388, 5761397, 5761400, 5761403, 5761407, 5761411, 5761413, 5761416, 5761417, 5761422, 5761425, 5761430, 5761433, 5761439, 5761441, 5761445, 5761447, 5761449, 5761453, 5761456, 5761459, 5761460, 5761465, 5761468, 5761471, 5761474, 5761475, 5761477, 5761479, 5761483, 5761486, 5761489, 5761491, 5761493, 5761495, 5761499, 5761502, 5761508, 5761510, 5761512, 5761514, 5761516, 5761522, 5761524, 5761527, 5761531, 5761533, 5761537, 5761540, 5761544, 5761546, 5761549, 5761552, 5761557, 5761560, 5761563, 5761566, 5761567, 5761569, 5761572, 5761577, 5761580, 5761582, 5761586, 5761588, 5761589, 5761594, 5761596, 5761600, 5761603, 5761610, 5761611, 5761612, 5761615, 5761624, 5761625, 5761628, 5761629, 5761631, 5761635, 5761637, 5761641, 5761643, 5761645, 5761647, 5761650, 5761655, 5761658, 5761660, 5761665, 5761667, 5761668, 5761671, 5761678, 5761680, 5761683, 5761688, 5761690, 5761692, 5761696, 5761697, 5761703, 5761704, 5761707, 5761709, 5761713, 5761717, 5761718, 5761719, 5761724, 5761726, 5761727, 5761734, 5761735, 5761739, 5761743, 5761745, 5761749, 5761752, 5761754, 5761756, 5761760, 5761763, 5761766, 5761770, 5761772, 5761773, 5761775, 5761785, 5761787, 5761790, 5761792, 5761795, 5761796, 5761802, 5761806, 5761810, 5761812, 5761814, 5761817, 5761821, 5761822, 5761826, 5761828, 5761831, 5761838, 5761841, 5761845, 5761851, 5761854, 5761857, 5761859, 5761864, 5761867, 5761871, 5761873, 5761875, 5761877, 5761885, 5761886, 5761888, 5761890, 5761893, 5761898, 5761901, 5761905, 5761908, 5761909, 5761911, 5761917, 5761925, 5761931, 5761932, 5761938, 5761939, 5761941, 5761944, 5761947, 5761952, 5761954, 5761958, 5761960, 5761964, 5761966, 5761970, 5761971, 5761972, 5761977, 5761978, 5761986, 5761989, 5761990, 5761991, 5761994, 5761998, 5762005, 5762006, 5762010, 5762014, 5762017, 5762020, 5762024, 5762026, 5762029, 5762030, 5762033, 5762037, 5762038, 5762043, 5762045, 5762049, 5762052, 5762056, 5762061, 5762064, 5762067, 5762072, 5762073, 5762075, 5762083, 5762085, 5762091, 5762094, 5762095, 5762097, 5762101, 5762104, 5762107, 5762108, 5762109, 5762112, 5762119, 5762121, 5762123, 5762125, 5762134, 5762137, 5762142, 5762145, 5762151, 5762152, 5762155, 5762159, 5762163, 5762166, 5762169, 5762170, 5762175, 5762176, 5762180, 5762182, 5762186, 5762188, 5762191, 5762192, 5762194, 5762196, 5762203, 5762204, 5762208, 5762210, 5762215, 5762217, 5762220, 5762222, 5762226, 5762230, 5762236, 5762238, 5762241, 5762242, 5762247, 5762250, 5762253, 5762255, 5762257, 5762262, 5762265, 5762269, 5762270, 5762272, 5762276, 5762277, 5762282, 5762284, 5762286, 5762288, 5762290, 5762298, 5762301, 5762303, 5762306, 5762308, 5762309, 5762311, 5762316, 5762324, 5762328, 5762332, 5762334, 5762337, 5762340, 5762344, 5762346, 5762351, 5762356, 5762357, 5762362, 5762363, 5762365, 5762368, 5762372, 5762374, 5762375, 5762376, 5762384, 5762386, 5762387, 5762392, 5762394, 5762399, 5762402, 5762410, 5762413, 5762417, 5762419, 5762420, 5762426, 5762427, 5762429, 5762433, 5762438, 5762440, 5762442, 5762446, 5762450, 5762451, 5762453, 5762457, 5762459, 5762463, 5762465, 5762467, 5762473, 5762475, 5762481, 5762484, 5762486, 5762488, 5762492, 5762496, 5762500, 5762501, 5762503, 5762508, 5762510, 5762513, 5762515, 5762518, 5762520, 5762525, 5762528, 5762531, 5762533, 5762536, 5762540, 5762542, 5762544, 5762545, 5762550, 5762552, 5762553, 5762556, 5762559, 5762560, 5762562, 5762565, 5762569, 5762571, 5762575, 5762578, 5762582, 5762583, 5762586, 5762589, 5762592, 5762596, 5762597, 5762602, 5762603, 5762606, 5762608, 5762612, 5762616, 5762618, 5762621, 5762624, 5762627, 5762628, 5762631, 5762633, 5762636, 5762640, 5762642, 5762644, 5762648, 5762652, 5762655, 5762657, 5762658, 5762661, 5762665, 5762669, 5762672, 5762675, 5762676, 5762679, 5762681, 5762683, 5762688, 5762689, 5762694, 5762696, 5762697, 5762702, 5762705, 5762706, 5762709, 5762714, 5762715, 5762721, 5762723, 5762726, 5762728, 5762729, 5762731, 5762738, 5762740, 5762743, 5762744, 5762749, 5762750, 5762754, 5762755, 5762758, 5762763, 5762765, 5762768, 5762771, 5762774, 5762777, 5762778, 5762782, 5762784, 5762785, 5762789, 5762790, 5762793, 5762798, 5762799, 5762802, 5762806, 5762808, 5762810, 5762816, 5762818, 5762821, 5762823, 5762827, 5762830, 5762833, 5762836, 5762839, 5762841, 5762844, 5762847, 5762849, 5762853, 5762856, 5762858, 5762861, 5762865, 5762868, 5762871, 5762874, 5762877, 5762878, 5762882, 5762885, 5762887, 5762892, 5762895, 5762897, 5762901, 5762903, 5762906, 5762909, 5762911, 5762913, 5762916, 5762919, 5762923, 5762925, 5762929, 5762933, 5762935, 5762937, 5762940, 5762942, 5762945, 5762947, 5762950, 5762956, 5762959, 5762962, 5762965, 5762968, 5762971, 5762973, 5762978, 5762982, 5762986, 5762988, 5762993, 5762996, 5762999, 5763001, 5763006, 5763010, 5763012, 5763015, 5763022, 5763024, 5763028, 5763030, 5763039, 5763043, 5763047, 5763050, 5763055, 5763057, 5763061, 5763064, 5763069, 5763076, 5763078, 5763080, 5763085, 5763090, 5763102, 5763105, 5763113, 5763117, 5763120, 5763127, 5763134, 5763138, 5763142, 5763145, 5763150, 5763164, 5763167, 5763171, 5763177, 5763181, 5763184, 5763189, 5763197, 5763202, 5763207, 5763215, 5763222, 5763228, 5763234, 5763237, 5763240, 5763248, 5763251, 5763256, 5763262, 5763269, 5763274, 5763278, 5763285, 5763291, 5763297, 5763302, 5763307, 5763310, 5763315, 5763318, 5763324, 5763330, 5763333, 5763337, 5763341, 5763343, 5763347, 5763349, 5763353, 5763356, 5763358, 5763360, 5763363, 5763365, 5763368, 5763370, 5763373, 5763376, 5763378, 5763380, 5763383, 5763385, 5763388, 5763390, 5763393, 5763396, 5763398, 5763400, 5763402, 5763405, 5763409, 5763411, 5763415, 5763416, 5763421, 5763422, 5763427, 5763428, 5763432, 5763433, 5763436, 5763440, 5763446, 5763447, 5763451, 5763455, 5763458, 5763459, 5763463, 5763468) AND `id` IN (276622, 1220001, 1220002, 1220004, 1220005, 1220006);
UPDATE `gameobject` SET `id` = 276622 WHERE `guid` IN (5763471, 5763475, 5763478, 5763479, 5763482, 5763484, 5763489, 5763492, 5763495, 5763503, 5763508, 5763510, 5763512, 5763515, 5763519, 5763522, 5763527, 5763528, 5763533, 5763536, 5763543, 5763548, 5763550, 5763556, 5763559, 5763560, 5763566, 5763573, 5763576, 5763580, 5763581, 5763587, 5763591, 5763593, 5763600, 5763602, 5763607, 5763610, 5763615, 5763619, 5763629, 5763635, 5765559, 5765565, 5765567, 5765574, 5765585, 5765591, 5765592, 5765595, 5765601, 5765608, 5765615, 5765620, 5765622, 5765623, 5765630, 5765632, 5765636, 5765649, 5765651, 5765652, 5765657, 5765660, 5765662, 5765668, 5765672, 5765676, 5765686, 5765698, 5765713, 5765728, 5765731, 5765735, 5765742, 5765751, 5765772) AND `id` IN (276622, 1220001, 1220002, 1220004, 1220005, 1220006);
UPDATE `gameobject` SET `id` = 276234 WHERE `guid` IN (5720090, 5720127, 5720168, 5720172, 5720176, 5720186, 5720197, 5720199, 5720207, 5720208, 5720213, 5720264, 5720265, 5720268, 5720273, 5720303, 5720355, 5720357, 5720371, 5720382, 5720433, 5720472, 5720572, 5720591, 5720602, 5720609, 5720610, 5720614, 5720621, 5720656, 5720658, 5720693, 5720728, 5720730, 5720737, 5720742, 5721375, 5721795, 5721926, 5721931, 5721938, 5721949, 5721955, 5721959, 5722012, 5722019, 5722027, 5722108, 5722140, 5722148, 5722190, 5722197, 5722208, 5722221, 5722240, 5722282, 5722321, 5722344, 5722356, 5722368, 5722385, 5722411, 5722432, 5722438, 5722443, 5722452, 5722463, 5722475, 5722546, 5722554, 5722564, 5722569, 5722580, 5722587, 5722594, 5722596, 5722619, 5722625, 5722664, 5722674, 5722686, 5722708, 5722720, 5722738, 5722744, 5722872, 5723094, 5726634, 5763637, 5763639, 5763640, 5763647, 5763650, 5763654, 5763656, 5763659, 5763660, 5763662, 5763669, 5763670, 5763674, 5763679, 5763682, 5763683, 5763684, 5763686, 5763690, 5763693, 5763694, 5763704, 5763706, 5763707, 5763709, 5763710, 5763713, 5763714, 5763717, 5763720, 5763721, 5763726, 5763727, 5763729, 5763730, 5763732, 5763735, 5763758, 5763785, 5763789, 5763791, 5764759, 5764763, 5764766, 5764769, 5764776, 5764778, 5764781, 5764784, 5764788, 5764791, 5764795, 5764797, 5764801, 5764803, 5764806, 5764809, 5764813, 5764815, 5764818, 5764822, 5764825, 5764827, 5764830, 5764832, 5764836, 5764838, 5764842, 5764845, 5764848, 5764850, 5764853, 5764855, 5764858, 5764860, 5764864, 5764866, 5764871, 5764876, 5764879, 5764881, 5764884, 5764886, 5764889, 5764891, 5764895, 5764900, 5764908, 5764910, 5764915, 5764917, 5764920, 5764926, 5764929, 5764931, 5764936, 5764939, 5764942, 5764945, 5764948, 5764952, 5764957, 5764960, 5764963, 5764965, 5764969, 5764971, 5764974, 5764976, 5764979, 5764982, 5764986, 5764988, 5764991, 5764993, 5764996, 5764998, 5765003, 5765005, 5765008, 5765010, 5765013, 5765015, 5765018, 5765021, 5765025, 5765027, 5765031, 5765035, 5765040, 5765044, 5765047, 5765049, 5765052, 5765054, 5765057, 5765059, 5765064, 5765066, 5765071, 5765075, 5765078, 5765080, 5765083, 5765085, 5765088, 5765090, 5765093, 5765096, 5765100, 5765102, 5765106, 5765108, 5765111, 5765113, 5765117, 5765120, 5765125, 5765128, 5765133, 5765135, 5765139, 5765142, 5765146, 5765148, 5765151, 5765154, 5765160, 5765162, 5765165, 5765168, 5765172, 5765174, 5765177, 5765179, 5765182, 5765184, 5765187, 5765190, 5765196, 5765200, 5765203, 5765206, 5765210, 5765212, 5765215, 5765219, 5765222, 5765224, 5765229, 5765232, 5765235, 5765237, 5765242, 5765245, 5765249, 5765253, 5765257, 5765259, 5765264, 5765266, 5765269, 5765272, 5765276, 5765278, 5765283, 5765285, 5765288, 5765292, 5765296, 5765298, 5765301, 5765304, 5765308, 5765311, 5765314, 5765316, 5765319, 5765321, 5765326, 5765328, 5765333, 5765335, 5765338, 5765343, 5765346, 5765349, 5765353, 5765355, 5765358, 5765362, 5765365, 5765369, 5765373, 5765376, 5765380, 5765382, 5765386, 5765388, 5765392, 5765394, 5765397, 5765399, 5765403, 5765405, 5765408, 5765411, 5765414, 5765416, 5765420, 5765424, 5765427, 5765431, 5765434, 5765437, 5765441, 5765443, 5765447, 5765449, 5765455, 5765458, 5765461, 5765463, 5765466, 5765468, 5765471, 5765473, 5765476, 5765478, 5765481, 5765483) AND `id` IN (276234, 1220008, 1220009);
UPDATE `gameobject` SET `id` = 276236 WHERE `guid` IN (5720121, 5720174, 5720195, 5720204, 5720214, 5720267, 5720302, 5720364, 5720418, 5720494, 5720603, 5720613, 5720650, 5720723, 5720732, 5720746, 5725141, 5725161, 5725167, 5725195, 5725205, 5725206, 5725208, 5725210, 5725268, 5725303, 5725377, 5725384, 5725394, 5725401, 5725417, 5725434, 5725437, 5725446, 5725459, 5725460, 5725469, 5725517, 5725521, 5725528, 5725535, 5725536, 5725543, 5725580, 5725581, 5725609, 5725640, 5725655, 5725660, 5725661, 5725669, 5725675, 5725690, 5725693, 5725700, 5725701, 5725704, 5725707, 5725708, 5725723, 5725756, 5725790, 5725795, 5725880, 5725912, 5725922, 5725925, 5725929, 5725936, 5725956, 5725958, 5725974, 5725975, 5725992, 5726005, 5726011, 5726013, 5726022, 5763642, 5763653, 5763658, 5763666, 5763671, 5763680, 5763685, 5763692, 5763697, 5763708, 5763712, 5763716, 5763725, 5763728, 5763731, 5763774, 5763790, 5763792, 5763793, 5763795, 5763796, 5763798, 5763799, 5763802, 5763804, 5763805, 5763807, 5763809, 5763812, 5763813, 5763814, 5763816, 5763817, 5763819, 5763820, 5763822, 5763824, 5763825, 5763827, 5763828, 5763830, 5763831, 5763833, 5763834, 5763835, 5763837, 5763838, 5763840, 5763841, 5763843, 5763844, 5763845, 5763848, 5763849, 5763851, 5763853, 5763855, 5763856, 5763857, 5763859, 5763860, 5763863, 5763864, 5763866, 5763867, 5763868, 5763870, 5763871, 5763873, 5763874, 5763876, 5763877, 5763880, 5763883, 5763885, 5763889, 5763890, 5763892, 5763893, 5763895, 5763899, 5763900, 5763904, 5763905, 5763909, 5763910, 5763911, 5763913, 5763914, 5763916, 5763917, 5763919, 5763920, 5763921, 5763925, 5763926, 5763930, 5763932, 5763934, 5763936, 5763938, 5763941, 5763944, 5763947, 5763948, 5763950, 5763951, 5763954, 5763958, 5763960, 5763962, 5763963, 5763968, 5763969, 5763970, 5763972, 5763973, 5763976, 5763978, 5763982, 5763983, 5763984, 5763986, 5763987, 5763990, 5763991, 5763994, 5763997, 5763998, 5764002, 5764003, 5764007, 5764008, 5764010, 5764012, 5764014, 5764021, 5764022, 5764028, 5764029, 5764032, 5764033, 5764034, 5764035, 5764038, 5764039, 5764041, 5764043, 5764045, 5764048, 5764049, 5764050, 5764052, 5764053, 5764055, 5764056, 5764058, 5764059, 5764060, 5764062, 5764063, 5764065, 5764066, 5764068, 5764069, 5764070, 5764072, 5764074, 5764076, 5764077, 5764079, 5764080, 5764081, 5764083, 5764084, 5764086, 5764087, 5764089, 5764090, 5764091, 5764094, 5764095, 5764097, 5764100, 5764103, 5764104, 5764105, 5764107, 5764109, 5764111, 5764112, 5764114, 5764115, 5764116, 5764119, 5764120, 5764122, 5764124, 5764129, 5764130, 5764131, 5764133, 5764134, 5764136, 5764137, 5764140, 5764141, 5764142, 5764146, 5764148, 5764150, 5764151, 5764153, 5764154, 5764155, 5764157, 5764158, 5764161, 5764162, 5764164, 5764165, 5764167, 5764170, 5764171, 5764173, 5764174, 5764176, 5764177, 5764178, 5764180, 5764182, 5764184, 5764185, 5764187, 5764188, 5764191, 5764193, 5764194, 5764196, 5764197, 5764199, 5764200, 5764201, 5764205, 5764206, 5764208, 5764210, 5764212, 5764213, 5764214, 5764216, 5764217, 5764220, 5764221, 5764223, 5764225, 5764226, 5764230, 5764231, 5764236, 5764237, 5764240, 5764241, 5764242, 5764247, 5764248, 5764254, 5764255, 5764257, 5764258, 5764259, 5764261, 5764262, 5764264, 5764265, 5764269, 5764270, 5764271, 5764273, 5764274) AND `id` IN (276236, 1220008, 1220010);
UPDATE `gameobject` SET `id` = 276238 WHERE `guid` IN (5721286, 5721319, 5721381, 5721434, 5721446, 5721447, 5721467, 5721468, 5721552, 5721553, 5721565, 5721566, 5721569, 5721590, 5721592, 5721615, 5721646, 5721665, 5721688, 5721689, 5721694, 5721703, 5721718, 5721721, 5721742, 5721745, 5721747, 5721762, 5721789, 5723952, 5723973, 5723979, 5723986, 5724017, 5724048, 5724085, 5724181, 5724217, 5724284, 5724334, 5724344, 5724372, 5724442, 5724501, 5724573, 5724581, 5724631, 5724659, 5724676, 5724705, 5724710, 5724734, 5724746, 5724771, 5724903, 5724940, 5724996, 5725004, 5725016, 5725032, 5725056, 5725078, 5725105, 5725111, 5725115, 5726110, 5726195, 5726394, 5726452, 5726457, 5726462, 5726544, 5726546, 5726548, 5726550, 5760400, 5760401, 5760403, 5760405, 5760406, 5760409, 5760410, 5760412, 5760413, 5760414, 5760416, 5760417, 5760420, 5760421, 5760424, 5760425, 5760426, 5760428, 5760429, 5760432, 5760433, 5760435, 5760436, 5760437, 5760439, 5760440, 5760443, 5760444, 5760446, 5760447, 5760448, 5760451, 5760452, 5760457, 5760458, 5760460, 5760461, 5760462, 5760464, 5760466, 5760469, 5760470, 5760473, 5760474, 5760476, 5760478, 5760479, 5760481, 5760482, 5760484, 5760485, 5760487, 5760489, 5760493, 5760496, 5760498, 5760500, 5760503, 5760505, 5760508, 5760511, 5760516, 5760517, 5760519, 5760523, 5760524, 5760526, 5760528, 5760530, 5760531, 5760533, 5760534, 5760535, 5760537, 5760538, 5760540, 5760541, 5760543, 5760545, 5760546, 5760549, 5760550, 5760555, 5760556, 5760558, 5760560, 5760561, 5760563, 5760564, 5760568, 5760570, 5760572, 5760573, 5760574, 5760577, 5760578, 5760582, 5760583, 5760585, 5760586, 5760587, 5760589, 5760590, 5760595, 5760596, 5760598, 5760599, 5760600, 5760602, 5760604, 5760607, 5760608, 5760612, 5760613, 5760614, 5760617, 5760618, 5760620, 5760621, 5760624, 5760625, 5760626, 5760628, 5760629, 5760631, 5760632, 5760634, 5760636, 5760637, 5760638, 5760640, 5760641, 5760643, 5760644, 5760646, 5760647, 5760648, 5760652, 5760653, 5760654, 5760656, 5760657, 5760659, 5760661, 5764277, 5764281, 5764285, 5764293, 5764296, 5764299, 5764304, 5764308, 5764311, 5764316, 5764319, 5764323, 5764327, 5764330, 5764333, 5764338, 5764341, 5764345, 5764354, 5764358, 5764361, 5764366, 5764369, 5764373, 5764379, 5764383, 5764386, 5764390, 5764395, 5764399, 5764403, 5764406, 5764410, 5764414, 5764417, 5764423, 5764427, 5764431, 5764434, 5764439, 5764443, 5764447, 5764453, 5764457, 5764460, 5764465, 5764470, 5764474, 5764480, 5764483, 5764487, 5764493, 5764496, 5764501, 5764506, 5764510, 5764515, 5764524, 5764531, 5764535, 5764540, 5764544, 5764548, 5764554, 5764560, 5764564, 5764570, 5764574, 5764577, 5764584, 5764591, 5764594, 5764599, 5764604, 5764612, 5764619, 5764622, 5764629, 5764639, 5764643, 5764648, 5764658, 5764663, 5764668, 5764673, 5764679, 5764683, 5764689, 5764692, 5764695, 5764700, 5764703, 5764708, 5764712, 5764716, 5764720, 5764728, 5764731, 5764734, 5764739, 5764743, 5764747, 5764752, 5764755) AND `id` IN (276238, 1220008, 1220011);
UPDATE `gameobject` SET `id` = 276237 WHERE `guid` IN (5721304, 5721374, 5721377, 5721387, 5721455, 5721516, 5721561, 5721576, 5721610, 5721648, 5721693, 5721713, 5721741, 5721758, 5721791, 5721835, 5721925, 5721927, 5721934, 5721936, 5721943, 5721950, 5721951, 5721956, 5721962, 5722004, 5722015, 5722020, 5722023, 5722030, 5722119, 5722122, 5722141, 5722172, 5722177, 5722191, 5722206, 5722207, 5722220, 5722224, 5722230, 5722244, 5722299, 5722309, 5722325, 5722352, 5722353, 5722364, 5722372, 5722377, 5722403, 5722419, 5722420, 5722434, 5722440, 5722441, 5722447, 5722456, 5722458, 5722474, 5722530, 5722540, 5722553, 5722562, 5722563, 5722566, 5722573, 5722575, 5722584, 5722589, 5722591, 5722595, 5722597, 5722608, 5722624, 5722661, 5722663, 5722668, 5722675, 5722678, 5722703, 5722711, 5722716, 5722724, 5722739, 5722741, 5722859, 5722970, 5723017, 5725998, 5726447, 5726497, 5726547, 5760399, 5760404, 5760408, 5760411, 5760415, 5760418, 5760423, 5760427, 5760431, 5760434, 5760438, 5760442, 5760445, 5760450, 5760454, 5760459, 5760463, 5760467, 5760472, 5760477, 5760480, 5760483, 5760488, 5760494, 5760499, 5760506, 5760515, 5760518, 5760525, 5760529, 5760532, 5760536, 5760539, 5760542, 5760547, 5760552, 5760557, 5760562, 5760567, 5760571, 5760575, 5760579, 5760584, 5760588, 5760591, 5760597, 5760601, 5760605, 5760611, 5760616, 5760619, 5760623, 5760627, 5760630, 5760633, 5760639, 5760642, 5760645, 5760650, 5760655, 5760658, 5760662, 5764757, 5764758, 5764762, 5764764, 5764765, 5764767, 5764773, 5764775, 5764777, 5764779, 5764780, 5764783, 5764786, 5764787, 5764790, 5764793, 5764794, 5764796, 5764798, 5764800, 5764802, 5764804, 5764805, 5764807, 5764810, 5764811, 5764814, 5764816, 5764817, 5764819, 5764823, 5764824, 5764826, 5764828, 5764829, 5764831, 5764833, 5764834, 5764837, 5764840, 5764841, 5764844, 5764846, 5764847, 5764849, 5764851, 5764852, 5764854, 5764856, 5764857, 5764859, 5764861, 5764863, 5764865, 5764867, 5764869, 5764875, 5764877, 5764878, 5764880, 5764882, 5764883, 5764885, 5764887, 5764888, 5764890, 5764892, 5764893, 5764898, 5764901, 5764906, 5764909, 5764912, 5764914, 5764916, 5764918, 5764919, 5764923, 5764927, 5764928, 5764930, 5764932, 5764935, 5764937, 5764940, 5764941, 5764943, 5764946, 5764947, 5764949, 5764953, 5764954, 5764959, 5764961, 5764962, 5764964, 5764966, 5764967, 5764970, 5764972, 5764973, 5764975, 5764977, 5764978, 5764980, 5764983, 5764984, 5764987, 5764989, 5764990, 5764992, 5764994, 5764995, 5764997, 5765001, 5765002, 5765004, 5765006, 5765007, 5765009, 5765011, 5765012, 5765014, 5765016, 5765017, 5765019, 5765023, 5765024, 5765026, 5765028, 5765030, 5765032, 5765037, 5765038, 5765042, 5765045, 5765046, 5765048, 5765050, 5765051, 5765053, 5765055, 5765056, 5765058, 5765060, 5765063, 5765065, 5765067, 5765069, 5765070, 5765074, 5765076, 5765077, 5765079, 5765081, 5765082, 5765084, 5765086, 5765087, 5765089, 5765091, 5765092, 5765094, 5765098, 5765099, 5765101, 5765104, 5765105, 5765107, 5765109, 5765110, 5765112, 5765115, 5765116, 5765118, 5765121, 5765123, 5765126, 5765129, 5765130, 5765134, 5765136, 5765137, 5765141, 5765144, 5765145, 5765147, 5765149, 5765150, 5765153, 5765155, 5765157, 5765161, 5765163, 5765164, 5765167, 5765169, 5765170, 5765173, 5765175, 5765176, 5765178, 5765180, 5765181, 5765183, 5765185, 5765186, 5765189, 5765193, 5765194, 5765197, 5765201, 5765202, 5765205, 5765207, 5765209, 5765211, 5765213, 5765214, 5765216, 5765220, 5765221, 5765223, 5765227, 5765228, 5765231, 5765233, 5765234, 5765236, 5765238, 5765239, 5765244, 5765247, 5765248, 5765251, 5765254, 5765256, 5765258, 5765261, 5765262, 5765265, 5765267, 5765268, 5765270, 5765273, 5765275, 5765277, 5765280, 5765282, 5765284, 5765286, 5765287, 5765290, 5765293, 5765294, 5765297, 5765299, 5765300, 5765303, 5765305, 5765307, 5765309, 5765312, 5765313, 5765315, 5765317, 5765318, 5765320, 5765322, 5765323, 5765327, 5765329, 5765330, 5765334, 5765336, 5765337, 5765339, 5765344, 5765345, 5765347, 5765350, 5765352, 5765354, 5765356, 5765357, 5765361, 5765363, 5765364, 5765368, 5765370, 5765371, 5765375, 5765377, 5765378, 5765381, 5765383, 5765384, 5765387, 5765389, 5765391, 5765393, 5765395, 5765396, 5765398, 5765400, 5765402, 5765404, 5765406, 5765407, 5765410, 5765412, 5765413, 5765415, 5765418, 5765419, 5765421, 5765425, 5765426, 5765430, 5765432, 5765433, 5765435, 5765438, 5765440, 5765442, 5765444, 5765446, 5765448, 5765450, 5765454, 5765456, 5765459, 5765460, 5765462, 5765464, 5765465, 5765467, 5765469, 5765470, 5765472, 5765474, 5765475, 5765477, 5765479, 5765480, 5765482, 5765484) AND `id` IN (276237, 1220008, 1220013, 1220014);
UPDATE `gameobject` SET `id` = 246490 WHERE `guid` IN (5721382, 5721383, 5721384, 5721577, 5721582, 5721764) AND `id` IN (246490, 1220024);
UPDATE `gameobject` SET `id` = 276239 WHERE `guid` IN (5721540, 5723950, 5723953, 5723960, 5723969, 5723975, 5723977, 5723981, 5723982, 5723987, 5723997, 5723998, 5724046, 5724047, 5724059, 5724061, 5724098, 5724149, 5724151, 5724197, 5724207, 5724246, 5724247, 5724296, 5724303, 5724322, 5724337, 5724341, 5724358, 5724371, 5724374, 5724381, 5724408, 5724443, 5724499, 5724506, 5724572, 5724576, 5724578, 5724580, 5724617, 5724619, 5724656, 5724657, 5724662, 5724664, 5724668, 5724679, 5724697, 5724706, 5724709, 5724715, 5724724, 5724731, 5724740, 5724744, 5724756, 5724763, 5724779, 5724832, 5724885, 5724920, 5724934, 5724941, 5724995, 5724999, 5725002, 5725003, 5725005, 5725015, 5725028, 5725029, 5725040, 5725045, 5725046, 5725066, 5725077, 5725096, 5725104, 5725106, 5725109, 5725110, 5725112, 5725113, 5726064, 5726109, 5726113, 5764275, 5764276, 5764278, 5764280, 5764283, 5764284, 5764286, 5764288, 5764292, 5764294, 5764295, 5764297, 5764298, 5764300, 5764302, 5764303, 5764305, 5764307, 5764309, 5764310, 5764313, 5764314, 5764315, 5764317, 5764318, 5764321, 5764322, 5764324, 5764325, 5764326, 5764328, 5764329, 5764331, 5764332, 5764334, 5764335, 5764336, 5764339, 5764340, 5764342, 5764343, 5764346, 5764350, 5764351, 5764356, 5764357, 5764359, 5764360, 5764362, 5764363, 5764365, 5764367, 5764368, 5764370, 5764371, 5764374, 5764376, 5764378, 5764381, 5764382, 5764384, 5764385, 5764387, 5764388, 5764389, 5764393, 5764394, 5764396, 5764398, 5764400, 5764401, 5764402, 5764404, 5764405, 5764407, 5764408, 5764411, 5764412, 5764413, 5764415, 5764416, 5764420, 5764422, 5764424, 5764425, 5764426, 5764429, 5764430, 5764432, 5764433, 5764435, 5764436, 5764438, 5764440, 5764442, 5764444, 5764445, 5764448, 5764449, 5764451, 5764454, 5764456, 5764458, 5764459, 5764461, 5764462, 5764464, 5764466, 5764469, 5764471, 5764472, 5764475, 5764477, 5764478, 5764481, 5764482, 5764484, 5764485, 5764488, 5764491, 5764492, 5764494, 5764495, 5764497, 5764500, 5764502, 5764503, 5764504, 5764507, 5764508, 5764512, 5764514, 5764518, 5764520, 5764523, 5764528, 5764529, 5764532, 5764534, 5764536, 5764538, 5764539, 5764542, 5764543, 5764546, 5764547, 5764549, 5764551, 5764553, 5764558, 5764559, 5764561, 5764563, 5764565, 5764566, 5764567, 5764572, 5764573, 5764575, 5764576, 5764579, 5764581, 5764583, 5764585, 5764590, 5764592, 5764593, 5764595, 5764596, 5764598, 5764602, 5764603, 5764605, 5764609, 5764613, 5764616, 5764617, 5764620, 5764621, 5764627, 5764628, 5764630, 5764631, 5764633, 5764640, 5764641, 5764644, 5764645, 5764650, 5764652, 5764657, 5764659, 5764660, 5764666, 5764667, 5764669, 5764670, 5764672, 5764677, 5764678, 5764680, 5764681, 5764684, 5764686, 5764688, 5764690, 5764691, 5764693, 5764694, 5764697, 5764698, 5764699, 5764701, 5764702, 5764705, 5764706, 5764709, 5764710, 5764711, 5764713, 5764714, 5764717, 5764718, 5764721, 5764722, 5764727, 5764729, 5764730, 5764732, 5764733, 5764735, 5764736, 5764738, 5764740, 5764741, 5764744, 5764745, 5764749, 5764750, 5764751, 5764753, 5764754, 5764756) AND `id` IN (276239, 1220008, 1220012);
UPDATE `gameobject` SET `id` = 246492 WHERE `guid` IN (5721992, 5721994, 5721995, 5722002, 5722008, 5722038, 5722163, 5722210, 5722222, 5722226, 5722229, 5722232, 5722310, 5722323, 5722330, 5722331, 5722333, 5722335, 5722375, 5722376, 5722421, 5722422, 5722426, 5722436, 5722439, 5722459, 5722460, 5722462, 5722467, 5722468, 5722532, 5722533, 5722534, 5722538, 5722547, 5722556, 5722565, 5722637, 5722640, 5722644, 5722647, 5722660, 5722679, 5722680, 5722682, 5725996, 5725997, 5725999) AND `id` IN (246492, 1220026);
UPDATE `gameobject` SET `id` = 246491 WHERE `guid` IN (5723966, 5724094, 5724200, 5724745, 5724918, 5724921, 5724945, 5724946, 5725025, 5725026) AND `id` IN (246491, 1220025);
UPDATE `gameobject` SET `id` = 276240 WHERE `guid` IN (5725148, 5725194, 5725207, 5725218, 5725329, 5725398, 5725422, 5725443, 5725461, 5725518, 5725533, 5725564, 5725582, 5725646, 5725667, 5725679, 5725697, 5725705, 5725718, 5725775, 5725907, 5725924, 5725935, 5725972, 5725980, 5726008, 5726033, 5763794, 5763797, 5763803, 5763806, 5763810, 5763815, 5763818, 5763821, 5763826, 5763829, 5763832, 5763836, 5763839, 5763842, 5763847, 5763850, 5763854, 5763858, 5763861, 5763865, 5763869, 5763872, 5763875, 5763882, 5763887, 5763891, 5763897, 5763902, 5763906, 5763912, 5763915, 5763918, 5763922, 5763928, 5763933, 5763939, 5763945, 5763949, 5763956, 5763961, 5763966, 5763971, 5763975, 5763981, 5763985, 5763989, 5763993, 5763999, 5764005, 5764009, 5764017, 5764024, 5764030, 5764036, 5764037, 5764040, 5764047, 5764051, 5764054, 5764057, 5764061, 5764064, 5764067, 5764071, 5764075, 5764078, 5764082, 5764085, 5764088, 5764092, 5764096, 5764102, 5764106, 5764110, 5764113, 5764117, 5764121, 5764126, 5764132, 5764135, 5764138, 5764143, 5764149, 5764152, 5764156, 5764159, 5764163, 5764169, 5764172, 5764175, 5764179, 5764183, 5764186, 5764192, 5764195, 5764198, 5764203, 5764207, 5764211, 5764215, 5764218, 5764222, 5764228, 5764232, 5764239, 5764243, 5764252, 5764256, 5764260, 5764263, 5764266, 5764272) AND `id` IN (276240, 1220008);
UPDATE `gameobject` SET `id` = 246489 WHERE `guid` IN (5725159, 5725387, 5725430, 5725436, 5725444, 5725456, 5725457, 5725458, 5725483, 5725526, 5725529, 5725530, 5725641, 5725653, 5725656, 5725657, 5725659, 5725665, 5725666, 5725670, 5725672, 5725691, 5725703, 5725721, 5725722, 5725934, 5725961, 5725962, 5726006, 5726007, 5726038) AND `id` IN (246489, 1220023);

-- gameobject_loot_template: 52 rows, 0 of them stay
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360104 AND `Item` IN (171828, 171833, 171840, 360130);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360105 AND `Item` IN (171828, 171833, 171840, 171841, 360130);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360106 AND `Item` IN (171829, 171833, 171840, 171841, 360130);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360107 AND `Item` IN (171831, 171833, 171840, 171841, 360130);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360108 AND `Item` IN (171832, 171833, 171840, 171841, 360130);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360109 AND `Item` IN (171830, 171833, 171840, 171841, 360130);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360110 AND `Item` IN (171833, 171841, 360130);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360111 AND `Item` IN (169701, 171315);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360112 AND `Item` IN (168586, 171315);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360113 AND `Item` IN (170554, 171315);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360114 AND `Item` IN (168589, 171315);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360115 AND `Item` IN (168583, 171315);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360116 AND `Item` IN (171315, 187699);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360117 AND `Item` IN (171315, 187699);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360118 AND `Item` IN (173032);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360119 AND `Item` IN (173033);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360120 AND `Item` IN (173034);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360121 AND `Item` IN (173036);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360122 AND `Item` IN (173035);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360123 AND `Item` IN (173037);

-- gameobject_template: 24 rows, 0 of them stay
DELETE FROM `gameobject_template` WHERE `entry` IN (380240, 380241, 380242, 380243, 1220001, 1220002, 1220003, 1220004, 1220005, 1220006, 1220007, 1220008, 1220009, 1220010, 1220011, 1220012, 1220013, 1220014, 1220021, 1220022, 1220023, 1220024, 1220025, 1220026);

-- gemproperties_dbc: 8 rows, 0 of them stay
DELETE FROM `gemproperties_dbc` WHERE `ID` IN (3816, 3817, 3819, 3820, 3821, 3823, 3824, 3825);

-- gossip_menu_option: 1 rows, 0 of them stay
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19041 AND `OptionID` IN (1);

-- item_dbc: 197 rows, 0 of them stay
DELETE FROM `item_dbc` WHERE `ID` IN (168583, 168586, 168589, 169701, 170554, 171263, 171264, 171266, 171267, 171268, 171269, 171270, 171271, 171272, 171273, 171274, 171275, 171276, 171278, 171284, 171285, 171286, 171287, 171288, 171289, 171290, 171291, 171292, 171301, 171315, 171349, 171350, 171351, 171352, 171392, 171428, 171828, 171829, 171830, 171831, 171832, 171833, 171840, 171841, 172040, 172041, 172042, 172043, 172044, 172045, 172046, 172047, 172048, 172049, 172050, 172051, 172052, 172053, 172054, 172055, 172056, 172057, 172058, 172059, 172061, 172062, 172063, 172068, 172069, 172089, 172092, 172094, 172096, 172097, 172230, 172231, 172232, 172357, 172358, 172360, 172361, 172362, 172364, 172407, 172408, 172410, 172411, 172413, 172414, 172415, 172418, 172419, 172437, 172438, 172439, 172934, 172935, 172936, 172937, 173032, 173033, 173034, 173035, 173036, 173037, 173056, 173057, 173058, 173059, 173060, 173065, 173108, 173109, 173110, 173121, 173122, 173123, 173125, 173126, 173127, 173128, 173129, 173168, 173170, 173171, 173172, 173173, 173191, 173192, 175788, 175886, 175970, 176811, 177061, 177062, 177660, 177661, 177715, 177716, 177962, 178786, 178787, 179314, 179315, 180457, 180732, 180733, 182660, 182668, 183094, 183095, 183096, 183099, 183101, 183106, 183823, 183951, 183952, 183953, 183954, 184090, 184479, 184480, 186694, 186704, 186725, 186726, 186991, 187006, 187007, 187008, 187648, 187699, 187802, 187804, 187812, 380380, 380381, 380600, 380601, 380602, 380603, 380604, 380605, 380606, 380607, 380608, 380609, 380610, 380611, 380612, 380613, 380614, 380615, 380616, 380617, 380618);

-- item_loot_template: 6 rows, 0 of them stay
DELETE FROM `item_loot_template` WHERE `Entry` = 186694 AND `Item` IN (171828, 171829, 171830, 171831, 171832, 171833);

-- item_template: 11463 rows, 11267 of them stay, of these 11267 only in single columns
UPDATE `item_template` SET `RequiredDisenchantSkill` = 825, `DisenchantID` = 3624 WHERE `entry` IN (81058, 81059, 81060, 81061, 81062, 81063, 81064, 81065, 81066, 81067, 81068, 81069, 81070, 81071, 81072, 81073, 81074, 81075, 81076, 81077, 81078, 81079, 81080, 81081, 81082, 81083, 81084, 81085, 81086, 81087, 81088, 81089, 81090, 81091, 81092, 81093, 81094, 81095, 81096, 81097, 81098, 81099, 81100, 81101, 81102, 81103, 81104, 81105, 81106, 81107, 81108, 81109, 81110, 81111, 81112, 81113, 81114, 81123, 81124, 81125, 81126, 81127, 81128, 81129, 81130, 81131, 81132, 81133, 81134, 81135, 81136, 81138, 81139, 81140, 81141, 81179, 81180, 81181, 81182, 81184, 81185, 81186, 81187, 81188, 81189, 81190, 81191, 81192, 81229, 81230, 81232, 81233, 81234, 81235, 81236, 81237, 81238, 81239, 81240, 81241, 81242, 81243, 81244, 81245, 81246, 81247, 81248, 81249, 81251, 81252, 81253, 81254, 81255, 81256, 81257, 81262, 81263, 81264, 81270, 81271, 81272, 81273, 81274, 81275, 81276, 81277, 81279, 81280, 81281, 81282, 81283, 81284, 81285, 81286, 81287, 81288, 81289, 81290, 81291, 81292, 83647, 83995, 84028, 84029, 84030, 84032, 84033, 84034, 84036, 87362, 87363, 87364, 87365, 87369, 87382, 87387, 87451, 87452, 87454, 87469, 87487, 87489, 87517, 89611, 89648, 89649, 89652, 89653, 89662, 89684, 89685, 90601, 90603, 90609, 94575, 94576, 94581, 94582, 94587, 94588, 95391, 95392, 121316, 121325, 121416, 121417, 121418, 121435, 121441, 121442, 121443, 121444, 121445, 121446, 121447, 121482, 121487, 121488, 121515, 121516, 121517, 121518, 121568, 121570, 121572, 121574, 121575, 121576, 121593, 121594, 121595, 121596, 121597, 121664, 121665, 121666, 121667, 121673, 121674, 121675, 121676, 121724, 121735, 121737, 121739, 121747, 121754, 121755, 121759, 121801, 121804, 121806, 121808, 121810, 129035, 129037, 129041, 129048, 129056, 129061, 129062, 129063, 129064, 129065, 129066, 129067, 129068, 129069, 129072, 129073, 129075, 129078, 129079, 129080, 129081, 129082, 129083, 129084, 129085, 129086, 129087, 129090, 129091, 129101, 129109, 129110, 129123, 129133, 129144, 129163, 129199, 129206, 129219, 129258, 129259, 129260, 129264, 129266, 129291, 129342, 129343, 129346, 129347, 129985, 129993, 130001, 130012, 130115, 130116, 130118, 130121, 130122, 130125, 130126, 130127, 130132, 130133, 130134, 130135, 130136, 130137, 130275, 130284, 130285, 130286, 131730, 131761, 131767, 131769, 131773, 131775, 131776, 131780, 131791, 131796, 131797, 131798, 131799, 131921, 132089, 132090, 132091, 132092, 132093, 132110, 132111, 132113, 132116, 132359, 132895, 132898, 132911, 132936, 133608, 133609, 133610, 133611, 133613, 133614, 133615, 133616, 133617, 133618, 133620, 133621, 133622, 133623, 133625, 133626, 133628, 133629, 133630, 133631, 133632, 133633, 133634, 133636, 133637, 133638, 133639, 133641, 133642, 133644, 133645, 133646, 133647, 133679, 133765, 133766, 133767, 133769, 133770, 133771, 133805, 134152, 134209, 134217, 134223, 134225, 134228, 134230, 134239, 134251, 134253, 134255, 134256, 134260, 134261, 134263, 134267, 134280, 134304, 134357, 134360, 134368, 134371, 134389, 134390, 134395, 134398, 134402, 134404, 134405, 134406, 134407, 134408, 134410, 134411, 134412, 134413, 134414, 134415, 134416, 134417, 134418, 134419, 134420, 134421, 134422, 134423, 134424, 134425, 134426, 134427, 134428, 134429, 134430, 134431, 134432, 134433, 134434, 134435, 134436, 134437, 134438, 134439, 134440, 134441, 134442, 134443, 134444, 134445, 134446, 134447, 134448, 134449, 134450, 134451, 134452, 134453, 134454, 134455, 134456, 134457, 134458, 134459, 134460, 134461, 134462, 134463, 134464, 134465, 134466, 134467, 134468, 134469, 134470, 134471, 134472, 134473, 134474, 134475, 134476, 134477, 134478, 134479, 134480, 134481, 134482, 134483, 134484, 134485, 134487, 134488, 134489, 134490, 134491, 134492, 134493, 134495, 134497, 134498, 134499, 134500, 134501, 134502, 134503, 134504, 134505, 134506, 134507, 134508, 134509, 134510, 134511, 134512, 134513, 134514, 134515, 134516, 134517, 134518, 134519, 134520, 134521, 134522, 134523, 134524, 134525, 134526, 134527, 134528, 134529, 134530, 134531, 134532, 134533, 134534, 134537, 134539, 134540, 134541, 134542, 136714, 136715, 136716, 136724, 136770, 136772, 136773, 136774, 136775, 136776, 136777, 136975, 136976, 136977, 136978, 136979, 137300, 137301, 137304, 137305, 137306, 137309, 137310, 137311, 137312, 137314, 137315, 137319, 137320, 137321, 137322, 137324, 137325, 137329, 137331, 137332, 137333, 137334, 137336, 137337, 137338, 137341, 137342, 137344, 137348, 137349, 137352, 137353, 137354, 137355, 137357, 137360, 137361, 137362, 137364, 137367, 137368, 137369, 137372, 137373, 137378, 137397, 137398, 137400, 137404, 137405, 137406, 137409, 137410, 137413, 137415, 137416, 137417, 137418, 137419, 137424, 137425, 137427, 137428, 137429, 137430, 137431, 137432, 137433, 137434, 137435, 137436, 137437, 137438, 137439, 137440, 137441, 137442, 137443, 137444, 137445, 137446, 137447, 137448, 137449, 137450, 137451, 137452, 137453, 137454, 137455, 137456, 137457, 137458, 137459, 137460, 137461, 137462, 137479, 137480, 137482, 137483, 137484, 137485, 137486, 137487, 137488, 137489, 137496, 137497, 137498, 137499, 137502, 137503, 137504, 137505, 137506, 137507, 137508, 137509, 137510, 137511, 137512, 137513, 137514, 137515, 137516, 137517, 137518, 137519, 137520, 137521, 137522, 137523, 137524, 137525, 137526, 137527, 137528, 137529, 137530, 137531, 137532, 137533, 137535, 137536, 137537, 137538, 137539, 137540, 137541, 138395, 138417, 138418, 138419, 138421, 138856, 138857, 138859, 138862, 139240, 139241, 139242, 139243, 139244, 139245, 139246, 139247, 139280, 139281, 139282, 139283, 139387, 139897, 139918, 139926, 139952, 139969, 140019, 140592, 140593, 140594, 140595, 140618, 140619, 140620, 140621, 140681, 140682, 140683, 141548, 141549, 141550, 141551, 141866, 141868, 141869, 141871, 141873, 141874, 141875, 141881, 141882, 144468, 144469, 144470, 144471, 144472, 144473, 144474, 144475, 144476, 144477, 144478, 144479, 144480, 144481, 144482, 144483, 144484, 144485, 144486, 144487, 144488, 144489, 144490, 144491, 144492, 144493, 144494, 144495, 144496, 144497, 144498, 144499, 144500, 144501, 144502, 144503, 151299, 151300, 151301, 151302, 151303, 151304, 151305, 151307, 151308, 151309, 151310, 151311, 151312, 151313, 151314, 151315, 151316, 151317, 151318, 151319, 151320, 151321, 151322, 151323, 151324, 151325, 151326, 151327, 151328, 151329, 151330, 151331, 151332, 151333, 151336, 151337, 151338, 151339, 151340, 444443, 444444, 444445, 444446, 444447, 444448, 444449, 444450, 444451, 444452, 444453, 444454, 444455, 444456, 444457, 444458, 444459, 444460, 444461, 444462, 444463, 444464, 444465, 444466, 444467, 444468, 444469, 444470, 444471, 444472, 444473, 444474, 444475, 444476, 444477, 444478, 444479, 444480, 444481, 444482, 444483, 444484, 444485, 444488, 444489, 444492, 444493, 444496, 444497, 444500, 444501, 444504, 444505, 444508, 444509, 444512, 444513, 444516, 444517, 444520, 444521, 444524, 444525, 444528, 444529, 444532, 444533, 444536, 444537, 444540, 444541, 444544, 444545, 444548, 444549, 444552, 444553, 444556, 444557, 444560, 444561, 444564, 444565, 444568, 444569, 444572, 444573, 444576, 444577, 444580, 444581, 444584, 444585, 444588, 444589, 444592, 444593, 444596, 444597, 444600, 444601, 444604, 444605, 444608, 444609, 444612, 444613, 444616, 444617, 444620, 444621, 444624, 444625, 444628, 444629, 444632, 444633, 444636, 444637, 444640, 444641, 444644, 444645, 444648, 444649, 444652, 444653, 444656, 444657, 444659, 444661, 444663, 444665, 444667, 444669, 444671, 444673, 444675, 444677, 444679, 444681, 444683, 444685, 444687, 444689, 444691, 444693, 444843, 444844, 444845, 444846, 444847, 444848, 444849, 444850, 444851, 444852, 444853, 444854, 444855, 444856, 444857, 444858, 444859, 444860, 444861, 444862, 444863, 444864, 444865, 444866, 444867, 444868, 444869);
UPDATE `item_template` SET `RequiredDisenchantSkill` = 825, `DisenchantID` = 3624 WHERE `entry` IN (444870, 444871, 444872, 444873, 444874, 444875, 444876, 444877, 444878, 444879, 444880, 444881, 444882, 444883, 444884, 444885, 444888, 444889, 444892, 444893, 444896, 444897, 444900, 444901, 444904, 444905, 444908, 444909, 444912, 444913, 444916, 444917, 444920, 444921, 444924, 444925, 444928, 444929, 444932, 444933, 444936, 444937, 444940, 444941, 444944, 444945, 444948, 444949, 444952, 444953, 444956, 444957, 444960, 444961, 444964, 444965, 444968, 444969, 444972, 444973, 444976, 444977, 444980, 444981, 444984, 444985, 444988, 444989, 444992, 444993, 444996, 444997, 445000, 445001, 445004, 445005, 445008, 445009, 445012, 445013, 445016, 445017, 445020, 445021, 445024, 445025, 445028, 445029, 445032, 445033, 445036, 445037, 445040, 445041, 445044, 445045, 445048, 445049, 445052, 445053, 445056, 445057, 445059, 445061, 445063, 445065, 445067, 445069, 445071, 445073, 445075, 445077, 445079, 445081, 445083, 445085, 445087, 445089, 445091, 445093, 445201, 445203, 445205, 445207, 445209, 445211, 445213, 445215, 445217, 445219, 445221, 445223, 445225, 445227, 445229, 445231, 445233, 445235, 445237, 445239, 445241, 445243, 445245, 445247, 445249, 445251, 445253, 445255, 445257, 445259, 445261, 445263, 445265, 445267, 445269, 445271, 445273, 445275, 445277, 445279, 445281, 445283, 445285, 445288, 445289, 445292, 445293, 445296, 445297, 445300, 445301, 445304, 445305, 445308, 445309, 445312, 445313, 445316, 445317, 445320, 445321, 445324, 445325, 445328, 445329, 445332, 445333, 445336, 445337, 445340, 445341, 445344, 445345, 445348, 445349, 445352, 445353, 445356, 445357, 445360, 445361, 445364, 445365, 445368, 445369, 445372, 445373, 445376, 445377, 445380, 445381, 445384, 445385, 445388, 445389, 445392, 445393, 445396, 445397, 445400, 445401, 445404, 445405, 445408, 445409, 445412, 445413, 445416, 445417, 445420, 445421, 445424, 445425, 445428, 445429, 445432, 445433, 445436, 445437, 445440, 445441, 445444, 445445, 445448, 445449, 445452, 445453, 445456, 445457, 445459, 445461, 445463, 445465, 445467, 445469, 445471, 445473, 445475, 445477, 445479, 445481, 445483, 445485, 445487, 445489, 445491, 445493, 445643, 445644, 445645, 445646, 445647, 445648, 445649, 445650, 445651, 445652, 445653, 445654, 445655, 445656, 445657, 445658, 445659, 445660, 445661, 445662, 445663, 445664, 445665, 445666, 445667, 445668, 445669, 445670, 445671, 445672, 445673, 445674, 445675, 445676, 445677, 445678, 445679, 445680, 445681, 445682, 445683, 445684, 445685, 445688, 445689, 445692, 445693, 445696, 445697, 445700, 445701, 445704, 445705, 445708, 445709, 445712, 445713, 445716, 445717, 445720, 445721, 445724, 445725, 445728, 445729, 445732, 445733, 445736, 445737, 445740, 445741, 445744, 445745, 445748, 445749, 445752, 445753, 445756, 445757, 445760, 445761, 445764, 445765, 445768, 445769, 445772, 445773, 445776, 445777, 445780, 445781, 445784, 445785, 445788, 445789, 445792, 445793, 445796, 445797, 445800, 445801, 445804, 445805, 445808, 445809, 445812, 445813, 445816, 445817, 445820, 445821, 445824, 445825, 445828, 445829, 445832, 445833, 445836, 445837, 445840, 445841, 445844, 445845, 445848, 445849, 445852, 445853, 445856, 445857, 445859, 445861, 445863, 445865, 445867, 445869, 445871, 445873, 445875, 445877, 445879, 445881, 445883, 445885, 445887, 445889, 445891, 445893, 446001, 446003, 446005, 446007, 446009, 446011, 446013, 446015, 446017, 446019, 446021, 446023, 446025, 446027, 446029, 446031, 446033, 446035, 446037, 446039, 446041, 446043, 446045, 446047, 446049, 446051, 446053, 446055, 446057, 446059, 446061, 446063, 446065, 446067, 446069, 446071, 446073, 446075, 446077, 446079, 446081, 446083, 446085, 446088, 446089, 446092, 446093, 446096, 446097, 446100, 446101, 446104, 446105, 446108, 446109, 446112, 446113, 446116, 446117, 446120, 446121, 446124, 446125, 446128, 446129, 446132, 446133, 446136, 446137, 446140, 446141, 446144, 446145, 446148, 446149, 446152, 446153, 446156, 446157, 446160, 446161, 446164, 446165, 446168, 446169, 446172, 446173, 446176, 446177, 446180, 446181, 446184, 446185, 446188, 446189, 446192, 446193, 446196, 446197, 446200, 446201, 446204, 446205, 446208, 446209, 446212, 446213, 446216, 446217, 446220, 446221, 446224, 446225, 446228, 446229, 446232, 446233, 446236, 446237, 446240, 446241, 446244, 446245, 446248, 446249, 446252, 446253, 446256, 446257, 446259, 446261, 446263, 446265, 446267, 446269, 446271, 446273, 446275, 446277, 446279, 446281, 446283, 446285, 446287, 446289, 446291, 446293, 446401, 446403, 446405, 446407, 446409, 446411, 446413, 446415, 446417, 446419, 446421, 446423, 446425, 446427, 446429, 446431, 446433, 446435, 446437, 446439, 446441, 446443, 446445, 446447, 446449, 446451, 446453, 446455, 446457, 446459, 446461, 446463, 446465, 446467, 446469, 446471, 446473, 446475, 446477, 446479, 446481, 446483, 446485, 446488, 446489, 446492, 446493, 446496, 446497, 446500, 446501, 446504, 446505, 446508, 446509, 446512, 446513, 446516, 446517, 446520, 446521, 446524, 446525, 446528, 446529, 446532, 446533, 446536, 446537, 446540, 446541, 446544, 446545, 446548, 446549, 446552, 446553, 446556, 446557, 446560, 446561, 446564, 446565, 446568, 446569, 446572, 446573, 446576, 446577, 446580, 446581, 446584, 446585, 446588, 446589, 446592, 446593, 446596, 446597, 446600, 446601, 446604, 446605, 446608, 446609, 446612, 446613, 446616, 446617, 446620, 446621, 446624, 446625, 446628, 446629, 446632, 446633, 446636, 446637, 446640, 446641, 446644, 446645, 446648, 446649, 446652, 446653, 446656, 446657, 446659, 446661, 446663, 446665, 446667, 446669, 446671, 446673, 446675, 446677, 446679, 446681, 446683, 446685, 446687, 446689, 446691, 446693, 446801, 446803, 446805, 446807, 446809, 446811, 446813, 446815, 446817, 446819, 446821, 446823, 446825, 446827, 446829, 446831, 446833, 446835, 446837, 446839, 446841, 446843, 446845, 446847, 446849, 446851, 446853, 446855, 446857, 446859, 446861, 446863, 446865, 446867, 446869, 446871, 446873, 446875, 446877, 446879, 446881, 446883, 446885, 446888, 446889, 446892, 446893, 446896, 446897, 446900, 446901, 446904, 446905, 446908, 446909, 446912, 446913, 446916, 446917, 446920, 446921, 446924, 446925, 446928, 446929, 446932, 446933, 446936, 446937, 446940, 446941, 446944, 446945, 446948, 446949, 446952, 446953, 446956, 446957, 446960, 446961, 446964, 446965, 446968, 446969, 446972, 446973, 446976, 446977, 446980, 446981, 446984, 446985, 446988, 446989, 446992, 446993, 446996, 446997, 447000, 447001, 447004, 447005, 447008, 447009, 447012, 447013, 447016, 447017, 447020, 447021, 447024, 447025, 447028, 447029, 447032, 447033, 447036, 447037, 447040, 447041, 447044, 447045, 447048, 447049, 447052, 447053, 447056, 447057, 447059, 447061, 447063, 447065, 447067, 447069, 447071, 447073, 447075, 447077, 447079, 447081, 447083, 447085, 447087, 447089, 447091, 447093, 447215, 447216, 447217, 447218, 447223, 447224, 447229, 447230, 447270, 447271, 447272, 447275, 447276, 447277, 447292, 447293, 447294, 447295, 447296, 447297, 447760, 447761, 447768, 447769, 447791, 447792, 447807, 447808, 447822, 447823, 447824, 447825, 447826, 447827, 448320, 448321, 448328, 448329, 448334, 448335, 448369, 448370, 448372, 448375, 448378, 448399, 448400, 448401, 448402, 448403, 448404, 448411, 448412, 448413, 448414, 448415, 448416, 448880, 448881, 448924, 448933, 448953, 448954, 448959, 448960, 448986, 448987, 448988, 448989, 448990, 448991, 449440, 449441);
UPDATE `item_template` SET `RequiredDisenchantSkill` = 825, `DisenchantID` = 3625 WHERE `entry` IN (82859, 84801, 84802, 84803, 84804, 84805, 84806, 84807, 84808, 84809, 84810, 84811, 84812, 84813, 84814, 84815, 84816, 84817, 84818, 84819, 84822, 84823, 84824, 84825, 84826, 84827, 84828, 84829, 84830, 84831, 84832, 84833, 84834, 84835, 84837, 84838, 84840, 84841, 84842, 84843, 84844, 84845, 84846, 84847, 84886, 84887, 84888, 84889, 84890, 84891, 84892, 84946, 84947, 84948, 84949, 84950, 84951, 84952, 84953, 84954, 84955, 84956, 84957, 84958, 84959, 84960, 84972, 84973, 84974, 84975, 84976, 84977, 84978, 84979, 84980, 84981, 84982, 84983, 84984, 84985, 84986, 85284, 85285, 85286, 85287, 85288, 85289, 85290, 85291, 85292, 85293, 85294, 85295, 85296, 85297, 85298, 85299, 85300, 85301, 85302, 85303, 85304, 85305, 85306, 85307, 85308, 85309, 85310, 85311, 85312, 85313, 85314, 85315, 85316, 85317, 85318, 85319, 85320, 85321, 85322, 85323, 85324, 85325, 85326, 85327, 85328, 85329, 85330, 85331, 85332, 85333, 85334, 85335, 85336, 85337, 85338, 85339, 85340, 85341, 85342, 85343, 85344, 85345, 85346, 85347, 85348, 85349, 85350, 85351, 85352, 85353, 85354, 85355, 85356, 85357, 85358, 85359, 85360, 85361, 85362, 85363, 85364, 85365, 85366, 85367, 85368, 85369, 85370, 85371, 85372, 85373, 85374, 85375, 85376, 85377, 85378, 85379, 85380, 85381, 85382, 85383, 85922, 85923, 85924, 85925, 85926, 85975, 85976, 85977, 85978, 85979, 85980, 85982, 85983, 85984, 85985, 85986, 85987, 85988, 85989, 85990, 85991, 85992, 85993, 85994, 85995, 85996, 85997, 86027, 86038, 86039, 86040, 86041, 86042, 86043, 86044, 86045, 86046, 86047, 86071, 86075, 86076, 86080, 86081, 86082, 86083, 86084, 86086, 86127, 86128, 86129, 86130, 86131, 86132, 86133, 86134, 86135, 86136, 86137, 86138, 86139, 86140, 86141, 86142, 86144, 86145, 86146, 86147, 86148, 86149, 86150, 86151, 86152, 86153, 86154, 86155, 86156, 86157, 86158, 86159, 86160, 86161, 86162, 86163, 86164, 86165, 86166, 86167, 86168, 86169, 86170, 86171, 86172, 86173, 86174, 86175, 86176, 86177, 86178, 86179, 86180, 86181, 86182, 86200, 86201, 86202, 86203, 86204, 86205, 86210, 86211, 86212, 86213, 86214, 86217, 86219, 86226, 86227, 86228, 86229, 86230, 86231, 86232, 86233, 86234, 86315, 86316, 86317, 86318, 86319, 86320, 86321, 86322, 86323, 86324, 86325, 86326, 86327, 86328, 86329, 86330, 86331, 86332, 86333, 86334, 86335, 86336, 86337, 86338, 86339, 86340, 86341, 86342, 86343, 86383, 86384, 86385, 86386, 86387, 86388, 86389, 86390, 86391, 86513, 86514, 86624, 86625, 86626, 86627, 86628, 86629, 86630, 86631, 86632, 86633, 86634, 86635, 86636, 86637, 86638, 86639, 86640, 86641, 86642, 86643, 86644, 86645, 86646, 86647, 86648, 86649, 86650, 86651, 86652, 86653, 86654, 86655, 86656, 86657, 86658, 86659, 86660, 86661, 86662, 86663, 86664, 86665, 86666, 86667, 86668, 86669, 86670, 86671, 86672, 86673, 86674, 86675, 86676, 86677, 86678, 86679, 86680, 86681, 86682, 86683, 86684, 86685, 86686, 86687, 86688, 86689, 86690, 86691, 86692, 86693, 86694, 86695, 86696, 86697, 86698, 86699, 86700, 86701, 86702, 86703, 86704, 86705, 86706, 86707, 86708, 86709, 86710, 86711, 86712, 86713, 86714, 86715, 86716, 86717, 86718, 86719, 86720, 86721, 86722, 86723, 86739, 86740, 86741, 86742, 86743, 86744, 86745, 86746, 86747, 86748, 86749, 86750, 86751, 86752, 86753, 86754, 86755, 86756, 86757, 86758, 86759, 86760, 86761, 86762, 86763, 86764, 86765, 86766, 86767, 86768, 86769, 86770, 86771, 86772, 86773, 86774, 86775, 86776, 86777, 86778, 86779, 86780, 86781, 86782, 86783, 86784, 86785, 86786, 86787, 86788, 86789, 86790, 86791, 86792, 86793, 86794, 86795, 86796, 86797, 86798, 86799, 86800, 86801, 86802, 86803, 86804, 86805, 86806, 86807, 86808, 86809, 86810, 86811, 86812, 86813, 86814, 86815, 86816, 86817, 86818, 86819, 86820, 86821, 86822, 86823, 86824, 86825, 86826, 86827, 86828, 86829, 86830, 86831, 86832, 86833, 86834, 86835, 86836, 86837, 86838, 86839, 86840, 86841, 86842, 86843, 86844, 86845, 86846, 86847, 86848, 86849, 86850, 86851, 86852, 86853, 86854, 86855, 86856, 86857, 86858, 86859, 86860, 86861, 86862, 86863, 86864, 86865, 86866, 86867, 86868, 86869, 86870, 86871, 86872, 86873, 86874, 86875, 86876, 86877, 86878, 86879, 86880, 86881, 86882, 86883, 86884, 86885, 86886, 86887, 86888, 86889, 86890, 86891, 86892, 86893, 86894, 86895, 86896, 86897, 86898, 86899, 86900, 86901, 86902, 86903, 86904, 86905, 86906, 86907, 86908, 86909, 86910, 86911, 86912, 86913, 86914, 86915, 86916, 86917, 86918, 86919, 86920, 86921, 86922, 86923, 86924, 86925, 86926, 86927, 86928, 86929, 86930, 86931, 86932, 86933, 86934, 86935, 86936, 86937, 86938, 86939, 86940, 86941, 86942, 86943, 86944, 86945, 86946, 86947, 86948, 86949, 86950, 86951, 86952, 86953, 86954, 86955, 86956, 86957, 86958, 86959, 86960, 86961, 86962, 86963, 86964, 86965, 86966, 86967, 86968, 86969, 86970, 86971, 86972, 86973, 86974, 86975, 86976, 86977, 86978, 86979, 86980, 86981, 86982, 86983, 86984, 86985, 86986, 86987, 86988, 86989, 86990, 86991, 87002, 87003, 87004, 87005, 87006, 87007, 87008, 87009, 87010, 87011, 87012, 87013, 87014, 87015, 87016, 87017, 87018, 87019, 87020, 87021, 87022, 87023, 87024, 87025, 87026, 87027, 87028, 87029, 87030, 87031, 87032, 87033, 87034, 87035, 87036, 87037, 87038, 87039, 87040, 87041, 87042, 87043, 87044, 87045, 87046, 87047, 87048, 87049, 87050, 87051, 87052, 87053, 87054, 87055, 87056, 87057, 87058, 87059, 87060, 87061, 87062, 87063, 87064, 87065, 87066, 87067, 87068, 87069, 87070, 87071, 87072, 87073, 87074, 87075, 87076, 87077, 87078, 87079, 87080, 87081, 87082, 87083, 87099, 87100, 87101, 87102, 87103, 87104, 87105, 87106, 87107, 87108, 87109, 87110, 87111, 87112, 87113, 87114, 87115, 87116, 87117, 87118, 87119, 87120, 87121, 87122, 87123, 87124, 87125, 87126, 87127, 87128, 87129, 87130, 87131, 87132, 87133, 87134, 87135, 87136, 87137, 87138, 87139, 87140, 87141, 87142, 87143, 87144, 87145, 87146, 87147, 87148, 87149, 87150, 87151, 87152, 87153, 87154, 87155, 87156, 87157, 87158, 87159, 87160, 87161, 87162, 87163, 87164, 87165, 87166, 87167, 87168, 87169, 87170, 87171, 87172, 87173, 87174, 87175, 87176, 87177, 87178, 87179, 87180, 87181, 87182, 87183, 87184, 87185, 87186, 87187, 87188, 87189, 87190, 87191, 87192, 87193, 87194, 87195, 87196, 87197, 87198, 87199, 87200, 87201, 87542, 87543, 87544, 87545, 87546, 87547, 87550, 87551, 87822, 87823, 87824, 87825, 87826, 87827, 89424, 89425, 89426, 89766, 89767, 89768, 89802, 89803, 89817, 89818, 89819, 89820, 89821, 89822, 89823, 89824, 89825, 89826, 89827, 89828, 89829, 89830, 89831, 89832, 89833, 89834, 89835, 89836, 89837, 89839, 89841, 89842, 89843, 89883, 89884, 89885, 89886, 89887, 89917, 89918, 89919, 89920, 89921, 89922, 89923, 89924, 89925, 89926, 89927, 89928, 89929, 89930, 89931, 89932, 89933, 89934, 89935, 89936, 89937, 89938, 89939, 89940, 89941, 89942, 89943, 89944, 89945, 89946, 89947, 89948, 89949, 89950, 89951, 89952, 89953, 89954, 89955, 89956, 89957, 89958, 89959, 89960, 89961, 89962, 89963, 89964, 89965, 89966, 89967, 89968, 89969, 89970, 89971, 89972, 89973, 89974, 89975, 89976, 89977, 89978, 89979, 89980, 89981);
UPDATE `item_template` SET `RequiredDisenchantSkill` = 825, `DisenchantID` = 3625 WHERE `entry` IN (89982, 89983, 89984, 89985, 89986, 90176, 90408, 90409, 90410, 90411, 90412, 90413, 90414, 90415, 90416, 90417, 90418, 90419, 90420, 90421, 90422, 90423, 90424, 90425, 90429, 90430, 90431, 90432, 90433, 90434, 90435, 90436, 90437, 90438, 90439, 90440, 90441, 90442, 90443, 90444, 90445, 90446, 90447, 90448, 90449, 90450, 90451, 90452, 90453, 90454, 90455, 90456, 90503, 90504, 90505, 90506, 90507, 90508, 90509, 90510, 90511, 90512, 90513, 90514, 90515, 90516, 90517, 90518, 90519, 90520, 90521, 90522, 90523, 90524, 90525, 90526, 90527, 90528, 90529, 90530, 90570, 90571, 90572, 90573, 90574, 90575, 90576, 90577, 90578, 90579, 90580, 90581, 90582, 90583, 90584, 90585, 90586, 90587, 90588, 90589, 90590, 90591, 90738, 90739, 90740, 90858, 90859, 90860, 90861, 90862, 90906, 90907, 90908, 90909, 90910, 90911, 90912, 90913, 90914, 94512, 94513, 94514, 94515, 94516, 94518, 94519, 94520, 94521, 94522, 94523, 94524, 94525, 94526, 94527, 94528, 94529, 94530, 94531, 94532, 94577, 94578, 94579, 94580, 94583, 94584, 94585, 94586, 94589, 94590, 94591, 94592, 94709, 94722, 94723, 94724, 94725, 94726, 94727, 94728, 94729, 94730, 94731, 94732, 94733, 94734, 94735, 94736, 94737, 94738, 94739, 94740, 94741, 94742, 94743, 94744, 94745, 94746, 94747, 94748, 94749, 94750, 94751, 94752, 94753, 94754, 94755, 94756, 94757, 94758, 94759, 94760, 94761, 94762, 94763, 94764, 94765, 94766, 94767, 94768, 94769, 94770, 94771, 94772, 94773, 94774, 94775, 94776, 94777, 94778, 94779, 94780, 94781, 94782, 94783, 94784, 94785, 94786, 94787, 94788, 94789, 94790, 94791, 94792, 94793, 94794, 94795, 94796, 94797, 94798, 94799, 94800, 94801, 94802, 94803, 94804, 94805, 94806, 94807, 94808, 94809, 94810, 94811, 94812, 94813, 94814, 94815, 94816, 94817, 94818, 94819, 94820, 94821, 94822, 94823, 94824, 94826, 94922, 94923, 94924, 94925, 94926, 94927, 94928, 94929, 94930, 94931, 94937, 94938, 94939, 94940, 94941, 94942, 94943, 94944, 94945, 94946, 94947, 94948, 94949, 94950, 94951, 94952, 94953, 94954, 94955, 94956, 94957, 94958, 94959, 94960, 94961, 94962, 94963, 94964, 94965, 94966, 94967, 94968, 94969, 94970, 94971, 94972, 94973, 94974, 94975, 94976, 94977, 94978, 94979, 94980, 94981, 94982, 94983, 94984, 94985, 94986, 94987, 94988, 94989, 94990, 94991, 94992, 94993, 94994, 94995, 94996, 94997, 94998, 94999, 95000, 95001, 95002, 95003, 95004, 95005, 95006, 95007, 95008, 95009, 95010, 95011, 95012, 95013, 95014, 95015, 95016, 95017, 95018, 95019, 95020, 95021, 95022, 95023, 95024, 95025, 95026, 95027, 95028, 95029, 95030, 95031, 95032, 95033, 95034, 95035, 95036, 95037, 95038, 95039, 95040, 95050, 95060, 95061, 95062, 95063, 95064, 95065, 95066, 95067, 95068, 95069, 95202, 95203, 95204, 95205, 95206, 95207, 95208, 95209, 95210, 95211, 95212, 95213, 95214, 95215, 95216, 95217, 95218, 95219, 95220, 95221, 95222, 95223, 95224, 95225, 95226, 95227, 95228, 95229, 95230, 95231, 95232, 95233, 95234, 95235, 95236, 95237, 95238, 95239, 95240, 95241, 95242, 95243, 95244, 95245, 95246, 95247, 95248, 95249, 95250, 95251, 95252, 95253, 95254, 95255, 95256, 95257, 95258, 95259, 95260, 95261, 95262, 95263, 95264, 95280, 95281, 95282, 95283, 95284, 95285, 95286, 95287, 95288, 95289, 95290, 95291, 95292, 95293, 95294, 95295, 95296, 95297, 95298, 95299, 95300, 95301, 95302, 95303, 95304, 95305, 95306, 95307, 95308, 95309, 95310, 95311, 95312, 95313, 95314, 95315, 95316, 95317, 95318, 95319, 95320, 95321, 95322, 95323, 95324, 95325, 95326, 95327, 95328, 95329, 95330, 95331, 95332, 95333, 95334, 95335, 95336, 95337, 95338, 95339, 95472, 95473, 95498, 95499, 95500, 95501, 95502, 95503, 95504, 95505, 95506, 95507, 95510, 95511, 95512, 95513, 95514, 95515, 95516, 95535, 95624, 95625, 95626, 95627, 95628, 95629, 95630, 95632, 95633, 95634, 95635, 95636, 95637, 95638, 95639, 95640, 95641, 95642, 95643, 95644, 95645, 95646, 95647, 95648, 95649, 95650, 95651, 95652, 95653, 95654, 95655, 95656, 95657, 95658, 95659, 95660, 95661, 95662, 95663, 95665, 95666, 95667, 95668, 95669, 95670, 95671, 95672, 95674, 95675, 95676, 95677, 95678, 95679, 95680, 95682, 95683, 95684, 95685, 95686, 95687, 95688, 95689, 95690, 95691, 95692, 95693, 95694, 95695, 95696, 95697, 95698, 95699, 95700, 95701, 95702, 95703, 95704, 95705, 95706, 95707, 95709, 95710, 95711, 95712, 95713, 95714, 95715, 95716, 95717, 95718, 95719, 95720, 95721, 95722, 95723, 95724, 95725, 95726, 95727, 95728, 95729, 95730, 95731, 95733, 95734, 95735, 95736, 95737, 95738, 95739, 95740, 95741, 95742, 95743, 95744, 95745, 95746, 95747, 95748, 95749, 95750, 95751, 95752, 95753, 95754, 95755, 95756, 95757, 95758, 95759, 95760, 95761, 95762, 95763, 95764, 95765, 95766, 95767, 95768, 95769, 95770, 95771, 95772, 95773, 95774, 95775, 95776, 95777, 95778, 95779, 95780, 95781, 95782, 95783, 95784, 95785, 95786, 95787, 95788, 95789, 95790, 95791, 95792, 95793, 95794, 95795, 95797, 95798, 95799, 95800, 95801, 95802, 95803, 95804, 95805, 95806, 95807, 95808, 95809, 95810, 95811, 95812, 95813, 95814, 95815, 95816, 95817, 95818, 95819, 95820, 95821, 95825, 95826, 95827, 95828, 95829, 95830, 95831, 95832, 95833, 95834, 95835, 95836, 95837, 95838, 95839, 95840, 95841, 95842, 95843, 95844, 95845, 95846, 95847, 95848, 95849, 95850, 95851, 95852, 95853, 95854, 95858, 95859, 95860, 95861, 95862, 95863, 95864, 95865, 95866, 95867, 95868, 95869, 95870, 95871, 95872, 95873, 95874, 95875, 95876, 95877, 95878, 95882, 95883, 95884, 95885, 95886, 95890, 95891, 95892, 95893, 95894, 95910, 95911, 95912, 95913, 95914, 95915, 95916, 95917, 95918, 95919, 95920, 95921, 95922, 95923, 95924, 95925, 95926, 95927, 95928, 95929, 95930, 95931, 95932, 95933, 95934, 95935, 95936, 95937, 95938, 95939, 95940, 95941, 95942, 95943, 95944, 95945, 95946, 95947, 95948, 95949, 95950, 95951, 95952, 95953, 95954, 95958, 95959, 95960, 95961, 95962, 95963, 95964, 95965, 95966, 95967, 95968, 95969, 95970, 95971, 95972, 95973, 95974, 95975, 95976, 95977, 95978, 95979, 95980, 95981, 95982, 95983, 95984, 95985, 95986, 95987, 95988, 95989, 95990, 95991, 95992, 95993, 95994, 95995, 96368, 96369, 96370, 96371, 96372, 96373, 96374, 96375, 96376, 96377, 96378, 96379, 96380, 96381, 96382, 96383, 96384, 96385, 96386, 96387, 96388, 96389, 96390, 96391, 96392, 96393, 96394, 96395, 96396, 96397, 96398, 96399, 96400, 96401, 96402, 96403, 96404, 96405, 96406, 96407, 96408, 96409, 96410, 96411, 96412, 96413, 96414, 96415, 96416, 96417, 96418, 96419, 96420, 96421, 96422, 96423, 96424, 96425, 96426, 96427, 96428, 96429, 96430, 96431, 96432, 96433, 96434, 96435, 96436, 96437, 96438, 96439, 96440, 96441, 96442, 96443, 96444, 96445, 96446, 96447, 96448, 96449, 96450, 96451, 96452, 96453, 96454, 96455, 96456, 96457, 96458, 96459, 96460, 96461, 96462, 96463, 96464, 96465, 96466, 96467, 96468, 96469, 96470, 96471, 96472, 96473, 96474, 96475, 96476, 96477, 96478, 96479, 96480, 96481, 96482, 96483, 96484, 96485, 96486, 96487, 96488, 96489, 96490, 96491, 96492, 96493, 96494, 96495, 96496, 96497, 96498, 96499, 96500, 96501, 96502, 96503, 96504, 96505, 96506, 96507, 96508);
UPDATE `item_template` SET `RequiredDisenchantSkill` = 825, `DisenchantID` = 3625 WHERE `entry` IN (96509, 96510, 96511, 96512, 96513, 96514, 96515, 96516, 96517, 96518, 96519, 96520, 96521, 96522, 96523, 96524, 96525, 96526, 96527, 96528, 96529, 96530, 96531, 96532, 96533, 96534, 96535, 96536, 96537, 96538, 96539, 96540, 96541, 96542, 96543, 96544, 96545, 96546, 96547, 96548, 96549, 96550, 96551, 96552, 96553, 96554, 96555, 96556, 96557, 96558, 96559, 96560, 96561, 96562, 96563, 96564, 96565, 96569, 96570, 96571, 96572, 96573, 96574, 96575, 96576, 96577, 96578, 96579, 96580, 96581, 96582, 96583, 96584, 96585, 96586, 96587, 96588, 96589, 96590, 96591, 96592, 96593, 96594, 96595, 96596, 96597, 96598, 96602, 96603, 96604, 96605, 96606, 96607, 96608, 96609, 96610, 96611, 96612, 96613, 96614, 96615, 96616, 96617, 96618, 96619, 96620, 96621, 96622, 96626, 96627, 96628, 96629, 96630, 96634, 96635, 96636, 96637, 96638, 96654, 96655, 96656, 96657, 96658, 96659, 96660, 96661, 96662, 96663, 96664, 96665, 96666, 96667, 96668, 96669, 96670, 96671, 96672, 96673, 96674, 96675, 96676, 96677, 96678, 96679, 96680, 96681, 96682, 96683, 96684, 96685, 96686, 96687, 96688, 96689, 96690, 96691, 96692, 96693, 96694, 96695, 96696, 96697, 96698, 96725, 96726, 96727, 96728, 96729, 96730, 96731, 96732, 96733, 96734, 96735, 96736, 96737, 96738, 96739, 96742, 96744, 96745, 96746, 96751, 96752, 96753, 96758, 96759, 96760, 96761, 96764, 96765, 96766, 96767, 96768, 96772, 96774, 96776, 96777, 96778, 96782, 96787, 96788, 96796, 96798, 96799, 96800, 96804, 96808, 96809, 96810, 96811, 96812, 96813, 96816, 96817, 96823, 96826, 96829, 96830, 96831, 96832, 96837, 96838, 96839, 96841, 96845, 96846, 96849, 96850, 96851, 96855, 96860, 96861, 96862, 96863, 96865, 96866, 96868, 96869, 96881, 96882, 96883, 96884, 96892, 96893, 96894, 96902, 96903, 96904, 96905, 96910, 96913, 96914, 96922, 96926, 96934, 96935, 96937, 96986, 96988, 96989, 97086, 97087, 97089, 97090, 97091, 97126, 97127, 97129, 98137, 98138, 98139, 98140, 98141, 98142, 98143, 98144, 98145, 98977, 98978, 98979, 98980, 98981, 98982, 98983, 98984, 98985, 98986, 98987, 98988, 98989, 98990, 98991, 98992, 98993, 98994, 98995, 98996, 98997, 98998, 98999, 99000, 99001, 99002, 99003, 99004, 99005, 99006, 99007, 99008, 99009, 99010, 99011, 99012, 99013, 99014, 99015, 99016, 99017, 99018, 99019, 99020, 99021, 99022, 99023, 99024, 99025, 99026, 99027, 99028, 99029, 99030, 99031, 99032, 99033, 99034, 99035, 99036, 99037, 99038, 99039, 99040, 99041, 99042, 99043, 99044, 99045, 99046, 99047, 99048, 99049, 99052, 99053, 99054, 99055, 99056, 99057, 99058, 99059, 99060, 99066, 99067, 99076, 99077, 99078, 99079, 99080, 99081, 99082, 99083, 99084, 99085, 99086, 99087, 99088, 99089, 99090, 99091, 99092, 99093, 99094, 99095, 99096, 99097, 99098, 99099, 99100, 99101, 99102, 99103, 99104, 99105, 99106, 99107, 99108, 99109, 99110, 99111, 99112, 99113, 99114, 99115, 99116, 99117, 99118, 99119, 99120, 99121, 99122, 99123, 99124, 99125, 99126, 99127, 99128, 99129, 99130, 99131, 99132, 99133, 99134, 99135, 99136, 99137, 99138, 99139, 99152, 99153, 99157, 99158, 99159, 99160, 99161, 99162, 99163, 99164, 99165, 99166, 99167, 99168, 99169, 99170, 99171, 99172, 99173, 99174, 99175, 99176, 99177, 99178, 99179, 99180, 99181, 99182, 99183, 99184, 99185, 99186, 99187, 99188, 99189, 99190, 99191, 99192, 99193, 99194, 99195, 99196, 99197, 99198, 99199, 99200, 99201, 99202, 99203, 99204, 99205, 99206, 99322, 99323, 99324, 99325, 99326, 99327, 99328, 99329, 99330, 99331, 99332, 99333, 99334, 99335, 99336, 99337, 99338, 99339, 99340, 99341, 99342, 99343, 99344, 99345, 99346, 99347, 99348, 99349, 99350, 99351, 99352, 99353, 99354, 99355, 99356, 99357, 99358, 99359, 99360, 99361, 99362, 99363, 99364, 99365, 99366, 99367, 99368, 99369, 99370, 99371, 99372, 99373, 99374, 99375, 99376, 99377, 99378, 99379, 99380, 99387, 99397, 99398, 99399, 99400, 99401, 99402, 99403, 99404, 99405, 99406, 99407, 99408, 99409, 99410, 99411, 99412, 99413, 99414, 99415, 99416, 99417, 99418, 99419, 99420, 99421, 99422, 99423, 99424, 99425, 99426, 99427, 99428, 99429, 99430, 99431, 99432, 99433, 99434, 99435, 99436, 99557, 99558, 99559, 99560, 99561, 99562, 99563, 99564, 99566, 99567, 99568, 99569, 99570, 99571, 99572, 99573, 99574, 99575, 99576, 99577, 99578, 99579, 99580, 99581, 99582, 99583, 99584, 99585, 99586, 99587, 99588, 99589, 99590, 99591, 99592, 99593, 99594, 99595, 99596, 99597, 99598, 99599, 99600, 99601, 99602, 99603, 99604, 99605, 99608, 99609, 99610, 99611, 99612, 99613, 99614, 99615, 99616, 99617, 99618, 99619, 99620, 99621, 99622, 99623, 99624, 99625, 99626, 99627, 99628, 99629, 99630, 99631, 99632, 99633, 99634, 99635, 99636, 99637, 99638, 99639, 99640, 99645, 99646, 99647, 99648, 99649, 99650, 99651, 99652, 99656, 99657, 99658, 99659, 99660, 99661, 99662, 99663, 99664, 99665, 99666, 102292, 102293, 102294, 102295, 102296, 102297, 102298, 102299, 102300, 102301, 102302, 102303, 102304, 102305, 102306, 102307, 102308, 102309, 102310, 102311, 102615, 102617, 102618, 102620, 102621, 102623, 102624, 102630, 102631, 102638, 102639, 102640, 102641, 102642, 102644, 102645, 102646, 102647, 102648, 102649, 102650, 102651, 102654, 102657, 102660, 102662, 102663, 102665, 102666, 102668, 102669, 102670, 102674, 102677, 102678, 102679, 102683, 102684, 102686, 102687, 102688, 102691, 102692, 102694, 102695, 102696, 102698, 102701, 102702, 102704, 102705, 102707, 102708, 102709, 102711, 102716, 102719, 102722, 102723, 102724, 102725, 102729, 102730, 102732, 102733, 102735, 102736, 102737, 102739, 102742, 102745, 102746, 102748, 102749, 102752, 102753, 102754, 102755, 102756, 102757, 102758, 102761, 102764, 102765, 102767, 102768, 102769, 102770, 102771, 102772, 102773, 102774, 102775, 102778, 102780, 102781, 103649, 103726, 103727, 103728, 103729, 103730, 103731, 103732, 103733, 103734, 103735, 103736, 103737, 103738, 103739, 103740, 103741, 103742, 103743, 103744, 103745, 103747, 103748, 103749, 103750, 103751, 103752, 103753, 103754, 103755, 103756, 103757, 103758, 103759, 103760, 103761, 103762, 103763, 103764, 103765, 103766, 103767, 103768, 103769, 103770, 103771, 103772, 103773, 103774, 103775, 103776, 103777, 103778, 103779, 103780, 103781, 103782, 103783, 103784, 103785, 103787, 103788, 103790, 103791, 103792, 103793, 103794, 103796, 103798, 103799, 103800, 103801, 103802, 103803, 103804, 103805, 103806, 103807, 103808, 103809, 103810, 103811, 103812, 103813, 103814, 103815, 103816, 103817, 103818, 103819, 103820, 103821, 103822, 103823, 103824, 103826, 103827, 103828, 103829, 103830, 103831, 103832, 103834, 103835, 103836, 103837, 103838, 103839, 103840, 103841, 103842, 103843, 103844, 103845, 103846, 103847, 103848, 103849, 103850, 103851, 103852, 103853, 103854, 103855, 103856, 103857, 103858, 103859, 103860, 103861, 103862, 103863, 103864, 103865, 103866, 103867, 103868, 103869, 103870, 103871, 103872, 103873, 103874, 103875, 103876, 103877, 103878, 103879, 103880, 103881, 103882, 103883, 103884, 103885, 103886, 103887, 103888, 103889, 103890, 103891, 103892, 103893, 103894, 103895, 103896, 103898, 103899, 103900, 103901, 103902, 103904, 103905, 103906, 103907, 103908, 103909, 103910, 103911, 103912, 103913, 103914, 103915, 103916, 103917, 103918, 103919, 103920, 103921, 103922, 103923, 103924, 103925, 103926, 103927, 103928, 103929, 103930, 103931, 103932, 103933, 103934, 103935, 103936, 103937, 103938, 103939);
UPDATE `item_template` SET `RequiredDisenchantSkill` = 825, `DisenchantID` = 3625 WHERE `entry` IN (103940, 103941, 103942, 103943, 103944, 103945, 103946, 103947, 103948, 103949, 103950, 103951, 103952, 103953, 103954, 103955, 103956, 103957, 103958, 103959, 103960, 103961, 103962, 103963, 103964, 103965, 103966, 103967, 103968, 103969, 103970, 103971, 103972, 103973, 103974, 104308, 104311, 104411, 104412, 104413, 104414, 104415, 104416, 104417, 104418, 104419, 104420, 104421, 104422, 104423, 104424, 104425, 104426, 104427, 104428, 104429, 104430, 104431, 104432, 104433, 104434, 104435, 104436, 104437, 104438, 104439, 104440, 104441, 104442, 104443, 104444, 104445, 104446, 104447, 104448, 104449, 104450, 104451, 104452, 104453, 104454, 104455, 104456, 104457, 104458, 104459, 104460, 104461, 104462, 104463, 104464, 104465, 104466, 104467, 104468, 104469, 104470, 104471, 104472, 104473, 104474, 104475, 104476, 104477, 104478, 104479, 104480, 104481, 104482, 104483, 104484, 104485, 104486, 104487, 104488, 104489, 104490, 104491, 104492, 104493, 104494, 104495, 104496, 104497, 104498, 104499, 104500, 104501, 104502, 104503, 104504, 104505, 104506, 104507, 104508, 104509, 104510, 104511, 104512, 104513, 104514, 104515, 104516, 104517, 104518, 104519, 104520, 104521, 104522, 104523, 104524, 104525, 104526, 104527, 104528, 104529, 104530, 104531, 104532, 104533, 104534, 104535, 104536, 104537, 104538, 104539, 104540, 104541, 104542, 104543, 104544, 104545, 104546, 104547, 104548, 104549, 104550, 104551, 104552, 104553, 104554, 104555, 104556, 104557, 104558, 104559, 104560, 104561, 104562, 104563, 104564, 104565, 104566, 104567, 104568, 104569, 104570, 104571, 104572, 104573, 104574, 104575, 104576, 104577, 104578, 104579, 104580, 104581, 104582, 104583, 104584, 104585, 104586, 104587, 104588, 104589, 104590, 104591, 104592, 104593, 104594, 104595, 104596, 104597, 104598, 104599, 104600, 104601, 104602, 104603, 104604, 104605, 104606, 104607, 104608, 104609, 104610, 104611, 104612, 104613, 104614, 104615, 104616, 104617, 104618, 104619, 104620, 104621, 104622, 104623, 104624, 104625, 104626, 104627, 104628, 104629, 104630, 104631, 104632, 104633, 104634, 104635, 104636, 104637, 104638, 104639, 104640, 104641, 104642, 104643, 104644, 104645, 104646, 104647, 104648, 104649, 104650, 104651, 104652, 104653, 104654, 104655, 104656, 104657, 104658, 104659, 104661, 104662, 104663, 104664, 104665, 104666, 104667, 104668, 104669, 104670, 104671, 104672, 104673, 104674, 104677, 104678, 104679, 104680, 104681, 104682, 104683, 104684, 104685, 104686, 104687, 104688, 104690, 104692, 104693, 104694, 104695, 104697, 104698, 104699, 104700, 104701, 104702, 104703, 104705, 104706, 104707, 104708, 104709, 104710, 104711, 104713, 104714, 104715, 104716, 104717, 104719, 104720, 104721, 104722, 104723, 104724, 104728, 104729, 104730, 104731, 104732, 104734, 104735, 104737, 104738, 104739, 104740, 104741, 104742, 104743, 104746, 104747, 104748, 104749, 104750, 104752, 104753, 104754, 104755, 104756, 104757, 104758, 104759, 104760, 104761, 104762, 104763, 104764, 104765, 104768, 104769, 104770, 104771, 104772, 104774, 104775, 104776, 104777, 104778, 104779, 104781, 104782, 104783, 104784, 104785, 104786, 104788, 104790, 104791, 104794, 104795, 104796, 104797, 104798, 104799, 104800, 104801, 104803, 104804, 104805, 104806, 104807, 104808, 104809, 104810, 104812, 104813, 104814, 104815, 104816, 104817, 104818, 104820, 104822, 104823, 104824, 104826, 104828, 104829, 104830, 104831, 104832, 104834, 104835, 104836, 104837, 104838, 104839, 104840, 104841, 104843, 104844, 104845, 104847, 104848, 104849, 104850, 104851, 104852, 104853, 104854, 104856, 104857, 104858, 104861, 104863, 104866, 104867, 104869, 104870, 104871, 104872, 104874, 104876, 104878, 104879, 104880, 104882, 104883, 104884, 104886, 104887, 104888, 104889, 104890, 104891, 104892, 104893, 104894, 104896, 104897, 104899, 104900, 104902, 104903, 104904, 104905, 104906, 104907, 104908, 104909, 104910, 104911, 104912, 104913, 104914, 104915, 104916, 104917, 104918, 104919, 104920, 104921, 104922, 104923, 104925, 104926, 104927, 104928, 104929, 104930, 104931, 104932, 104933, 104934, 104935, 104936, 104937, 104938, 104939, 104940, 104941, 104942, 104943, 104944, 104945, 104946, 104947, 104948, 104949, 104950, 104951, 104952, 104953, 104954, 104955, 104956, 104957, 104958, 104959, 104960, 104962, 104963, 104964, 104965, 104966, 104967, 104968, 104969, 104970, 104971, 104972, 104973, 104975, 104977, 104978, 104979, 104980, 104981, 104982, 104983, 104984, 104985, 104986, 104987, 104988, 104989, 104990, 104991, 104992, 104994, 104995, 104996, 104997, 104998, 104999, 105000, 105001, 105002, 105003, 105004, 105005, 105006, 105007, 105008, 105009, 105010, 105011, 105012, 105013, 105014, 105015, 105016, 105017, 105018, 105019, 105020, 105021, 105022, 105023, 105024, 105025, 105026, 105027, 105028, 105030, 105031, 105032, 105033, 105034, 105035, 105036, 105037, 105038, 105039, 105040, 105041, 105043, 105044, 105045, 105046, 105047, 105048, 105049, 105050, 105052, 105053, 105054, 105055, 105056, 105057, 105058, 105059, 105060, 105061, 105062, 105063, 105064, 105065, 105066, 105067, 105068, 105069, 105070, 105071, 105072, 105073, 105075, 105076, 105077, 105078, 105079, 105080, 105081, 105083, 105084, 105085, 105086, 105087, 105088, 105089, 105090, 105091, 105092, 105093, 105094, 105095, 105096, 105097, 105098, 105099, 105100, 105101, 105102, 105103, 105104, 105105, 105106, 105107, 105108, 105110, 105112, 105113, 105114, 105115, 105116, 105117, 105118, 105119, 105120, 105121, 105122, 105123, 105124, 105125, 105126, 105127, 105128, 105129, 105130, 105131, 105132, 105133, 105134, 105135, 105136, 105137, 105138, 105139, 105140, 105141, 105142, 105143, 105145, 105146, 105147, 105148, 105149, 105150, 105151, 105152, 105153, 105154, 105155, 105156, 105157, 105158, 105159, 105160, 105161, 105162, 105163, 105164, 105165, 105166, 105167, 105168, 105169, 105170, 105171, 105172, 105174, 105175, 105176, 105177, 105178, 105179, 105180, 105181, 105182, 105183, 105184, 105185, 105186, 105187, 105188, 105189, 105190, 105191, 105192, 105193, 105194, 105195, 105196, 105197, 105198, 105199, 105200, 105201, 105202, 105203, 105204, 105205, 105206, 105207, 105208, 105209, 105211, 105212, 105213, 105214, 105215, 105216, 105217, 105218, 105219, 105220, 105221, 105222, 105224, 105226, 105227, 105228, 105229, 105230, 105231, 105232, 105233, 105234, 105235, 105236, 105237, 105238, 105239, 105240, 105241, 105243, 105244, 105245, 105246, 105247, 105248, 105249, 105250, 105251, 105252, 105253, 105254, 105255, 105256, 105257, 105258, 105259, 105260, 105261, 105262, 105263, 105264, 105265, 105266, 105267, 105268, 105269, 105270, 105271, 105272, 105273, 105274, 105275, 105276, 105277, 105279, 105280, 105281, 105282, 105283, 105284, 105285, 105286, 105287, 105288, 105289, 105290, 105292, 105293, 105294, 105295, 105296, 105297, 105298, 105299, 105301, 105302, 105303, 105304, 105305, 105306, 105307, 105308, 105309, 105310, 105311, 105312, 105313, 105314, 105315, 105316, 105317, 105318, 105319, 105320, 105321, 105322, 105324, 105325, 105326, 105327, 105328, 105329, 105330, 105332, 105333, 105334, 105335, 105336, 105337, 105338, 105339, 105340, 105341, 105342, 105343, 105344, 105345, 105346, 105347, 105348, 105349, 105350, 105351, 105352, 105353, 105354, 105355, 105356, 105357, 105359, 105361, 105362, 105363, 105364, 105365, 105366, 105367, 105368, 105369, 105370, 105371, 105372, 105373, 105374, 105375, 105376, 105377, 105378, 105379, 105380, 105381, 105382, 105383, 105384, 105385, 105386, 105387, 105388, 105389, 105390, 105391, 105392, 105393, 105394, 105395, 105396, 105397, 105398, 105399, 105400, 105401, 105402, 105403, 105404, 105405, 105406, 105407, 105423, 105436, 105438, 105443, 105451, 105465, 105473, 105480, 105483, 105492, 105498, 105513, 105514, 105520, 105534, 105536, 105539, 105558, 105566, 105568, 105574, 105589, 105593, 105602, 105606, 105611, 105612, 105615, 105620, 105622, 105624, 105628, 105632, 105645, 105648, 105754, 105755, 105756, 105757, 105758);
UPDATE `item_template` SET `RequiredDisenchantSkill` = 825, `DisenchantID` = 3625 WHERE `entry` IN (105759, 105760, 105761, 105762, 105763, 105764, 105765, 105766, 105767, 105768, 105769, 105770, 105771, 105772, 105773, 105774, 105775, 105776, 105777, 105778, 105779, 105780, 105781, 105782, 105783, 105784, 105785, 105786, 105787, 105788, 105789, 105790, 105791, 105792, 105793, 105794, 105795, 105796, 105797, 105798, 105799, 105800, 105801, 105802, 105803, 105804, 105805, 105806, 105807, 105808, 105809, 105810, 105811, 105812, 105813, 105814, 105815, 105816, 105817, 105818, 105819, 105820, 105821, 105822, 105823, 105824, 105825, 105826, 105827, 105828, 105829, 105830, 105831, 105832, 105833, 105834, 105835, 105836, 105837, 105838, 105839, 138211, 138212, 138214, 138215, 138216, 138217, 138218, 138219, 138220, 138221, 138222, 138224, 138225, 138309, 138310, 138311, 138312, 138313, 138314, 138315, 138316, 138317, 138318, 138319, 138320, 138321, 138322, 138323, 138324, 138326, 138327, 138329, 138330, 138332, 138333, 138335, 138336, 138338, 138339, 138340, 138341, 138342, 138343, 138344, 138345, 138346, 138347, 138348, 138349, 138350, 138351, 138352, 138353, 138354, 138355, 138356, 138357, 138358, 138359, 138360, 138361, 138362, 138363, 138364, 138365, 138366, 138368, 138369, 138370, 138371, 138372, 138373, 138374, 139187, 139188, 139189, 139190, 139191, 139192, 139193, 139194, 139195, 139196, 139197, 139198, 139199, 139200, 139201, 139202, 139203, 139204, 139205, 139206, 139207, 139208, 139209, 139211, 139212, 139213, 139214, 139215, 139216, 139217, 139218, 139219, 139220, 139221, 139222, 139224, 139225, 139226, 139227, 139228, 139229, 139230, 139231, 139232, 139233, 139234, 139235, 139236, 139237, 139238, 139239, 139248, 139320, 139321, 139322, 139323, 139324, 139325, 139326, 139327, 139328, 139329, 139330, 139332, 139333, 139334, 139335, 139336, 140789, 140790, 140791, 140792, 140793, 140794, 140795, 140796, 140797, 140798, 140799, 140800, 140801, 140802, 140803, 140804, 140805, 140806, 140807, 140808, 140809, 140848, 140849, 140850, 140851, 140852, 140853, 140854, 140855, 140857, 140858, 140859, 140860, 140861, 140862, 140863, 140864, 140865, 140866, 140867, 140868, 140869, 140870, 140871, 140872, 140873, 140874, 140875, 140876, 140877, 140878, 140879, 140880, 140881, 140882, 140883, 140884, 140885, 140886, 140887, 140888, 140889, 140890, 140891, 140892, 140893, 140894, 140895, 140896, 140897, 140898, 140899, 140900, 140901, 140902, 140903, 140904, 140905, 140906, 140907, 140908, 140909, 140910, 140911, 140912, 140913, 140914, 140917, 140919, 140993, 140996, 141006, 141413, 141414, 141415, 141416, 141417, 141418, 141419, 141420, 141421, 141422, 141423, 141424, 141425, 141426, 141427, 141428, 141429, 141430, 141431, 141432, 141433, 141434, 141435, 141436, 141437, 141438, 141439, 141440, 141441, 141442, 141443, 141444, 141445, 141448, 141449, 141453, 141455, 141459, 141466, 141470, 141473, 141475, 141476, 141481, 141482, 141486, 141487, 141488, 141491, 141492, 141495, 141506, 141533, 141534, 141535, 141536, 141537, 141538, 141539, 141540, 141541, 141542, 141543, 141544, 141545, 141546, 141547, 141570, 141586, 141694, 141695, 141696, 142123, 142124, 142125, 142126, 142127, 142128, 142129, 142130, 142131, 142132, 142133, 142134, 142135, 142136, 142137, 142138, 142139, 142140, 142141, 142142, 142143, 142144, 142145, 142146, 142147, 142148, 142149, 142150, 142151, 142152, 142153, 142154, 142157, 142158, 142159, 142160, 142161, 142162, 142164, 142165, 142166, 142167, 142168, 142169, 142170, 142171, 142172, 142173, 142174, 142196, 142197, 142198, 142201, 142202, 142203, 142204, 142205, 142206, 142207, 142215, 142296, 142297, 142298, 142299, 142300, 142301, 142302, 142303, 142304, 142410, 142411, 142412, 142413, 142414, 142415, 142416, 142417, 142418, 142419, 142420, 142421, 142422, 142423, 142424, 142425, 142426, 142427, 142428, 142429, 142430, 142431, 142432, 142433, 142434, 142435, 142506, 142507, 142508, 142520, 142521, 142540, 142541, 144399, 144400, 144401, 144403, 144404, 144405, 144406, 144407, 146984, 146985, 146986, 146987, 146988, 146989, 146990, 146991, 146992, 146993, 146994, 146995, 146996, 146997, 146998, 146999, 147000, 147001, 147002, 147003, 147004, 147005, 147006, 147007, 147009, 147010, 147011, 147012, 147013, 147014, 147015, 147016, 147017, 147018, 147019, 147020, 147021, 147022, 147023, 147024, 147025, 147026, 147027, 147028, 147029, 147030, 147031, 147032, 147033, 147034, 147035, 147037, 147038, 147039, 147040, 147041, 147042, 147043, 147044, 147045, 147046, 147047, 147048, 147049, 147050, 147051, 147052, 147053, 147054, 147055, 147056, 147057, 147059, 147060, 147061, 147062, 147063, 147064, 147065, 147066, 147067, 147068, 147069, 147070, 147071, 147072, 147073, 147121, 147122, 147123, 147124, 147125, 147126, 147133, 147134, 147135, 147136, 147137, 147138, 147139, 147140, 147141, 147142, 147143, 147144, 147145, 147146, 147147, 147148, 147149, 147150, 147157, 147158, 147159, 147160, 147161, 147162, 147163, 147164, 147165, 147166, 147167, 147168, 147169, 147170, 147171, 147172, 147173, 147174, 147175, 147176, 147177, 147178, 147179, 147180, 147181, 147182, 147183, 147184, 147185, 147186, 147187, 147188, 147189, 147190, 147191, 147192, 147193, 147194, 147195, 147347, 147422, 147423, 147424, 147425, 147426, 147427, 147428, 147429, 151190, 151937, 151938, 151939, 151940, 151941, 151942, 151943, 151944, 151945, 151946, 151947, 151948, 151949, 151950, 151951, 151952, 151953, 151954, 151955, 151956, 151957, 151958, 151960, 151962, 151963, 151964, 151965, 151966, 151969, 151970, 151971, 151972, 151973, 151975, 151976, 151977, 151978, 151979, 151980, 151981, 151982, 151983, 151984, 151985, 151986, 151987, 151988, 151989, 151990, 151991, 151992, 151993, 151994, 151995, 151996, 151997, 151998, 151999, 152000, 152001, 152002, 152003, 152004, 152005, 152006, 152007, 152008, 152009, 152010, 152011, 152012, 152013, 152014, 152015, 152016, 152017, 152018, 152019, 152020, 152021, 152022, 152023, 152062, 152063, 152064, 152084, 152085, 152086, 152087, 152088, 152089, 152090, 152091, 152093, 152112, 152113, 152114, 152115, 152116, 152117, 152124, 152125, 152126, 152127, 152128, 152129, 152130, 152131, 152132, 152133, 152134, 152135, 152136, 152137, 152138, 152139, 152140, 152141, 152148, 152149, 152150, 152151, 152152, 152153, 152154, 152155, 152156, 152157, 152158, 152159, 152160, 152161, 152162, 152163, 152164, 152165, 152166, 152167, 152168, 152169, 152170, 152171, 152172, 152173, 152174, 152175, 152176, 152177, 152178, 152179, 152180, 152181, 152182, 152183, 152280, 152281, 152282, 152283, 152284, 152289, 152412, 152413, 152414, 152416, 152423, 152424, 152645, 152679, 152680, 152681, 152682, 152683, 152684, 152686, 152687, 152688, 153018, 153019, 153544, 154173, 154174, 154175, 154176, 154177, 444694, 444695, 444696, 444697, 444698, 444699, 444700, 444701, 444702, 444703, 444704, 444705, 444706, 444707, 444708, 444709, 444710, 444711, 444712, 444713, 444714, 444715, 444716, 444717, 444718, 444719, 444720, 444721, 444722, 444723, 444724, 444725, 444726, 444727, 444728, 444729, 444730, 444731, 444732, 444733, 444734, 444735, 444736, 444737, 444738, 444739, 444740, 444741, 444742, 444743, 444744, 444745, 444746, 444747, 444748, 444749, 444750, 444751, 444752, 444753, 444754, 444755, 444756, 444757, 444758, 444759, 444760, 444761, 444762, 444763, 444764, 444765, 444766, 444767, 444768, 444769, 444770, 444771, 444772, 444773, 444774, 444775, 444776, 444777, 444778, 444779, 444780, 444781, 444782, 444783, 444784, 444785, 444786, 444787, 444788, 444789, 444790, 444791, 444792, 444793, 444794, 444795, 444796, 444797, 445094, 445095, 445096, 445097, 445098, 445099, 445100, 445101, 445102, 445103, 445104, 445105, 445106, 445107, 445108, 445109, 445110, 445111, 445112, 445113, 445114, 445115, 445116, 445117, 445118, 445119, 445120, 445121, 445122, 445123, 445124, 445125, 445126, 445127, 445128, 445129, 445130, 445131, 445132, 445133, 445134, 445135, 445136, 445137, 445138, 445139, 445140, 445141, 445142, 445143, 445144, 445145, 445146, 445147, 445148, 445149);
UPDATE `item_template` SET `RequiredDisenchantSkill` = 825, `DisenchantID` = 3625 WHERE `entry` IN (445150, 445151, 445152, 445153, 445154, 445155, 445156, 445157, 445158, 445159, 445160, 445161, 445162, 445163, 445164, 445165, 445166, 445167, 445168, 445169, 445170, 445171, 445172, 445173, 445174, 445175, 445176, 445177, 445178, 445179, 445180, 445181, 445182, 445183, 445184, 445185, 445186, 445187, 445188, 445189, 445190, 445191, 445192, 445193, 445194, 445195, 445196, 445197, 445494, 445495, 445496, 445497, 445498, 445499, 445500, 445501, 445502, 445503, 445504, 445505, 445506, 445507, 445508, 445509, 445510, 445511, 445512, 445513, 445514, 445515, 445516, 445517, 445518, 445519, 445520, 445521, 445522, 445523, 445524, 445525, 445526, 445527, 445528, 445529, 445530, 445531, 445532, 445533, 445534, 445535, 445536, 445537, 445538, 445539, 445540, 445541, 445542, 445543, 445544, 445545, 445546, 445547, 445548, 445549, 445550, 445551, 445552, 445553, 445554, 445555, 445556, 445557, 445558, 445559, 445560, 445561, 445562, 445563, 445564, 445565, 445566, 445567, 445568, 445569, 445570, 445571, 445572, 445573, 445574, 445575, 445576, 445577, 445578, 445579, 445580, 445581, 445582, 445583, 445584, 445585, 445586, 445587, 445588, 445589, 445590, 445591, 445592, 445593, 445594, 445595, 445596, 445597, 445894, 445895, 445896, 445897, 445898, 445899, 445900, 445901, 445902, 445903, 445904, 445905, 445906, 445907, 445908, 445909, 445910, 445911, 445912, 445913, 445914, 445915, 445916, 445917, 445918, 445919, 445920, 445921, 445922, 445923, 445924, 445925, 445926, 445927, 445928, 445929, 445930, 445931, 445932, 445933, 445934, 445935, 445936, 445937, 445938, 445939, 445940, 445941, 445942, 445943, 445944, 445945, 445946, 445947, 445948, 445949, 445950, 445951, 445952, 445953, 445954, 445955, 445956, 445957, 445958, 445959, 445960, 445961, 445962, 445963, 445964, 445965, 445966, 445967, 445968, 445969, 445970, 445971, 445972, 445973, 445974, 445975, 445976, 445977, 445978, 445979, 445980, 445981, 445982, 445983, 445984, 445985, 445986, 445987, 445988, 445989, 445990, 445991, 445992, 445993, 445994, 445995, 445996, 445997, 446294, 446295, 446296, 446297, 446298, 446299, 446300, 446301, 446302, 446303, 446304, 446305, 446306, 446307, 446308, 446309, 446310, 446311, 446312, 446313, 446314, 446315, 446316, 446317, 446318, 446319, 446320, 446321, 446322, 446323, 446324, 446325, 446326, 446327, 446328, 446329, 446330, 446331, 446332, 446333, 446334, 446335, 446336, 446337, 446338, 446339, 446340, 446341, 446342, 446343, 446344, 446345, 446346, 446347, 446348, 446349, 446350, 446351, 446352, 446353, 446354, 446355, 446356, 446357, 446358, 446359, 446360, 446361, 446362, 446363, 446364, 446365, 446366, 446367, 446368, 446369, 446370, 446371, 446372, 446373, 446374, 446375, 446376, 446377, 446378, 446379, 446380, 446381, 446382, 446383, 446384, 446385, 446386, 446387, 446388, 446389, 446390, 446391, 446392, 446393, 446394, 446395, 446396, 446397, 446694, 446695, 446696, 446697, 446698, 446699, 446700, 446701, 446702, 446703, 446704, 446705, 446706, 446707, 446708, 446709, 446710, 446711, 446712, 446713, 446714, 446715, 446716, 446717, 446718, 446719, 446720, 446721, 446722, 446723, 446724, 446725, 446726, 446727, 446728, 446729, 446730, 446731, 446732, 446733, 446734, 446735, 446736, 446737, 446738, 446739, 446740, 446741, 446742, 446743, 446744, 446745, 446746, 446747, 446748, 446749, 446750, 446751, 446752, 446753, 446754, 446755, 446756, 446757, 446758, 446759, 446760, 446761, 446762, 446763, 446764, 446765, 446766, 446767, 446768, 446769, 446770, 446771, 446772, 446773, 446774, 446775, 446776, 446777, 446778, 446779, 446780, 446781, 446782, 446783, 446784, 446785, 446786, 446787, 446788, 446789, 446790, 446791, 446792, 446793, 446794, 446795, 446796, 446797, 447094, 447095, 447096, 447097, 447098, 447099, 447100, 447101, 447102, 447103, 447104, 447105, 447106, 447107, 447108, 447109, 447110, 447111, 447112, 447113, 447114, 447115, 447116, 447117, 447118, 447119, 447120, 447121, 447122, 447123, 447124, 447125, 447126, 447127, 447128, 447129, 447130, 447131, 447132, 447133, 447134, 447135, 447136, 447137, 447138, 447139, 447140, 447141, 447142, 447143, 447144, 447145, 447146, 447147, 447148, 447149, 447150, 447151, 447152, 447153, 447154, 447155, 447156, 447157, 447158, 447159, 447160, 447161, 447162, 447163, 447164, 447165, 447166, 447167, 447168, 447169, 447170, 447171, 447172, 447173, 447174, 447175, 447176, 447177, 447178, 447179, 447180, 447181, 447182, 447183, 447184, 447185, 447186, 447187, 447188, 447189, 447190, 447191, 447192, 447193, 447194, 447195, 447196, 447197, 449442, 449443, 449444, 449445, 449446, 449447, 455000, 455001, 455002, 455003, 455004, 455005, 455006, 455007, 455008, 455009, 455010, 455011, 455012, 455013, 455014, 455015, 455016, 455017, 455018, 455019, 455020, 455021, 455022, 455023, 455024, 455025, 455026, 455027, 455028, 455029, 455030, 455031, 455032, 455033, 455034, 455035, 455036, 455037, 455038, 455039, 455040, 455041, 455042, 455043, 455044, 455045, 455046, 455047, 455048, 455049, 455050, 455051, 455052, 455053, 455054, 455055, 455056, 455057, 455058, 455059, 455060, 455061, 455062, 455063, 455064, 455065, 455066, 455067, 455068, 455069, 455070, 455071, 455072, 455073, 455074, 455075, 455076, 455077, 455078, 455079, 455080, 455081, 455082, 455083, 455084, 455085, 455086, 455087, 455088, 455089, 455090, 455091, 455092, 455093, 455094, 455095, 455096, 455097, 455098, 455099, 455100, 455101, 455102, 455103, 455104, 455105, 455106, 455107, 455108, 455109, 455110, 455111, 455112, 455113, 455114, 455115, 455116, 455117, 455118, 455119, 455120, 455121, 455122, 455123, 455124, 455125, 455126, 455127, 455128, 455129, 455130, 455131, 455132, 455133, 455134, 455135, 455136, 455137, 455138, 455139, 455140, 455141, 455142, 455143, 455144, 455145, 455146, 455147, 455148, 455149, 455150, 455151, 455152, 455153, 455154, 455155, 455156, 455157, 455158, 455159, 455160, 455161, 455162, 455163, 455164, 455165, 455166, 455167, 455168, 455169, 455170, 455171, 455172, 455173, 455174, 455175, 455176, 455177, 455178, 455179, 455180, 455181, 455182, 455183, 455184, 455185, 455186, 455187, 455188, 455189, 455190, 455191, 455192, 455193, 455194, 455195, 455196, 455197, 455198, 455199, 455200, 455201, 455202, 455203, 455204, 455205, 455206, 455207, 455208, 455209, 455210, 455211, 455212, 455213, 455214, 455215, 455216, 455217, 455218, 455219, 455220, 455221, 455222, 455223, 455224, 456000, 456001, 456002, 456003, 456004, 456005, 456006, 456007, 456008, 456009, 456010, 456011, 456012, 456013, 456014, 456015, 456016, 456017, 456018, 456019, 456020, 456021, 456022, 456023, 456024, 456025, 456026, 456027, 456028, 456029, 456030, 456031, 456032, 456033, 456034, 456035, 456036, 456037, 456038, 456039, 456040, 456041, 456042, 456043, 456044, 456045, 456046, 456047, 456048, 456049, 456050, 456051, 456052, 456053, 456054, 456055, 456056, 456057, 456058, 456059, 456060, 456061, 456062, 456063, 456064, 456065, 456066, 456067, 456068, 456069, 456070, 456071, 456072, 456073, 456074, 456075, 456076, 456077, 456078, 456079, 456080, 456081, 456082, 456083, 456084, 456085, 456086, 456087, 456088, 456089, 456090, 456091, 456092, 456093, 456094, 456095, 456096, 456097, 456098, 456099, 456100, 456101, 456102, 457000, 457001, 457002, 457003, 457004, 457005, 457006, 457007, 457008, 457009, 457010, 457011, 457012, 457013, 457014, 457015, 457016, 457017, 457018, 457019, 457020, 457021, 457022, 457025, 457026, 457027, 457028, 457029, 457030, 457031, 457032, 457033, 457034, 457035, 457036, 457037, 457038, 457039, 457040, 457041, 457042, 457043, 457044, 457045, 457046, 457047, 457048, 457049, 457054, 457055, 457056, 457057, 457058, 457059, 457060, 457061, 457062, 457063, 457064, 457065, 457066, 457067, 457068, 457069, 457070, 457071, 457072, 457073, 457074, 457075, 457076, 457077, 457078, 457079, 457080, 457081, 457082, 457083, 457084, 457085, 457086, 457087, 457088, 457089, 457090, 457091, 457092, 457093, 457094, 457095, 457096, 457097, 457098, 457099, 457100, 457101, 457102, 457103);
UPDATE `item_template` SET `RequiredDisenchantSkill` = 825, `DisenchantID` = 3625 WHERE `entry` IN (457104, 457105, 457106, 457107, 457108, 457109, 457110, 457111, 457112, 457113, 457114, 457115, 457116, 457117, 457118, 457119, 457120, 457121, 457122, 457123, 457124, 457125, 457130, 457131, 457132, 457133, 457134, 457135, 457136, 457137, 457138, 457139, 457140, 457141, 457142, 457143, 457144, 457145, 457146, 457147, 457148, 457149, 457150, 457151, 457152, 457153, 457154, 457155, 457156, 457157, 457158, 457159, 457160, 457161, 457162, 457163, 457164, 457165, 457166, 457167, 457168, 457169, 457170, 457171, 457172, 457173, 457174, 457175, 457176, 457177, 457178, 457179, 457180, 457181, 457182, 457183, 457184, 457185, 457186, 457187, 457188, 457189, 457190, 457191, 457192, 457193, 457194, 457195, 457196, 457197, 457198, 457199, 457200, 457201, 457202, 457203, 457204, 457205, 457206, 457207, 457208, 457209, 457210, 457211, 457212, 457213, 457214, 457215, 457216, 457217, 457218, 457219, 457220, 457221, 457222, 457223, 457224, 457225, 457226, 457227, 457228, 457229, 457230, 457231, 457232, 457233, 457234, 457235, 457236, 457237, 457238, 457239, 457240, 457241, 457242, 457243, 457244, 457245, 457246, 457247, 457248, 457249, 457250, 457251, 457252, 457253, 457254, 457255, 457256, 457257, 457258, 457259, 457260, 457261, 457262, 457263, 457264, 457265, 457266, 457267, 457270, 457271, 457272, 457273, 457274, 457275, 457276, 457277, 457278, 457279, 457280, 457281, 457282, 457283, 457284, 457285, 457286, 457287, 457288, 457289, 457290, 457291, 457292, 457293, 457294, 457295, 457296, 457297, 457298, 457299, 457300, 457301, 457302, 457303, 457304, 457305, 457306, 457307, 457308, 457309, 457310, 457313, 457314, 457315, 457316, 457317, 457318, 457319, 457320, 457321, 457322, 457323, 457324, 457325, 457326, 457327, 457328, 457329, 457330, 457331, 457332, 457333, 457334, 457335, 457336, 457337, 457338, 457339, 457340, 457341, 457342, 457343, 457344, 457345, 457346, 457347, 457348, 457349, 457350, 457351, 457352, 457353, 457354, 457355, 457356, 457357, 457358, 457359, 457360, 457361, 457362, 457365, 457366, 457367, 457368, 457369, 457370, 457371, 457372, 457373, 457374, 457375, 457376, 457377, 457378, 457379, 457380, 457381, 457382, 457383, 457384, 457385, 457386, 457387, 457388, 457389, 457390, 457391, 457392, 457393, 457394, 457395, 457396, 457397, 457398, 457399, 457400, 457401, 457402, 457403, 457404, 457407, 457408, 457409, 457410, 457411, 457412, 457413, 457414, 457415, 457416, 457417, 457418, 457419, 457420, 457421, 457422, 457423, 457424, 457425, 457426, 457427, 457428, 457429, 457430, 457431, 457432, 457433, 457434, 457435, 457436, 457437, 457438, 457439, 457440, 457441, 457442, 457443, 457444, 457445, 457446, 457447, 457448, 457449, 457450, 457451, 457452, 457453, 457454, 457455, 457456, 457457, 457458, 458000, 458001, 458002, 458003, 458004, 458005, 458006, 458007, 458008, 458009, 458010, 458011, 458012, 458013, 458014, 458015, 458016, 458017, 458018, 458019, 458020, 458021, 458022, 458023, 458024, 458025, 458026, 458027, 458028, 458029, 458030, 458031, 458032, 458033, 458034, 458035, 458036, 458037, 458038, 458039, 458040, 458041, 458042, 458043, 458044, 458045, 458046, 458047, 458048, 458049, 458050, 458051, 458052, 458053, 458054, 458055, 458056, 458057, 458058, 458059, 458060, 458061, 458062, 458063, 458064, 458065, 458066, 458067, 458068, 458069, 458070, 458071, 458072, 458073, 458074, 458075, 458076, 458077, 458078, 458079, 458080, 458081, 458082, 458083, 458084, 458085, 458086, 458087, 458088, 458089, 458090, 458091, 458092, 458093, 458094, 458095, 458096, 458097, 458098, 458099, 458100, 458101, 458102, 458103, 458104, 458105, 458106, 458107, 458108, 458109, 458110, 458111, 458112, 458113, 458114, 458115, 458116, 458117, 458118, 458119, 458120, 458121, 458122, 458123, 458124, 458125, 458126, 458127, 458128, 458129, 458130, 458131, 458132, 458133, 458134, 458135, 458136, 458137, 458138, 458139, 458140, 458141, 458142, 458143, 458144, 458145, 458146, 458147, 458148, 458149, 458150, 458151, 458152, 458153, 458154, 458155, 458156, 458157, 458158, 458159, 458160, 458161, 458162, 458163, 458164, 458165, 458166, 458167, 458168, 458169, 458170, 458171, 458172, 458173, 458174, 458175, 458176, 458177, 458178, 458179, 458180, 458181, 458182, 458183, 458184, 458185, 458186, 458187, 458188, 458189, 458190, 458191, 458192, 458193, 458194, 458195, 458196, 458197, 458198, 458199, 458200, 458201, 458202, 458203, 458204, 458205, 458206, 458207, 458208, 458209, 458210, 458211, 458212, 458213, 458214, 458215, 458216, 458217, 458218, 458219, 458220, 458221, 458222, 458223, 458224, 458225, 458226, 458227, 458228, 458229, 458230, 458231, 458232, 458233, 458234, 458235, 458236, 458237, 458238, 458239, 458240, 458241, 458242, 458243, 458244, 458245, 458246, 458247, 458248, 458249, 458250, 458251, 458252, 458253, 458254, 458255, 458256, 458257, 458258, 458259, 458260, 458261, 458262, 458263, 458264, 458265, 458266, 458267, 458268, 458269, 458270, 458271, 458272, 458273, 458274, 458275, 458276, 458277, 458278, 458279, 458280, 458281, 458282, 458283, 458284, 458285, 458286, 458287, 458288, 458289, 458290, 458291, 458292, 458293, 458294, 458295, 458296, 458297, 458298, 458299, 458300, 458301, 458302, 458303, 458304, 458305, 458306, 458307, 458308, 458309, 458310, 458311, 458312, 458313, 458314, 458315, 458316, 458317, 458318, 458319, 458320, 458321, 458322, 458323, 458324, 458325, 458326, 458327, 458328, 458329, 458330, 458331, 458332, 458333, 458334, 458335, 458336, 458337, 458338, 458339, 458340, 458341, 458342, 458343, 458344, 458345, 458346, 458347, 458348, 458349, 458350, 458351, 458352, 458353, 458354, 458355, 458356, 458357, 458358, 458359, 458360, 458361, 458362, 458363, 458364, 458365, 458366, 458367, 458368, 458369, 458370, 458371, 458372, 458373, 458374, 458375, 458376, 458377, 458378, 458379, 458380, 458381, 458382, 458383, 458384, 458385, 458386, 458387, 458388, 458389, 458390, 458391, 458392, 458393, 458394, 458395, 458396, 458397, 458398, 458399, 458400, 458401, 458402, 458403, 458404, 458405, 458406, 458407, 458408, 458409, 458410, 458411, 458412, 458413, 458414, 458415, 458416, 458417, 458418, 458419, 458420, 458421, 458422, 458423, 458424, 458425, 458426, 458427, 458428, 458429, 458430, 458431, 458432, 458433, 459000, 459001, 459002, 459003, 459004, 459005, 459006, 459007, 459008, 459009, 459010, 459011, 459012, 459013, 459014, 459015, 459016, 459017, 459018, 459019, 459020, 459021, 459022, 459023, 459024, 459025, 459026, 459027, 459028, 459029, 459030, 459031, 459032, 459034, 459035, 459036, 459037, 459038, 459039, 459040, 459041, 459042, 459043, 459044, 459045, 459046, 459047, 459048, 459049, 459050, 459051, 459052, 459053, 459054, 459055, 459056, 459057, 459058, 459059, 459060, 459061, 459062, 459063, 459064, 459065, 459066, 459067, 459068, 459069, 459070, 459071, 459072, 459073, 459074, 459075, 459076, 459077, 459078, 459079, 459080, 459081, 459082, 459083, 459084, 459085, 459086, 459087, 459088, 459089, 459090, 459091, 459092, 459093, 459094, 459095, 459096, 459097, 459098, 459099, 459100, 459101, 459102, 459103, 459104, 459105, 459106, 459107, 459108, 459109, 459110, 459111, 459112, 459113, 459114, 459115, 459116, 459117, 459118, 459119, 459120, 459121, 459122, 459123, 459124, 459125, 459126, 459127, 459128, 459129, 459130, 459131, 459132, 459133, 459134, 459135, 459136, 459137, 459138, 459139, 459140, 459141, 459142, 459143, 459144, 459145, 459146, 459147, 459148, 459149, 459150, 459151, 459152, 459153, 459154, 459155, 459156, 459157, 459158, 459159, 459160, 459161, 459162, 459163, 459164, 459165, 459166, 459167, 459168, 459169, 459170, 459171, 459172, 459173, 459174, 459175, 459176, 459177, 459178, 459179, 459180, 459181, 459182, 459183, 459184, 459185, 459186, 459187, 459188, 459189, 459190, 459191, 459192, 459193, 459194, 459195, 459196, 459197, 459198, 459199, 459200, 459201, 459202, 459203, 459204, 459205, 459206, 459207, 459208, 459209, 459210, 459211, 459212, 459213, 459214, 459215, 459216, 459217, 459218, 459219, 459220, 459221, 459222, 459223);
UPDATE `item_template` SET `RequiredDisenchantSkill` = 825, `DisenchantID` = 3625 WHERE `entry` IN (459224, 459225, 459226, 459227, 459228, 459229, 459230, 459231, 459232, 459233, 459234, 459235, 459236, 459237, 459238, 459239, 459240, 459241, 459242, 459243, 459244, 459245, 459246, 459247, 459248, 459249, 459250, 459251, 459252, 459253, 459254, 459255, 459256, 459257, 459258, 459259, 459260, 459261, 459262, 459263, 459264, 459265, 459266, 459267, 459268, 459269, 459270, 459271, 459272, 459273, 459274, 459275, 459276, 459277, 459278, 459279, 459280, 459281, 459282, 459283, 459284, 459285, 459286, 459287, 459288, 459289, 459290, 459291, 459292, 459293, 459294, 459295, 459296, 459297, 459298, 459299, 459300, 459301, 459302, 459303, 459304, 459305, 459306, 459307, 459308, 459309, 459310, 459311, 459312, 459313, 459314, 459315, 459316, 459317, 459318, 459319, 459320, 459321, 459322, 459323, 459324, 459325, 459326, 459327, 459328, 459329, 459330, 459331, 459332, 459333, 459334, 459335, 459336, 459337, 459338, 459339, 459340, 459341, 459342, 459343, 459344, 459345, 459346, 459347, 459348, 459349, 459350, 459351, 459352, 459353, 459354, 459355, 459356, 459357, 459358, 459359, 459360, 459361, 459362, 459363, 459364, 459365, 459366, 459367, 459368, 459369, 459370, 459371, 459372, 459373, 459374, 459375, 459376, 459377, 459378, 459379, 459380, 459381, 459382, 459383, 459384, 459385, 459386, 459387, 459388, 459389, 459390, 459391, 459392, 459393, 459394, 459395, 459396, 459397, 459398, 459399, 459400, 459401, 459402, 459403, 459404, 459405, 459406, 459407, 459408, 459409, 459410, 459411, 459412, 459413, 459414, 459415, 459416, 459417, 459418, 459419, 459420, 459421, 459422, 459423, 459424, 459425, 459426, 459427, 459428, 459429, 459430, 459431, 459432, 459433, 459434, 459435, 459436, 459437, 459438, 459439, 459440, 459441, 459442, 459443, 459444, 459445, 459446, 459447, 459449, 459450, 459451, 459452, 459453, 459454, 459455, 459456, 459457, 459458, 459459, 459460, 459461, 459462, 459463, 459464, 459465, 459466, 459467, 459468, 459469, 459470, 459471, 459472, 459473, 459474, 459475, 459476, 459477, 459478, 459479, 459480, 459481, 459482, 459483, 459484, 459485, 459486, 459487, 459488, 459489, 459490, 459491, 459492, 459493, 461000, 461001, 461002, 461003, 461004, 461005, 461006, 461007, 461008, 461009, 461010, 461011, 461012, 461013, 461014, 461015, 461016, 461017, 461018, 461019, 461020, 461021, 461022, 461023, 461024, 461025, 461026, 461027, 461028, 461029, 461030, 461031, 461032, 461033, 461034, 461035, 461036, 461037, 461038, 461039, 461040, 461041, 461042, 461043, 461044, 461045, 461046);
UPDATE `item_template` SET `RequiredDisenchantSkill` = 825, `DisenchantID` = 3623 WHERE `entry` IN (121001, 121002, 121003, 121004, 121005, 121006, 121007, 121008, 121012, 121014, 121015, 121016, 121017, 121018, 121019, 121020, 121021, 121022, 121023, 121024, 121027, 121028, 121040, 121041, 121042, 121043, 121044, 121045, 121046, 121047, 121048, 121049, 121050, 121051, 121052, 121053, 121054, 121055, 121056, 121057, 121058, 121059, 121060, 121061, 121062, 121063, 121067, 121069, 121070, 121071, 121072, 121073, 121074, 121075, 121076, 121077, 121078, 121079, 121082, 121083, 121095, 121096, 121097, 121098, 121099, 121100, 121101, 121102, 121103, 121104, 121105, 121106, 121107, 121108, 121109, 121110, 121111, 121112, 121113, 121114, 121115, 121116, 121117, 121118, 121122, 121124, 121125, 121126, 121127, 121128, 121129, 121130, 121131, 121132, 121133, 121134, 121137, 121138, 121150, 121151, 121152, 121153, 121154, 121155, 121156, 121157, 121158, 121159, 121160, 121161, 121162, 121163, 121164, 121165, 121166, 121167, 121168, 121169, 121170, 121171, 121172, 121173, 121177, 121179, 121180, 121181, 121182, 121183, 121184, 121185, 121187, 121188, 121189, 121192, 121193, 121205, 121206, 121207, 121208, 121210, 121211, 121212, 121213, 121214, 121215, 121216, 121217, 121219, 121221, 121222, 121223, 121224, 121225, 121226, 121227, 121228, 121232, 121234, 121235, 121236, 121237, 121238, 121239, 121240, 121241, 121242, 121243, 121244, 121247, 121248, 121260, 121261, 121262, 121263, 121264, 121265, 121266, 121267, 121268, 121269, 121270, 121271, 121272, 121273, 121274, 121275, 121276, 121277, 121278, 121279, 121280, 121281, 121282, 121283, 121288, 121292, 121293, 121294, 121295, 121296, 121297, 121298, 121299, 121307, 121315, 121317, 121318, 121319, 121320, 121321, 121322, 121323, 121324, 121326, 121327, 121328, 121330, 121419, 121420, 121421, 121422, 121423, 121425, 121426, 121427, 121428, 121429, 121430, 121431, 121432, 121433, 121434, 121436, 121437, 121438, 121439, 121480, 121481, 121484, 121489, 121490, 121491, 121492, 121493, 121494, 121498, 121499, 121500, 121501, 121519, 121520, 121521, 121522, 121560, 121567, 121577, 121578, 121579, 121580, 121581, 121582, 121583, 121584, 121598, 121599, 121600, 121601, 121602, 121603, 121604, 121605, 121641, 121643, 121646, 121647, 121649, 121651, 121653, 121654, 121655, 121656, 121657, 121658, 121659, 121660, 121662, 121663, 121668, 121669, 121670, 121671, 121672, 121677, 121678, 121679, 121680, 121681, 121683, 121684, 121721, 121722, 121726, 121731, 121732, 121751, 121753, 121756, 121758, 121798, 129168, 129170, 129171, 129172, 129225, 129226, 129227, 129228, 129229, 129230, 129231, 129232, 129233, 129234, 129235, 129236, 129252, 129255, 129256, 129257, 129316, 129317, 129318, 129319, 129329, 129335, 129336, 129337, 129350, 129353, 129358, 129359, 129360, 129361, 129363, 129364, 129365, 129992, 130000, 130008, 130009, 130021, 130282, 130287, 130288, 130289, 130291, 130292, 130293, 130294, 130295, 130296, 130297, 130298, 130309, 130312, 132772, 132773, 132908, 132909, 132910, 132948, 132949, 132951, 132954, 132961, 132962, 132963, 132964, 132967, 132968, 132969, 132970, 132971, 132974, 132975, 134135, 134136, 134138, 134139, 134140, 134141, 134142, 134146, 134149, 134150, 134151, 134153, 134154, 134155, 134157, 134158, 134159, 134160, 134161, 134163, 134164, 134165, 134166, 134167, 134168, 134169, 134170, 134171, 134172, 134173, 134174, 134176, 134177, 134179, 134180, 134181, 134182, 134183, 134184, 134186, 134187, 134191, 134192, 134193, 134194, 134195, 134196, 134197, 134198, 134199, 134203, 134204, 134207, 134208, 134210, 134211, 134212, 134213, 134214, 134215, 134216, 134218, 134219, 134220, 134221, 134222, 134224, 134227, 134229, 134236, 134237, 134238, 134240, 134241, 134242, 134243, 134245, 134246, 134249, 134252, 134254, 134257, 134258, 134259, 134262, 134264, 134265, 134266, 134268, 134269, 134270, 134271, 134272, 134274, 134275, 134279, 134281, 134282, 134284, 134285, 134286, 134287, 134290, 134295, 134296, 134297, 134298, 134299, 134300, 134301, 134305, 134307, 134308, 134309, 134310, 134312, 134313, 134315, 134316, 134317, 134318, 134323, 134324, 134325, 134326, 134328, 134329, 134330, 134331, 134339, 134340, 134341, 134342, 134343, 134344, 134345, 134346, 134347, 134348, 134349, 134350, 134351, 134352, 134353, 134354, 134355, 134356, 134358, 134359, 134361, 134362, 134365, 134367, 134369, 134370, 134372, 134373, 134374, 134375, 134376, 134379, 134380, 134383, 134384, 134385, 134386, 134387, 134391, 134392, 134393, 134394, 134396, 134397, 134554, 134555, 134556, 134557, 136725, 136726, 136727, 136728, 136729, 136730, 136731, 136732, 136733, 136737, 136738, 136739, 136741, 136742, 136743, 136744, 136745, 136748, 136754, 136755, 136756, 136757, 136758, 136759, 136760, 136761, 136762, 136763, 136764, 136765, 136766, 136768, 138820, 138821, 138822, 138823, 138840, 138841, 138842, 138843, 138850, 138851, 138852, 139056, 139057, 139058, 139059, 139060, 139061, 139062, 139063, 139065, 139066, 139068, 139069, 139070, 139071, 139072, 139073, 139074, 139077, 139078, 139079, 139080, 139082, 139084, 139085, 139086, 139087, 139088, 139089, 139090, 139091, 139092, 139094, 139095, 139096, 139097, 139098, 139100, 139101, 139103, 139105, 139106, 139107, 139109, 139110, 139115, 139117, 139118, 139119, 139121, 139122, 139123, 139124, 139125, 139126, 139127, 139128, 139129, 139130, 139910, 139913, 139914, 139916, 139917, 139923, 139929, 139938, 139948, 139950, 139953, 139966, 139974, 139976, 139980, 139990, 139998, 140003, 140009, 140012, 140013, 140017, 140725, 140726, 140727, 140728, 141618, 141619, 141620, 141621, 141622, 141623, 141647, 141969, 141970, 141971, 141972, 141973, 141974, 444400, 444401, 444402, 444403, 444404, 444405, 444406, 444407, 444408, 444409, 444410, 444411, 444412, 444413, 444414, 444415, 444416, 444417, 444418, 444419, 444420, 444421, 444422, 444423, 444424, 444425, 444426, 444427, 444428, 444429, 444430, 444431, 444432, 444433, 444434, 444435, 444436, 444437, 444438, 444439, 444440, 444441, 444442, 444486, 444487, 444490, 444491, 444494, 444495, 444498, 444499, 444502, 444503, 444506, 444507, 444510, 444511, 444514, 444515, 444518, 444519, 444522, 444523, 444526, 444527, 444530, 444531, 444534, 444535, 444538, 444539, 444542, 444543, 444546, 444547, 444550, 444551, 444554, 444555, 444558, 444559, 444562, 444563, 444566, 444567, 444570, 444571, 444574, 444575, 444578, 444579, 444582, 444583, 444586, 444587, 444590, 444591, 444594, 444595, 444598, 444599, 444602, 444603, 444606, 444607, 444610, 444611, 444614, 444615, 444618, 444619, 444622, 444623, 444626, 444627, 444630, 444631, 444634, 444635, 444638, 444639, 444642, 444643, 444646, 444647, 444650, 444651, 444654, 444655, 444658, 444660, 444662, 444664, 444666, 444668, 444670, 444672, 444674, 444676, 444678, 444680, 444682, 444684, 444686, 444688, 444690, 444692, 444800, 444801, 444802, 444803, 444804, 444805, 444806, 444807, 444808, 444809, 444810, 444811, 444812, 444813, 444814, 444815, 444816, 444817, 444818, 444819, 444820, 444821, 444822, 444823, 444824, 444825, 444826, 444827, 444828, 444829, 444830, 444831, 444832, 444833, 444834, 444835, 444836, 444837, 444838, 444839, 444840, 444841, 444842, 444886, 444887, 444890, 444891, 444894, 444895, 444898, 444899, 444902, 444903, 444906, 444907, 444910, 444911, 444914, 444915, 444918, 444919, 444922, 444923, 444926, 444927, 444930, 444931, 444934, 444935, 444938, 444939, 444942, 444943, 444946, 444947, 444950, 444951, 444954, 444955, 444958, 444959, 444962, 444963, 444966, 444967, 444970, 444971, 444974, 444975, 444978, 444979, 444982, 444983, 444986, 444987, 444990, 444991, 444994, 444995, 444998, 444999, 445002, 445003, 445006, 445007, 445010, 445011, 445014, 445015, 445018, 445019, 445022, 445023, 445026, 445027, 445030, 445031, 445034, 445035, 445038, 445039, 445042, 445043, 445046, 445047, 445050, 445051, 445054, 445055, 445058, 445060, 445062, 445064, 445066, 445068, 445070, 445072, 445074, 445076, 445078, 445080, 445082, 445084, 445086, 445088, 445090, 445092, 445200, 445202, 445204, 445206);
UPDATE `item_template` SET `RequiredDisenchantSkill` = 825, `DisenchantID` = 3623 WHERE `entry` IN (445208, 445210, 445212, 445214, 445216, 445218, 445220, 445222, 445224, 445226, 445228, 445230, 445232, 445234, 445236, 445238, 445240, 445242, 445244, 445246, 445248, 445250, 445252, 445254, 445256, 445258, 445260, 445262, 445264, 445266, 445268, 445270, 445272, 445274, 445276, 445278, 445280, 445282, 445284, 445286, 445287, 445290, 445291, 445294, 445295, 445298, 445299, 445302, 445303, 445306, 445307, 445310, 445311, 445314, 445315, 445318, 445319, 445322, 445323, 445326, 445327, 445330, 445331, 445334, 445335, 445338, 445339, 445342, 445343, 445346, 445347, 445350, 445351, 445354, 445355, 445358, 445359, 445362, 445363, 445366, 445367, 445370, 445371, 445374, 445375, 445378, 445379, 445382, 445383, 445386, 445387, 445390, 445391, 445394, 445395, 445398, 445399, 445402, 445403, 445406, 445407, 445410, 445411, 445414, 445415, 445418, 445419, 445422, 445423, 445426, 445427, 445430, 445431, 445434, 445435, 445438, 445439, 445442, 445443, 445446, 445447, 445450, 445451, 445454, 445455, 445458, 445460, 445462, 445464, 445466, 445468, 445470, 445472, 445474, 445476, 445478, 445480, 445482, 445484, 445486, 445488, 445490, 445492, 445600, 445601, 445602, 445603, 445604, 445605, 445606, 445607, 445608, 445609, 445610, 445611, 445612, 445613, 445614, 445615, 445616, 445617, 445618, 445619, 445620, 445621, 445622, 445623, 445624, 445625, 445626, 445627, 445628, 445629, 445630, 445631, 445632, 445633, 445634, 445635, 445636, 445637, 445638, 445639, 445640, 445641, 445642, 445686, 445687, 445690, 445691, 445694, 445695, 445698, 445699, 445702, 445703, 445706, 445707, 445710, 445711, 445714, 445715, 445718, 445719, 445722, 445723, 445726, 445727, 445730, 445731, 445734, 445735, 445738, 445739, 445742, 445743, 445746, 445747, 445750, 445751, 445754, 445755, 445758, 445759, 445762, 445763, 445766, 445767, 445770, 445771, 445774, 445775, 445778, 445779, 445782, 445783, 445786, 445787, 445790, 445791, 445794, 445795, 445798, 445799, 445802, 445803, 445806, 445807, 445810, 445811, 445814, 445815, 445818, 445819, 445822, 445823, 445826, 445827, 445830, 445831, 445834, 445835, 445838, 445839, 445842, 445843, 445846, 445847, 445850, 445851, 445854, 445855, 445858, 445860, 445862, 445864, 445866, 445868, 445870, 445872, 445874, 445876, 445878, 445880, 445882, 445884, 445886, 445888, 445890, 445892, 446000, 446002, 446004, 446006, 446008, 446010, 446012, 446014, 446016, 446018, 446020, 446022, 446024, 446026, 446028, 446030, 446032, 446034, 446036, 446038, 446040, 446042, 446044, 446046, 446048, 446050, 446052, 446054, 446056, 446058, 446060, 446062, 446064, 446066, 446068, 446070, 446072, 446074, 446076, 446078, 446080, 446082, 446084, 446086, 446087, 446090, 446091, 446094, 446095, 446098, 446099, 446102, 446103, 446106, 446107, 446110, 446111, 446114, 446115, 446118, 446119, 446122, 446123, 446126, 446127, 446130, 446131, 446134, 446135, 446138, 446139, 446142, 446143, 446146, 446147, 446150, 446151, 446154, 446155, 446158, 446159, 446162, 446163, 446166, 446167, 446170, 446171, 446174, 446175, 446178, 446179, 446182, 446183, 446186, 446187, 446190, 446191, 446194, 446195, 446198, 446199, 446202, 446203, 446206, 446207, 446210, 446211, 446214, 446215, 446218, 446219, 446222, 446223, 446226, 446227, 446230, 446231, 446234, 446235, 446238, 446239, 446242, 446243, 446246, 446247, 446250, 446251, 446254, 446255, 446258, 446260, 446262, 446264, 446266, 446268, 446270, 446272, 446274, 446276, 446278, 446280, 446282, 446284, 446286, 446288, 446290, 446292, 446400, 446402, 446404, 446406, 446408, 446410, 446412, 446414, 446416, 446418, 446420, 446422, 446424, 446426, 446428, 446430, 446432, 446434, 446436, 446438, 446440, 446442, 446444, 446446, 446448, 446450, 446452, 446454, 446456, 446458, 446460, 446462, 446464, 446466, 446468, 446470, 446472, 446474, 446476, 446478, 446480, 446482, 446484, 446486, 446487, 446490, 446491, 446494, 446495, 446498, 446499, 446502, 446503, 446506, 446507, 446510, 446511, 446514, 446515, 446518, 446519, 446522, 446523, 446526, 446527, 446530, 446531, 446534, 446535, 446538, 446539, 446542, 446543, 446546, 446547, 446550, 446551, 446554, 446555, 446558, 446559, 446562, 446563, 446566, 446567, 446570, 446571, 446574, 446575, 446578, 446579, 446582, 446583, 446586, 446587, 446590, 446591, 446594, 446595, 446598, 446599, 446602, 446603, 446606, 446607, 446610, 446611, 446614, 446615, 446618, 446619, 446622, 446623, 446626, 446627, 446630, 446631, 446634, 446635, 446638, 446639, 446642, 446643, 446646, 446647, 446650, 446651, 446654, 446655, 446658, 446660, 446662, 446664, 446666, 446668, 446670, 446672, 446674, 446676, 446678, 446680, 446682, 446684, 446686, 446688, 446690, 446692, 446800, 446802, 446804, 446806, 446808, 446810, 446812, 446814, 446816, 446818, 446820, 446822, 446824, 446826, 446828, 446830, 446832, 446834, 446836, 446838, 446840, 446842, 446844, 446846, 446848, 446850, 446852, 446854, 446856, 446858, 446860, 446862, 446864, 446866, 446868, 446870, 446872, 446874, 446876, 446878, 446880, 446882, 446884, 446886, 446887, 446890, 446891, 446894, 446895, 446898, 446899, 446902, 446903, 446906, 446907, 446910, 446911, 446914, 446915, 446918, 446919, 446922, 446923, 446926, 446927, 446930, 446931, 446934, 446935, 446938, 446939, 446942, 446943, 446946, 446947, 446950, 446951, 446954, 446955, 446958, 446959, 446962, 446963, 446966, 446967, 446970, 446971, 446974, 446975, 446978, 446979, 446982, 446983, 446986, 446987, 446990, 446991, 446994, 446995, 446998, 446999, 447002, 447003, 447006, 447007, 447010, 447011, 447014, 447015, 447018, 447019, 447022, 447023, 447026, 447027, 447030, 447031, 447034, 447035, 447038, 447039, 447042, 447043, 447046, 447047, 447050, 447051, 447054, 447055, 447058, 447060, 447062, 447064, 447066, 447068, 447070, 447072, 447074, 447076, 447078, 447080, 447082, 447084, 447086, 447088, 447090, 447092, 447200, 447201, 447206, 447207, 447209, 447210, 447232, 447233, 447238, 447239, 447244, 447245, 447247, 447248, 447250, 447253, 447254, 447255, 447258, 447259, 447261, 447262, 447267, 447268, 447280, 447281, 447286, 447287, 447288, 447289, 447290, 447291, 447298, 447299, 447300, 447301, 447302, 447303, 447304, 447305, 447306, 447307, 447308, 447309, 447766, 447767, 447774, 447778, 447779, 447780, 447785, 447786, 447794, 447795, 447800, 447801, 447803, 447804, 447805, 447806, 447810, 447811, 447812, 447813, 447814, 447815, 447816, 447817, 447818, 447819, 447820, 447821, 447828, 447829, 447830, 447831, 447832, 447833, 448326, 448327, 448336, 448337, 448342, 448343, 448345, 448346, 448348, 448349, 448354, 448357, 448360, 448361, 448363, 448364, 448381, 448384, 448387, 448388, 448393, 448394, 448395, 448396, 448397, 448398, 448405, 448406, 448407, 448408, 448409, 448410, 448886, 448887, 448888, 448889, 448891, 448892, 448897, 448898, 448903, 448904, 448910, 448911, 448915, 448916, 448921, 448922, 448927, 448928, 448936, 448937, 448942, 448943, 448944, 448947, 448948, 448962, 448963, 448968, 448970, 448974, 448975, 448976, 448977, 448978, 448979, 448980, 448981, 448982, 448983, 448984, 448985);
UPDATE `item_template` SET `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (171374, 171375, 171376, 171377, 171378, 171379, 171380, 171381);
UPDATE `item_template` SET `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `dmg_min1` = 0.0, `dmg_max1` = 0.0, `delay` = 1000, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (171382, 171383, 171385, 171386, 171387, 171388, 171389, 172349, 173428);
UPDATE `item_template` SET `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `dmg_min1` = 0.0, `dmg_max1` = 0.0, `delay` = 1000, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (171384, 171390, 173054);
UPDATE `item_template` SET `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `block` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (171391);
UPDATE `item_template` SET `subclass` = 9, `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `dmg_min1` = 0.0, `dmg_max1` = 0.0, `delay` = 1000, `bonding` = 0, `sheath` = 1, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (171392);
UPDATE `item_template` SET `Quality` = 1, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (171412, 171413, 171414, 171415, 171416, 171417, 171418, 171419, 172314, 172315, 172316, 172317, 172318, 172319, 172320, 172321, 172322, 172323, 172324, 172325, 172326, 172327, 172328, 172329);
UPDATE `item_template` SET `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (171442, 171443, 171444, 171445, 171446, 171447, 171448, 171449, 172250, 172251, 172252, 172253, 172254, 172255, 172256, 172257, 172258, 172259, 172260, 172261, 172262, 172263, 172264, 172265);
UPDATE `item_template` SET `name` = 'Desolate Leather Vest', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172234);
UPDATE `item_template` SET `name` = 'Desolate Leather Treads', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172235);
UPDATE `item_template` SET `name` = 'Desolate Leather Gauntlets', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172236);
UPDATE `item_template` SET `name` = 'Desolate Leather Helm', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172237);
UPDATE `item_template` SET `name` = 'Desolate Leather Leggings', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172238);
UPDATE `item_template` SET `name` = 'Desolate Leather Pauldrons', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172239);
UPDATE `item_template` SET `name` = 'Desolate Leather Waistguard', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172240);
UPDATE `item_template` SET `name` = 'Desolate Leather Armguards', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172241);
UPDATE `item_template` SET `name` = 'Desolate Scale Vest', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172242);
UPDATE `item_template` SET `name` = 'Desolate Scale Treads', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172243);
UPDATE `item_template` SET `name` = 'Desolate Scale Gauntlets', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172244);
UPDATE `item_template` SET `name` = 'Desolate Scale Helm', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172245);
UPDATE `item_template` SET `name` = 'Desolate Scale Greaves', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172246);
UPDATE `item_template` SET `name` = 'Desolate Scale Pauldrons', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172247);
UPDATE `item_template` SET `name` = 'Desolate Scale Waistguard', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172248);
UPDATE `item_template` SET `name` = 'Desolate Scale Armguards', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172249);
UPDATE `item_template` SET `name` = 'Desolate Leather Cestus', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `dmg_min1` = 0.0, `dmg_max1` = 0.0, `delay` = 1000, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172348);
UPDATE `item_template` SET `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `dmg_min1` = 0.0, `dmg_max1` = 0.0, `delay` = 1000, `ammo_type` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172350, 172351, 172923);
UPDATE `item_template` SET `name` = 'Enchanted Twilight Wand', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `dmg_min1` = 0.0, `dmg_max1` = 0.0, `dmg_type1` = 0, `delay` = 1000, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172462);
UPDATE `item_template` SET `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `RequiredSkill` = 0, `RequiredSkillRank` = 0, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172905);
UPDATE `item_template` SET `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `RequiredSkill` = 0, `RequiredSkillRank` = 0, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (172906, 172907, 172908);
UPDATE `item_template` SET `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173050);
UPDATE `item_template` SET `name` = 'Versatile Solenium Ring', `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173131);
UPDATE `item_template` SET `name` = 'Masterful Phaedrum Ring', `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173132);
UPDATE `item_template` SET `name` = 'Quick Oxxein Ring', `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173133);
UPDATE `item_template` SET `name` = 'Deadly Sinvyr Ring', `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173134);
UPDATE `item_template` SET `name` = 'Versatile Laestrite Band', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173135);
UPDATE `item_template` SET `name` = 'Masterful Laestrite Band', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173136);
UPDATE `item_template` SET `name` = 'Quick Laestrite Band', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173137);
UPDATE `item_template` SET `name` = 'Deadly Laestrite Band', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173138);
UPDATE `item_template` SET `name` = 'Versatile Laestrite Choker', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173140);
UPDATE `item_template` SET `name` = 'Masterful Laestrite Choker', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173141);
UPDATE `item_template` SET `name` = 'Quick Laestrite Choker', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173142);
UPDATE `item_template` SET `name` = 'Deadly Laestrite Choker', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173143);
UPDATE `item_template` SET `name` = 'Versatile Solenium Necklace', `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173144);
UPDATE `item_template` SET `name` = 'Masterful Phaedrum Necklace', `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173145);
UPDATE `item_template` SET `name` = 'Quick Oxxein Necklace', `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173146);
UPDATE `item_template` SET `name` = 'Deadly Sinvyr Necklace', `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `socketColor_1` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173147);
UPDATE `item_template` SET `name` = 'Shrouded Cloth Robe', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173193);
UPDATE `item_template` SET `name` = 'Shrouded Cloth Cape', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173194);
UPDATE `item_template` SET `name` = 'Shrouded Cloth Sandals', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173195);
UPDATE `item_template` SET `name` = 'Shrouded Cloth Mittens', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173196);
UPDATE `item_template` SET `name` = 'Shrouded Cloth Hood', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173197);
UPDATE `item_template` SET `name` = 'Shrouded Cloth Pants', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173198);
UPDATE `item_template` SET `name` = 'Shrouded Cloth Spaulders', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173199);
UPDATE `item_template` SET `name` = 'Shrouded Cloth Belt', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173200);
UPDATE `item_template` SET `name` = 'Shrouded Cloth Bracers', `Quality` = 2, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173201);
UPDATE `item_template` SET `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173214, 173216, 173217, 173218, 173219, 173220, 173221, 173222);
UPDATE `item_template` SET `Quality` = 3, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173215);
UPDATE `item_template` SET `Quality` = 1, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173241, 173243, 173244, 173245, 173246, 173247, 173248, 173249);
UPDATE `item_template` SET `Quality` = 1, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `stat_type6` = 0, `stat_value6` = 0, `stat_type7` = 0, `stat_value7` = 0, `armor` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (173242);
UPDATE `item_template` SET `Quality` = 1, `BuyPrice` = 0, `SellPrice` = 0, `ItemLevel` = 0, `RequiredLevel` = 1, `stat_type1` = 0, `stat_value1` = 0, `stat_type2` = 0, `stat_value2` = 0, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0, `bonding` = 0, `RequiredDisenchantSkill` = -1, `DisenchantID` = 0 WHERE `entry` IN (178926, 178927);
DELETE FROM `item_template` WHERE `entry` IN (168583, 168586, 168589, 169701, 170554, 171263, 171264, 171266, 171267, 171268, 171269, 171270, 171271, 171272, 171273, 171274, 171275, 171276, 171278, 171284, 171285, 171286, 171287, 171288, 171289, 171290, 171291, 171292, 171301, 171315, 171349, 171350, 171351, 171352, 171428, 171828, 171829, 171830, 171831, 171832, 171833, 171840, 171841, 172040, 172041, 172042, 172043, 172044, 172045, 172046, 172047, 172048, 172049, 172050, 172051, 172052, 172053, 172054, 172055, 172056, 172057, 172058, 172059, 172061, 172062, 172063, 172068, 172069, 172089, 172092, 172094, 172096, 172097, 172230, 172231, 172232, 172357, 172358, 172360, 172361, 172362, 172364, 172407, 172408, 172410, 172411, 172413, 172414, 172415, 172418, 172419, 172437, 172438, 172439, 172934, 172935, 172936, 172937, 173032, 173033, 173034, 173035, 173036, 173037, 173056, 173057, 173058, 173059, 173060, 173065, 173108, 173109, 173110, 173121, 173122, 173123, 173125, 173126, 173127, 173128, 173129, 173168, 173170, 173171, 173172, 173173, 173191, 173192, 175788, 175886, 175970, 176811, 177061, 177062, 177660, 177661, 177715, 177716, 177962, 178786, 178787, 179314, 179315, 180457, 180732, 180733, 182660, 182668, 183094, 183095, 183096, 183099, 183101, 183106, 183823, 183951, 183952, 183953, 183954, 184090, 184479, 184480, 186694, 186704, 186725, 186726, 186991, 187006, 187007, 187008, 187648, 187699, 187802, 187804, 187812, 380380, 380381, 380600, 380601, 380602, 380603, 380604, 380605, 380606, 380607, 380608, 380609, 380610, 380611, 380612, 380613, 380614, 380615, 380616, 380617, 380618);

-- itemdisplayinfo_dbc: 129 rows, 0 of them stay
DELETE FROM `itemdisplayinfo_dbc` WHERE `ID` IN (8132814, 8132880, 8133751, 8134002, 8135233, 8237135, 8463543, 8463544, 8463861, 8629056, 9020351, 9778229, 11387974, 11480675, 11502461, 11528421, 11528441, 11528442, 11528443, 11528444, 11528445, 11528446, 11528454, 11528455, 11528457, 11528458, 11528459, 11535747, 11535748, 11535750, 11535751, 11535754, 11535755, 11537032, 11566826, 11566828, 11566829, 11566830, 11566831, 11566832, 11566833, 11566834, 11566835, 11566836, 11566837, 11566838, 11566840, 11566850, 11566852, 11566853, 11566855, 11566856, 11566857, 11566858, 11566859, 11566860, 11566865, 11566867, 11566868, 11566869, 11586015, 11586016, 11586017, 11586019, 11586020, 11594132, 11608331, 11610501, 11610504, 11610506, 11610507, 11610996, 11613630, 11615503, 11615504, 11616941, 11620414, 11671885, 11671886, 11671887, 11671888, 11671889, 11671890, 11671891, 11671892, 11671893, 11671894, 11671895, 11671896, 11671897, 11671898, 11671900, 11671901, 11671902, 11671903, 11671904, 11671905, 11671906, 11692438, 11716970, 11716971, 11716972, 11716974, 11716977, 11716978, 11731242, 11743155, 11743163, 11743164, 11743166, 11743167, 11743169, 11743173, 11743174, 11743175, 11743188, 11743190, 11743193, 11743194, 11743195, 11743196, 11743197, 11749971, 11760523, 11760524, 11764219, 11764220, 12080344, 12240492);

-- lock_dbc: 13 rows, 0 of them stay
DELETE FROM `lock_dbc` WHERE `ID` IN (2169, 2170, 2171, 2172, 2173, 2174, 2175, 2176, 2177, 2178, 2179, 2180, 2181);

-- milling_loot_template: 21 rows, 0 of them stay
DELETE FROM `milling_loot_template` WHERE `Entry` = 168583 AND `Item` IN (173056, 173057, 175788);
DELETE FROM `milling_loot_template` WHERE `Entry` = 168586 AND `Item` IN (173056, 173057, 175788);
DELETE FROM `milling_loot_template` WHERE `Entry` = 168589 AND `Item` IN (173056, 173057, 175788);
DELETE FROM `milling_loot_template` WHERE `Entry` = 169701 AND `Item` IN (173056, 173057, 175788);
DELETE FROM `milling_loot_template` WHERE `Entry` = 170554 AND `Item` IN (173056, 173057, 175788);
DELETE FROM `milling_loot_template` WHERE `Entry` = 171315 AND `Item` IN (173056, 173057, 175788);
DELETE FROM `milling_loot_template` WHERE `Entry` = 187699 AND `Item` IN (173056, 173057, 175788);

-- mod_auctionhousebot_disabled_items: 337 rows, 0 of them stay
DELETE FROM `mod_auctionhousebot_disabled_items` WHERE `item` IN (168583, 168586, 168589, 169701, 170554, 171263, 171264, 171266, 171267, 171268, 171269, 171270, 171271, 171272, 171273, 171274, 171275, 171276, 171278, 171284, 171285, 171286, 171287, 171288, 171289, 171290, 171291, 171292, 171301, 171315, 171349, 171350, 171351, 171352, 171374, 171375, 171376, 171377, 171378, 171379, 171380, 171381, 171382, 171383, 171384, 171385, 171386, 171387, 171388, 171389, 171390, 171391, 171392, 171412, 171413, 171414, 171415, 171416, 171417, 171418, 171419, 171428, 171442, 171443, 171444, 171445, 171446, 171447, 171448, 171449, 171828, 171829, 171830, 171831, 171832, 171833, 171840, 171841, 172040, 172041, 172042, 172043, 172044, 172045, 172046, 172047, 172048, 172049, 172050, 172051, 172052, 172053, 172054, 172055, 172056, 172057, 172058, 172059, 172061, 172062, 172063, 172068, 172069, 172089, 172092, 172094, 172096, 172097, 172230, 172231, 172232, 172234, 172235, 172236, 172237, 172238, 172239, 172240, 172241, 172242, 172243, 172244, 172245, 172246, 172247, 172248, 172249, 172250, 172251, 172252, 172253, 172254, 172255, 172256, 172257, 172258, 172259, 172260, 172261, 172262, 172263, 172264, 172265, 172314, 172315, 172316, 172317, 172318, 172319, 172320, 172321, 172322, 172323, 172324, 172325, 172326, 172327, 172328, 172329, 172348, 172349, 172350, 172351, 172357, 172358, 172360, 172361, 172362, 172364, 172407, 172408, 172410, 172411, 172413, 172414, 172415, 172418, 172419, 172437, 172438, 172439, 172462, 172905, 172906, 172907, 172908, 172923, 172934, 172935, 172936, 172937, 173032, 173033, 173034, 173035, 173036, 173037, 173050, 173054, 173056, 173057, 173058, 173059, 173060, 173065, 173108, 173109, 173110, 173121, 173122, 173123, 173125, 173126, 173127, 173128, 173129, 173131, 173132, 173133, 173134, 173135, 173136, 173137, 173138, 173140, 173141, 173142, 173143, 173144, 173145, 173146, 173147, 173168, 173170, 173171, 173172, 173173, 173191, 173192, 173193, 173194, 173195, 173196, 173197, 173198, 173199, 173200, 173201, 173214, 173215, 173216, 173217, 173218, 173219, 173220, 173221, 173222, 173241, 173242, 173243, 173244, 173245, 173246, 173247, 173248, 173249, 173428, 175788, 175886, 175970, 176811, 177061, 177062, 177660, 177661, 177715, 177716, 177962, 178786, 178787, 178926, 178927, 179314, 179315, 180457, 180732, 180733, 182660, 182668, 183094, 183095, 183096, 183099, 183101, 183106, 183823, 183951, 183952, 183953, 183954, 184090, 184479, 184480, 186694, 186704, 186725, 186726, 186991, 187006, 187007, 187008, 187648, 187699, 187802, 187804, 187812, 380380, 380381, 380600, 380601, 380602, 380603, 380604, 380605, 380606, 380607, 380608, 380609, 380610, 380611, 380612, 380613, 380614, 380615, 380616, 380617, 380618);

-- npc_vendor: 31 rows, 0 of them stay
DELETE FROM `npc_vendor` WHERE `entry` = 360015 AND (`item`, `ExtendedCost`) IN ((182660, 0), (183106, 0), (186991, 0));
DELETE FROM `npc_vendor` WHERE `entry` = 360016 AND (`item`, `ExtendedCost`) IN ((182668, 0), (187006, 0), (187007, 0), (187008, 0), (187804, 0));
DELETE FROM `npc_vendor` WHERE `entry` = 360062 AND (`item`, `ExtendedCost`) IN ((173060, 0), (173168, 0), (175886, 0), (177061, 0), (177062, 0), (178787, 0), (180732, 0), (180733, 0), (183094, 0), (183095, 0), (183096, 0), (183099, 0), (183101, 0), (183951, 0), (183952, 0), (183953, 0), (183954, 0));
DELETE FROM `npc_vendor` WHERE `entry` = 360063 AND (`item`, `ExtendedCost`) IN ((172056, 0), (172057, 0), (172058, 0), (172059, 0), (178786, 0), (187812, 0));

-- prospecting_loot_template: 19 rows, 0 of them stay
DELETE FROM `prospecting_loot_template` WHERE `Entry` = 171828 AND `Item` IN (360130);
DELETE FROM `prospecting_loot_template` WHERE `Entry` = 171829 AND `Item` IN (1, 173173, 360130);
DELETE FROM `prospecting_loot_template` WHERE `Entry` = 171830 AND `Item` IN (1, 173172, 360130);
DELETE FROM `prospecting_loot_template` WHERE `Entry` = 171831 AND `Item` IN (1, 173170, 360130);
DELETE FROM `prospecting_loot_template` WHERE `Entry` = 171832 AND `Item` IN (1, 173171, 360130);
DELETE FROM `prospecting_loot_template` WHERE `Entry` = 171833 AND `Item` IN (1, 173170, 173171, 173172, 173173, 360130);

-- reference_loot_template: 3 rows, 0 of them stay
DELETE FROM `reference_loot_template` WHERE `Entry` = 360130 AND `Item` IN (173108, 173109, 173110);

-- skill_fishing_base_level: 6 rows, 0 of them stay
DELETE FROM `skill_fishing_base_level` WHERE `entry` IN (7334, 7502, 7503, 7541, 7558, 7637);

-- skilllineability_dbc: 280 rows, 0 of them stay
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (60014, 60024, 60034, 60044, 60054, 60064, 60074, 60084, 60094, 60104, 60114, 60124, 60134, 60144, 62080, 62081, 62082, 62083, 62084, 62085, 62086, 62087, 62088, 62089, 62090, 62091, 62092, 62093, 62094, 62095, 62096, 62097, 62098, 62099, 62100, 62101, 62102, 62103, 62104, 62105, 62106, 62107, 62108, 62109, 62110, 62111, 62112, 62113, 62114, 62115, 62116, 62117, 62118, 62119, 62120, 62121, 62122, 62123, 62124, 62125, 62126, 62127, 62128, 62129, 62130, 62131, 62132, 62133, 62134, 62135, 62136, 62137, 62138, 62139, 62140, 62540, 62541, 62542, 62543, 62544, 62545, 62546, 62547, 62548, 62549, 62550, 62551, 62552, 62553, 62554, 62555, 62556, 62557, 62558, 62559, 62560, 62561, 62562, 62563, 62564, 62565, 62566, 62567, 62568, 62569, 62570, 62571, 62572, 62573, 62574, 62575, 62576, 62577, 62578, 62579, 62580, 62581, 62582, 62583, 62584, 62585, 62586, 62587, 62588, 62589, 62590, 62591, 62592, 62593, 62594, 62595, 62596, 62597, 62598, 62599, 62600, 62601, 62602, 62603, 62604, 62605, 62606, 62607, 62608, 62609, 62610, 62611, 62612, 62613, 62614, 62615, 62616, 62617, 62618, 62619, 62620, 62621, 62622, 62623, 62624, 62625, 62626, 62627, 62628, 62629, 62630, 62631, 62632, 62633, 62634, 62635, 62636, 62637, 62638, 62639, 62640, 62641, 62642, 62643, 62644, 62645, 62646, 62647, 62648, 62649, 62650, 62651, 62652, 62653, 62654, 62655, 62656, 62657, 62658, 62659, 62660, 62661, 62662, 62663, 62664, 62665, 62666, 62667, 62668, 62669, 62670, 62671, 62672, 62673, 62674, 62675, 62676, 62677, 62678, 62679, 62680, 62681, 62682, 62683, 62684, 62685, 62686, 62687, 62688, 62689, 62690, 62691, 62692, 62693, 62694, 62695, 62696, 62697, 62698, 62699, 62700, 62701, 62702, 62703, 62704, 62705, 62706, 62707, 62708, 62709, 62710, 62711, 62712, 62713, 62714, 62715, 62716, 62717, 62718, 62719, 62720, 62721, 62722, 62723, 62724, 62725, 62726, 62727, 62728, 62729, 62730, 62731, 62732, 62733, 62734, 62735, 62736, 62737, 62738, 62739, 62740, 62741, 62742, 62743, 62744);

-- skilltiers_dbc: 7 rows, of these 7 only in single columns
UPDATE `skilltiers_dbc` SET `Value_14` = 0 WHERE `ID` IN (2, 23, 41, 61, 62, 63, 161);

-- skinning_loot_template: 1046 rows, 386 of them stay
DELETE FROM `skinning_loot_template` WHERE `Entry` = 89013 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 89014 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 89016 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 89385 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 89386 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 89391 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 89652 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 89653 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 89696 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 89731 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 89891 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 90057 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 90134 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 90173 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 90313 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 90480 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 90803 AND `Item` IN (123919, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 90901 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 90903 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91069 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91128 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91202 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91265 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91269 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91308 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91423 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91486 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91569 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91645 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91715 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91717 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91795 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91799 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91803 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91824 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91825 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91920 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91954 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91956 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 92117 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 92328 AND `Item` IN (124102, 170554);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 92707 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 92794 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93095 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93110 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93313 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93314 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93318 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93327 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93328 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93330 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93333 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93344 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93371 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93619 AND `Item` IN (123919, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 93856 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 94149 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 94151 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 94196 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 94198 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 94386 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 94507 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 94509 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 94687 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 94691 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 94694 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 94986 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 95030 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 95073 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 95268 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 95270 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 95916 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 95951 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96021 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96146 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96265 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96266 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96267 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96268 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96287 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96410 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96878 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97013 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97091 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97266 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97345 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97449 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97454 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97504 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97516 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97572 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97755 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97793 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97828 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97895 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97957 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97976 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 98024 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 98653 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 98808 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 98884 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 98890 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 98955 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 98957 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99216 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99217 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99223 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99224 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99481 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99502 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99504 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99506 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99571 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99584 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99598 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99636 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99647 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99720 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99749 AND `Item` IN (124113, 124120, 172052, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99764 AND `Item` IN (123919, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99779 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99893 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99899 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 100100 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 100409 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 100496 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 100838 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 100841 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 100890 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101077 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101110 AND `Item` IN (124113, 124120, 172052, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101554 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101577 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101581 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101649 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101785 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101868 AND `Item` IN (123919, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101900 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102091 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102106 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102292 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102515 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102516 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102741 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102747 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102748 AND `Item` IN (124113, 124120, 172052, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102819 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102960 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103326 AND `Item` IN (124113, 124120, 172052, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103497 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103514 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103527 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103540 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103592 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103616 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103639 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103671 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103785 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103805 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103808 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103841 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 104147 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 104224 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 104226 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 104242 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 104404 AND `Item` IN (124113, 124120, 172052, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 104576 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 105104 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 105547 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 105838 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 105938 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 106192 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 106288 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 106467 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 106630 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 106804 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 106837 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 106920 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107258 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107328 AND `Item` IN (123919, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107469 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107487 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107503 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107667 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107753 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107755 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107758 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107803 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107805 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107846 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107852 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107914 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107917 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107928 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 107965 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108014 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108062 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108163 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108185 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108313 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108314 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108322 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108499 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108529 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108535 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108538 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108856 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108890 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108891 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 108927 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109110 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109138 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109338 AND `Item` IN (123918, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109349 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109351 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109521 AND `Item` IN (124113, 124118, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109594 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109630 AND `Item` IN (123919, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109653 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109692 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109694 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109702 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109803 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109807 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109809 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109819 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 109867 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110042 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110043 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110050 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110253 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110340 AND `Item` IN (124113, 124120, 172052, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110350 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110496 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110501 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110562 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110667 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110824 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110838 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 110846 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111206 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111273 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111281 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111291 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111376 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111380 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111383 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111387 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111388 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111389 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111390 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111402 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111414 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111496 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111508 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111570 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111571 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111633 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111647 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111674 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111682 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111751 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111787 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111929 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112052 AND `Item` IN (124102, 170554);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112068 AND `Item` IN (124113, 124120, 172052, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112336 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112444 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112497 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112636 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112637 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112802 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112825 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112827 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112861 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112909 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112910 AND `Item` IN (124113, 124120, 172052, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 112948 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113122 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113123 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113125 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113126 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113127 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113184 AND `Item` IN (124113, 124117, 172055, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113189 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113190 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113198 AND `Item` IN (124113, 124120, 172052, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113201 AND `Item` IN (124113, 124120, 172052, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113205 AND `Item` IN (124113, 124119, 172053, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113408 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113646 AND `Item` IN (124102, 170554);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113694 AND `Item` IN (124113, 124120, 172052, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 113854 AND `Item` IN (124115, 172092, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 114113 AND `Item` IN (123919, 171828);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 114959 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 115665 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 115669 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 115670 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 115674 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 115675 AND `Item` IN (124113, 172089, 172094);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 115677 AND `Item` IN (124113, 172089, 172094);
INSERT INTO `skinning_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(89013, 124113, 0, 99.6473, 0, 1, 0, 1, 2, NULL),
(89014, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(89016, 124113, 0, 99.7145, 0, 1, 0, 1, 2, NULL),
(89385, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(89386, 124115, 0, 99.3527, 0, 1, 0, 1, 3, NULL),
(89391, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(89652, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(89653, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(89696, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(89731, 124113, 0, 99.6316, 0, 1, 0, 1, 2, NULL),
(89891, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(90057, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(90134, 124113, 0, 99.5553, 0, 1, 0, 1, 2, NULL),
(90134, 124118, 0, 5.78924, 0, 1, 0, 1, 4, NULL),
(90173, 124113, 0, 99.636, 0, 1, 0, 1, 2, NULL),
(90313, 124113, 0, 99.6027, 0, 1, 0, 1, 2, NULL),
(90313, 124117, 0, 7.84632, 0, 1, 0, 1, 4, NULL),
(90480, 124115, 0, 99.4523, 0, 1, 0, 1, 3, NULL),
(90803, 123919, 0, 39.2781, 0, 1, 0, 1, 1, NULL),
(90901, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(90901, 124117, 0, 4.0, 0, 1, 0, 1, 4, NULL),
(90903, 124115, 0, 99.7896, 0, 1, 0, 1, 3, NULL),
(91069, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(91128, 123918, 0, 43.5851, 0, 1, 0, 1, 1, NULL),
(91202, 124115, 0, 99.4932, 0, 1, 0, 1, 3, NULL),
(91265, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(91269, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(91308, 124113, 0, 99.1354, 0, 1, 0, 1, 2, NULL),
(91423, 124113, 0, 99.3204, 0, 1, 0, 1, 2, NULL),
(91423, 124117, 0, 2.85921, 0, 1, 0, 1, 4, NULL),
(91486, 124115, 0, 99.412, 0, 1, 0, 1, 3, NULL),
(91569, 124113, 0, 99.7662, 0, 1, 0, 1, 2, NULL),
(91569, 124118, 0, 3.0, 0, 1, 0, 1, 4, NULL),
(91645, 124113, 0, 99.5714, 0, 1, 0, 1, 2, NULL),
(91715, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(91717, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(91795, 124115, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(91799, 124115, 0, 99.158, 0, 1, 0, 1, 2, NULL),
(91803, 124115, 0, 99.4029, 0, 1, 0, 1, 3, NULL),
(91824, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(91824, 124117, 0, 10.4461, 0, 1, 0, 1, 4, NULL),
(91825, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(91920, 124115, 0, 99.6798, 0, 1, 0, 1, 2, NULL),
(91954, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(91956, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(92117, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(92328, 124102, 0, 5.0, 0, 1, 1, 1, 3, NULL),
(92707, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(92794, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(93095, 124113, 0, 99.5845, 0, 1, 0, 1, 2, NULL),
(93095, 124118, 0, 4.0, 0, 1, 0, 1, 4, NULL),
(93110, 123918, 0, 43.4189, 0, 1, 0, 1, 1, NULL),
(93313, 124113, 0, 99.3409, 0, 1, 0, 1, 2, NULL),
(93313, 124119, 0, 6.83544, 0, 1, 0, 1, 4, NULL),
(93314, 124113, 0, 99.7185, 0, 1, 0, 1, 2, NULL),
(93314, 124119, 0, 9.0, 0, 1, 0, 1, 4, NULL),
(93318, 124113, 0, 99.5926, 0, 1, 0, 1, 2, NULL),
(93318, 124118, 0, 3.65811, 0, 1, 0, 1, 4, NULL),
(93327, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(93327, 124119, 0, 5.52721, 0, 1, 0, 1, 4, NULL),
(93328, 124113, 0, 98.6842, 0, 1, 0, 1, 1, NULL),
(93328, 124119, 0, 9.21053, 0, 1, 0, 1, 3, NULL),
(93330, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(93330, 124118, 0, 25.3669, 0, 1, 0, 2, 4, NULL),
(93333, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(93344, 123918, 0, 43.8037, 0, 1, 0, 1, 1, NULL),
(93371, 124113, 0, 99.8766, 0, 1, 0, 1, 2, NULL),
(93619, 123919, 0, 40.1282, 0, 1, 0, 1, 1, NULL),
(93856, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(93856, 124119, 0, 3.32717, 0, 1, 0, 2, 4, NULL),
(94149, 124113, 0, 99.5356, 0, 1, 0, 1, 2, NULL),
(94149, 124117, 0, 7.86005, 0, 1, 0, 1, 4, NULL),
(94151, 124113, 0, 99.5155, 0, 1, 0, 1, 2, NULL),
(94151, 124119, 0, 3.0, 0, 1, 0, 1, 4, NULL),
(94196, 124113, 0, 99.539, 0, 1, 0, 1, 2, NULL),
(94196, 124117, 0, 8.38244, 0, 1, 0, 1, 4, NULL),
(94198, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(94386, 124113, 0, 99.157, 0, 1, 0, 1, 2, NULL),
(94386, 124119, 0, 5.73016, 0, 1, 0, 1, 4, NULL),
(94507, 123918, 0, 43.6093, 0, 1, 0, 1, 1, NULL),
(94509, 123918, 0, 32.4961, 0, 1, 0, 1, 1, NULL),
(94687, 124115, 0, 99.4895, 0, 1, 0, 1, 3, NULL),
(94691, 124115, 0, 99.4465, 0, 1, 0, 1, 3, NULL),
(94694, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(94986, 124113, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(95030, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(95073, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(95268, 124113, 0, 99.8685, 0, 1, 0, 1, 2, NULL),
(95268, 124119, 0, 4.0, 0, 1, 0, 1, 4, NULL),
(95270, 124113, 0, 99.7039, 0, 1, 0, 1, 2, NULL),
(95270, 124118, 0, 5.0, 0, 1, 0, 1, 4, NULL),
(95916, 123918, 0, 46.0096, 0, 1, 0, 1, 1, NULL),
(95951, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(96021, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(96146, 124113, 0, 99.2259, 0, 1, 0, 1, 2, NULL),
(96146, 124118, 0, 6.32497, 0, 1, 0, 1, 4, NULL),
(96265, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(96265, 124117, 0, 1.3631, 0, 1, 0, 2, 4, NULL),
(96266, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(96266, 124119, 0, 0.774393, 0, 1, 0, 2, 3, NULL),
(96267, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(96268, 124113, 0, 99.2378, 0, 1, 0, 1, 2, NULL),
(96268, 124117, 0, 3.6242, 0, 1, 0, 1, 4, NULL),
(96287, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(96410, 124113, 0, 99.8676, 0, 1, 0, 1, 2, NULL),
(96410, 124119, 0, 4.0, 0, 1, 0, 1, 4, NULL),
(96878, 124115, 0, 99.752, 0, 1, 0, 1, 3, NULL),
(97013, 124115, 0, 98.3725, 0, 1, 0, 1, 3, NULL),
(97091, 124113, 0, 99.8497, 0, 1, 0, 1, 2, NULL),
(97091, 124117, 0, 8.0, 0, 1, 0, 1, 4, NULL),
(97266, 123918, 0, 53.8954, 0, 1, 0, 1, 1, NULL),
(97345, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(97449, 124113, 0, 98.4302, 0, 1, 0, 1, 2, NULL),
(97449, 124118, 0, 4.0, 0, 1, 0, 1, 4, NULL),
(97454, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(97504, 124115, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(97516, 124113, 0, 99.7968, 0, 1, 0, 1, 2, NULL),
(97516, 124119, 0, 1.83243, 0, 1, 0, 1, 4, NULL),
(97572, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(97755, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(97793, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(97828, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(97895, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(97957, 124113, 0, 99.6386, 0, 1, 0, 1, 2, NULL),
(97957, 124117, 0, 4.48289, 0, 1, 0, 1, 4, NULL),
(97976, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(98024, 124115, 0, 97.6385, 0, 1, 0, 1, 3, NULL),
(98653, 123918, 0, 44.0715, 0, 1, 0, 1, 1, NULL),
(98808, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(98808, 124117, 0, 2.0, 0, 1, 0, 1, 4, NULL),
(98884, 124113, 0, 99.6733, 0, 1, 0, 1, 2, NULL),
(98884, 124119, 0, 1.63347, 0, 1, 0, 1, 4, NULL),
(98890, 124113, 0, 99.4368, 0, 1, 0, 1, 2, NULL),
(98890, 124118, 0, 4.79226, 0, 1, 0, 1, 4, NULL),
(98955, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(98957, 123918, 0, 41.1288, 0, 1, 0, 1, 1, NULL),
(99216, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(99217, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(99223, 124115, 0, 99.6253, 0, 1, 0, 1, 3, NULL),
(99224, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(99481, 124113, 0, 99.4477, 0, 1, 0, 1, 2, NULL),
(99481, 124117, 0, 1.89472, 0, 1, 0, 1, 4, NULL),
(99502, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(99504, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(99506, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(99571, 124113, 0, 99.8175, 0, 1, 0, 1, 2, NULL),
(99571, 124118, 0, 3.0, 0, 1, 0, 1, 4, NULL),
(99584, 124113, 0, 99.8739, 0, 1, 0, 1, 2, NULL),
(99598, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(99636, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(99647, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(99647, 124117, 0, 3.0, 0, 1, 0, 1, 4, NULL),
(99720, 124115, 0, 99.6928, 0, 1, 0, 1, 1, NULL),
(99749, 124113, 0, 99.7678, 0, 1, 0, 1, 2, NULL),
(99749, 124120, 0, 3.56422, 0, 1, 0, 1, 4, NULL),
(99764, 123919, 0, 67.3886, 0, 1, 0, 1, 1, NULL),
(99779, 124115, 0, 99.7276, 0, 1, 0, 1, 3, NULL),
(99893, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(99899, 124115, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(100100, 124115, 0, 99.822, 0, 1, 0, 1, 3, NULL),
(100409, 124113, 0, 99.0, 0, 1, 0, 1, 2, NULL),
(100409, 124117, 0, 12.0, 0, 1, 0, 1, 4, NULL),
(100496, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(100838, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(100838, 124119, 0, 12.7352, 0, 1, 0, 1, 4, NULL),
(100841, 123918, 0, 52.2602, 0, 1, 0, 1, 1, NULL),
(100890, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(100890, 124117, 0, 7.28246, 0, 1, 0, 1, 4, NULL),
(101077, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(101077, 124117, 0, 4.86143, 0, 1, 0, 1, 4, NULL),
(101110, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(101110, 124120, 0, 3.31126, 0, 1, 0, 1, 4, NULL),
(101554, 124115, 0, 99.4797, 0, 1, 0, 1, 3, NULL),
(101577, 123918, 0, 45.6695, 0, 1, 0, 1, 1, NULL),
(101581, 123918, 0, 41.6832, 0, 1, 0, 1, 1, NULL),
(101649, 123918, 0, 45.8201, 0, 1, 0, 1, 1, NULL),
(101785, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(101868, 123919, 0, 51.8905, 0, 1, 0, 1, 1, NULL),
(101900, 124113, 0, 99.8118, 0, 1, 0, 1, 2, NULL),
(102091, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(102106, 124115, 0, 99.2031, 0, 1, 0, 1, 1, NULL),
(102292, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(102515, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(102516, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(102741, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(102747, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(102748, 124113, 0, 99.5888, 0, 1, 0, 1, 1, NULL),
(102748, 124120, 0, 9.72424, 0, 1, 0, 1, 4, NULL),
(102819, 124115, 0, 99.869, 0, 1, 0, 1, 2, NULL),
(102960, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(103326, 124113, 0, 99.873, 0, 1, 0, 1, 2, NULL),
(103326, 124120, 0, 2.67824, 0, 1, 0, 1, 4, NULL),
(103497, 124113, 0, 99.5816, 0, 1, 0, 1, 1, NULL),
(103514, 123918, 0, 43.9026, 0, 1, 0, 1, 1, NULL),
(103527, 124115, 0, 99.7788, 0, 1, 0, 1, 3, NULL),
(103540, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(103592, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(103616, 124113, 0, 99.7475, 0, 1, 0, 1, 2, NULL),
(103616, 124117, 0, 6.72025, 0, 1, 0, 1, 4, NULL),
(103639, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL);
INSERT INTO `skinning_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(103671, 124113, 0, 99.5379, 0, 1, 0, 1, 1, NULL),
(103785, 124113, 0, 99.5102, 0, 1, 0, 1, 2, NULL),
(103785, 124118, 0, 22.2698, 0, 1, 0, 1, 4, NULL),
(103805, 124113, 0, 99.4986, 0, 1, 0, 1, 2, NULL),
(103805, 124119, 0, 1.59825, 0, 1, 0, 1, 4, NULL),
(103808, 124115, 0, 97.588, 0, 1, 0, 1, 3, NULL),
(103841, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(104147, 124113, 0, 99.8135, 0, 1, 0, 1, 2, NULL),
(104147, 124118, 0, 2.88068, 0, 1, 0, 1, 4, NULL),
(104224, 124113, 0, 99.4908, 0, 1, 0, 1, 2, NULL),
(104226, 124113, 0, 99.6171, 0, 1, 0, 1, 2, NULL),
(104226, 124117, 0, 2.52393, 0, 1, 0, 1, 4, NULL),
(104242, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(104404, 124113, 0, 99.6622, 0, 1, 0, 1, 2, NULL),
(104404, 124120, 0, 5.59544, 0, 1, 0, 1, 4, NULL),
(104576, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(105104, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(105104, 124117, 0, 1.33303, 0, 1, 0, 1, 4, NULL),
(105547, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(105547, 124117, 0, 1.41405, 0, 1, 0, 1, 4, NULL),
(105838, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(105938, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(106192, 124115, 0, 93.6102, 0, 1, 0, 1, 1, NULL),
(106288, 124113, 0, 99.8553, 0, 1, 0, 1, 2, NULL),
(106288, 124118, 0, 3.16018, 0, 1, 0, 1, 4, NULL),
(106467, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(106467, 124118, 0, 5.31451, 0, 1, 0, 1, 4, NULL),
(106630, 123918, 0, 38.937, 0, 1, 0, 1, 1, NULL),
(106804, 124113, 0, 99.7459, 0, 1, 0, 1, 1, NULL),
(106804, 124118, 0, 6.43704, 0, 1, 0, 1, 4, NULL),
(106837, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(106837, 124119, 0, 6.0, 0, 1, 0, 1, 4, NULL),
(106920, 124113, 0, 99.7202, 0, 1, 0, 1, 2, NULL),
(106920, 124117, 0, 4.0, 0, 1, 0, 1, 4, NULL),
(107258, 124115, 0, 99.4113, 0, 1, 0, 1, 3, NULL),
(107328, 123919, 0, 70.1681, 0, 1, 0, 1, 1, NULL),
(107469, 124115, 0, 99.7174, 0, 1, 0, 1, 3, NULL),
(107487, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(107487, 124119, 0, 3.38221, 0, 1, 0, 1, 4, NULL),
(107503, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(107667, 124115, 0, 98.2796, 0, 1, 0, 1, 2, NULL),
(107753, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(107753, 124117, 0, 4.63182, 0, 1, 0, 1, 4, NULL),
(107755, 124113, 0, 99.7671, 0, 1, 0, 1, 2, NULL),
(107755, 124119, 0, 7.2191, 0, 1, 0, 1, 4, NULL),
(107758, 124113, 0, 99.633, 0, 1, 0, 1, 2, NULL),
(107758, 124119, 0, 4.64897, 0, 1, 0, 1, 4, NULL),
(107803, 124113, 0, 99.0, 0, 1, 0, 1, 2, NULL),
(107803, 124119, 0, 5.0, 0, 1, 0, 1, 4, NULL),
(107805, 124113, 0, 99.5454, 0, 1, 0, 1, 2, NULL),
(107805, 124119, 0, 3.71532, 0, 1, 0, 1, 4, NULL),
(107846, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(107852, 124113, 0, 99.8998, 0, 1, 0, 1, 2, NULL),
(107914, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(107917, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(107928, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(107965, 124115, 0, 99.2745, 0, 1, 0, 1, 3, NULL),
(108014, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(108062, 124115, 0, 99.8715, 0, 1, 0, 1, 3, NULL),
(108163, 124115, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(108185, 124115, 0, 99.7966, 0, 1, 0, 1, 3, NULL),
(108313, 124113, 0, 99.0, 0, 1, 0, 1, 2, NULL),
(108313, 124119, 0, 2.0, 0, 1, 0, 1, 4, NULL),
(108314, 124113, 0, 99.3939, 0, 1, 0, 1, 2, NULL),
(108322, 124113, 0, 99.282, 0, 1, 0, 1, 2, NULL),
(108322, 124119, 0, 20.2872, 0, 1, 0, 1, 4, NULL),
(108499, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(108499, 124118, 0, 3.0, 0, 1, 0, 1, 4, NULL),
(108529, 124115, 0, 99.7001, 0, 1, 0, 1, 3, NULL),
(108535, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(108538, 124113, 0, 99.6845, 0, 1, 0, 1, 2, NULL),
(108538, 124119, 0, 8.28457, 0, 1, 0, 1, 4, NULL),
(108856, 123918, 0, 42.2546, 0, 1, 0, 1, 1, NULL),
(108890, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(108890, 124119, 0, 1.30167, 0, 1, 0, 1, 4, NULL),
(108891, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(108927, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(109110, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(109138, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(109338, 123918, 0, 47.2773, 0, 1, 0, 1, 1, NULL),
(109349, 124113, 0, 99.794, 0, 1, 0, 1, 2, NULL),
(109351, 124113, 0, 99.7674, 0, 1, 0, 1, 2, NULL),
(109521, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(109521, 124118, 0, 1.71856, 0, 1, 0, 1, 4, NULL),
(109594, 124115, 0, 99.8583, 0, 1, 0, 1, 1, NULL),
(109630, 123919, 0, 71.6882, 0, 1, 0, 1, 1, NULL),
(109653, 124113, 0, 99.8137, 0, 1, 0, 1, 1, NULL),
(109692, 124115, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(109694, 124113, 0, 99.4821, 0, 1, 0, 1, 2, NULL),
(109702, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(109803, 124115, 0, 99.7801, 0, 1, 0, 1, 2, NULL),
(109807, 124113, 0, 99.7854, 0, 1, 0, 1, 2, NULL),
(109807, 124117, 0, 4.42329, 0, 1, 0, 1, 4, NULL),
(109809, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(109819, 124113, 0, 99.638, 0, 1, 0, 1, 2, NULL),
(109867, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(110042, 124113, 0, 99.652, 0, 1, 0, 1, 2, NULL),
(110042, 124119, 0, 3.0, 0, 1, 0, 1, 4, NULL),
(110043, 124113, 0, 99.3241, 0, 1, 0, 1, 2, NULL),
(110043, 124119, 0, 3.23141, 0, 1, 0, 1, 4, NULL),
(110050, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(110253, 124113, 0, 99.77, 0, 1, 0, 1, 2, NULL),
(110253, 124117, 0, 4.41978, 0, 1, 0, 1, 4, NULL),
(110340, 124113, 0, 98.8835, 0, 1, 0, 1, 2, NULL),
(110340, 124120, 0, 1.8105, 0, 1, 0, 1, 4, NULL),
(110350, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(110496, 124115, 0, 99.8952, 0, 1, 0, 1, 3, NULL),
(110501, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(110562, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(110562, 124117, 0, 6.0, 0, 1, 0, 1, 4, NULL),
(110667, 124115, 0, 99.852, 0, 1, 0, 1, 2, NULL),
(110824, 124115, 0, 99.8999, 0, 1, 0, 1, 2, NULL),
(110838, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(110846, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(111206, 124113, 0, 99.6694, 0, 1, 0, 1, 2, NULL),
(111206, 124117, 0, 2.69007, 0, 1, 0, 1, 4, NULL),
(111273, 124115, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(111281, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(111291, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(111376, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(111380, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(111383, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(111387, 124115, 0, 99.7816, 0, 1, 0, 1, 2, NULL),
(111388, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(111389, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(111390, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(111402, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(111414, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(111496, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(111508, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(111570, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(111571, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(111633, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(111647, 124115, 0, 99.3921, 0, 1, 0, 1, 1, NULL),
(111674, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(111682, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(111751, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(111787, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(111929, 124113, 0, 99.7415, 0, 1, 0, 1, 2, NULL),
(112052, 124102, 0, 80.0, 0, 1, 1, 1, 3, NULL),
(112068, 124113, 0, 99.8051, 0, 1, 0, 1, 2, NULL),
(112068, 124120, 0, 6.37181, 0, 1, 0, 1, 4, NULL),
(112336, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(112444, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(112497, 124113, 0, 99.8491, 0, 1, 0, 1, 2, NULL),
(112497, 124117, 0, 2.83731, 0, 1, 0, 1, 4, NULL),
(112636, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(112637, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(112802, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(112825, 124113, 0, 99.0, 0, 1, 0, 1, 2, NULL),
(112825, 124119, 0, 2.70898, 0, 1, 0, 1, 4, NULL),
(112827, 124113, 0, 93.2647, 0, 1, 0, 1, 2, NULL),
(112827, 124119, 0, 1.21609, 0, 1, 0, 1, 4, NULL),
(112861, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(112909, 124115, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(112910, 124113, 0, 99.2293, 0, 1, 0, 1, 3, NULL),
(112910, 124120, 0, 4.65988, 0, 1, 0, 1, 4, NULL),
(112948, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(113122, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(113123, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(113125, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(113126, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(113127, 124113, 0, 99.2176, 0, 1, 0, 1, 2, NULL),
(113184, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(113184, 124117, 0, 3.83867, 0, 1, 0, 1, 4, NULL),
(113189, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(113190, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(113198, 124113, 0, 91.5641, 0, 1, 0, 1, 1, NULL),
(113198, 124120, 0, 6.76626, 0, 1, 0, 1, 2, NULL),
(113201, 124113, 0, 99.8042, 0, 1, 0, 1, 2, NULL),
(113201, 124120, 0, 5.33529, 0, 1, 0, 1, 4, NULL),
(113205, 124113, 0, 99.6622, 0, 1, 0, 1, 2, NULL),
(113205, 124119, 0, 13.2432, 0, 1, 0, 1, 4, NULL),
(113408, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(113646, 124102, 0, 20.0, 0, 1, 1, 1, 3, NULL),
(113694, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(113694, 124120, 0, 2.80374, 0, 1, 0, 1, 3, NULL),
(113854, 124115, 0, 100.0, 0, 1, 0, 1, 3, NULL),
(114113, 123919, 0, 45.9488, 0, 1, 0, 1, 1, NULL),
(114959, 124113, 0, 98.1392, 0, 1, 0, 1, 1, NULL),
(115665, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(115669, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(115670, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(115674, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL),
(115675, 124113, 0, 100.0, 0, 1, 0, 1, 2, NULL),
(115677, 124113, 0, 100.0, 0, 1, 0, 1, 1, NULL);

-- spell_dbc: 649 rows, 270 of them stay, of these 270 only in single columns
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1089 WHERE `ID` IN (156055, 156060);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 511 WHERE `ID` IN (156064, 156079, 156080, 160600, 178207, 362020);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 460 WHERE `ID` IN (156070, 156071, 156073);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 690 WHERE `ID` IN (156077);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 767 WHERE `ID` IN (156084);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1228 WHERE `ID` IN (156423, 156426, 156428, 156430);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1435 WHERE `ID` IN (157136);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a cloak to increase critical strike rating by 92.  Takes effect at level 180.' WHERE `ID` IN (158877);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a cloak to increase haste rating by 92.  Takes effect at level 180.' WHERE `ID` IN (158878);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a cloak to increase Spirit by 92.  Takes effect at level 180.' WHERE `ID` IN (158881);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a cloak to increase critical strike rating by 92 and movement speed slightly.  Takes effect at level 180.' WHERE `ID` IN (158884);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a cloak to increase haste rating by 92 and movement speed slightly.  Takes effect at level 180.' WHERE `ID` IN (158885);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a cloak to increase Spirit by 92 and movement speed slightly.  Takes effect at level 180.' WHERE `ID` IN (158889);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a necklace to increase critical strike rating by 49.  Takes effect at level 180.' WHERE `ID` IN (158892);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a necklace to increase haste rating by 49.  Takes effect at level 180.' WHERE `ID` IN (158893);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a necklace to increase Spirit by 49.  Takes effect at level 180.' WHERE `ID` IN (158896);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a necklace to increase critical strike rating by 92.  Takes effect at level 180.' WHERE `ID` IN (158899);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a necklace to increase haste rating by 92.  Takes effect at level 180.' WHERE `ID` IN (158900);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a necklace to increase Spirit by 92.  Takes effect at level 180.' WHERE `ID` IN (158903);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase critical strike rating by 49.  Takes effect at level 180.' WHERE `ID` IN (158907);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase haste rating by 49.  Takes effect at level 180.' WHERE `ID` IN (158908);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase Spirit by 49.  Takes effect at level 180.' WHERE `ID` IN (158911);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase critical strike rating by 82.  Takes effect at level 180.' WHERE `ID` IN (158914);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase haste rating by 82.  Takes effect at level 180.' WHERE `ID` IN (158915);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase Spirit by 82.  Takes effect at level 180.' WHERE `ID` IN (158918);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1351 WHERE `ID` IN (159234);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 3228, `EffectBasePoints_2` = 537 WHERE `ID` IN (159238);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 881 WHERE `ID` IN (159675);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1125 WHERE `ID` IN (159676);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 990 WHERE `ID` IN (159678);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 11545 WHERE `ID` IN (159679);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 204, `EffectBasePoints_2` = 204 WHERE `ID` IN (160724, 160726, 160832, 160839, 362021, 362022, 362024, 362025);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 409, `EffectBasePoints_2` = 204, `EffectBasePoints_3` = 235 WHERE `ID` IN (160793, 362007, 362023);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 572 WHERE `ID` IN (160883, 191554, 191610, 191631);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 229, `EffectBasePoints_2` = 204 WHERE `ID` IN (160889, 160893, 160900, 160902);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 460, `EffectBasePoints_2` = 204, `EffectBasePoints_3` = 265 WHERE `ID` IN (160897);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1942 WHERE `ID` IN (162913, 162915, 162917, 162919);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 25820 WHERE `ID` IN (173260);
UPDATE `spell_dbc` SET `EffectDieSides_1` = 1793, `EffectBasePoints_1` = 5887 WHERE `ID` IN (173266);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 255, `EffectBasePoints_2` = 204 WHERE `ID` IN (180745, 180746, 180748, 180749);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 639 WHERE `ID` IN (180747);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 511, `EffectBasePoints_2` = 204, `EffectBasePoints_3` = 296 WHERE `ID` IN (180750);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1932 WHERE `ID` IN (188026);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 20257 WHERE `ID` IN (188029);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 578 WHERE `ID` IN (188031, 188033, 188034, 201336, 229206, 230935);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 867 WHERE `ID` IN (188035);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2622 WHERE `ID` IN (188091, 233150);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase critical strike rating by 69.  Takes effect at level 200.' WHERE `ID` IN (190866);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase haste rating by 69.  Takes effect at level 200.' WHERE `ID` IN (190867);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase Spirit by 69.  Takes effect at level 200.' WHERE `ID` IN (190869);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase critical strike rating by 93.  Takes effect at level 200.' WHERE `ID` IN (190870);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase haste rating by 93.  Takes effect at level 200.' WHERE `ID` IN (190871);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase Spirit by 93.  Takes effect at level 200.' WHERE `ID` IN (190873);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a cloak to increase Strength by 78.  Takes effect at level 200.' WHERE `ID` IN (190874);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a cloak to increase Agility by 78.  Takes effect at level 200.' WHERE `ID` IN (190875);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a cloak to increase Intellect by 78.  Takes effect at level 200.' WHERE `ID` IN (190876);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a cloak to increase Strength by 104.  Takes effect at level 200.' WHERE `ID` IN (190877);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a cloak to increase Agility by 104.  Takes effect at level 200.' WHERE `ID` IN (190878);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a cloak to increase Intellect by 104.  Takes effect at level 200.' WHERE `ID` IN (190879);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 317 WHERE `ID` IN (190909);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 3649 WHERE `ID` IN (191259);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1216 WHERE `ID` IN (191380);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 190 WHERE `ID` IN (191545, 191603, 191624, 362531);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 245 WHERE `ID` IN (191548, 191604, 191625);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 299 WHERE `ID` IN (191549, 191605, 191626);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 354 WHERE `ID` IN (191550, 191606, 191627);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 408 WHERE `ID` IN (191551, 191607, 191628);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 463 WHERE `ID` IN (191552, 191608, 191629);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 517 WHERE `ID` IN (191553, 191609, 191630);
UPDATE `spell_dbc` SET `EffectDieSides_1` = 2027, `EffectBasePoints_1` = 6655 WHERE `ID` IN (200285);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 231, `EffectBasePoints_2` = 231 WHERE `ID` IN (201223, 201330, 201334);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 462, `EffectBasePoints_2` = 231, `EffectBasePoints_3` = 265 WHERE `ID` IN (201332, 362013);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 45623 WHERE `ID` IN (201360, 222275, 362527, 362528, 362529);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 27373 WHERE `ID` IN (222302);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 759 WHERE `ID` IN (222342);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 259, `EffectBasePoints_2` = 231 WHERE `ID` IN (225597, 225598, 225600);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 520, `EffectBasePoints_2` = 231, `EffectBasePoints_3` = 300 WHERE `ID` IN (225599);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 647 WHERE `ID` IN (225601);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 288, `EffectBasePoints_2` = 231 WHERE `ID` IN (225602, 225603, 225605);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 578, `EffectBasePoints_2` = 231, `EffectBasePoints_3` = 335 WHERE `ID` IN (225604);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 723 WHERE `ID` IN (225606);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2280 WHERE `ID` IN (227747);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 7639 WHERE `ID` IN (228399);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 6082 WHERE `ID` IN (228401);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a necklace to increase Spirit by 104.  Takes effect at level 200.' WHERE `ID` IN (235696);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a necklace to increase haste rating by 104.  Takes effect at level 200.' WHERE `ID` IN (235697);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a necklace to increase critical strike rating by 104.  Takes effect at level 200.' WHERE `ID` IN (235698);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 22595 WHERE `ID` IN (251231);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 645 WHERE `ID` IN (251836, 251837, 251839, 256740, 288074);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 967 WHERE `ID` IN (251838);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1821 WHERE `ID` IN (252258);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase critical strike rating by 77.  Takes effect at level 220.' WHERE `ID` IN (255071);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase haste rating by 77.  Takes effect at level 220.' WHERE `ID` IN (255072);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase Spirit by 77.  Takes effect at level 220.' WHERE `ID` IN (255074);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase critical strike rating by 103.  Takes effect at level 220.' WHERE `ID` IN (255075);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase haste rating by 103.  Takes effect at level 220.' WHERE `ID` IN (255076);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase Spirit by 103.  Takes effect at level 220.' WHERE `ID` IN (255078);
UPDATE `spell_dbc` SET `EffectDieSides_1` = 2261, `EffectBasePoints_1` = 7423 WHERE `ID` IN (255252, 255319);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 257, `EffectBasePoints_2` = 257 WHERE `ID` IN (257408, 257413, 257422);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 290, `EffectBasePoints_2` = 257 WHERE `ID` IN (257410, 257415, 257424, 316319, 316863, 321689);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 515, `EffectBasePoints_2` = 257, `EffectBasePoints_3` = 296 WHERE `ID` IN (257418, 362017, 362019);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 580, `EffectBasePoints_2` = 257, `EffectBasePoints_3` = 335 WHERE `ID` IN (257420, 316871);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1373 WHERE `ID` IN (264878, 264957);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 13131 WHERE `ID` IN (265092);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 6565 WHERE `ID` IN (265096);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2694 WHERE `ID` IN (265442, 265443, 265446);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 4042 WHERE `ID` IN (265444);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 20354 WHERE `ID` IN (265476);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 9751 WHERE `ID` IN (265514, 271292);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1356 WHERE `ID` IN (267537);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 84 WHERE `ID` IN (268854, 268887, 268905);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 851 WHERE `ID` IN (268911);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 32556 WHERE `ID` IN (269120);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 3015 WHERE `ID` IN (276132);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 376 WHERE `ID` IN (276146);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1695 WHERE `ID` IN (276187);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2180 WHERE `ID` IN (276188);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2664 WHERE `ID` IN (276189);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 3149 WHERE `ID` IN (276190);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 3634 WHERE `ID` IN (276191);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 4119 WHERE `ID` IN (276192);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 4603 WHERE `ID` IN (276193);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 5088 WHERE `ID` IN (276194);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 3392 WHERE `ID` IN (276199);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 201, `EffectBasePoints_2` = 1695 WHERE `ID` IN (276204);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 259, `EffectBasePoints_2` = 2180 WHERE `ID` IN (276205);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 317, `EffectBasePoints_2` = 2664 WHERE `ID` IN (276206);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 374, `EffectBasePoints_2` = 3149 WHERE `ID` IN (276207);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 432, `EffectBasePoints_2` = 3634 WHERE `ID` IN (276208);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 490, `EffectBasePoints_2` = 4119 WHERE `ID` IN (276209);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 548, `EffectBasePoints_2` = 4603 WHERE `ID` IN (276210);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 605, `EffectBasePoints_2` = 5088 WHERE `ID` IN (276211);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1548 WHERE `ID` IN (279151, 279152, 279153);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2323 WHERE `ID` IN (279154, 362580);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 722 WHERE `ID` IN (288075, 316870);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 322, `EffectBasePoints_2` = 257 WHERE `ID` IN (297034, 297037);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 645, `EffectBasePoints_2` = 257, `EffectBasePoints_3` = 373 WHERE `ID` IN (297035);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 806 WHERE `ID` IN (297040);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase haste rating by 155.  Takes effect at level 220.' WHERE `ID` IN (297989);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase Spirit by 155.  Takes effect at level 220.' WHERE `ID` IN (297993);
UPDATE `spell_dbc` SET `Description_Lang_enUS` = 'Permanently enchant a ring to increase critical strike rating by 155.  Takes effect at level 220.' WHERE `ID` IN (298009);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1742 WHERE `ID` IN (298146, 298152, 298154);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2614 WHERE `ID` IN (298153);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 25823 WHERE `ID` IN (298155);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 359, `EffectBasePoints_2` = 359, `EffectBasePoints_3` = 5425 WHERE `ID` IN (298466);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 718, `EffectBasePoints_2` = 326 WHERE `ID` IN (298512);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 709 WHERE `ID` IN (298836, 298837, 298841);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1064 WHERE `ID` IN (298839);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 718, `EffectBasePoints_2` = 283 WHERE `ID` IN (300693);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1218 WHERE `ID` IN (300717, 362511);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 368, `EffectBasePoints_2` = 183, `EffectBasePoints_3` = 209 WHERE `ID` IN (362003, 362005);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 416, `EffectBasePoints_2` = 207, `EffectBasePoints_3` = 236 WHERE `ID` IN (362009, 362011);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 464, `EffectBasePoints_2` = 231, `EffectBasePoints_3` = 264 WHERE `ID` IN (362015);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 718, `EffectBasePoints_2` = 718, `EffectBasePoints_3` = 283 WHERE `ID` IN (362503);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 727 WHERE `ID` IN (362513);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 162 WHERE `ID` IN (362515);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1709 WHERE `ID` IN (362523);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2155 WHERE `ID` IN (362524);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1815 WHERE `ID` IN (362525);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1557 WHERE `ID` IN (362526);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2782, `EffectBasePoints_2` = 229, `EffectBasePoints_3` = 229 WHERE `ID` IN (362533);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 229 WHERE `ID` IN (362534);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 53, `EffectBasePoints_2` = 1739 WHERE `ID` IN (362536);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 115 WHERE `ID` IN (362538);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 1739 WHERE `ID` IN (362540);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 53 WHERE `ID` IN (362541);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2183 WHERE `ID` IN (362575);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2211 WHERE `ID` IN (362576);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2239 WHERE `ID` IN (362577);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2267 WHERE `ID` IN (362578);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2295 WHERE `ID` IN (362579);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2350 WHERE `ID` IN (362581);
UPDATE `spell_dbc` SET `EffectBasePoints_1` = 2378 WHERE `ID` IN (362582);
DELETE FROM `spell_dbc` WHERE `ID` IN (256134, 261423, 261424, 265105, 295084, 307087, 307093, 307094, 307095, 307096, 307097, 307098, 307100, 307101, 307103, 307118, 307119, 307120, 307121, 307122, 307123, 307124, 307125, 307142, 307143, 307144, 307157, 307159, 307160, 307161, 307162, 307163, 307164, 307165, 307185, 307187, 307192, 307193, 307194, 307195, 307196, 307199, 307381, 307382, 307383, 307384, 307494, 307495, 307496, 307497, 307663, 307664, 307665, 307666, 307667, 307668, 307669, 307670, 307671, 307672, 307674, 307675, 307676, 307677, 307678, 307679, 307680, 307681, 307682, 307705, 307706, 307707, 307708, 307709, 307710, 307711, 307712, 308397, 308400, 308402, 308403, 308404, 308405, 308410, 308411, 308412, 308413, 308414, 308415, 308417, 308419, 308420, 308425, 308426, 308429, 308430, 308431, 308433, 308434, 308435, 308458, 308462, 308474, 308475, 308488, 308489, 308504, 308505, 308506, 308507, 308509, 308510, 308514, 308515, 308520, 308521, 308525, 308526, 308637, 308646, 308897, 308899, 309174, 309175, 309176, 309177, 309178, 309179, 309180, 309181, 309182, 309183, 309184, 309185, 309186, 309187, 309188, 309189, 309190, 309191, 309192, 309193, 309198, 309199, 309200, 309201, 309202, 309203, 309204, 309205, 309206, 309207, 309208, 309209, 309210, 309211, 309212, 309213, 309230, 309231, 309232, 309233, 309234, 309235, 309236, 309237, 309238, 309239, 309240, 309241, 309242, 309243, 309244, 309245, 309525, 309526, 309528, 309530, 309532, 309534, 309535, 309608, 309609, 309612, 309613, 309615, 309616, 309617, 309619, 309636, 309637, 309638, 309644, 309645, 310501, 310504, 310507, 310509, 310522, 310524, 310525, 310526, 310536, 310869, 310870, 310871, 310872, 310873, 310874, 310875, 310876, 310877, 310878, 310879, 310880, 310881, 310882, 310883, 310884, 310885, 310886, 310896, 310897, 310898, 310899, 310900, 310901, 310902, 310903, 310904, 310923, 310924, 310944, 310945, 311405, 311406, 311408, 311423, 311649, 311688, 311689, 311859, 311863, 311865, 311866, 311867, 311868, 311870, 311871, 311880, 311881, 311882, 311883, 311884, 311885, 311886, 311887, 311902, 311903, 311904, 311905, 311906, 311907, 311908, 311909, 314646, 314648, 320798, 321029, 321389, 321442, 321937, 321958, 322015, 322253, 322301, 322302, 322587, 322588, 322589, 322590, 322591, 322593, 322594, 322595, 323609, 323612, 323755, 323761, 323762, 323923, 324773, 327701, 327706, 327714, 327715, 327786, 327851, 327860, 327864, 327877, 327920, 327921, 336463, 342887, 342890, 344314, 344316, 345985, 345986, 354759, 354764, 354766, 354768, 359333, 359336, 359867, 359870, 360014, 360034, 360054, 360074, 360094, 360114, 360134, 360154, 360174, 360194, 360214, 360234, 360254, 360274, 360294, 360314, 360334, 360354, 360374, 360394, 360414, 360434, 360454, 360474, 360494, 360514, 360534, 360554, 362583, 362584, 362585, 362586, 362587, 362588, 362590, 362591, 362592, 362593, 362594, 362595, 362596, 366292, 366300, 366301, 366302, 366303, 366304, 366305, 366306, 366307, 366308, 366309, 366310, 366311, 366312, 366313, 366314, 366315, 366316, 366317, 366318);

-- spell_group: 19 rows, 0 of them stay
DELETE FROM `spell_group` WHERE `id` = 1 AND `spell_id` IN (307185, 307187);
DELETE FROM `spell_group` WHERE `id` = 2 AND `spell_id` IN (307185, 307187);
DELETE FROM `spell_group` WHERE `id` = 1001 AND `spell_id` IN (308430, 308434, 308474, 308488, 308504, 308506, 308509, 308514, 308520, 308525, 308637, 327701, 327706, 327715, 327851);

-- spell_linked_spell: 5 rows, 0 of them stay
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 307185 AND (`spell_effect`, `type`) IN ((362588, 2));
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 308504 AND (`spell_effect`, `type`) IN ((362592, 2));
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 308506 AND (`spell_effect`, `type`) IN ((362593, 2));
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 327701 AND (`spell_effect`, `type`) IN ((362595, 2));
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 327706 AND (`spell_effect`, `type`) IN ((362596, 2));

-- spell_mixology: 2 rows, 0 of them stay
DELETE FROM `spell_mixology` WHERE `entry` IN (307185, 307187);

-- spell_proc: 8 rows, 0 of them stay
DELETE FROM `spell_proc` WHERE `SpellId` IN (307494, 307495, 307496, 307497, 308637, 327715, 362590, 362591);

-- spell_ranks: 14 rows, 0 of them stay
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 2018 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 2108 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 2259 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 2366 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 2550 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 2575 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 3273 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 3908 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 4036 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 7411 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 7620 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 8613 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 25229 AND `rank` IN (14);
DELETE FROM `spell_ranks` WHERE `first_spell_id` = 45357 AND `rank` IN (14);

-- spell_script_names: 5 rows, 0 of them stay
DELETE FROM `spell_script_names` WHERE `spell_id` = 308458 AND `ScriptName` IN ('spell_item_feast');
DELETE FROM `spell_script_names` WHERE `spell_id` = 308462 AND `ScriptName` IN ('spell_item_feast');
DELETE FROM `spell_script_names` WHERE `spell_id` = 310944 AND `ScriptName` IN ('spell_gen_bandage');
DELETE FROM `spell_script_names` WHERE `spell_id` = 310945 AND `ScriptName` IN ('spell_gen_bandage');
DELETE FROM `spell_script_names` WHERE `spell_id` = 359336 AND `ScriptName` IN ('spell_item_feast');

-- spellitemenchantment_dbc: 111 rows, 81 of them stay, of these 81 only in single columns
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 92, `EffectPointsMax_1` = 92, `Name_Lang_enUS` = '+92 Critical Strike Rating' WHERE `ID` IN (5281, 5317);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 49, `EffectPointsMax_1` = 49, `Name_Lang_enUS` = '+49 Critical Strike Rating' WHERE `ID` IN (5284, 5285);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 49, `EffectPointsMax_1` = 49, `Name_Lang_enUS` = '+49 Haste Rating' WHERE `ID` IN (5292, 5297);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 49, `EffectPointsMax_1` = 49, `Name_Lang_enUS` = '+49 Spirit' WHERE `ID` IN (5295, 5303);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 92, `EffectPointsMax_1` = 92, `Name_Lang_enUS` = '+92 Haste Rating' WHERE `ID` IN (5298, 5318);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 92, `EffectPointsMax_1` = 92, `Name_Lang_enUS` = '+92 Spirit' WHERE `ID` IN (5304, 5321);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 92, `EffectPointsMax_1` = 92, `Name_Lang_enUS` = '+92 Critical Strike Rating and Minor Movement Speed' WHERE `ID` IN (5310);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 92, `EffectPointsMax_1` = 92, `Name_Lang_enUS` = '+92 Haste Rating and Minor Movement Speed' WHERE `ID` IN (5311);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 92, `EffectPointsMax_1` = 92, `Name_Lang_enUS` = '+92 Spirit and Minor Movement Speed' WHERE `ID` IN (5314);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 82, `EffectPointsMax_1` = 82, `Name_Lang_enUS` = '+82 Critical Strike Rating' WHERE `ID` IN (5324, 5346);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 82, `EffectPointsMax_1` = 82, `Name_Lang_enUS` = '+82 Haste Rating' WHERE `ID` IN (5325, 5347);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 82, `EffectPointsMax_1` = 82, `Name_Lang_enUS` = '+82 Spirit' WHERE `ID` IN (5328, 5350);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 61, `EffectPointsMax_1` = 61, `Name_Lang_enUS` = '+61 Critical Strike Rating' WHERE `ID` IN (5339);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 61, `EffectPointsMax_1` = 61, `Name_Lang_enUS` = '+61 Haste Rating' WHERE `ID` IN (5340);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 61, `EffectPointsMax_1` = 61, `Name_Lang_enUS` = '+61 Spirit' WHERE `ID` IN (5344);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 92, `EffectPointsMax_1` = 92, `Name_Lang_enUS` = '+92 Stamina' WHERE `ID` IN (5345);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 123, `EffectPointsMax_1` = 123, `Name_Lang_enUS` = '+123 Stamina' WHERE `ID` IN (5351);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 109, `EffectPointsMax_1` = 109, `Name_Lang_enUS` = '+109 Critical Strike Rating' WHERE `ID` IN (5413);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 109, `EffectPointsMax_1` = 109, `Name_Lang_enUS` = '+109 Haste Rating' WHERE `ID` IN (5414);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 109, `EffectPointsMax_1` = 109, `Name_Lang_enUS` = '+109 Spirit' WHERE `ID` IN (5417);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 164, `EffectPointsMax_1` = 164, `Name_Lang_enUS` = '+164 Stamina' WHERE `ID` IN (5418);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 69, `EffectPointsMax_1` = 69, `Name_Lang_enUS` = '+69 Critical Strike Rating' WHERE `ID` IN (5423, 5459);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 69, `EffectPointsMax_1` = 69, `Name_Lang_enUS` = '+69 Haste Rating' WHERE `ID` IN (5424, 5460);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 69, `EffectPointsMax_1` = 69, `Name_Lang_enUS` = '+69 Spirit' WHERE `ID` IN (5426, 5462);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 93, `EffectPointsMax_1` = 93, `Name_Lang_enUS` = '+93 Critical Strike Rating' WHERE `ID` IN (5427, 5463);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 93, `EffectPointsMax_1` = 93, `Name_Lang_enUS` = '+93 Haste Rating' WHERE `ID` IN (5428, 5464);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 93, `EffectPointsMax_1` = 93, `Name_Lang_enUS` = '+93 Spirit' WHERE `ID` IN (5430, 5466);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 78, `EffectPointsMax_1` = 78, `Name_Lang_enUS` = '+78 Strength' WHERE `ID` IN (5431);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 78, `EffectPointsMax_1` = 78, `Name_Lang_enUS` = '+78 Agility' WHERE `ID` IN (5432);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 78, `EffectPointsMax_1` = 78, `Name_Lang_enUS` = '+78 Intellect' WHERE `ID` IN (5433);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 104, `EffectPointsMax_1` = 104, `Name_Lang_enUS` = '+104 Strength' WHERE `ID` IN (5434);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 104, `EffectPointsMax_1` = 104, `Name_Lang_enUS` = '+104 Agility' WHERE `ID` IN (5435);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 104, `EffectPointsMax_1` = 104, `Name_Lang_enUS` = '+104 Intellect' WHERE `ID` IN (5436);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 139, `EffectPointsMax_1` = 139, `Name_Lang_enUS` = '+139 Strength' WHERE `ID` IN (5467);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 139, `EffectPointsMax_1` = 139, `Name_Lang_enUS` = '+139 Agility' WHERE `ID` IN (5468);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 139, `EffectPointsMax_1` = 139, `Name_Lang_enUS` = '+139 Intellect' WHERE `ID` IN (5469);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 104, `EffectPointsMax_1` = 104, `Name_Lang_enUS` = '+104 Spirit' WHERE `ID` IN (5896);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 104, `EffectPointsMax_1` = 104, `Name_Lang_enUS` = '+104 Haste Rating' WHERE `ID` IN (5897);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 104, `EffectPointsMax_1` = 104, `Name_Lang_enUS` = '+104 Critical Strike Rating' WHERE `ID` IN (5898);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 124, `EffectPointsMax_1` = 124, `Name_Lang_enUS` = '+124 Critical Strike Rating' WHERE `ID` IN (5925);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 124, `EffectPointsMax_1` = 124, `Name_Lang_enUS` = '+124 Haste Rating' WHERE `ID` IN (5926);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 124, `EffectPointsMax_1` = 124, `Name_Lang_enUS` = '+124 Spirit' WHERE `ID` IN (5928);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 77, `EffectPointsMax_1` = 77, `Name_Lang_enUS` = '+77 Critical Strike Rating' WHERE `ID` IN (5938, 6072);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 77, `EffectPointsMax_1` = 77, `Name_Lang_enUS` = '+77 Haste Rating' WHERE `ID` IN (5939, 6075);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 77, `EffectPointsMax_1` = 77, `Name_Lang_enUS` = '+77 Spirit' WHERE `ID` IN (5941, 6081);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 103, `EffectPointsMax_1` = 103, `Name_Lang_enUS` = '+103 Critical Strike Rating' WHERE `ID` IN (5942, 6073);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 103, `EffectPointsMax_1` = 103, `Name_Lang_enUS` = '+103 Haste Rating' WHERE `ID` IN (5943, 6076);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 103, `EffectPointsMax_1` = 103, `Name_Lang_enUS` = '+103 Spirit' WHERE `ID` IN (5945, 6082);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 155, `EffectPointsMax_1` = 155, `Name_Lang_enUS` = '+155 Strength' WHERE `ID` IN (6084);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 155, `EffectPointsMax_1` = 155, `Name_Lang_enUS` = '+155 Agility' WHERE `ID` IN (6085);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 155, `EffectPointsMax_1` = 155, `Name_Lang_enUS` = '+155 Intellect' WHERE `ID` IN (6086);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 155, `EffectPointsMax_1` = 155, `Name_Lang_enUS` = '+155 Critical Strike Rating' WHERE `ID` IN (6108);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 155, `EffectPointsMax_1` = 155, `Name_Lang_enUS` = '+155 Haste Rating' WHERE `ID` IN (6109);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 155, `EffectPointsMax_1` = 155, `Name_Lang_enUS` = '+155 Spirit' WHERE `ID` IN (6111);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 138, `EffectPointsMax_1` = 138, `Name_Lang_enUS` = '+138 Spirit' WHERE `ID` IN (6117);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 138, `EffectPointsMax_1` = 138, `Name_Lang_enUS` = '+138 Haste Rating' WHERE `ID` IN (6118);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 138, `EffectPointsMax_1` = 138, `Name_Lang_enUS` = '+138 Critical Strike Rating' WHERE `ID` IN (6120);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 207, `EffectPointsMax_1` = 207, `Name_Lang_enUS` = '+207 Strength' WHERE `ID` IN (6121);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 207, `EffectPointsMax_1` = 207, `Name_Lang_enUS` = '+207 Agility' WHERE `ID` IN (6122);
UPDATE `spellitemenchantment_dbc` SET `EffectPointsMin_1` = 207, `EffectPointsMax_1` = 207, `Name_Lang_enUS` = '+207 Intellect' WHERE `ID` IN (6123);
DELETE FROM `spellitemenchantment_dbc` WHERE `ID` IN (6163, 6164, 6165, 6166, 6169, 6170, 6188, 6190, 6202, 6203, 6207, 6208, 6209, 6210, 6211, 6212, 6213, 6216, 6217, 6219, 6220, 6230, 6231, 6232, 6234, 6235, 6236, 6238, 6239, 6240);

-- trainer_spell: 554 rows, 0 of them stay
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95001 AND `SpellId` IN (256134, 261423, 261424, 295084, 307093, 307094, 307095, 307096, 307097, 307098, 307100, 307101, 307103, 307118, 307119, 307120, 307121, 307122, 307123, 307124, 307125, 307142, 307381, 307382, 307383, 307384, 322301, 342887, 344316, 359870, 360034, 362583, 362584);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95002 AND `SpellId` IN (307663, 307664, 307665, 307666, 307667, 307668, 307669, 307670, 307671, 307672, 307674, 307675, 307676, 307677, 307678, 307679, 307680, 307681, 307682, 307705, 307706, 307707, 307708, 307709, 307710, 307711, 307712, 322587, 322588, 322589, 322591, 322594, 322595, 360074, 366300, 366301, 366302, 366303, 366304, 366305, 366306, 366307, 366308, 366309, 366310);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95003 AND `SpellId` IN (265105, 309525, 309526, 309528, 309530, 309532, 309534, 309535, 309608, 309609, 309612, 309613, 309615, 309616, 309617, 309619, 309636, 309637, 309638, 309645, 323609, 323755, 323761, 323762, 324773, 360114, 366315);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95004 AND `SpellId` IN (310501, 310504, 310507, 310509, 310522, 310524, 310525, 310526, 310536, 360154, 366314);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95005 AND `SpellId` IN (360194);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95006 AND `SpellId` IN (311405, 311406, 311408, 311423, 311688, 311689, 321029, 360234, 362585, 362586, 362587, 366316, 366317, 366318);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95007 AND `SpellId` IN (311859, 311863, 311865, 311866, 311867, 311868, 311871, 311880, 311881, 311882, 311883, 311884, 311885, 311886, 311887, 311902, 311903, 311904, 311905, 311906, 311907, 311908, 311909, 327920, 327921, 360274);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95008 AND `SpellId` IN (308897, 308899, 309174, 309175, 309176, 309177, 309178, 309179, 309180, 309181, 309182, 309183, 309184, 309185, 309186, 309187, 309188, 309189, 309190, 309191, 309192, 309193, 309198, 309199, 309200, 309201, 309202, 309203, 309204, 309205, 309206, 309207, 309208, 309209, 309210, 309211, 309212, 309213, 309230, 309231, 309232, 309233, 309234, 309235, 309236, 309237, 309238, 309239, 309240, 309241, 309242, 309243, 309244, 309245, 360314, 366311, 366312, 366313);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95009 AND `SpellId` IN (360354);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95010 AND `SpellId` IN (360394);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95011 AND `SpellId` IN (310869, 310870, 310871, 310872, 310873, 310874, 310875, 310876, 310877, 310878, 310879, 310880, 310881, 310882, 310883, 310884, 310885, 310886, 310896, 310897, 310899, 310900, 310901, 310902, 310903, 310904, 345985, 345986, 360434);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95012 AND `SpellId` IN (308397, 308400, 308402, 308404, 308405, 308410, 308411, 308412, 308413, 308414, 308415, 308417, 308419, 308420, 308425, 308426, 360474);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95013 AND `SpellId` IN (310923, 310924, 360514);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 95014 AND `SpellId` IN (360554);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 401120 AND `SpellId` IN (360554);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410010 AND `SpellId` IN (360554);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410029 AND `SpellId` IN (311859, 311863, 311865, 311866, 311867, 311868, 311871, 311880, 311881, 311882, 311883, 311884, 311885, 311886, 311887, 311902, 311903, 311904, 311905, 311906, 311907, 311908, 311909, 327920, 327921, 360274);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410049 AND `SpellId` IN (360354);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410056 AND `SpellId` IN (308897, 308899, 309174, 309175, 309176, 309177, 309178, 309179, 309180, 309181, 309182, 309183, 309184, 309185, 309186, 309187, 309188, 309189, 309190, 309191, 309192, 309193, 309198, 309199, 309200, 309201, 309202, 309203, 309204, 309205, 309206, 309207, 309208, 309209, 309210, 309211, 309212, 309213, 309230, 309231, 309232, 309233, 309234, 309235, 309236, 309237, 309238, 309239, 309240, 309241, 309242, 309243, 309244, 309245, 360314, 366311, 366312, 366313);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410058 AND `SpellId` IN (307663, 307664, 307665, 307666, 307667, 307668, 307669, 307670, 307671, 307672, 307674, 307675, 307676, 307677, 307678, 307679, 307680, 307681, 307682, 307705, 307706, 307707, 307708, 307709, 307710, 307711, 307712, 322587, 322588, 322589, 322591, 322594, 322595, 360074, 366300, 366301, 366302, 366303, 366304, 366305, 366306, 366307, 366308, 366309, 366310);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410062 AND `SpellId` IN (265105, 309525, 309526, 309528, 309530, 309532, 309534, 309535, 309608, 309609, 309612, 309613, 309615, 309616, 309617, 309619, 309636, 309637, 309638, 309645, 323609, 323755, 323761, 323762, 324773, 360114, 366315);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410063 AND `SpellId` IN (311405, 311406, 311408, 311423, 311688, 311689, 321029, 360234, 362585, 362586, 362587, 366316, 366317, 366318);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410075 AND `SpellId` IN (308397, 308400, 308402, 308404, 308405, 308410, 308411, 308412, 308413, 308414, 308415, 308417, 308419, 308420, 308425, 308426, 360474);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410083 AND `SpellId` IN (360394);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410101 AND `SpellId` IN (360194);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410107 AND `SpellId` IN (310923, 310924, 360514);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410122 AND `SpellId` IN (256134, 261423, 261424, 295084, 307093, 307094, 307095, 307096, 307097, 307098, 307100, 307101, 307103, 307118, 307119, 307120, 307121, 307122, 307123, 307124, 307125, 307142, 307381, 307382, 307383, 307384, 322301, 342887, 344316, 359870, 360034, 362583, 362584);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410133 AND `SpellId` IN (360194);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410136 AND `SpellId` IN (308397, 308400, 308402, 308404, 308405, 308410, 308411, 308412, 308413, 308414, 308415, 308417, 308419, 308420, 308425, 308426, 360474);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410155 AND `SpellId` IN (360394);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410163 AND `SpellId` IN (310869, 310870, 310871, 310872, 310873, 310874, 310875, 310876, 310877, 310878, 310879, 310880, 310881, 310882, 310883, 310884, 310885, 310886, 310896, 310897, 310899, 310900, 310901, 310902, 310903, 310904, 345985, 345986, 360434);
DELETE FROM `trainer_spell` WHERE `TrainerId` = 410407 AND `SpellId` IN (310501, 310504, 310507, 310509, 310522, 310524, 310525, 310526, 310536, 360154, 366314);
