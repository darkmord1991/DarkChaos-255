-- Way back of 06_fallen_kingdom_dungeons.sql.
DELETE FROM `dc_teleporter` WHERE `id` IN (812, 813);
UPDATE `dc_teleporter` SET `name` = 'Shadowfang Keep (Cataclysm) (80+)' WHERE `id` = 808 AND `map` = 825;
UPDATE `dc_teleporter` SET `name` = 'Stratholme (DC) (45+)' WHERE `id` = 809 AND `map` = 821;
UPDATE `dc_teleporter` SET `name` = 'Scholomance (DC) (45+)' WHERE `id` = 810 AND `map` = 822;
