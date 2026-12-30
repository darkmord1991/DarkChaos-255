-- Deepholm (map 646): 22 quest item drops only for players who have the quest
--
-- They dropped for everybody.
-- Can be run again. Works from the next server start. Undo: 54_quest_items_only_with_quest_revert.sql.

UPDATE `creature_loot_template` SET `QuestRequired` = 1 WHERE (`Entry`, `Item`) IN (
(42524, 58845), (42527, 58168), (42606, 58501), (42607, 58501), (42780, 58168), (43123, 59062), (43181, 58959), (43218, 60264), (43339, 58959), (43367, 60767), (43367, 60768), (43368, 60767),
 (43368, 60768), (43372, 60768), (43456, 59144), (43598, 59323), (43992, 60383), (44220, 60487), (44221, 60383), (44847, 60745), (44849, 60745), (44855, 60745));
