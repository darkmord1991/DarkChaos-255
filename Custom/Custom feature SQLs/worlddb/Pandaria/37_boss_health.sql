-- Pandaria: the bosses of the nine dungeons get 2 times their health
--
-- Measured with groups of five bots on 2026-12-22 and 23, middle values: a boss of the WotLK dungeons lasts 41 seconds,
-- a boss of these nine dungeons 19 (Rattlegore 7, Kip'tilak 9, Thalnos 11). The fights ended before their mechanics
-- came; eight finished runs had two deaths together and no wipe. Damage stays as it is. One row serves normal, heroic
-- and Mythic, so all of them change. The scripts use shares of the health only, no fixed numbers. 41 creatures, the
-- partners in a fight included.
-- Works from the next start of the server. Safe to run twice: a row that has the new value already is left alone.

UPDATE `creature_template` SET `HealthModifier` = 16.6904 WHERE `entry` = 56439 AND `HealthModifier` BETWEEN 8.3447 AND 8.3457; -- Sha of Doubt
UPDATE `creature_template` SET `HealthModifier` = 11.1268 WHERE `entry` = 56448 AND `HealthModifier` BETWEEN 5.5629 AND 5.5639; -- Wise Mari
UPDATE `creature_template` SET `HealthModifier` = 19.4918 WHERE `entry` = 56541 AND `HealthModifier` BETWEEN 9.7454 AND 9.7464; -- Master Snowdrift
UPDATE `creature_template` SET `HealthModifier` = 20.8622 WHERE `entry` = 56589 AND `HealthModifier` BETWEEN 10.4306 AND 10.4316; -- Striker Ga'dok
UPDATE `creature_template` SET `HealthModifier` = 20.8622 WHERE `entry` = 56636 AND `HealthModifier` BETWEEN 10.4306 AND 10.4316; -- Commander Ri'mok
UPDATE `creature_template` SET `HealthModifier` = 22.2632 WHERE `entry` = 56637 AND `HealthModifier` BETWEEN 11.1311 AND 11.1321; -- Ook-Ook
UPDATE `creature_template` SET `HealthModifier` = 16.6974 WHERE `entry` = 56717 AND `HealthModifier` BETWEEN 8.3482 AND 8.3492; -- Hoptallus
UPDATE `creature_template` SET `HealthModifier` = 19.4918 WHERE `entry` = 56719 AND `HealthModifier` BETWEEN 9.7454 AND 9.7464; -- Sha of Violence
UPDATE `creature_template` SET `HealthModifier` = 13.9086 WHERE `entry` = 56732 AND `HealthModifier` BETWEEN 6.9538 AND 6.9548; -- Liu Flameheart
UPDATE `creature_template` SET `HealthModifier` = 15.5934 WHERE `entry` = 56747 AND `HealthModifier` BETWEEN 7.7962 AND 7.7972; -- Gu Cloudstrike
UPDATE `creature_template` SET `HealthModifier` = 6.6824 WHERE `entry` = 56754 AND `HealthModifier` BETWEEN 3.3407 AND 3.3417; -- Azure Serpent
UPDATE `creature_template` SET `HealthModifier` = 13.9086 WHERE `entry` = 56762 AND `HealthModifier` BETWEEN 6.9538 AND 6.9548; -- Yu'lon
UPDATE `creature_template` SET `HealthModifier` = 27.8658 WHERE `entry` = 56877 AND `HealthModifier` BETWEEN 13.9324 AND 13.9334; -- Raigonn
UPDATE `creature_template` SET `HealthModifier` = 16.7072 WHERE `entry` = 56884 AND `HealthModifier` BETWEEN 8.3531 AND 8.3541; -- Taran Zhu
UPDATE `creature_template` SET `HealthModifier` = 11.1464 WHERE `entry` = 56906 AND `HealthModifier` BETWEEN 5.5727 AND 5.5737; -- Saboteur Kip'tilak
UPDATE `creature_template` SET `HealthModifier` = 14.6470 WHERE `entry` = 58632 AND `HealthModifier` BETWEEN 7.3230 AND 7.3240; -- Armsmaster Harlan
UPDATE `creature_template` SET `HealthModifier` = 18.2984 WHERE `entry` = 58633 AND `HealthModifier` BETWEEN 9.1487 AND 9.1497; -- Instructor Chillheart
UPDATE `creature_template` SET `HealthModifier` = 4.1792 WHERE `entry` = 58791 AND `HealthModifier` BETWEEN 2.0891 AND 2.0901; -- Lilian's Soul
UPDATE `creature_template` SET `HealthModifier` = 10.4136 WHERE `entry` = 58826 AND `HealthModifier` BETWEEN 5.2063 AND 5.2073; -- Zao Sunseeker
UPDATE `creature_template` SET `HealthModifier` = 13.8848 WHERE `entry` = 59051 AND `HealthModifier` BETWEEN 6.9419 AND 6.9429; -- Strife
UPDATE `creature_template` SET `HealthModifier` = 19.5040 WHERE `entry` = 59080 AND `HealthModifier` BETWEEN 9.7515 AND 9.7525; -- Darkmaster Gandling
UPDATE `creature_template` SET `HealthModifier` = 27.8292 WHERE `entry` = 59150 AND `HealthModifier` BETWEEN 13.9141 AND 13.9151; -- Flameweaver Koegler
UPDATE `creature_template` SET `HealthModifier` = 16.7178 WHERE `entry` = 59153 AND `HealthModifier` BETWEEN 8.3584 AND 8.3594; -- Rattlegore
UPDATE `creature_template` SET `HealthModifier` = 14.6646 WHERE `entry` = 59184 AND `HealthModifier` BETWEEN 7.3318 AND 7.3328; -- Jandice Barov
UPDATE `creature_template` SET `HealthModifier` = 16.7178 WHERE `entry` = 59200 AND `HealthModifier` BETWEEN 8.3584 AND 8.3594; -- Lilian Voss
UPDATE `creature_template` SET `HealthModifier` = 14.6564 WHERE `entry` = 59223 AND `HealthModifier` BETWEEN 7.3277 AND 7.3287; -- Brother Korloff
UPDATE `creature_template` SET `HealthModifier` = 16.6974 WHERE `entry` = 59303 AND `HealthModifier` BETWEEN 8.3482 AND 8.3492; -- Houndmaster Braun
UPDATE `creature_template` SET `HealthModifier` = 22.2632 WHERE `entry` = 59479 AND `HealthModifier` BETWEEN 11.1311 AND 11.1321; -- Yan-Zhu the Uncasked
UPDATE `creature_template` SET `HealthModifier` = 13.8848 WHERE `entry` = 59726 AND `HealthModifier` BETWEEN 6.9419 AND 6.9429; -- Peril
UPDATE `creature_template` SET `HealthModifier` = 14.6564 WHERE `entry` = 59789 AND `HealthModifier` BETWEEN 7.3277 AND 7.3287; -- Thalnos the Soulrender
UPDATE `creature_template` SET `HealthModifier` = 7.3282 WHERE `entry` = 60040 AND `HealthModifier` BETWEEN 3.6636 AND 3.6646; -- Commander Durand
UPDATE `creature_template` SET `HealthModifier` = 11.1498 WHERE `entry` = 61243 AND `HealthModifier` BETWEEN 5.5744 AND 5.5754; -- Gekkan
UPDATE `creature_template` SET `HealthModifier` = 19.5120 WHERE `entry` = 61398 AND `HealthModifier` BETWEEN 9.7555 AND 9.7565; -- Xin the Weaponmaster
UPDATE `creature_template` SET `HealthModifier` = 8.3622 WHERE `entry` = 61442 AND `HealthModifier` BETWEEN 4.1806 AND 4.1816; -- Kuai the Brute
UPDATE `creature_template` SET `HealthModifier` = 8.3622 WHERE `entry` = 61444 AND `HealthModifier` BETWEEN 4.1806 AND 4.1816; -- Ming the Cunning
UPDATE `creature_template` SET `HealthModifier` = 8.3622 WHERE `entry` = 61445 AND `HealthModifier` BETWEEN 4.1806 AND 4.1816; -- Haiyan the Unstoppable
UPDATE `creature_template` SET `HealthModifier` = 36.2118 WHERE `entry` = 61485 AND `HealthModifier` BETWEEN 18.1054 AND 18.1064; -- General Pa'valak
UPDATE `creature_template` SET `HealthModifier` = 16.7132 WHERE `entry` = 61567 AND `HealthModifier` BETWEEN 8.3561 AND 8.3571; -- Vizier Jin'bak
UPDATE `creature_template` SET `HealthModifier` = 16.7132 WHERE `entry` = 61634 AND `HealthModifier` BETWEEN 8.3561 AND 8.3571; -- Commander Vo'jak
UPDATE `creature_template` SET `HealthModifier` = 16.7132 WHERE `entry` = 62205 AND `HealthModifier` BETWEEN 8.3561 AND 8.3571; -- Wing Leader Ner'onok
UPDATE `creature_template` SET `HealthModifier` = 9.5266 WHERE `entry` = 2303977 AND `HealthModifier` BETWEEN 4.7628 AND 4.7638; -- High Inquisitor Whitemane
