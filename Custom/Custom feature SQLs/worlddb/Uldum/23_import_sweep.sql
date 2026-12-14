-- DarkChaos: Uldum (map 752) import sweep, 2026-12-13. Every spawn and template on 752 was checked against the
-- server DBCs (Windows folder) and the minipc Errors.log of 12-12 23:17; only the clear defects are fixed here.
-- Re-runnable: each statement is guarded by the old value. Revert: 23_import_sweep_revert.sql.
-- Re-apply after a regenerated 04_ (the creature rows below come from it).

-- 1. Four SmartAI teleports still sent players to map 1 at Uldum coordinates (void on 3.3.5 Kalimdor), the class
--    20_ fixed for seven other lists. All four targets lie on 752 tiles; Cyclonas' Skywall target is 30 yd from
--    kl_skywall_entrance_building_03.
--    53524 Cyclonas (gossip), 4486000 Harrison Jones (27141 accept), 7506800 Confiscated Artillery (spellclick),
--    7507100 Wondi's Bunny - Three if by Air.
UPDATE `smart_scripts` SET `action_param1` = 752 WHERE `entryorguid` = 53524 AND `source_type` = 0 AND `id` = 0
    AND `action_type` = 62 AND `action_param1` = 1;
UPDATE `smart_scripts` SET `action_param1` = 752 WHERE `entryorguid` = 4486000 AND `source_type` = 9 AND `id` = 3
    AND `action_type` = 62 AND `action_param1` = 1;
UPDATE `smart_scripts` SET `action_param1` = 752 WHERE `entryorguid` = 7506800 AND `source_type` = 9 AND `id` = 2
    AND `action_type` = 62 AND `action_param1` = 1;
UPDATE `smart_scripts` SET `action_param1` = 752 WHERE `entryorguid` = 7507100 AND `source_type` = 9 AND `id` = 1
    AND `action_type` = 62 AND `action_param1` = 1;

-- 2. Three patrols stood still: their creature_addon path (13-16 points, starting 4-8 yd from the spawn) was imported
--    but MovementType stayed 0, as in Neltharion. Ramkahen Citizen 46402 (7726105) and two Schnottz Elite
--    Infantrymen 48631 (7736993, 7737000). Left standing on purpose: Advisor Kathem 47594 (quest giver) and Prince
--    Nadun 48987 (quest NPC on the open action-44 list).
UPDATE `creature` SET `MovementType` = 2 WHERE `id` = 46402 AND `guid` = 7726105 AND `MovementType` = 0;
UPDATE `creature` SET `MovementType` = 2 WHERE `id` = 48631 AND `guid` IN (7736993, 7737000) AND `MovementType` = 0;

-- 3. Errors.log: gossip menu 9848 ("Can you repair my gear?") on two vendors without the gossip flag, so the core
--    never shows it (same data in Cata). Cleared; repair stays in the vendor window (npcflag 4224).
--    48617 Blacksmith Abasi, 49409 "Chesty" Jake.
UPDATE `creature_template` SET `gossip_menu_id` = 0 WHERE `entry` IN (48617, 49409) AND `gossip_menu_id` = 9848;

-- 4. Errors.log: Dead Trooper 47213 has the spellclick flag but no npc_spellclick_spells row (its Cata spell 87975 is
--    not in our Spell.dbc); the core strips the flag at every start. Cleared in the template. No quest uses it.
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~16777216 WHERE `entry` = 47213 AND `npcflag` & 16777216;

-- 5. Blacksmith Abasi 48617 sold Reins of the Brown / Tan Riding Camel 63044 / 63045 for gold, but their learn spells
--    88748 / 88749 are in no server Spell.dbc: the bought item teaches nothing. Removed from the vendor (the
--    19_drop_dead_recipes rule). To sell them again, port the two spells and the camel mount displays first.
DELETE FROM `npc_vendor` WHERE `entry` = 48617 AND `item` IN (63044, 63045);
