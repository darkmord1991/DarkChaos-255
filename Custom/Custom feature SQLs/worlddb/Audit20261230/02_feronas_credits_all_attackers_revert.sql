-- Takes 02_feronas_credits_all_attackers.sql back: only the character who spoke to Feronas gets the credit.

UPDATE `smart_scripts` SET `target_type` = 12, `target_param1` = 1, `comment` = 'Feronas Sindweller - At 0-1% HP - Quest credit to stored invoker' WHERE `entryorguid` = 3747923 AND `source_type` = 0 AND `id` = 7 AND `action_type` = 33;
