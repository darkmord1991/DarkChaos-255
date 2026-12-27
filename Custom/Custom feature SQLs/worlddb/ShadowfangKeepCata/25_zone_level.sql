-- Shadowfang Keep (map 825) for level 134 to 140, the level of Silverpine Forest on map 751. Run 24_zone_level_spells.sql first.
-- The dungeon still had its Cataclysm levels (18 to 21, heroic 85 to 87) and no loot. Health and melee follow the Stonecore
-- (map 725). The casters keep exp 0 with raised modifiers: their spells take the health of players from that column,
-- with exp 2 one Shadow Bolt would take a third of it.

-- Loot lists: only the blue items of one level step, taken from the lists of the zone on map 751. A boss rolls them once or twice.
DELETE FROM `reference_loot_template` WHERE `Entry` = 752320;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 752320, `r`.`Item`, 0, 0, 0, 1, 1, 1, 1, 'Dungeon blues, level 134'
FROM `reference_loot_template` `r` JOIN `item_template` `i` ON `i`.`entry` = `r`.`Item`
WHERE `r`.`Entry` = 752212 AND `r`.`Reference` = 0 AND `i`.`Quality` = 3;
DELETE FROM `reference_loot_template` WHERE `Entry` = 752321;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 752321, `r`.`Item`, 0, 0, 0, 1, 1, 1, 1, 'Dungeon blues, level 138'
FROM `reference_loot_template` `r` JOIN `item_template` `i` ON `i`.`entry` = `r`.`Item`
WHERE `r`.`Entry` = 752213 AND `r`.`Reference` = 0 AND `i`.`Quality` = 3;
DELETE FROM `reference_loot_template` WHERE `Entry` = 752325;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 752325, `r`.`Item`, 0, 0, 0, 1, 1, 1, 1, 'Dungeon blues, level 160'
FROM `reference_loot_template` `r` JOIN `item_template` `i` ON `i`.`entry` = `r`.`Item`
WHERE `r`.`Entry` = 752261 AND `r`.`Reference` = 0 AND `i`.`Quality` = 3;

