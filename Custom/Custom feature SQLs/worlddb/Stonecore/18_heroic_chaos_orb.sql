-- The Stonecore (map 725): heroic High Priestess Azil drops a Chaos Orb (52078)
--
-- The last heroic bosses of the other Cataclysm dungeons drop one. When this loot was imported, the item did not exist here yet.
-- Can be run again. Works from the next server start. Undo: 18_heroic_chaos_orb_revert.sql.

DELETE FROM `creature_loot_template` WHERE `Entry` = 49624 AND `Item` = 52078;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(49624, 52078, 0, 100, 0, 1, 0, 1, 1, 'High Priestess Azil (heroic) - Chaos Orb');
