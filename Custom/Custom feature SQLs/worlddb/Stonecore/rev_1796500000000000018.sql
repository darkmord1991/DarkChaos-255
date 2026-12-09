-- The Stonecore (map 725): the two Stonecore Teleporters open a menu
--
-- DC change (owner's choice, 2026-12-06): in Cata a click on 51396 (entrance) / 51397 (Slabhide's lair) cast
-- 95284 / 95285, which jumped to the other teleporter, and only once Slabhide was dead. Now both open a gossip menu
-- (npc_sc_stonecore_teleporter, src/server/scripts/DC/Stonecore/stonecore.cpp) that lists the entrance and every boss
-- area whose boss is dead.
--   * npcflag: UNIT_NPC_FLAG_GOSSIP (1) in place of rev ...009's UNIT_NPC_FLAG_SPELLCLICK (16777216). That flag made
--     them work from the start; the instance script no longer adds it either.
--   * AIName stays NullCreatureAI: the script has no AI of its own, so the core still picks that one.
--   * The npc_spellclick_spells rows and the 95284 / 95285 conditions stay; nothing uses them without the flag.
-- Needs the worldserver build that has npc_sc_stonecore_teleporter. With an older build the menu is empty.

UPDATE `creature_template` SET `npcflag` = 1, `ScriptName` = 'npc_sc_stonecore_teleporter' WHERE `entry` IN (51396,51397);
