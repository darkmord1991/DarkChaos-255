-- DarkChaos: SGBS SmartAI link fix. Three imported ranged mobs share Neltharion's script pattern in which row 8
-- (range 0-5: allow combat movement) links to row 9 (display melee weapon), but row 9 kept event_type 9 (range, all
-- params 0) instead of 61 (linked). SmartScript::ProcessAction logs "Link Event 9 found but has wrong type (should
-- be 61, is 9)" and the melee switch never runs. Row 9 becomes a plain link; its params are already 0.
--   4304856 Stonevault Cave Hunter, 4308978 Thauris Balgarr, 4314390 Expeditionary Mountaineer
-- Re-runnable. Re-apply after any re-run of 08_smartai.sql (that file rewrites these rows from the source).
UPDATE `smart_scripts` SET `event_type` = 61
    WHERE `source_type` = 0 AND `entryorguid` IN (4304856, 4308978, 4314390) AND `id` = 9 AND `link` = 10
    AND `event_type` = 9;