-- Normal difficulty
UPDATE `creature_template` SET `minlevel` = 135, `maxlevel` = 136, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5003864 WHERE `entry` = 5003864; -- Fel Steed
UPDATE `creature_template` SET `minlevel` = 134, `maxlevel` = 135, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5003865 WHERE `entry` = 5003865; -- Shadow Charger
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 138, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5003869 WHERE `entry` = 5003869; -- Lesser Gargoyle
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 138, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5003870 WHERE `entry` = 5003870; -- Stone Sleeper
UPDATE `creature_template` SET `minlevel` = 138, `maxlevel` = 138, `exp` = 2, `HealthModifier` = 5, `DamageModifier` = 1.6, `mingold` = 22000, `maxgold` = 30000, `lootid` = 5003872 WHERE `entry` = 5003872; -- Deathsworn Captain
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 138, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5003873 WHERE `entry` = 5003873; -- Tormented Officer
UPDATE `creature_template` SET `minlevel` = 135, `maxlevel` = 137, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5003875 WHERE `entry` = 5003875; -- Haunted Servitor
UPDATE `creature_template` SET `minlevel` = 135, `maxlevel` = 136, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5003877 WHERE `entry` = 5003877; -- Wailing Guardsman
UPDATE `creature_template` SET `minlevel` = 135, `maxlevel` = 136, `exp` = 2, `HealthModifier` = 0.9, `DamageModifier` = 0.9, `mingold` = 3500, `maxgold` = 5200, `lootid` = 5047131 WHERE `entry` = 5047131; -- Frantic Geist
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 138, `exp` = 2, `HealthModifier` = 0.9, `DamageModifier` = 0.9, `mingold` = 3500, `maxgold` = 5200, `lootid` = 5047132 WHERE `entry` = 5047132; -- Dark Creeper
UPDATE `creature_template` SET `minlevel` = 135, `maxlevel` = 136, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5047134 WHERE `entry` = 5047134; -- Corpse Eater
UPDATE `creature_template` SET `minlevel` = 135, `maxlevel` = 136, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5047135 WHERE `entry` = 5047135; -- Fetid Ghoul
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 138, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5047136 WHERE `entry` = 5047136; -- Unstable Ravager
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 138, `exp` = 2, `HealthModifier` = 4, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5047137 WHERE `entry` = 5047137; -- Mindless Horror
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 138, `exp` = 2, `HealthModifier` = 4, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5047138 WHERE `entry` = 5047138; -- Pustulant Monstrosity
UPDATE `creature_template` SET `minlevel` = 135, `maxlevel` = 136, `exp` = 0, `HealthModifier` = 7.92645, `DamageModifier` = 5.8361, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5047140 WHERE `entry` = 5047140; -- Sorcerous Skeleton
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 138, `exp` = 0, `HealthModifier` = 7.939753, `DamageModifier` = 5.848, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5047141 WHERE `entry` = 5047141; -- Dread Scryer
UPDATE `creature_template` SET `minlevel` = 135, `maxlevel` = 136, `exp` = 2, `HealthModifier` = 4, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5047143 WHERE `entry` = 5047143; -- Spitebone Skeleton
UPDATE `creature_template` SET `minlevel` = 135, `maxlevel` = 136, `exp` = 2, `HealthModifier` = 4, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5047145 WHERE `entry` = 5047145; -- Spitebone Guardian
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 138, `exp` = 2, `HealthModifier` = 4, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5047146 WHERE `entry` = 5047146; -- Spitebone Flayer
UPDATE `creature_template` SET `minlevel` = 135, `maxlevel` = 136, `exp` = 0, `HealthModifier` = 7.92645, `DamageModifier` = 5.8361, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5047231 WHERE `entry` = 5047231; -- Shadowy Attendant
UPDATE `creature_template` SET `minlevel` = 135, `maxlevel` = 136, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 16000, `maxgold` = 24000, `lootid` = 5047232 WHERE `entry` = 5047232; -- Ghostly Cook
UPDATE `creature_template` SET `minlevel` = 136, `maxlevel` = 136, `exp` = 2, `HealthModifier` = 19.6, `DamageModifier` = 1.99, `mingold` = 28000, `maxgold` = 34000, `lootid` = 5046962 WHERE `entry` = 5046962; -- Baron Ashbury
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 137, `exp` = 2, `HealthModifier` = 19.6, `DamageModifier` = 1.99, `mingold` = 28000, `maxgold` = 34000, `lootid` = 5003887 WHERE `entry` = 5003887; -- Baron Silverlaine
UPDATE `creature_template` SET `minlevel` = 138, `maxlevel` = 138, `exp` = 2, `HealthModifier` = 19.6, `DamageModifier` = 1.99, `mingold` = 28000, `maxgold` = 34000, `lootid` = 5004278 WHERE `entry` = 5004278; -- Commander Springvale
UPDATE `creature_template` SET `minlevel` = 139, `maxlevel` = 139, `exp` = 2, `HealthModifier` = 19.6, `DamageModifier` = 1.99, `mingold` = 28000, `maxgold` = 34000, `lootid` = 5046963 WHERE `entry` = 5046963; -- Lord Walden
UPDATE `creature_template` SET `minlevel` = 140, `maxlevel` = 140, `exp` = 2, `HealthModifier` = 23.5, `DamageModifier` = 1.99, `mingold` = 32000, `maxgold` = 38000, `lootid` = 5046964 WHERE `entry` = 5046964; -- Lord Godfrey
UPDATE `creature_template` SET `minlevel` = 140, `maxlevel` = 140, `exp` = 2, `HealthModifier` = 0.206612, `DamageModifier` = 0.5, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050561; -- Bloodthirsty Ghoul
UPDATE `creature_template` SET `minlevel` = 138, `maxlevel` = 138, `exp` = 2, `HealthModifier` = 2, `DamageModifier` = 1.4, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050613; -- Wailing Guardsman (summoned)
UPDATE `creature_template` SET `minlevel` = 138, `maxlevel` = 138, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050615; -- Tormented Officer (summoned)
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 137, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050834; -- Rethilgore
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 137, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050851; -- Wolf Master Nandos
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 137, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050857; -- Odo the Blindwatcher
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 137, `exp` = 2, `HealthModifier` = 2.59, `DamageModifier` = 1.4, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050869; -- Razorclaw the Butcher
UPDATE `creature_template` SET `minlevel` = 137, `maxlevel` = 137, `exp` = 2, `HealthModifier` = 0.32, `DamageModifier` = 0.7, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050923; -- Lupine Spectre

