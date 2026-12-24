-- The Arcway (map 1516): rows that belong to the scripts and that no importer writes. Hand-written.
-- Needs 02_, 04_ and 07_. Undo: 14_script_rows_revert.sql.

-- Nal'tira: her adds come from her script and only in heroic (the aura summons one every twenty seconds). The pipe shows its
-- energy only during Corstilax' Energy Burst.
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` IN (98207,99446);

-- Vandros opens the hunt: everybody in the Arcway hears him, wherever the last of the four has died.
UPDATE `creature_text` SET `TextRange` = 3 WHERE `CreatureID` = 98208 AND `GroupID` IN (0,1);

-- The Arcway: Long Buried Knowledge (42491, Suramar's): the map lies in the vault behind Ivanyr. Every player takes one.
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 251641;
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(251641,138394,0,100,1,1,0,1,1,'Suramar Leyline Map');
-- the importer writes 0 when it has no loot rows itself
UPDATE `gameobject_template` SET `Data1` = 251641 WHERE `entry` = 251641;
