-- Undo of 64_boss_health.sql
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Temple of the Jade Serpent
UPDATE `creature_template` SET `HealthModifier` = 10.4136 WHERE `entry` = 58826 AND `HealthModifier` BETWEEN 41.644 AND 41.664; -- Zao Sunseeker
UPDATE `creature_template` SET `HealthModifier` = 13.8848 WHERE `entry` = 59051 AND `HealthModifier` BETWEEN 25.538 AND 25.558; -- Strife
UPDATE `creature_template` SET `HealthModifier` = 13.8848 WHERE `entry` = 59726 AND `HealthModifier` BETWEEN 25.538 AND 25.558; -- Peril
UPDATE `creature_template` SET `HealthModifier` = 16.6903992 WHERE `entry` = 56439 AND `HealthModifier` BETWEEN 32.536 AND 32.556; -- Sha of Doubt

-- Stormstout Brewery
UPDATE `creature_template` SET `HealthModifier` = 22.2632008 WHERE `entry` = 56637 AND `HealthModifier` BETWEEN 39.396 AND 39.416; -- Ook-Ook
UPDATE `creature_template` SET `HealthModifier` = 16.6973991 WHERE `entry` = 56717 AND `HealthModifier` BETWEEN 39.396 AND 39.416; -- Hoptallus
UPDATE `creature_template` SET `HealthModifier` = 22.2632008 WHERE `entry` = 59479 AND `HealthModifier` BETWEEN 39.396 AND 39.416; -- Yan-Zhu the Uncasked

-- Shado-Pan Monastery
UPDATE `creature_template` SET `HealthModifier` = 15.5934 WHERE `entry` = 56747 AND `HealthModifier` BETWEEN 21.821 AND 21.841; -- Gu Cloudstrike
UPDATE `creature_template` SET `HealthModifier` = 6.68240023 WHERE `entry` = 56754 AND `HealthModifier` BETWEEN 9.345 AND 9.365; -- Azure Serpent
UPDATE `creature_template` SET `HealthModifier` = 19.4918003 WHERE `entry` = 56541 AND `HealthModifier` BETWEEN 45.211 AND 45.231; -- Master Snowdrift
UPDATE `creature_template` SET `HealthModifier` = 19.4918003 WHERE `entry` = 56719 AND `HealthModifier` BETWEEN 43.457 AND 43.477; -- Sha of Violence
UPDATE `creature_template` SET `HealthModifier` = 16.7071991 WHERE `entry` = 56884 AND `HealthModifier` BETWEEN 37.080 AND 37.100; -- Taran Zhu

-- Mogu'shan Palace
UPDATE `creature_template` SET `HealthModifier` = 8.36219978 WHERE `entry` = 61442 AND `HealthModifier` BETWEEN 24.408 AND 24.428; -- Kuai the Brute
UPDATE `creature_template` SET `HealthModifier` = 8.36219978 WHERE `entry` = 61444 AND `HealthModifier` BETWEEN 24.408 AND 24.428; -- Ming the Cunning
UPDATE `creature_template` SET `HealthModifier` = 8.36219978 WHERE `entry` = 61445 AND `HealthModifier` BETWEEN 24.408 AND 24.428; -- Haiyan the Unstoppable
UPDATE `creature_template` SET `HealthModifier` = 11.1498003 WHERE `entry` = 61243 AND `HealthModifier` BETWEEN 35.000 AND 35.020; -- Gekkan
UPDATE `creature_template` SET `HealthModifier` = 19.5119991 WHERE `entry` = 61398 AND `HealthModifier` BETWEEN 28.673 AND 28.693; -- Xin the Weaponmaster

-- Siege of Niuzao Temple
UPDATE `creature_template` SET `HealthModifier` = 16.7131996 WHERE `entry` = 61567 AND `HealthModifier` BETWEEN 35.756 AND 35.776; -- Vizier Jin'bak
UPDATE `creature_template` SET `HealthModifier` = 16.7131996 WHERE `entry` = 61634 AND `HealthModifier` BETWEEN 47.121 AND 47.141; -- Commander Vo'jak
UPDATE `creature_template` SET `HealthModifier` = 16.7131996 WHERE `entry` = 62205 AND `HealthModifier` BETWEEN 37.428 AND 37.448; -- Wing Leader Ner'onok

-- Gate of the Setting Sun
UPDATE `creature_template` SET `HealthModifier` = 11.1464005 WHERE `entry` = 56906 AND `HealthModifier` BETWEEN 41.232 AND 41.252; -- Saboteur Kip'tilak
UPDATE `creature_template` SET `HealthModifier` = 20.8621998 WHERE `entry` = 56636 AND `HealthModifier` BETWEEN 56.109 AND 56.129; -- Commander Ri'mok
UPDATE `creature_template` SET `HealthModifier` = 27.8658009 WHERE `entry` = 56877 AND `HealthModifier` BETWEEN 45.690 AND 45.710; -- Raigonn

-- Scarlet Halls
UPDATE `creature_template` SET `HealthModifier` = 14.6470003 WHERE `entry` = 58632 AND `HealthModifier` BETWEEN 35.729 AND 35.749; -- Armsmaster Harlan
UPDATE `creature_template` SET `HealthModifier` = 27.8292007 WHERE `entry` = 59150 AND `HealthModifier` BETWEEN 39.229 AND 39.249; -- Flameweaver Koegler

-- Scarlet Monastery (Pandaria)
UPDATE `creature_template` SET `HealthModifier` = 14.6563997 WHERE `entry` = 59789 AND `HealthModifier` BETWEEN 36.924 AND 36.944; -- Thalnos the Soulrender
UPDATE `creature_template` SET `HealthModifier` = 14.6563997 WHERE `entry` = 59223 AND `HealthModifier` BETWEEN 32.234 AND 32.254; -- Brother Korloff

-- Scholomance (Pandaria)
UPDATE `creature_template` SET `HealthModifier` = 18.2984009 WHERE `entry` = 58633 AND `HealthModifier` BETWEEN 50.677 AND 50.697; -- Instructor Chillheart
UPDATE `creature_template` SET `HealthModifier` = 14.6646004 WHERE `entry` = 59184 AND `HealthModifier` BETWEEN 32.985 AND 33.005; -- Jandice Barov
UPDATE `creature_template` SET `HealthModifier` = 16.7178001 WHERE `entry` = 59153 AND `HealthModifier` BETWEEN 44.292 AND 44.312; -- Rattlegore
UPDATE `creature_template` SET `HealthModifier` = 16.7178001 WHERE `entry` = 59200 AND `HealthModifier` BETWEEN 25.735 AND 25.755; -- Lilian Voss
UPDATE `creature_template` SET `HealthModifier` = 4.17920017 WHERE `entry` = 58791 AND `HealthModifier` BETWEEN 6.426 AND 6.446; -- Lilian's Soul
UPDATE `creature_template` SET `HealthModifier` = 19.5039997 WHERE `entry` = 59080 AND `HealthModifier` BETWEEN 49.140 AND 49.160; -- Darkmaster Gandling

-- Mythic+: the timers without the extra seconds
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 0 WHERE `map_id` IN (959, 960, 961, 962, 994, 1001, 1004, 1007, 1011);
