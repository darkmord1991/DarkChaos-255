-- The Stonecore (map 725): loot
--
-- Needs rev ...009 (the templates carry these lootids). From cata_world, as the Cata tables have it:
--   * Bosses: one blue from an equal-chance group (GroupId 1, Chance 0) per kill; normal and heroic tables separate.
--     High Priestess Azil drops two rolls from a reference table (423330 normal, 496240 heroic; ids unused here).
--     Slabhide's 0.1 % group 2 is the Vitreous Stone Drake mount (63043), not in item_template here: skipped.
--   * Trash (Rift Conjurer, Bruiser, Sentry, Warbringer, Flayer, Berserker, Earthshaper): Embersilk Cloth, food,
--     water, grey vendor items. Magmalord / Crystalspawn Giant also drop Elemental Goo (quest item).
--   * Rows whose item is not in item_template are left out: 55800 / 56337 (Slabhide), 55821 / 56350 (Azil),
--     52078 Chaos Orb (Azil heroic), 63043. Currency rows: none in the source.
-- Item quality, not loot: the 23 NORMAL-mode boss items (55792-55820) and the Magmalord's Heavy Geode Mace (55822)
-- exist here only as shells (ItemLevel 0, no stats).
-- The heroic ones (563xx) have stats (ItemLevel 346, RequiredLevel 101). The normal set needs the same item pass,
-- together with the Deepholm level-band decision; until then normal mode drops empty blues.

-- ---------------------------------------------------------------------------
-- creature_loot_template
-- ---------------------------------------------------------------------------
DELETE FROM `creature_loot_template` WHERE `Entry` IN (42188,42333,42691,42692,42695,42696,42789,42808,42810,43214,
43430,43438,43537,49538,49624,49642,49654);

INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`)
SELECT l.`Entry`, l.`Item`, l.`Reference`, l.`Chance`, l.`QuestRequired`, l.`LootMode`, l.`GroupId`, l.`MinCount`,
    l.`MaxCount`, COALESCE(l.`Comment`, '')
FROM `cata_world`.`creature_loot_template` l
WHERE l.`Entry` IN (42188,42333,42691,42692,42695,42696,42789,42808,42810,43214,43430,43438,43537,49538,49624,49642,49654)
  AND l.`IsCurrency` = 0
  AND (l.`Reference` <> 0 OR EXISTS (SELECT 1 FROM `item_template` i WHERE i.`entry` = l.`Item`));

-- ---------------------------------------------------------------------------
-- reference_loot_template (High Priestess Azil)
-- ---------------------------------------------------------------------------
DELETE FROM `reference_loot_template` WHERE `Entry` IN (423330,496240);

INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`)
SELECT r.`Entry`, r.`Item`, r.`Reference`, r.`Chance`, r.`QuestRequired`, r.`LootMode`, r.`GroupId`, r.`MinCount`,
    r.`MaxCount`, COALESCE(r.`Comment`, '')
FROM `cata_world`.`reference_loot_template` r
WHERE r.`Entry` IN (423330,496240)
  AND r.`IsCurrency` = 0
  AND (r.`Reference` <> 0 OR EXISTS (SELECT 1 FROM `item_template` i WHERE i.`entry` = r.`Item`));
