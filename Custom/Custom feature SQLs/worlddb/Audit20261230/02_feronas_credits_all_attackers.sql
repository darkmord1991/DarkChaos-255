-- Wanted: The Demon Hunter (28217, Felwood on map 750): everybody who fights Feronas Sindweller gets the credit (2026-12-30)
--
-- Feronas does not die, she gives up at 1 % health. Only the one character who had spoken to her got the credit, so everybody else who fought
-- along went away empty and had to start her again, one after the other: on 12-30 at 17:13 CET 227 characters waited for her.
-- Now all characters she is fighting with get it, together with their groups.
-- Can be run again. Works from the next server start. Undo: 02_feronas_credits_all_attackers_revert.sql.

UPDATE `smart_scripts` SET `target_type` = 24, `target_param1` = 0, `comment` = 'Feronas Sindweller - At 0-1% HP - Quest credit to all attackers' WHERE `entryorguid` = 3747923 AND `source_type` = 0 AND `id` = 7 AND `action_type` = 33;
