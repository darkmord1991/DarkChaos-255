-- The Feast of Winter Veil (7061 Horde, 7063 Alliance) is started by permanent NPCs (Sagorne Creststrider 13417,
-- Historian Karnik 2916) and was gated only by the seasonal prequests 6964/7062. A seasonal quest record is cleared
-- only when Winter Veil starts again, so a player who did the prequest could take the feast quest all year.
-- Offer it only while game event 2 (Winter Veil) runs. Ported from CoA 5ead90a933 (#15304).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceEntry` IN (7061, 7063) AND `ConditionTypeOrReference` = 12;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(19, 0, 7061, 0, 0, 12, 0, 2, 0, 0, 0, 0, 0, '', 'The Feast of Winter Veil (H) - available only during Winter Veil'),
(19, 0, 7063, 0, 0, 12, 0, 2, 0, 0, 0, 0, 0, '', 'The Feast of Winter Veil (A) - available only during Winter Veil');
