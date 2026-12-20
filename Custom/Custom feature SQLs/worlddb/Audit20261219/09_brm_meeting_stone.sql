-- Audit20261219 09: stacked meeting stones in Blackrock Mountain (map 753)
-- Revert: 09_brm_meeting_stone.revert.sql.
--
-- The SGBS import (BadlandsBurningSteppes/04_spawns.sql) brought Neltharion's own "Meeting Stone" 310009 (display
-- 5494, AreaID 4926 = Cata's Blackrock Caverns) and put it 1.1 yd from the stock Lower Blackrock Spire stone 179585,
-- so the two models stand inside each other at (-7626, -1226). Cata has no stone there besides 179585 (cata_world
-- holds 179584, 179585 and 205566 in the mountain), so the extra spawn goes. The template stays; nothing else spawns
-- it. tools/gen_sgbs_import.py now lists 310009 in GO_SKIP, so a re-run of 04_ does not bring it back.
DELETE FROM `gameobject` WHERE `guid` = 14124607 AND `id` = 310009;
