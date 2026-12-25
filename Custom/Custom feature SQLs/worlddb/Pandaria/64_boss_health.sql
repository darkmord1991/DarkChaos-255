-- Pandaria: longer boss fights in the nine five-mans, about 40 seconds for five bots; damage stays as it is
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Temple of the Jade Serpent
UPDATE `creature_template` SET `HealthModifier` = 41.6544 WHERE `entry` = 58826 AND `HealthModifier` BETWEEN 10.404 AND 10.424; -- Zao Sunseeker
UPDATE `creature_template` SET `HealthModifier` = 25.548 WHERE `entry` = 59051 AND `HealthModifier` BETWEEN 13.875 AND 13.895; -- Strife
UPDATE `creature_template` SET `HealthModifier` = 25.548 WHERE `entry` = 59726 AND `HealthModifier` BETWEEN 13.875 AND 13.895; -- Peril
UPDATE `creature_template` SET `HealthModifier` = 32.5463 WHERE `entry` = 56439 AND `HealthModifier` BETWEEN 16.680 AND 16.700; -- Sha of Doubt

-- Stormstout Brewery
UPDATE `creature_template` SET `HealthModifier` = 39.4059 WHERE `entry` = 56637 AND `HealthModifier` BETWEEN 22.253 AND 22.273; -- Ook-Ook
UPDATE `creature_template` SET `HealthModifier` = 39.4059 WHERE `entry` = 56717 AND `HealthModifier` BETWEEN 16.687 AND 16.707; -- Hoptallus
UPDATE `creature_template` SET `HealthModifier` = 39.4059 WHERE `entry` = 59479 AND `HealthModifier` BETWEEN 22.253 AND 22.273; -- Yan-Zhu the Uncasked

-- Shado-Pan Monastery
UPDATE `creature_template` SET `HealthModifier` = 21.8308 WHERE `entry` = 56747 AND `HealthModifier` BETWEEN 15.583 AND 15.603; -- Gu Cloudstrike
UPDATE `creature_template` SET `HealthModifier` = 9.3554 WHERE `entry` = 56754 AND `HealthModifier` BETWEEN 6.672 AND 6.692; -- Azure Serpent
UPDATE `creature_template` SET `HealthModifier` = 45.221 WHERE `entry` = 56541 AND `HealthModifier` BETWEEN 19.482 AND 19.502; -- Master Snowdrift
UPDATE `creature_template` SET `HealthModifier` = 43.4667 WHERE `entry` = 56719 AND `HealthModifier` BETWEEN 19.482 AND 19.502; -- Sha of Violence
UPDATE `creature_template` SET `HealthModifier` = 37.09 WHERE `entry` = 56884 AND `HealthModifier` BETWEEN 16.697 AND 16.717; -- Taran Zhu

-- Mogu'shan Palace
UPDATE `creature_template` SET `HealthModifier` = 24.4176 WHERE `entry` = 61442 AND `HealthModifier` BETWEEN 8.352 AND 8.372; -- Kuai the Brute
UPDATE `creature_template` SET `HealthModifier` = 24.4176 WHERE `entry` = 61444 AND `HealthModifier` BETWEEN 8.352 AND 8.372; -- Ming the Cunning
UPDATE `creature_template` SET `HealthModifier` = 24.4176 WHERE `entry` = 61445 AND `HealthModifier` BETWEEN 8.352 AND 8.372; -- Haiyan the Unstoppable
UPDATE `creature_template` SET `HealthModifier` = 35.0104 WHERE `entry` = 61243 AND `HealthModifier` BETWEEN 11.140 AND 11.160; -- Gekkan
UPDATE `creature_template` SET `HealthModifier` = 28.6826 WHERE `entry` = 61398 AND `HealthModifier` BETWEEN 19.502 AND 19.522; -- Xin the Weaponmaster

