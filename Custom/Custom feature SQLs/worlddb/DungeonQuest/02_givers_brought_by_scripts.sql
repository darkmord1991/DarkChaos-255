-- =====================================================================
-- Universal Quest Master (700100): leave 20 quests to the giver inside the dungeon
-- ---------------------------------------------------------------------
-- The quest master no longer offers a quest when its own giver is in the same dungeon. The server finds a giver that
-- is spawned there by itself (155 quests). These 20 have a giver that only a script brings in, so there is no spawn to
-- find. `enabled` = 0 tells the server the same thing. Turning them in at the quest master still works.
--
-- Checked one by one in the dungeon scripts, SmartAI and summon spells. Needs the server program with the change in
-- npc_universal_quest_master.cpp; an older program ignores the column here, so the order does not matter.
--
-- Takes effect after a restart, or with `.reload dc_dungeon_quests`. Can be run again.
-- Run it again after 01_blackrock_depths_and_spire.sql or HourOfTwilight/08_quests.sql: they set their rows back to 1.
-- Undo: 02_givers_brought_by_scripts_undo.sql
-- =====================================================================

UPDATE `dc_dungeon_quest_mapping` SET `enabled` = 0 WHERE (`dungeon_id`, `quest_id`) IN (
    (109, 8733),    -- Sunken Temple: Eranikus, Tyrant of the Dream (Malfurion Stormrage)
    (229, 4742),    -- Blackrock Spire: Seal of Ascension (Vaelan)
    (229, 4743),    -- Blackrock Spire: Seal of Ascension (Vaelan)
    (229, 5047),    -- Blackrock Spire: Finkle Einhorn, At Your Service! (Finkle Einhorn, after The Beast is skinned)
    (349, 7046),    -- Maraudon: The Scepter of Celebras (Celebras the Redeemed)
    (349, 7066),    -- Maraudon: Seed of Life (Zaetar's Spirit)
    (540, 9525),    -- The Shattered Halls: Imprisoned in the Citadel (Drisella)
    (557, 10218),   -- Mana-Tombs: Someone Else's Hard Work Pays Off (Cryo-Engineer Sha'heen)
    (578, 13127),   -- The Oculus: Mage-Lord Urom (Image of Belgaristrasz)
    (578, 13128),   -- The Oculus: A Wing and a Prayer (Image of Belgaristrasz)
    (585, 11492),   -- Magisters' Terrace: Hard to Kill (Kalecgos)
    (595, 13151),   -- The Culling of Stratholme: A Royal Escort (Chromie)
    (600, 13129),   -- Drak'Tharon Keep: Head Games (Kurzel)
    (632, 24499),   -- The Forge of Souls: Echoes of Tortured Souls (Lady Jaina Proudmoore)
    (632, 24500),   -- The Forge of Souls: Wrath of the Lich King (Archmage Koreln)
    (658, 24498),   -- Pit of Saron: The Path to the Citadel (Lady Jaina Proudmoore)
    (658, 24710),   -- Pit of Saron: Deliverance from the Pit (Martin Victus)
    (658, 24712),   -- Pit of Saron: Deliverance from the Pit (Gorkun Ironskull)
    (668, 24500),   -- Halls of Reflection: Wrath of the Lich King (Archmage Koreln)
    (940, 30103)    -- Hour of Twilight: To Wyrmrest! (Thrall)
);
