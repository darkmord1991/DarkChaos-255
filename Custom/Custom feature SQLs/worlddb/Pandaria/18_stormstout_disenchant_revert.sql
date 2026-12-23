-- Stormstout Brewery: the boss gear on the common disenchanting rule: revert
-- Every other item of required level 200 and up gives the Kul Tiran materials (pandaria_band.DISENCHANT); these 12
-- (required level 200) were written with the Legion ones. Undo: 18_stormstout_disenchant.sql
UPDATE `item_template` SET `DisenchantID` = 3621, `RequiredDisenchantSkill` = 750 WHERE `entry` IN (80892, 80893, 80894, 80895, 80896, 80897, 80898, 80899, 80900, 80901, 80902, 80903) AND `DisenchantID` = 3624;
