-- DarkChaos: Twilight Highlands (map 753) import sweep, 2026-12-13. Every spawn and template on 753 was checked
-- against the server DBCs (Windows folder) and the minipc Errors.log of 12-12 23:17; only the clear defects are
-- fixed here. Re-runnable: each statement is guarded by the old value. Revert: 21_import_sweep_revert.sql.
-- Re-apply after a regenerated 04_ (the creature row below comes from it).

-- 1. Errors.log: Brot 50457 (guid 8246892) has MovementType 46 (Neltharion's value; Cata has 0). The core resets it
--    to idle at every start and logs it. Set to 0.
UPDATE `creature` SET `MovementType` = 0 WHERE `id` = 50457 AND `guid` = 8246892 AND `MovementType` = 46;

-- 2. Errors.log: Altar of Flame / Frost / Earth / Air 50635 / 50636 / 50638 / 50643 carry the spellclick flag, but
--    their Cata click spells (68742, 94269-94275) are not in our Spell.dbc and no npc_spellclick_spells row exists;
--    the core strips the flag at every start. Cleared in the template.
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~16777216 WHERE `entry` IN (50635, 50636, 50638, 50643)
    AND `npcflag` & 16777216;

-- 3. Fargo Flintlocke 44806 ("Twilight Shores" 28832, the Alliance way in; ender 49022 is on 753) teleports on
--    accept to map 0 at Highbank coordinates, which is void on 3.3.5 Azeroth. He is not spawned today, so this was
--    dormant; the target now points at 753.
UPDATE `smart_scripts` SET `action_param1` = 753 WHERE `entryorguid` = 44806 AND `source_type` = 0 AND `id` = 0
    AND `action_type` = 62 AND `action_param1` = 0;
