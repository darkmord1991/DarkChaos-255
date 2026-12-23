-- Undo 04_dungeons.sql: the Pandaria dungeons are normal mode only again, the Cataclysm ones lose their Mythic profile
UPDATE `gameobject` SET `spawntimesecs` = 7200 WHERE `map` = 994 AND `id` IN (214794,214824,214825,214826,214827) AND `spawntimesecs` = 604800;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 16530115 AND 16530129 AND `id` = 700001;
DELETE FROM `dc_mplus_featured_dungeons` WHERE `map_id` IN (644,645,657,670,725,755,959,960,961,962,994,1001,1004,1007,1011);
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` IN (644,645,657,670,725,755,959,960,961,962,994,1001,1004,1007,1011);
DELETE FROM `dc_dungeon_setup` WHERE `map_id` IN (644,645,657,670,725,755,959,960,961,962,994,1001,1004,1007,1011);
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (644,645,657,670,725,755);
UPDATE `dc_mplus_dungeons` SET `season_enabled` = 0 WHERE `dungeon_id` IN (959,960,961,962,994,1001,1004,1007,1011);
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (644,645,657,670,725,755);
UPDATE `dc_dungeon_mythic_profile` SET `heroic_enabled` = 0, `mythic_enabled` = 0, `loot_ilvl` = 219, `reward_band` = 0, `spell_level` = 0 WHERE `map_id` IN (959,960,961,962,994,1001,1004,1007,1011);
UPDATE `dungeon_access_template` SET `min_level` = 168 WHERE `map_id` = 644 AND `difficulty` = 2;
UPDATE `dungeon_access_template` SET `min_level` = 188 WHERE `map_id` = 645 AND `difficulty` = 2;
UPDATE `dungeon_access_template` SET `min_level` = 168 WHERE `map_id` = 657 AND `difficulty` = 2;
UPDATE `dungeon_access_template` SET `min_level` = 189 WHERE `map_id` = 670 AND `difficulty` = 2;
UPDATE `dungeon_access_template` SET `min_level` = 130 WHERE `map_id` = 725 AND `difficulty` = 2;
UPDATE `dungeon_access_template` SET `min_level` = 168 WHERE `map_id` = 755 AND `difficulty` = 2;
