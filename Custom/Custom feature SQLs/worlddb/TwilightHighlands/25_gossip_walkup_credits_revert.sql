-- DarkChaos: Twilight Highlands - revert of 25_gossip_walkup_credits.sql (removes only the rows it added; none of
-- these SmartAI ids or condition groups existed before, read from acore_world on 2026-12-16). Needs a worldserver
-- restart (or `.reload conditions` then `.reload smart_scripts`), like the fix.

DELETE FROM `smart_scripts` WHERE `entryorguid` = 46968 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46609 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46813 AND `source_type` = 0 AND `id` IN (7, 8, 9);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45708 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 46968;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 46609;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 8 AND `SourceEntry` = 46813;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 45708;
