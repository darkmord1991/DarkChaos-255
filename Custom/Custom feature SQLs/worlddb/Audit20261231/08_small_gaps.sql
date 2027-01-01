-- 1. Deepholm (646): two Greater Fire Elementals were there twice in the phase of "The Binding" (32768), each on the same spot as 9805687 and
--    9805688. The two old ones stay in the phase before it (16384).
UPDATE `creature` SET `phaseMask` = 16384 WHERE `guid` = 9805685 AND `id` = 44684 AND `phaseMask` = 49152;
UPDATE `creature` SET `phaseMask` = 16384 WHERE `guid` = 9805686 AND `id` = 44684 AND `phaseMask` = 49152;

-- 2. Nam Ironpaw at Halfhill (870) had an empty shop: his goods cost Ironpaw Tokens, which do not exist here. He sells the five plain
--    cooking ingredients for gold.
DELETE FROM `npc_vendor` WHERE `entry` = 64395;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(64395, 1, 74660, 0, 0, 0, 0),
(64395, 2, 74851, 0, 0, 0, 0),
(64395, 3, 74661, 0, 0, 0, 0),
(64395, 4, 74662, 0, 0, 0, 0),
(64395, 5, 74853, 0, 0, 0, 0);
