-- DarkChaos: Uldum - revert of 27_gossip_walkup_credits.sql (removes only the rows it added; neither SmartAI id 2
-- nor condition group 3 existed for 47176 / 47185 before, read from acore_world on 2026-12-16). Needs a worldserver
-- restart (or `.reload conditions` then `.reload smart_scripts`), like the fix.

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (47176, 47185) AND `source_type` = 0 AND `id` = 2;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` IN (47176, 47185);
