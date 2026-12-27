-- DB update for acore_chars: take the ItemQuality challenge off the random bots (accounts RNDBOT%)
-- Run it with the worldserver stopped: online characters write their settings back. A second run changes nothing.
--
-- The challenge allows only white and grey gear, so these bots end up naked after a level change.
-- 166 bots had it on 2026-12-23. Characters of players are not touched.

-- The fourth value of the list is the ItemQuality switch.
UPDATE `character_settings` `s`
  JOIN `characters` `c` ON `c`.`guid` = `s`.`guid`
  JOIN `acore_logon`.`account` `a` ON `a`.`id` = `c`.`account`
  SET `s`.`data` =
    CONCAT(SUBSTRING_INDEX(`s`.`data`, ' ', 3), ' 0', SUBSTRING(`s`.`data`, CHAR_LENGTH(SUBSTRING_INDEX(`s`.`data`, ' ', 4)) + 1))
  WHERE `s`.`source` = 'mod-challenge-modes'
    AND SUBSTRING_INDEX(SUBSTRING_INDEX(`s`.`data`, ' ', 4), ' ', -1) = '1'
    AND `a`.`username` LIKE 'RNDBOT%';

-- The same switch in the tracking table (flag 8).
UPDATE `dc_character_challenge_modes` `m`
  JOIN `characters` `c` ON `c`.`guid` = `m`.`guid`
  JOIN `acore_logon`.`account` `a` ON `a`.`id` = `c`.`account`
  SET `m`.`active_modes` = `m`.`active_modes` & ~8
  WHERE (`m`.`active_modes` & 8) <> 0
    AND `a`.`username` LIKE 'RNDBOT%';
