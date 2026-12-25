-- The game clients read changed items, objects and quests again (2026-12-25)
-- For the database acore_world. Takes effect at the next restart. No undo needed.
--
-- Why: a client keeps its copy of an item or object until this number rises. Without it, whoever has already seen one of the seven
-- quest items of 01_quest_repairs.sql still sees it without a "Use"; the same goes for the memorial flames of Pandaria 66.
-- Every run raises the number once more; that only makes the clients read again one more time.

UPDATE `version` SET `cache_id` = `cache_id` + 1;
