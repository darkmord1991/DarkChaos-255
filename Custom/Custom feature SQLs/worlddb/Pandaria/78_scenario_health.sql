-- Pandaria: health of the enemies in the first four scenarios (Arena of Annihilation, A Brewing Storm, Greenstone Village,
-- Unga Ingoo) for today's strength at level 230. The balance pass of 12-25/26 left instances out: on 12-31 one level 230
-- bot alone beat the arena's fighters in 7 to 20 seconds each. Now a boss lasts about 45 to 60 seconds against one player.
-- Only HealthModifier changes (37 creatures), damage stays. The scenario gives one player 45 %, two 75 %, three 100 % of it.
-- Every line changes a row only while it has the old value: a second run does nothing. Takes effect at the next start.
-- After a new run of a scenario's 03_creature_templates.sql run this file again. Undo: 78_scenario_health_revert.sql.

-- Arena of Annihilation: Scar-Shell, Jol'Grum, Little Liuyang, Chagan Firehoof, Batu, Cloudbender Kobo, Maki Waterblade, Satay Byu, Flamecoaxing Spirit
UPDATE `creature_template` SET `HealthModifier` = 22.0050 WHERE `entry` = 63311 AND `HealthModifier` BETWEEN 4.4008 AND 4.4012;
UPDATE `creature_template` SET `HealthModifier` = 23.8386 WHERE `entry` = 63312 AND `HealthModifier` BETWEEN 4.9509 AND 4.9513;
UPDATE `creature_template` SET `HealthModifier` = 27.4569 WHERE `entry` = 63313 AND `HealthModifier` BETWEEN 6.1776 AND 6.1780;
UPDATE `creature_template` SET `HealthModifier` = 22.7383 WHERE `entry` = 63318 AND `HealthModifier` BETWEEN 4.7675 AND 4.7679;
UPDATE `creature_template` SET `HealthModifier` = 5.5010 WHERE `entry` = 63872 AND `HealthModifier` BETWEEN 1.1000 AND 1.1004;
UPDATE `creature_template` SET `HealthModifier` = 27.5075 WHERE `entry` = 63316 AND `HealthModifier` BETWEEN 5.5013 AND 5.5017;
UPDATE `creature_template` SET `HealthModifier` = 27.5075 WHERE `entry` = 64280 AND `HealthModifier` BETWEEN 5.5013 AND 5.5017;
UPDATE `creature_template` SET `HealthModifier` = 27.5075 WHERE `entry` = 64281 AND `HealthModifier` BETWEEN 5.5013 AND 5.5017;
UPDATE `creature_template` SET `HealthModifier` = 1.1441 WHERE `entry` = 63539 AND `HealthModifier` BETWEEN 0.3659 AND 0.3663;

-- A Brewing Storm: Viletongue Raider, Viletongue Skirmisher, Viletongue Decimator, Borokhula the Destroyer
UPDATE `creature_template` SET `HealthModifier` = 1.2835 WHERE `entry` = 58737 AND `HealthModifier` BETWEEN 0.3665 AND 0.3669;
UPDATE `creature_template` SET `HealthModifier` = 1.1002 WHERE `entry` = 58738 AND `HealthModifier` BETWEEN 0.2932 AND 0.2936;
UPDATE `creature_template` SET `HealthModifier` = 8.0683 WHERE `entry` = 71353 AND `HealthModifier` BETWEEN 1.2834 AND 1.2838;
UPDATE `creature_template` SET `HealthModifier` = 27.5075 WHERE `entry` = 58739 AND `HealthModifier` BETWEEN 5.5013 AND 5.5017;

