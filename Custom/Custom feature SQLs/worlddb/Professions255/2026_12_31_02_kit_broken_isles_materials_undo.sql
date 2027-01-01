-- Takes 2026_12_31_02_kit_broken_isles_materials.sql back.
-- For the database acore_world.

DELETE FROM `dc_profession_band_material` WHERE (`skill`, `slot`, `min_skill`) IN ((186, 1, 950), (186, 2, 950), (182, 1, 950), (182, 2, 950), (393, 1, 946), (393, 2, 946));
UPDATE `dc_profession_band_material` SET `max_skill` = 999 WHERE `skill` IN (182, 186) AND `min_skill` = 850;
UPDATE `dc_profession_band_material` SET `max_skill` = 999 WHERE `skill` = 393 AND `min_skill` = 826;

UPDATE `item_template` SET `description` = 'Kit accessory, works from your bags: on ore that is not grey, Sorcerous Earth (Draenor, 20%), Infernal Brimstone (Legion, 10%) or Tidalcore (Kul Tiran, 4%); on older ore that is not grey, 20% chance of a Mote of Harmony.' WHERE `entry` = 380171;
UPDATE `item_template` SET `description` = 'Kit accessory, works from your bags: 20% chance to find the zone''s rare material when mining ore that is not grey. Where a zone has none, such ore may give Primal Spirit (Draenor, 5%), Blood of Sargeras (Legion, 5%) or Expulsom (Kul Tiran, 3%).' WHERE `entry` = 380172;
UPDATE `item_template` SET `description` = 'Kit accessory, works from your bags: on herbs that are not grey, Sorcerous Water (Draenor, 20%), Felwort (Legion, 5%) or Anchor Weed (Kul Tiran, 5%); on older herbs that are not grey, 20% chance of a Mote of Harmony.' WHERE `entry` = 380174;
UPDATE `item_template` SET `description` = 'Kit accessory, works from your bags: 20% chance to find the zone''s rare material when gathering herbs that are not grey. Where a zone has none, such herbs may give Primal Spirit (Draenor, 5%), Blood of Sargeras (Legion, 5%) or Expulsom (Kul Tiran, 3%).' WHERE `entry` = 380175;
UPDATE `item_template` SET `description` = 'Kit accessory, works from your bags: from beasts that are not grey, Sumptuous Fur (Draenor, 10%), Felhide (Legion, 4%) or Tempest Hide (Kul Tiran, 4%); from older beasts that are not grey, 4% chance of a Magnificent Hide.' WHERE `entry` = 380177;
UPDATE `item_template` SET `description` = 'Kit accessory, works from your bags: 20% chance to find the zone''s rare material when skinning beasts that are not grey. Where a zone has none, such beasts may give Primal Spirit (Draenor, 5%), Blood of Sargeras (Legion, 5%) or Expulsom (Kul Tiran, 3%).' WHERE `entry` = 380178;