-- Heroic difficulty, level 160 to 162
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 1.1, `DamageModifier` = 1, `mingold` = 4500, `maxgold` = 6200, `lootid` = 5048842 WHERE `entry` = 5048842; -- Frantic Geist (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 1.1, `DamageModifier` = 1, `mingold` = 4500, `maxgold` = 6200, `lootid` = 5049125 WHERE `entry` = 5049125; -- Dark Creeper (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5048851 WHERE `entry` = 5048851; -- Corpse Eater (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5048942 WHERE `entry` = 5048942; -- Haunted Servitor (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5048967 WHERE `entry` = 5048967; -- Shadow Charger (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5048968 WHERE `entry` = 5048968; -- Fel Steed (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 0, `HealthModifier` = 10.143695, `DamageModifier` = 6.4667, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5048973 WHERE `entry` = 5048973; -- Shadowy Attendant (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5048981 WHERE `entry` = 5048981; -- Ghostly Cook (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5048985 WHERE `entry` = 5048985; -- Wailing Guardsman (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5049059 WHERE `entry` = 5049059; -- Tormented Officer (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5049126 WHERE `entry` = 5049126; -- Fetid Ghoul (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 0, `HealthModifier` = 10.143695, `DamageModifier` = 6.4667, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5049130 WHERE `entry` = 5049130; -- Sorcerous Skeleton (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5049160 WHERE `entry` = 5049160; -- Stone Sleeper (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 0, `HealthModifier` = 10.143695, `DamageModifier` = 6.4667, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5049164 WHERE `entry` = 5049164; -- Dread Scryer (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5049184 WHERE `entry` = 5049184; -- Unstable Ravager (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5049155 WHERE `entry` = 5049155; -- Lesser Gargoyle (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 5, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5049174 WHERE `entry` = 5049174; -- Spitebone Guardian (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 5, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5049186 WHERE `entry` = 5049186; -- Spitebone Flayer (1)
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 5, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5048919 WHERE `entry` = 5048919; -- Mindless Horror (1)
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 5, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5048988 WHERE `entry` = 5048988; -- Spitebone Skeleton (1)
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 5, `DamageModifier` = 1.52, `mingold` = 20000, `maxgold` = 28000, `lootid` = 5049187 WHERE `entry` = 5049187; -- Pustulant Monstrosity (1)
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 21, `DamageModifier` = 2.24, `mingold` = 36000, `maxgold` = 44000, `lootid` = 5049708 WHERE `entry` = 5049708; -- Baron Ashbury (1)
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 21, `DamageModifier` = 2.24, `mingold` = 36000, `maxgold` = 44000, `lootid` = 5049709 WHERE `entry` = 5049709; -- Baron Silverlaine (1)
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 21, `DamageModifier` = 2.24, `mingold` = 36000, `maxgold` = 44000, `lootid` = 5049710 WHERE `entry` = 5049710; -- Commander Springvale (1)
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 21, `DamageModifier` = 2.24, `mingold` = 36000, `maxgold` = 44000, `lootid` = 5049711 WHERE `entry` = 5049711; -- Lord Walden (1)
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 25, `DamageModifier` = 2.24, `mingold` = 40000, `maxgold` = 48000, `lootid` = 5049712 WHERE `entry` = 5049712; -- Lord Godfrey (1)
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 0.144589, `DamageModifier` = 0.5, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050562; -- Bloodthirsty Ghoul (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 2.5, `DamageModifier` = 1.4, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050614; -- Wailing Guardsman (summoned) (1)
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050616; -- Tormented Officer (summoned) (1)
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050835; -- Rethilgore (1)
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050852; -- Wolf Master Nandos (1)
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 0.4, `DamageModifier` = 0.8, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5050924; -- Lupine Spectre (1)
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5051034; -- Razorclaw the Butcher (1)
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 3.26, `DamageModifier` = 1.52, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5051086; -- Odo the Blindwatcher (1)

-- Friendly characters on both sides
UPDATE `creature_template` SET `minlevel` = 138, `maxlevel` = 138, `exp` = 2 WHERE `entry` = 5047006; -- Packleader Ivar Bloodfang
UPDATE `creature_template` SET `minlevel` = 134, `maxlevel` = 135, `exp` = 2 WHERE `entry` = 5047027; -- Bloodfang Berserker
UPDATE `creature_template` SET `minlevel` = 134, `maxlevel` = 135, `exp` = 2 WHERE `entry` = 5047030; -- Veteran Forsaken Trooper
UPDATE `creature_template` SET `minlevel` = 134, `maxlevel` = 135, `exp` = 2 WHERE `entry` = 5047031; -- Forsaken Blightspreader
UPDATE `creature_template` SET `minlevel` = 138, `maxlevel` = 138, `exp` = 2 WHERE `entry` = 5047293; -- Deathstalker Commander Belmont
UPDATE `creature_template` SET `minlevel` = 140, `maxlevel` = 140, `exp` = 2 WHERE `entry` = 5047294; -- High Warlord Cromush
UPDATE `creature_template` SET `minlevel` = 136, `maxlevel` = 136, `exp` = 2 WHERE `entry` = 5047862; -- Magistrate Henry Maleb
UPDATE `creature_template` SET `minlevel` = 134, `maxlevel` = 134, `exp` = 0 WHERE `entry` = 5047865; -- Forsaken Trooper
UPDATE `creature_template` SET `minlevel` = 134, `maxlevel` = 134, `exp` = 0 WHERE `entry` = 5048124; -- Rabid Mastiff
UPDATE `creature_template` SET `minlevel` = 134, `maxlevel` = 134, `exp` = 0 WHERE `entry` = 5051400; -- Haunted Stable Hand

-- Prelate Ironmane, the extra boss of the Turtle WoW keep, with two clerics. His room there does not exist in our building,
-- so he stands at the end of the upper corridor, where nothing else is.
REPLACE INTO `creature_template` (`entry`, `difficulty_entry_1`, `name`, `subname`, `IconName`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `family`, `type`, `type_flags`, `lootid`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(5061969, 5061971, 'Prelate Ironmane', '', '', 138, 138, 0, 16, 0, 1, 1.42857, 20, 1, 0, 6.7547, 2000, 2000, 1, 1, 2, 64, 2048, 0, 6, 72, 5061969, 28000, 34000, 'SmartAI', 0, 1, 54.033887, 10, 1, 1, 1, 0, 1, '', 12340),
(5061970, 5061972, 'Spectral Cleric', '', '', 136, 137, 0, 16, 0, 1, 1.14286, 20, 1, 0, 4.2628, 2000, 2000, 1, 1, 2, 64, 2048, 0, 6, 72, 5061970, 16000, 24000, 'SmartAI', 0, 1, 8.732356, 10, 1, 1, 1, 0, 0, '', 12340),
(5061971, 0, 'Prelate Ironmane (1)', '', '', 162, 162, 0, 16, 0, 1, 1.42857, 20, 1, 0, 7.5211, 2000, 2000, 1, 1, 2, 64, 2048, 0, 6, 72, 5061971, 36000, 44000, 'SmartAI', 0, 1, 61.716899, 10, 1, 1, 1, 0, 1, '', 12340),
(5061972, 0, 'Spectral Cleric (1)', '', '', 160, 160, 0, 16, 0, 1, 1.14286, 20, 1, 0, 4.8326, 2000, 2000, 1, 1, 2, 64, 2048, 0, 6, 72, 5061972, 20000, 28000, 'SmartAI', 0, 1, 11.166321, 10, 1, 1, 1, 0, 0, '', 12340);
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 5061969 AND 5061972;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(5061969, 0, 5548, 1, 1, 12340),
(5061970, 0, 7008, 1, 1, 12340),
(5061971, 0, 5548, 1, 1, 12340),
(5061972, 0, 7008, 1, 1, 12340);
DELETE FROM `creature_template_addon` WHERE `entry` BETWEEN 5061969 AND 5061972;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(5061969, 0, 0, 0, 1, 0, 0, '22650'),
(5061970, 0, 0, 0, 1, 0, 0, '22650'),
(5061971, 0, 0, 0, 1, 0, 0, '22650'),
(5061972, 0, 0, 0, 1, 0, 0, '22650');
DELETE FROM `creature_text` WHERE `CreatureID` = 5061969;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(5061969, 0, 0, 'What, you come for confession?', 12, 0, 100, 0, 0, 0, 0, 0, 'Prelate Ironmane - on aggro'),
(5061969, 1, 0, 'Free... At last...', 12, 0, 100, 0, 0, 0, 0, 0, 'Prelate Ironmane - on death');
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (5061969, 5061970);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(5061969, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Prelate Ironmane - On Aggro - Say Line 0'),
(5061969, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Prelate Ironmane - On Death - Say Line 1'),
(5061969, 0, 2, 0, 0, 0, 100, 0, 1000, 3000, 5000, 8000, 0, 0, 11, 15238, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Prelate Ironmane - In Combat - Cast Holy Smite'),
(5061969, 0, 3, 0, 0, 0, 100, 0, 6000, 9000, 9000, 14000, 0, 0, 11, 14875, 0, 0, 0, 0, 0, 5, 40, 0, 0, 14875, 0, 0, 0, 0, 'Prelate Ironmane - In Combat - Cast Curse of Agony'),
(5061969, 0, 4, 0, 0, 0, 100, 0, 12000, 15000, 14000, 17000, 0, 0, 11, 15785, 0, 0, 0, 0, 0, 5, 30, 1, 1, 0, 0, 0, 0, 0, 'Prelate Ironmane - In Combat - Cast Mana Burn'),
(5061970, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 8000, 10000, 0, 0, 11, 25054, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Spectral Cleric - In Combat - Cast Holy Smite');
DELETE FROM `creature` WHERE `id` IN (5061969, 5061970) AND `guid` BETWEEN 16762000 AND 16762002;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(16762000, 5061969, 825, 209, 209, 7, 1, 0, -278.9, 2323.6, 95.95, 5.92, 7200, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Prelate Ironmane'),
(16762001, 5061970, 825, 209, 209, 7, 1, 0, -275.5, 2326, 95.95, 5.92, 7200, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Spectral Cleric'),
(16762002, 5061970, 825, 209, 209, 7, 1, 0, -276.2, 2319.8, 95.95, 5.92, 7200, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Spectral Cleric');

-- Loot
DELETE FROM `creature_loot_template` WHERE `Entry` IN (5003864, 5003865, 5003869, 5003870, 5003872, 5003873, 5003875, 5003877, 5047131, 5047132, 5047134, 5047135, 5047136, 5047137, 5047138, 5047140, 5047141, 5047143, 5047145, 5047146, 5047231, 5047232, 5046962, 5003887, 5004278, 5046963, 5046964, 5048842, 5049125, 5048851, 5048942, 5048967, 5048968, 5048973, 5048981, 5048985, 5049059, 5049126, 5049130, 5049160, 5049164, 5049184, 5049155, 5049174, 5049186, 5048919, 5048988, 5049187, 5049708, 5049709, 5049710, 5049711, 5049712, 5061969, 5061970, 5061971, 5061972);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(5003864, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5003864, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5003864, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5003865, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5003865, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5003865, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5003869, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5003869, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5003869, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5003870, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5003870, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5003870, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5003872, 752320, 752320, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 134'),
(5003872, 752232, 752232, 5, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5003873, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5003873, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5003873, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5003873, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5003875, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5003875, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5003875, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5003875, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5003877, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5003877, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5003877, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5003877, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047131, 72988, 0, 30, 0, 1, 0, 1, 2, 'Windwool Cloth'),
(5047131, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047131, 752212, 752212, 2, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047131, 752232, 752232, 0.1, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047132, 72988, 0, 30, 0, 1, 0, 1, 2, 'Windwool Cloth'),
(5047132, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047132, 752212, 752212, 2, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047132, 752232, 752232, 0.1, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047134, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5047134, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047134, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047134, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047135, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5047135, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047135, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047135, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047136, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5047136, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047136, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047136, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047137, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5047137, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047137, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047137, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047138, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5047138, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047138, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047138, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047140, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5047140, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047140, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047140, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047141, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5047141, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047141, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047141, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047143, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5047143, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047143, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047143, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047145, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5047145, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047145, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047145, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047146, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5047146, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047146, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047146, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047231, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5047231, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047231, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047231, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5047232, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5047232, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5047232, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5047232, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5046962, 752320, 752320, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 134'),
(5046962, 752232, 752232, 15, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5003887, 752320, 752320, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 134'),
(5003887, 752232, 752232, 15, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5004278, 752320, 752320, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 134'),
(5004278, 752232, 752232, 15, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5046963, 752320, 752320, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 134'),
(5046963, 752232, 752232, 15, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5046964, 752321, 752321, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 138'),
(5046964, 752233, 752233, 35, 0, 1, 0, 1, 1, 'Epics, level 138'),
(5048842, 72988, 0, 30, 0, 1, 0, 1, 2, 'Windwool Cloth'),
(5048842, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5048842, 752261, 752261, 2, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5048842, 752264, 752264, 0.1, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049125, 72988, 0, 30, 0, 1, 0, 1, 2, 'Windwool Cloth'),
(5049125, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5049125, 752261, 752261, 2, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5049125, 752264, 752264, 0.1, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5048851, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5048851, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5048851, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5048851, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5048942, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5048942, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5048942, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5048942, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5048967, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5048967, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5048967, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5048968, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5048968, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5048968, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5048973, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5048973, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5048973, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5048973, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5048981, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5048981, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5048981, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5048981, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5048985, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5048985, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5048985, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5048985, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049059, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5049059, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5049059, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5049059, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049126, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5049126, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5049126, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5049126, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049130, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5049130, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5049130, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5049130, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049160, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5049160, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5049160, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049164, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5049164, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5049164, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5049164, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049184, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5049184, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5049184, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5049184, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049155, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5049155, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5049155, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049174, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5049174, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5049174, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5049174, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049186, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5049186, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5049186, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5049186, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5048919, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5048919, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5048919, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5048919, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5048988, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5048988, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5048988, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5048988, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049187, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5049187, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5049187, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5049187, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049708, 752325, 752325, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 160'),
(5049708, 752264, 752264, 20, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049709, 752325, 752325, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 160'),
(5049709, 752264, 752264, 20, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049710, 752325, 752325, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 160'),
(5049710, 752264, 752264, 20, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049711, 752325, 752325, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 160'),
(5049711, 752264, 752264, 20, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5049712, 752325, 752325, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 160'),
(5049712, 752264, 752264, 40, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5061969, 752320, 752320, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 134'),
(5061969, 752232, 752232, 15, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5061970, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5061970, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5061970, 752212, 752212, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 134'),
(5061970, 752232, 752232, 0.3, 0, 1, 0, 1, 1, 'Epics, level 134'),
(5061971, 752325, 752325, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 160'),
(5061971, 752264, 752264, 20, 0, 1, 0, 1, 1, 'Epics, level 160'),
(5061972, 72988, 0, 45, 0, 1, 0, 1, 4, 'Windwool Cloth'),
(5061972, 89112, 0, 4, 0, 1, 0, 1, 1, 'Mote of Harmony'),
(5061972, 752261, 752261, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 160'),
(5061972, 752264, 752264, 0.3, 0, 1, 0, 1, 1, 'Epics, level 160');

-- The eight quests inside the keep
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 132, `RewardMoney` = 158620, `RewardXPDifficulty` = 6 WHERE `ID` IN (90100, 90101, 90104, 90105);
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 132, `RewardMoney` = 203180, `RewardXPDifficulty` = 7 WHERE `ID` IN (90102, 90106);
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 132, `RewardMoney` = 253800, `RewardXPDifficulty` = 8 WHERE `ID` IN (90103, 90107);

-- Who may enter. Mythic stays shut: nothing is made for it yet.
UPDATE `dungeon_access_template` SET `min_level` = 132 WHERE `id` = 158 AND `map_id` = 825;
UPDATE `dungeon_access_template` SET `min_level` = 158 WHERE `id` = 159 AND `map_id` = 825;
UPDATE `dungeon_access_template` SET `min_level` = 255 WHERE `id` = 160 AND `map_id` = 825;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 825;
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 825;
INSERT INTO `dc_dungeon_mythic_profile` (`map_id`, `name`, `heroic_enabled`, `mythic_enabled`, `base_health_mult`, `heroic_health_mult`, `base_damage_mult`, `heroic_level_normal`, `heroic_level_elite`, `heroic_level_boss`, `mythic_level_normal`, `mythic_level_elite`, `mythic_level_boss`, `death_budget`, `wipe_budget`, `boss_extra_seconds`, `loot_ilvl`, `reward_band`, `spell_level`, `token_reward`) VALUES
(825, 'Shadowfang Keep (Cataclysm)', 0, 0, 1.35, 1, 1.2, 0, 0, 0, 0, 0, 0, 12, 3, 0, 528, 0, 0, 300311);
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 825;
INSERT INTO `dc_dungeon_setup` (`map_id`, `dungeon_name`, `expansion`, `is_unlocked`, `normal_enabled`, `heroic_enabled`, `heroic_scaling_mode`, `mythic_enabled`, `mythic_plus_enabled`, `season_lock`, `notes`) VALUES
(825, 'Shadowfang Keep (Cataclysm)', 3, 1, 1, 1, 0, 0, 0, NULL, 'Silverpine band on map 751: normal 134-140, heroic 160 with its own templates');
