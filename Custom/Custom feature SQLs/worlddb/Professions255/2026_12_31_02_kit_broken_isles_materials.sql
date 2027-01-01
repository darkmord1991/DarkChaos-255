-- The gathering accessories of the profession kit (tier 4) give Broken Isles materials on Broken Isles nodes.
-- Until now ore and herbs of skill 950-999 gave Kul Tiran materials, and from 1000 up the first accessory gave Motes
-- of Harmony and the second one nothing. New: Nightsteel Ore 5%, Duskshade 10%, Heavy Scarred Hide 4%; the second
-- accessory gives an Orboreal Shard at 3%. Ore and herbs switch at skill 950, beasts at 946 (level 233 and up; the
-- beasts of Pandaria end at 232). The texts of the six accessories name the new materials.
-- For the database acore_world. Can be run again. Loads at the next server start.
-- Undo: 2026_12_31_02_kit_broken_isles_materials_undo.sql.

UPDATE `dc_profession_band_material` SET `max_skill` = 949 WHERE `skill` IN (182, 186) AND `min_skill` = 850;
UPDATE `dc_profession_band_material` SET `max_skill` = 945 WHERE `skill` = 393 AND `min_skill` = 826;

DELETE FROM `dc_profession_band_material` WHERE (`skill`, `slot`, `min_skill`) IN ((186, 1, 950), (186, 2, 950), (182, 1, 950), (182, 2, 950), (393, 1, 946), (393, 2, 946));
INSERT INTO `dc_profession_band_material` (`skill`, `slot`, `min_skill`, `max_skill`, `item`, `chance`, `comment`) VALUES
(186, 1, 950, 1099, 171833, 5, 'Mining Broken Isles: Nightsteel Ore'),
(186, 2, 950, 1099, 178787, 3, 'Mining Broken Isles: Orboreal Shard'),
(182, 1, 950, 1099, 171315, 10, 'Herbalism Broken Isles: Duskshade'),
(182, 2, 950, 1099, 178787, 3, 'Herbalism Broken Isles: Orboreal Shard'),
(393, 1, 946, 1099, 172097, 4, 'Skinning Broken Isles: Heavy Scarred Hide'),
(393, 2, 946, 1099, 178787, 3, 'Skinning Broken Isles: Orboreal Shard');

UPDATE `item_template` SET `description` = 'Kit accessory, works from your bags: ore that is not grey may give Sorcerous Earth (Draenor, 20%), Infernal Brimstone (Legion, 10%), Tidalcore (Kul Tiran, 4%) or Nightsteel Ore (Broken Isles, 5%); older ore, 20% chance of a Mote of Harmony.' WHERE `entry` = 380171;
UPDATE `item_template` SET `description` = 'Kit accessory, works from your bags: 20% chance to find the zone''s rare material in ore that is not grey. In other zones Primal Spirit (Draenor, 5%), Blood of Sargeras (Legion, 5%), Expulsom (Kul Tiran, 3%) or Orboreal Shard (Broken Isles, 3%).' WHERE `entry` = 380172;
UPDATE `item_template` SET `description` = 'Kit accessory, works from your bags: herbs that are not grey may give Sorcerous Water (Draenor, 20%), Felwort (Legion, 5%), Anchor Weed (Kul Tiran, 5%) or Duskshade (Broken Isles, 10%); older herbs, 20% chance of a Mote of Harmony.' WHERE `entry` = 380174;
UPDATE `item_template` SET `description` = 'Kit accessory, works from your bags: 20% chance to find the zone''s rare material with herbs that are not grey. In other zones Primal Spirit (Draenor, 5%), Blood of Sargeras (Legion, 5%), Expulsom (Kul Tiran, 3%) or Orboreal Shard (Broken Isles, 3%).' WHERE `entry` = 380175;
UPDATE `item_template` SET `description` = 'Kit accessory, works from your bags: beasts that are not grey may give Sumptuous Fur (Draenor, 10%), Felhide (Legion, 4%), Tempest Hide (Kul Tiran, 4%) or Heavy Scarred Hide (Broken Isles, 4%); older beasts, 4% chance of a Magnificent Hide.' WHERE `entry` = 380177;
UPDATE `item_template` SET `description` = 'Kit accessory, works from your bags: 20% chance to find the zone''s rare material on beasts that are not grey. In other zones Primal Spirit (Draenor, 5%), Blood of Sargeras (Legion, 5%), Expulsom (Kul Tiran, 3%) or Orboreal Shard (Broken Isles, 3%).' WHERE `entry` = 380178;
