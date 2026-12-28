-- Naxxramas of level 160 (map 2921): the two warnings of the Tesla Coils (351098) at Stalagg and Feugen. For acore_world. No build.
-- They tell the raid that a helper is too far from his platform. Without them the server writes an error each time.
-- Same texts as the stock coil 16218. Works from the next server start. Safe to run twice. Way back: 21_tesla_coil_texts_undo.sql
DELETE FROM `creature_text` WHERE `CreatureID` = 351098;
INSERT INTO `creature_text`
(`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(351098, 0, 0, '%s loses its link!', 41, 0, 100, 0, 0, 0, 12156, 3, 'Tesla Coil (160) EMOTE_TESLA_LINK_BREAKS'),
(351098, 1, 0, '%s overloads!', 41, 0, 100, 0, 0, 0, 12178, 3, 'Tesla Coil (160) EMOTE_TESLA_OVERLOAD');
