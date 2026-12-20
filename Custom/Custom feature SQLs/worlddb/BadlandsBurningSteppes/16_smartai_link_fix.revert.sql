-- DarkChaos: undo 16_smartai_link_fix.sql. Named .revert.sql so it sorts BEFORE the forward file. Apply it alone,
-- only to undo.
UPDATE `smart_scripts` SET `event_type` = 9
    WHERE `source_type` = 0 AND `entryorguid` IN (4304856, 4308978, 4314390) AND `id` = 9 AND `link` = 10
    AND `event_type` = 61;
