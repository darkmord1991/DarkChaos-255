-- Jade Forest: three sparring partners summon their opponents again (Bold Karasshi, Rivett Clutchpop, Amber Kearnen).
-- Their "Summon Creature" lines had the value 2 for "attack the invoker". The server only accepts 0 or 1 there and skipped the lines
-- at the start of 13:24 on 2026-12-22. 1 does the same here: the opponent attacks the player who chose the gossip option.
-- Takes effect with the next restart. Undo: 16_summon_attack_revert.sql

UPDATE `smart_scripts` SET `action_param4` = 1
  WHERE `source_type` = 0 AND `entryorguid` = 56222 AND `id` = 1 AND `action_type` = 12 AND `action_param1` = 59572 AND `action_param4` = 2;

UPDATE `smart_scripts` SET `action_param4` = 1
  WHERE `source_type` = 0 AND `entryorguid` = 56525 AND `id` IN (1, 2, 3) AND `action_type` = 12 AND `action_param1` = 59572
    AND `action_param4` = 2;

UPDATE `smart_scripts` SET `action_param4` = 1
  WHERE `source_type` = 0 AND `entryorguid` = 59563 AND `id` = 1 AND `action_type` = 12 AND `action_param1` = 59562 AND `action_param4` = 2;
