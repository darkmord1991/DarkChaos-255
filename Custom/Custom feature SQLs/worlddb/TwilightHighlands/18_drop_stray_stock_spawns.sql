-- Twilight Highlands (map 753): drop 21 stray spawns of pre-Cataclysm creatures that only Neltharion placed.
-- Written by hand 2026-12-12 (step 7, bot audit); safe to re-run (DELETE only).
--
-- Needs 04_spawns.sql applied first. All 21 use stock entries with stock levels 13-82 (not banded), all are hostile
-- to every player, and cata_world has no spawn of the same entry within 15 yd of any of them. Most sit in or
-- next to Dragonmaw Port, the Horde inn and flight-master hub. There they attack players and bots who walk within
-- 5 yd, and they give TravelMgr two level-68 grind cells. Nothing else references them: no addon, formation,
-- SmartAI, pool, event, path or condition. Stock spawns of these entries (Outland, map 530) are not touched.
--   5187 Southsea Cannon (1)          17016 Dragonmaw Clan Soldier (3)    19922 Tornado (1)
--   22252 Dragonmaw Peon (13)         23311 Disobedient Dragonmaw Peon (1)
--   40947 Twilight Cultist (1)        42895 Tornado (1)
-- tools/gen_th_import.py still writes them to 04_ (its spawn set also decides the tiers of nearby spawns), so after
-- a re-generated 04_ is applied, apply this file again. To undo, re-apply these guids' rows from 04_spawns.sql.

DELETE FROM `creature` WHERE `map` = 753 AND `id` IN (5187, 17016, 19922, 22252, 23311, 40947, 42895) AND `guid` IN (
8045671, 8088970, 8088971, 8088972, 8103796, 8112735, 8112736, 8112737, 8112738, 8112739, 8112740, 8112741,
8112742, 8112743, 8112744, 8112745, 8112746, 8112747, 8115681, 8197851, 8209994);
