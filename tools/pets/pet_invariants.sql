-- DarkChaos: what must never be true for class pets. Run on acore_chars after a deploy and in the overnight check.
--
-- One row per rule, and `bad` must be 0 in each. Reads only. A pet that moves at this moment can be counted once, so
-- look again before you believe a 1. The bots are found by their account names, so the rule about them needs the name
-- of the account database (acore_logon).

SELECT 'identity row without its pet' AS `rule`, COUNT(*) AS `bad`
FROM `dc_pet_identity` `i`
LEFT JOIN `character_pet` `p` ON `p`.`id` = `i`.`id` AND `p`.`owner` IN (`i`.`owner`, `i`.`owner` + 2000000000)
WHERE `p`.`id` IS NULL
UNION ALL
SELECT 'identity row of another creature', COUNT(*)
FROM `dc_pet_identity` `i`
JOIN `character_pet` `p` ON `p`.`id` = `i`.`id` AND `p`.`owner` = `i`.`owner`
WHERE `p`.`entry` <> `i`.`entry`
UNION ALL
SELECT 'identity row of a bot', COUNT(*)
FROM `dc_pet_identity` `i`
JOIN `characters` `o` ON `o`.`guid` = `i`.`owner`
JOIN `acore_logon`.`account` `a` ON `a`.`id` = `o`.`account`
WHERE `a`.`username` LIKE 'RNDBOT%'
UNION ALL
SELECT 'bond above level 10, or a level without points', COUNT(*)
FROM `dc_pet_identity` WHERE `bond_level` > 10 OR (`bond_level` > 0 AND `bond` = 0)
UNION ALL
SELECT 'more than eight favourites', COUNT(*)
FROM (SELECT `owner` FROM `dc_pet_identity` WHERE `flags` & 1 GROUP BY `owner` HAVING COUNT(*) > 8) `a`
UNION ALL
SELECT 'hunter with two current pets', COUNT(*)
FROM (SELECT `owner` FROM `character_pet` WHERE `PetType` = 1 AND `slot` = 0 GROUP BY `owner` HAVING COUNT(*) > 1) `b`
UNION ALL
SELECT 'two pets in one stable slot', COUNT(*)
FROM (SELECT `owner`, `slot` FROM `character_pet` WHERE `slot` BETWEEN 1 AND 50 GROUP BY `owner`, `slot` HAVING COUNT(*) > 1) `c`
UNION ALL
SELECT 'hunter pet in a slot that does not exist', COUNT(*)
FROM `character_pet` WHERE `PetType` = 1 AND `slot` > 50 AND `slot` <> 100
UNION ALL
SELECT 'hunter pet dismissed next to a current one', COUNT(*)
FROM `character_pet` `d`
JOIN `character_pet` `c` ON `c`.`owner` = `d`.`owner` AND `c`.`slot` = 0 AND `c`.`PetType` = 1
WHERE `d`.`PetType` = 1 AND `d`.`slot` = 100
UNION ALL
-- The direct test of "you do not lose them": in the log, not released, and gone. A deleted character takes its pets along.
SELECT 'pet of a player that is gone without a release', COUNT(*)
FROM (SELECT `pet_id`, MAX(`owner`) AS `owner`, MAX(`event` = 6) AS `released` FROM `dc_pet_log` GROUP BY `pet_id`) `l`
JOIN `characters` `o` ON `o`.`guid` = `l`.`owner` AND `o`.`deleteDate` IS NULL
LEFT JOIN `character_pet` `p` ON `p`.`id` = `l`.`pet_id`
WHERE `p`.`id` IS NULL AND `l`.`released` = 0;
