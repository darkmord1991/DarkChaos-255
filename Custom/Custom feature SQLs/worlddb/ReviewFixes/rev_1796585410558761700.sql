-- Wailing Caverns: Disciple of Naralex (3678) started his escort (action 53) on the action invoker (target_type 7),
-- so the player who talked to him became the escort target and he despawned once no group member was in range;
-- Mutanus the Devourer could then never be summoned. With himself as target no player is stored and he walks the
-- path alone.
-- Port of CoA 6a49bbda59 (its second row, id 39, does not exist here).
UPDATE `smart_scripts` SET `target_type` = 1
WHERE `entryorguid` = 3678 AND `source_type` = 0 AND `id` = 3 AND `action_type` = 53 AND `target_type` = 7;
