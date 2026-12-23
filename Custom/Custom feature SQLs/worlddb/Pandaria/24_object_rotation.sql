-- Pandaria: turns 7906 gameobjects the way they stand in the source (maps 870, 959, 960, 961, 962, 1011).
-- The source server ignores the stored rotation when an object is only turned, not tilted, and uses the orientation. This server sends the
-- stored rotation to the client: most of them (chests, portals, doors, campfires) were drawn
-- without any turn, while the server's collision used the right one.
-- Checked against a second database: 2,195 of the 2,207 objects both have stand exactly this way there.
-- Needs the SQL of releases 1 to 5. Run it again after any of those files. Takes effect with the next restart.
-- Undo: 24_object_rotation_revert.sql

UPDATE `gameobject` SET `rotation2` = SIN(`orientation` / 2), `rotation3` = COS(`orientation` / 2)
WHERE `map` IN (870, 959, 960, 961, 962, 1011) AND `VerifiedBuild` = 18414 AND `Comment` LIKE 'PA-548%'
    AND `rotation0` = 0 AND `rotation1` = 0
    AND ABS(ABS(SIN(`orientation` / 2) * `rotation2` + COS(`orientation` / 2) * `rotation3`) - 1) > 0.00001;
