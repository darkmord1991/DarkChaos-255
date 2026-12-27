-- DarkChaos: parks the pets in the stable slots 5-50, before an older worldserver build starts
--
-- A build from before the 50-slot stable knows four slots. It takes every other pet of a hunter for "not in a slot" and
-- deletes it the first time the hunter's active pet is saved. This gives those pets to the owner number
-- owner + 2000000000, where an old build neither loads nor deletes them. Pet number, name, talents and spells stay.
-- unpark_stable.sql gives them back.
--
-- It takes the dismissed pets (slot 100) of a hunter along when there is another pet they stand beside, because the older
-- build keeps only one.
--
-- Run it on acore_chars after the server has stopped and before the older build starts. Running it again changes
-- nothing. The last query shows how many pets are parked. While pets are parked, do not start a server with
-- AiPlayerbot.DeleteRandomBotAccounts = 1: that deletes every pet without a character.

UPDATE `character_pet` SET `owner` = `owner` + 2000000000 WHERE `PetType` = 1 AND `slot` BETWEEN 5 AND 50 AND `owner` < 2000000000;
UPDATE `character_pet` `p`
JOIN `character_pet` `other` ON `other`.`owner` = `p`.`owner` AND `other`.`PetType` = 1
  AND (`other`.`slot` = 0 OR (`other`.`slot` = 100 AND `other`.`id` > `p`.`id`))
SET `p`.`owner` = `p`.`owner` + 2000000000
WHERE `p`.`PetType` = 1 AND `p`.`slot` = 100 AND `p`.`owner` < 2000000000;
SELECT COUNT(*) AS `parked_pets` FROM `character_pet` WHERE `owner` > 2000000000;
