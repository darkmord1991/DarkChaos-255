-- Arenas 6: exact rotations for the decorations whose rounded ones the server refused (acore_world).
-- Only for a database that got 03 before 2026-12-25 13:45 CET; 03 has them now. Can be run again. Takes effect at the next start.
-- Written by tools/ar_sql.py.

UPDATE `gameobject` SET `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.7101851, `rotation3` = 0.7040151 WHERE `guid` = 2600007 AND `id` = 249825;
UPDATE `gameobject` SET `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.2923719, `rotation3` = 0.9563047 WHERE `guid` = 2600008 AND `id` = 3839;
UPDATE `gameobject` SET `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.2923719, `rotation3` = 0.9563047 WHERE `guid` = 2600014 AND `id` = 3845;
UPDATE `gameobject` SET `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.9135449, `rotation3` = 0.4067379 WHERE `guid` = 2600019 AND `id` = 3916;
UPDATE `gameobject` SET `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.4067359, `rotation3` = 0.9135458 WHERE `guid` = 2600022 AND `id` = 3919;
UPDATE `gameobject` SET `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.8890161, `rotation3` = 0.457876 WHERE `guid` = 2600026 AND `id` = 3923;
UPDATE `gameobject` SET `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.2714401, `rotation3` = 0.9624553 WHERE `guid` = 2600047 AND `id` = 182159;
UPDATE `gameobject` SET `rotation0` = -0.0108943, `rotation1` = 0.0020561, `rotation2` = -0.4168788, `rotation3` = 0.9088945 WHERE `guid` = 2600097 AND `id` = 266462;
UPDATE `gameobject` SET `rotation0` = -0.0020561, `rotation1` = -0.0108938, `rotation2` = 0.9088945, `rotation3` = 0.4168788 WHERE `guid` = 2600098 AND `id` = 266463;
