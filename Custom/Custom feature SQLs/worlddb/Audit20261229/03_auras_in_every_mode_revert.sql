-- Takes 03_auras_in_every_mode.sql back.

UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` IN (49292, 49293, 49299, 49303, 39709, 39988, 39995, 48676, 48745, 48746, 50131, 50132, 50133, 49897, 49898, 49899, 49903, 49904, 49905, 50203, 50217, 50231, 49321);
UPDATE `creature_addon` SET `auras` = NULL WHERE `guid` IN (9645121, 9645122);
