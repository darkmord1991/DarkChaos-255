-- Takes 2026_12_25_15_quest_conditions_and_fonts.sql back
-- For the database acore_world.

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 91202 AND `SourceId` = 0 AND `ConditionTypeOrReference` = 14 AND `ConditionValue1` = 38337;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 108327 AND `SourceId` = 0 AND `ConditionTypeOrReference` = 14 AND `ConditionValue1` = 42786;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 62767 AND `SourceId` = 0 AND `ConditionTypeOrReference` = 14 AND `ConditionValue1` = 31083;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 6820306 AND 6820318 AND `id` = 700001;
