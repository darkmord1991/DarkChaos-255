-- Gives pets that learned a new rank of Growl rank 9 back, switched on or off as it was.
-- Database: acore_chars, server stopped.

UPDATE IGNORE `pet_spell` SET `spell` = 61676 WHERE `spell` BETWEEN 970001 AND 970007;
DELETE FROM `pet_spell` WHERE `spell` BETWEEN 970001 AND 970007;