-- Greenstone Village: Sassy Seedling, Wily Woodling, Greenstone Terror, Belligerent Blossom, Cursed Jade, Cursed Brew, Jade Destroyer, Beast of Jade, Vengeful Hui, Bloodthirsty Prowler
UPDATE `creature_template` SET `HealthModifier` = 0.1467 WHERE `entry` = 61157 AND `HealthModifier` BETWEEN 0.0438 AND 0.0442;
UPDATE `creature_template` SET `HealthModifier` = 0.9168 WHERE `entry` = 61155 AND `HealthModifier` BETWEEN 0.2565 AND 0.2569;
UPDATE `creature_template` SET `HealthModifier` = 1.2837 WHERE `entry` = 61159 AND `HealthModifier` BETWEEN 0.3299 AND 0.3303;
UPDATE `creature_template` SET `HealthModifier` = 0.9168 WHERE `entry` = 61183 AND `HealthModifier` BETWEEN 0.2565 AND 0.2569;
UPDATE `creature_template` SET `HealthModifier` = 8.0685 WHERE `entry` = 61174 AND `HealthModifier` BETWEEN 1.4668 AND 1.4672;
UPDATE `creature_template` SET `HealthModifier` = 10.2690 WHERE `entry` = 62637 AND `HealthModifier` BETWEEN 2.2003 AND 2.2007;
UPDATE `creature_template` SET `HealthModifier` = 16.5038 WHERE `entry` = 62619 AND `HealthModifier` BETWEEN 3.6673 AND 3.6677;
UPDATE `creature_template` SET `HealthModifier` = 16.5038 WHERE `entry` = 66772 AND `HealthModifier` BETWEEN 3.6673 AND 3.6677;
UPDATE `creature_template` SET `HealthModifier` = 27.5073 WHERE `entry` = 61156 AND `HealthModifier` BETWEEN 5.1345 AND 5.1349;
UPDATE `creature_template` SET `HealthModifier` = 0.9169 WHERE `entry` = 870850 AND `HealthModifier` BETWEEN 0.2932 AND 0.2936;

-- Unga Ingoo: Unga Spearscamp, Unga Bird-Haver, Trained Jungle Lory, Gagoon, Oku-Oku, Unga Totemchipper, Unga Nibstabber, Unga Beachbummer, Unga Hozekateer, Unga Scallywag, Jungle Brewstealer, Ookie, Chihozen Binono, Captain Ook
UPDATE `creature_template` SET `HealthModifier` = 1.8337 WHERE `entry` = 62474 AND `HealthModifier` BETWEEN 0.5866 AND 0.5870;
UPDATE `creature_template` SET `HealthModifier` = 8.0685 WHERE `entry` = 62475 AND `HealthModifier` BETWEEN 2.2003 AND 2.2007;
UPDATE `creature_template` SET `HealthModifier` = 0.1467 WHERE `entry` = 62476 AND `HealthModifier` BETWEEN 0.0438 AND 0.0442;
UPDATE `creature_template` SET `HealthModifier` = 6.6015 WHERE `entry` = 62485 AND `HealthModifier` BETWEEN 1.4668 AND 1.4672;
UPDATE `creature_template` SET `HealthModifier` = 6.6015 WHERE `entry` = 62486 AND `HealthModifier` BETWEEN 1.4668 AND 1.4672;
UPDATE `creature_template` SET `HealthModifier` = 1.1003 WHERE `entry` = 62492 AND `HealthModifier` BETWEEN 0.3299 AND 0.3303;
UPDATE `creature_template` SET `HealthModifier` = 1.1002 WHERE `entry` = 62494 AND `HealthModifier` BETWEEN 0.2932 AND 0.2936;
UPDATE `creature_template` SET `HealthModifier` = 0.3667 WHERE `entry` = 62499 AND `HealthModifier` BETWEEN 0.1098 AND 0.1102;
UPDATE `creature_template` SET `HealthModifier` = 1.2835 WHERE `entry` = 63256 AND `HealthModifier` BETWEEN 0.3665 AND 0.3669;
UPDATE `creature_template` SET `HealthModifier` = 0.9168 WHERE `entry` = 62590 AND `HealthModifier` BETWEEN 0.2565 AND 0.2569;
UPDATE `creature_template` SET `HealthModifier` = 1.1003 WHERE `entry` = 67027 AND `HealthModifier` BETWEEN 0.3299 AND 0.3303;
UPDATE `creature_template` SET `HealthModifier` = 10.2690 WHERE `entry` = 62468 AND `HealthModifier` BETWEEN 2.2003 AND 2.2007;
UPDATE `creature_template` SET `HealthModifier` = 10.2690 WHERE `entry` = 62498 AND `HealthModifier` BETWEEN 2.2003 AND 2.2007;
UPDATE `creature_template` SET `HealthModifier` = 27.5073 WHERE `entry` = 62465 AND `HealthModifier` BETWEEN 5.1345 AND 5.1349;
