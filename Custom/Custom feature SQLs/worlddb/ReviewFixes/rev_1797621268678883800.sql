-- Three stock-world fixes ported from Ascension CoA (azerothcore-wotlk-coa, review 2026-12-18).
--
-- Black Lotus guid 201055 (pool 20048, Eastern Plaguelands) lies at z -61.5 under the Naxxramas teleporter, 195 yd
-- below the terrain (133.1). When the pool picks it (3 of 23), that node cannot be reached. The pool keeps 22 members.
-- CoA e49fef4279, #14803.
DELETE FROM `pool_gameobject` WHERE `guid` = 201055 AND `pool_entry` = 20048;
DELETE FROM `gameobject` WHERE `guid` = 201055 AND `id` = 176589 AND `map` = 0 AND `position_z` < 0;

-- Gordunni Ogre Mage 5237 disables combat movement on reset and only casts Lightning Bolt 9532. When a wall blocks
-- the bolt, nothing turns movement back on, so it stands still. SMARTCAST_ENABLE_COMBAT_MOVE_ON_LOS (512) on both
-- Lightning Bolt casts lets it close in. CoA 317d146d83, #12800.
UPDATE `smart_scripts` SET `action_param2` = 512
WHERE `entryorguid` = 5237 AND `source_type` = 0 AND `id` IN (1, 3)
    AND `action_type` = 11 AND `action_param1` = 9532 AND `action_param2` = 0;

-- The Demon Scarred Cloak (quest 770) is started by item 4854 but never asks for it, so the cloak stays in the bags
-- after the turn-in to Skorn Whitecloud. Item 4854 already has maxcount 1. CoA a80eb1f1bf, #14916.
UPDATE `quest_template` SET `RequiredItemId1` = 4854, `RequiredItemCount1` = 1
WHERE `ID` = 770 AND `RequiredItemId1` = 0 AND `RequiredItemCount1` = 0;
