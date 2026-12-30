-- Deepholm (map 646): takes 53_texts.sql back. None of these rows existed before.

DELETE FROM `quest_request_items` WHERE `ID` IN (26258, 26411, 26499, 26501, 26537, 26632, 26752, 26770, 26792, 26836, 26857, 26861, 26971, 27007, 27010, 27046, 27049, 27050, 27136, 27932, 27935, 28390, 28391);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (27936, 28391, 28488);
DELETE FROM `creature_text` WHERE `CreatureID` IN (42788, 42900, 42916, 43138, 43170, 43229, 43456, 43836, 43984, 44352, 44353, 44631, 44633, 44647, 44835, 45034) AND `comment` = 'Deepholm more lines';
