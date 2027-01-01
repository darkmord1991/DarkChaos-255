-- Eastern and Western Plaguelands (map 751): quests that are offered in the old and in the Cataclysm version (2026-12-31)
--
-- The Cataclysm version stays (owner's rule of 2026-12-30, as in Audit20261230/10 for map 750). Only the offers of the old versions go: whoever
-- has an old one in the log can still hand it in.
-- * The old story of Darrowshire (Pamela's Doll, Brother Carlin, Heroes, Villains and Marauders of Darrowshire ...) ran beside the new one
--   (27383 to 27392) with the same people. Its second quest was never finished here, so the later ones never opened.
-- * Augustus Receipt Book, Zaeldarr the Outcast, Victory For Now and Strange New Faces were offered twice.
-- Augustus the Touched opens his shop now also after the new version of his quest.
-- Duskwing (206135) stays, because the quests of Nathanos build on it.
-- Works from the next start of the server. Can be run again. Undo: 01_old_quest_versions_751_revert.sql.

-- 1. Offers of the old versions
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN (
    (3612384, 206164), -- Augustus the Touched: Augustus' Receipt Book; stays: 27534, same giver
    (3644452, 26926), -- Koltira Deathweaver: Victory, For Now; stays: 226926, same giver, leads on to After the Crusade
    (4110837, 26979), -- High Executor Derrington: Strange New Faces; stays: 226979, same giver, leads on to When Death is Not Enough
    (3611038, 206021), -- Caretaker Alen: Zaeldarr the Outcast; stays: 27432 (Argus Highbeacon's camp)
    (3610927, 205142), -- Marlene Redpath: Little Pamela; stays: 27383
    (3610926, 205149), -- Pamela Redpath: Pamela's Doll; part of the old story, nobody ever finished it here
    (3610926, 205152), -- Pamela Redpath: Auntie Marlene; part of the old story
    (3610927, 205153), -- Marlene Redpath: A Strange Historian; part of the old story
    (3610667, 205154), -- Chromie: The Annals of Darrowshire; part of the old story
    (3610667, 205210), -- Chromie: Brother Carlin; part of the old story
    (3611063, 205168), -- Carlin Redpath: Heroes of Darrowshire; part of the old story
    (3611063, 205181), -- Carlin Redpath: Villains of Darrowshire; stays: 27387
    (3611063, 205206), -- Carlin Redpath: Marauders of Darrowshire; stays: 27389
    (3611063, 205941), -- Carlin Redpath: Return to Chromie; part of the old story
    (3610667, 205721), -- Chromie: The Battle of Darrowshire; stays: 27390
    (3610926, 205241), -- Pamela Redpath: Uncle Carlin; stays: 27385
    (3611063, 205211) -- Carlin Redpath: Defenders of Darrowshire; stays: 27529
);

-- 2. Augustus the Touched: text and shop follow 27534 too
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (14, 15) AND `SourceGroup` = 4085 AND `ConditionTypeOrReference` = 8 AND `ConditionValue1` = 27534;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(14, 4085, 4979, 0, 0, 8, 0, 27534, 0, 0, 1, 0, 0, '', 'Augustus the Touched - Show text 4979 if quest 27534 NOT rewarded (DC)'),
(14, 4085, 4980, 0, 2, 8, 0, 27534, 0, 0, 0, 0, 0, '', 'Augustus the Touched - Show text 4980 if quest 27534 rewarded (DC)'),
(15, 4085, 0, 0, 2, 8, 0, 27534, 0, 0, 0, 0, 0, '', 'Augustus the Touched - Show vendor option if quest 27534 rewarded (DC)');
