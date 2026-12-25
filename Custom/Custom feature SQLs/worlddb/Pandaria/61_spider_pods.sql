-- 61: The spider pods of the Vale (Ashweb Hatchling 58568, quest 30204 "That's Not a Rock!").
-- A pod starts its list (eight small spiders) and asks for its own removal in the same step. The core removes the pod
-- first, the spiders then find nobody who called them and skip their own first step: they stay aggressive and do not
-- die after six seconds. An egg trap calls 40 to 64 of them at once. The pod now goes one second later.
-- Undo: 61_spider_pods_revert.sql
UPDATE `smart_scripts` SET `action_param1` = 1000 WHERE `entryorguid` = 58568 AND `source_type` = 0 AND `id` = 2 AND `action_type` = 41;
