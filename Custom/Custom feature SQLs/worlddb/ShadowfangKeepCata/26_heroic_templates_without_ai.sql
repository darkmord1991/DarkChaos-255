-- Shadowfang Keep (map 825): the heroic templates of Prelate Ironmane and the Spectral Cleric name no AI any more. For acore_world. No build.
-- The heroic creature takes its script from the normal one (5061969, 5061970). The name on the heroic template only gave two lines in the log.
-- Way back: 26_heroic_templates_without_ai_undo.sql
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (5061971, 5061972);
