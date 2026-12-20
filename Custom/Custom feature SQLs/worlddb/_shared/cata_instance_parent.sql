-- DarkChaos: instance_template.parent for the seven Cata instances (The Stonecore 725, The Vortex Pinnacle 657,
-- Lost City of the Tol'vir 755, Halls of Origination 644, Grim Batol 670, Throne of the Four Winds 754, The Bastion
-- of Twilight 671). Re-runnable.
--
-- `parent` is the world map the instance's exit leads to. ObjectMgr::GetGoBackTrigger (ObjectMgr.cpp:7653) finds
-- the exit of a dungeon as "the areatrigger_teleport on this map whose target map = parent". All seven were ported
-- with parent 0, but their exits lead to 646 / 752 / 753, so the lookup finds nothing for any of them. Its callers
-- are the login paths: CharacterHandler.cpp:968 (the player cannot be added to the instance, or the instance login
-- is no longer valid: full, reset, lockout changed) and PlayerStorage.cpp:5522 (the instance map cannot be created).
-- With parent 0 such a player is sent to their hearthstone home instead of to the entrance.
-- The corpse-run check in MapMgr::PlayerCannotEnter (MapMgr.cpp:203) walks the same field.
--
--   map  exit trigger  exit target  parent
--   725  6194          646          646   Deepholm
--   657  6610          752          752   Uldum
--   755  6488          752          752
--   644  6487          752          752
--   754  6673          752          752
--   670  6177          753          753   Twilight Highlands
--   671  6341          753          753
--
-- Not changed here: 631 / 632 / 658 / 668 / 724 (Icecrown dungeons, ICC, Ruby Sanctum) also have parent 0 with
-- exits to 571, but that is upstream AzerothCore's own data (data/sql/base/db_world/instance_template.sql).
-- 819 / 820 / 825 (Timbermaw Hold, BFD Ashenvale, Shadowfang Keep Cata) have the same fault; they belong to other
-- DC ports.
--
-- Loaded at startup only (ObjectMgr::LoadInstanceTemplate): restart after applying.
-- Undo: cata_instance_parent_revert.sql.
UPDATE `instance_template` SET `parent` = 646 WHERE `map` = 725;
UPDATE `instance_template` SET `parent` = 752 WHERE `map` IN (657, 755, 644, 754);
UPDATE `instance_template` SET `parent` = 753 WHERE `map` IN (670, 671);

-- Report: every instance's parent must be the target map of its own exit (want 0 rows)
SELECT `it`.`map`, `it`.`parent`, `t`.`ID` AS `exit_trigger`, `t`.`target_map`
    FROM `instance_template` `it`
    JOIN `areatrigger` `a` ON `a`.`map` = `it`.`map`
    JOIN `areatrigger_teleport` `t` ON `t`.`ID` = `a`.`entry` AND `t`.`target_map` <> `it`.`map`
    WHERE `it`.`map` IN (725, 657, 755, 644, 754, 670, 671) AND `t`.`target_map` <> `it`.`parent`;
