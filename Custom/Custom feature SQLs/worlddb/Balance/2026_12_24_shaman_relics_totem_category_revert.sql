-- Way back of 2026_12_24_shaman_relics_totem_category.sql: the seven relics without a totem category, as before.
UPDATE `item_template` SET `TotemCategory` = 0
WHERE `entry` IN (400836, 400851, 400866, 400881, 410201, 55852, 56372) AND `TotemCategory` = 21;
