-- Retire the 73 placeholder templates "Pandaren Variant 500101" .. "500173" (entries 3461101-3461173).
-- Added 2026-04-06 by Custom/Custom feature SQLs/worlddb/Custom pandaren/2026_04_06_00_dc_custom_pandaren_entries.sql
-- for displays 500101-500173, whose models (Creature\pandaren\PandaMale.M2 / PandaFemale.M2) were never shipped:
-- they draw nothing. No spawns, scripts, texts, vendors, quests, loot, gossip or conditions use them (checked 2026-12-07).
-- The pandaren NPCs that exist use the composite route (displays 503900/503901 with CreatureDisplayInfoExtra rows).
-- The display rows and creature_model_info rows stay. Re-running the 04-06 script would bring the templates back.
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 3461101 AND 3461173 AND `CreatureDisplayID` BETWEEN 500101 AND 500173;
DELETE FROM `creature_template` WHERE `entry` BETWEEN 3461101 AND 3461173 AND `name` LIKE 'Pandaren Variant %';
