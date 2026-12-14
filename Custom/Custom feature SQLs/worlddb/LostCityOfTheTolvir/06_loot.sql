-- Lost City of the Tol'vir (map 755): loot
--
-- Needs 03_ (the templates carry these lootids).
--   * Bosses (Husam, Lockmaw, Barim, Siamat, Augh; normal and heroic): bfa_world, which has the 4.x boss tables
--     cata_world lacks. Items this item_template does not have (71715, 71636, 71638) are skipped.
--   * Trash (19 entries): cata_world (no reference rows: the Cata references 436120 / 448190 / 489510 / 510880
--     belong to the Cata boss tables, which bfa_world replaces). Currency rows are skipped.
--   * Camel (47720) and the critter 49743 already have loot here and are left alone.
-- Heroic trash shares the normal entry's lootid (03_).

-- ---------------------------------------------------------------------------
-- creature_loot_template
-- ---------------------------------------------------------------------------
DELETE FROM `creature_loot_template` WHERE `Entry` IN (43612,43614,44577,44819,48932,48951,49043,49045,51088,
44896,44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,44982,45001,45007,45062,45065,45096,45097,45122);

INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`)
SELECT b.`Entry`, b.`Item`, b.`Reference`, b.`Chance`, b.`QuestRequired`, b.`LootMode`, b.`GroupId`, b.`MinCount`,
    b.`MaxCount`, COALESCE(b.`Comment`, '')
FROM `bfa_world`.`creature_loot_template` b
WHERE b.`Entry` IN (43612,43614,44577,44819,48932,48951,49043,49045,51088)
  AND b.`Reference` = 0
  AND EXISTS (SELECT 1 FROM `item_template` i WHERE i.`entry` = b.`Item`);

INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`)
SELECT l.`Entry`, l.`Item`, l.`Reference`, l.`Chance`, l.`QuestRequired`, l.`LootMode`, l.`GroupId`, l.`MinCount`,
    l.`MaxCount`, COALESCE(l.`Comment`, '')
FROM `cata_world`.`creature_loot_template` l
WHERE l.`Entry` IN (44896,44897,44898,44922,44924,44926,44932,44976,44977,44980,44981,44982,45001,45007,45062,45065,
    45096,45097,45122)
  AND l.`IsCurrency` = 0
  AND (l.`Reference` <> 0 OR EXISTS (SELECT 1 FROM `item_template` i WHERE i.`entry` = l.`Item`));
