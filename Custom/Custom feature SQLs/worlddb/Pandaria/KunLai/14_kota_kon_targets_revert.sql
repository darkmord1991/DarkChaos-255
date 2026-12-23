-- Kun-Lai Summit: takes 13_kota_kon_targets.sql back; Kun-Lai's 02-09 have no conditions for these spells

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (117632, 117677);
