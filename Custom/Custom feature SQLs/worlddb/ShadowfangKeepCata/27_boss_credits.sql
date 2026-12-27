-- Shadowfang Keep (map 825): the kill credit of the five bosses, so that the bots know them and a lock names them.
-- For acore_world. No build. Takes effect at the next start. Needs the rows 3838 to 3852 of the table file DungeonEncounter.dbc on the server.
-- Safe to run twice. Way back: 27_boss_credits_undo.sql
DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3838 AND 3852;
INSERT INTO `instance_encounters` (`entry`, `creditType`, `creditEntry`, `lastEncounterDungeon`, `comment`) VALUES
(3838, 0, 5046962, 0, 'Shadowfang Keep 825 (normal) - Baron Ashbury'),
(3839, 0, 5003887, 0, 'Shadowfang Keep 825 (normal) - Baron Silverlaine'),
(3840, 0, 5004278, 0, 'Shadowfang Keep 825 (normal) - Commander Springvale'),
(3841, 0, 5046963, 0, 'Shadowfang Keep 825 (normal) - Lord Walden'),
(3842, 0, 5046964, 0, 'Shadowfang Keep 825 (normal) - Lord Godfrey'),
(3843, 0, 5046962, 0, 'Shadowfang Keep 825 (heroic) - Baron Ashbury'),
(3844, 0, 5003887, 0, 'Shadowfang Keep 825 (heroic) - Baron Silverlaine'),
(3845, 0, 5004278, 0, 'Shadowfang Keep 825 (heroic) - Commander Springvale'),
(3846, 0, 5046963, 0, 'Shadowfang Keep 825 (heroic) - Lord Walden'),
(3847, 0, 5046964, 0, 'Shadowfang Keep 825 (heroic) - Lord Godfrey'),
(3848, 0, 5046962, 0, 'Shadowfang Keep 825 (Mythic) - Baron Ashbury'),
(3849, 0, 5003887, 0, 'Shadowfang Keep 825 (Mythic) - Baron Silverlaine'),
(3850, 0, 5004278, 0, 'Shadowfang Keep 825 (Mythic) - Commander Springvale'),
(3851, 0, 5046963, 0, 'Shadowfang Keep 825 (Mythic) - Lord Walden'),
(3852, 0, 5046964, 0, 'Shadowfang Keep 825 (Mythic) - Lord Godfrey');
