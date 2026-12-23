-- Undo 13_quartermasters.sql: the live values of 2026-12-22 (all 0).
UPDATE `item_template` SET `RequiredReputationFaction` = 0, `RequiredReputationRank` = 0 WHERE `entry` IN (95517, 95518, 95519, 95520, 95521, 95522, 95523, 95524, 95525, 95526, 95527, 95528, 95529, 95530, 95531, 95532, 95533, 95534);
UPDATE `item_template` SET `RequiredReputationFaction` = 0, `RequiredReputationRank` = 0, `BuyPrice` = 0, `SellPrice` = 0 WHERE `entry` = 95592;
UPDATE `item_template` SET `RequiredReputationFaction` = 0, `RequiredReputationRank` = 0, `BuyPrice` = 0, `SellPrice` = 0 WHERE `entry` = 95591;