-- Siege of Niuzao Temple
UPDATE `creature_template` SET `HealthModifier` = 35.7662 WHERE `entry` = 61567 AND `HealthModifier` BETWEEN 16.703 AND 16.723; -- Vizier Jin'bak
UPDATE `creature_template` SET `HealthModifier` = 47.1312 WHERE `entry` = 61634 AND `HealthModifier` BETWEEN 16.703 AND 16.723; -- Commander Vo'jak
UPDATE `creature_template` SET `HealthModifier` = 37.4376 WHERE `entry` = 62205 AND `HealthModifier` BETWEEN 16.703 AND 16.723; -- Wing Leader Ner'onok

-- Gate of the Setting Sun
UPDATE `creature_template` SET `HealthModifier` = 41.2417 WHERE `entry` = 56906 AND `HealthModifier` BETWEEN 11.136 AND 11.156; -- Saboteur Kip'tilak
UPDATE `creature_template` SET `HealthModifier` = 56.1193 WHERE `entry` = 56636 AND `HealthModifier` BETWEEN 20.852 AND 20.872; -- Commander Ri'mok
UPDATE `creature_template` SET `HealthModifier` = 45.6999 WHERE `entry` = 56877 AND `HealthModifier` BETWEEN 27.856 AND 27.876; -- Raigonn

-- Scarlet Halls
UPDATE `creature_template` SET `HealthModifier` = 35.7387 WHERE `entry` = 58632 AND `HealthModifier` BETWEEN 14.637 AND 14.657; -- Armsmaster Harlan
UPDATE `creature_template` SET `HealthModifier` = 39.2392 WHERE `entry` = 59150 AND `HealthModifier` BETWEEN 27.819 AND 27.839; -- Flameweaver Koegler

-- Scarlet Monastery (Pandaria)
UPDATE `creature_template` SET `HealthModifier` = 36.9341 WHERE `entry` = 59789 AND `HealthModifier` BETWEEN 14.646 AND 14.666; -- Thalnos the Soulrender
UPDATE `creature_template` SET `HealthModifier` = 32.2441 WHERE `entry` = 59223 AND `HealthModifier` BETWEEN 14.646 AND 14.666; -- Brother Korloff

-- Scholomance (Pandaria)
UPDATE `creature_template` SET `HealthModifier` = 50.6866 WHERE `entry` = 58633 AND `HealthModifier` BETWEEN 18.288 AND 18.308; -- Instructor Chillheart
UPDATE `creature_template` SET `HealthModifier` = 32.9954 WHERE `entry` = 59184 AND `HealthModifier` BETWEEN 14.655 AND 14.675; -- Jandice Barov
UPDATE `creature_template` SET `HealthModifier` = 44.3022 WHERE `entry` = 59153 AND `HealthModifier` BETWEEN 16.708 AND 16.728; -- Rattlegore
UPDATE `creature_template` SET `HealthModifier` = 25.7454 WHERE `entry` = 59200 AND `HealthModifier` BETWEEN 16.708 AND 16.728; -- Lilian Voss
UPDATE `creature_template` SET `HealthModifier` = 6.436 WHERE `entry` = 58791 AND `HealthModifier` BETWEEN 4.169 AND 4.189; -- Lilian's Soul
UPDATE `creature_template` SET `HealthModifier` = 49.1501 WHERE `entry` = 59080 AND `HealthModifier` BETWEEN 19.494 AND 19.514; -- Darkmaster Gandling

-- Mythic+: seconds the timer gets for the longer fights in a key of level 2; the server multiplies them with the health of the key level.
-- Counted from the health before file 37, because no timer was changed for that file.
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 140 WHERE `map_id` = 960; -- Temple of the Jade Serpent
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 120 WHERE `map_id` = 961; -- Stormstout Brewery
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 160 WHERE `map_id` = 959; -- Shado-Pan Monastery
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 140 WHERE `map_id` = 994; -- Mogu'shan Palace
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 150 WHERE `map_id` = 1011; -- Siege of Niuzao Temple
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 150 WHERE `map_id` = 962; -- Gate of the Setting Sun
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 80 WHERE `map_id` = 1001; -- Scarlet Halls
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 90 WHERE `map_id` = 1004; -- Scarlet Monastery (Pandaria)
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 200 WHERE `map_id` = 1007; -- Scholomance (Pandaria)
