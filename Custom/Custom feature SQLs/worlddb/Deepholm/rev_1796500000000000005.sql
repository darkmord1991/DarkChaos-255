-- Deepholm: correct the gameobject AIName written by rev_1796500000000000002
--
-- rev_...002 set `AIName` = 'SmartAI' on Ball and Chain (205098, 24 spawns on map 646) and Waygate Controller (205161).
-- 'SmartAI' is the creature AI name; gameobjects register theirs as 'SmartGameObjectAI'. ObjectMgr only logged
-- "non-registered `AIName` ... removing" without clearing it, so the minipc worldserver crashed (SIGSEGV in
-- FactorySelector::SelectGameObjectAI) on 2026-12-05 21:18 UTC when a grid with one of them loaded. The core now
-- clears an unknown gameobject AIName; this makes their SmartAI rows (one each, source_type 1) run again.
-- rev_...002 itself is regenerated with the right name, so re-applying it later gives the same result.

UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI'
WHERE `entry` IN (205098,205161) AND `AIName` = 'SmartAI';
