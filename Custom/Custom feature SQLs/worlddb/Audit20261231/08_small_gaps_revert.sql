-- Undo of 08_small_gaps.sql
UPDATE `creature` SET `phaseMask` = 49152 WHERE `guid` = 9805685 AND `id` = 44684 AND `phaseMask` = 16384;
UPDATE `creature` SET `phaseMask` = 49152 WHERE `guid` = 9805686 AND `id` = 44684 AND `phaseMask` = 16384;

DELETE FROM `npc_vendor` WHERE `entry` = 64395;
