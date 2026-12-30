-- All repairs of 2026-12-29 for maps 750/751, their dungeons and raids, Deepholm and Stonecore: run this one file once (world database)
--
-- It holds the 29 files named below, unchanged and in the right order. Not in it: Firelands (run already) and HyjalCata 345/346 (they need the
-- client files first).
-- Can be run again. Works from the next server start. To take one part back, run the undo file beside its original.

-- ===== 1 of 29: Audit20261229/01_small_repairs.sql

-- Quest repairs on the maps 750 and 751, one herb on 861 (2026-12-29)
--
-- 1. Into the Maw! exists four times. 25617 and 25624 both give the Fang of Lo'Gosh, 25618 and 25623 both the Fang of Goldrinn, and a character
--    can hold only one of each. So the second quest of a pair could not be handed in (329 times between 12-28 22:54 and 12-29 10:08).
--    Now only one of each pair can be taken, as in Cataclysm. A character who already holds both of a pair gives one up.
-- 2. Aviana's Legacy (27874) waited for a quest that nobody can take beside its twin. It follows Forgemaster Pyrendius (25600) now, as in Cataclysm.
-- 3. Elementary! (25303), Return to Duskwhisper (25312) and Prismbreak (14192) still had their old fixed levels (81, 116, 11), so
--    nobody went on after the quest before them. Now they grow with the character, like the rest of their line.
-- 4. The Farmers' Militia (27084, Andorhal): the collar does nothing here, so no player could finish it. Now six Provincial Minutemen have to die.
-- 5. A Twilight Jasmine on map 861 hung 13 yards in the air. It stands on the ground now.
-- Can be run again. Works from the next server start. Undo: 01_small_repairs_revert.sql.

UPDATE `quest_template_addon` SET `ExclusiveGroup` = 25617 WHERE `ID` IN (25617, 25624);
UPDATE `quest_template_addon` SET `ExclusiveGroup` = 25618 WHERE `ID` IN (25618, 25623);

UPDATE `quest_template_addon` SET `PrevQuestID` = 25600 WHERE `ID` = 27874;

UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 110 WHERE `ID` IN (25303, 25312);
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 78 WHERE `ID` = 14192;

UPDATE `quest_template` SET `RequiredNpcOrGo1` = 3644944, `ObjectiveText1` = '', `LogDescription` = 'Kill 6 Provincial Minutemen within Andorhal.' WHERE `ID` = 27084;

UPDATE `gameobject` SET `position_z` = 73.7 WHERE `guid` = 9010201 AND `id` = 3802751;

-- ===== 2 of 29: Audit20261229/02_quest_targets_return_faster.sql

-- Quest targets on map 750 return faster (2026-12-29)
--
-- Ten named enemies came back only after about six minutes (elite: ten), so at most 10 per hour for up to 25 quests taken per hour. Example: 13844 was
-- taken 276 times and handed in 40 times (12-28 22:54 to 12-29 10:08). They return after 30 seconds now.
-- Six groups and the Tainted Wood (26454, 209517) return after 90 instead of 300 seconds.
-- Can be run again. Works from the next server start. Undo: 02_quest_targets_return_faster_revert.sql.

UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 15861611 AND `id` = 3734033; -- Teegan Holloway, quest 13844
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 15860125 AND `id` = 3732862; -- Jorkil the Soulripper, quest 13515
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 16751401 AND `id` = 3734398; -- Nightmare Guardian, quest 13587
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 16330402 AND `id` = 3709877; -- Prince Xavalis, quest 28129
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 16466014 AND `id` = 3636594; -- Lorekeeper Amberwind, quest 14428
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 15860725 AND `id` = 3732970; -- Ritko, quest 13511
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 15830050 AND `id` = 3747842; -- Arch Druid Navarax, quest 28264
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 16464123 AND `id` = 3612759; -- Tideress, quest 26470
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 16330403 AND `id` = 3709516; -- Lord Banehollow, quest 28155
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 3889100 AND `id` = 3636407; -- Bingham Gadgetspring, quest 14383

UPDATE `creature` SET `spawntimesecs` = 90 WHERE `map` = 750 AND `spawntimesecs` = 300 AND `id` IN (3612856, 3636611, 3636890, 3732859, 3733056, 3734248);
UPDATE `gameobject` SET `spawntimesecs` = 90 WHERE `map` = 750 AND `spawntimesecs` = 300 AND `id` = 3781916;

-- ===== 3 of 29: Audit20261229/03_auras_in_every_mode.sql

-- Cataclysm dungeons and raids (644, 645, 670, 671, 754, 755): creatures keep their permanent auras in the higher modes too
--
-- The server reads the addon row of the mode's own creature entry. Those rows were empty, so the auras were missing in heroic, Mythic
-- and 25 player modes: the Conflagration burned nobody, the Azureborne Seer had no Twisted Arcane, the Void Lord no Void Infusion,
-- the Myrmidon no spiked shield, Al'Akir no Fixate. Some rows are looks only. The values are those of the normal mode.
-- Not in here: Sinestra (her script casts Drained) and Evolved Drakonaar (Blade Tempest is an attack of 4 seconds, no state).
-- Heroic groups take a little more damage than before, as meant.
-- Can be run again. Works from the next server start. Undo: 03_auras_in_every_mode_revert.sql.

-- Halls of Origination (644)
UPDATE `creature_template_addon` SET `auras` = '74780' WHERE `entry` = 49292; -- Star Shard
UPDATE `creature_template_addon` SET `auras` = '74869 74880 72242' WHERE `entry` = 49293; -- Spatial Anomaly
UPDATE `creature_template_addon` SET `auras` = '75864' WHERE `entry` = 49299; -- Living Vine
UPDATE `creature_template_addon` SET `auras` = '77458 77470 77591' WHERE `entry` = 49303; -- Void Lord

-- Blackrock Caverns (645)
UPDATE `creature_template_addon` SET `auras` = '74911' WHERE `entry` = 39709; -- Twilight Flame Caller
UPDATE `creature_template_addon` SET `auras` = '18950' WHERE `entry` = 39988; -- Evolved Twilight Zealot
UPDATE `creature_template_addon` SET `auras` = '75083 75077' WHERE `entry` = 39995; -- Conflagration

-- Grim Batol (670)
UPDATE `creature_template_addon` SET `auras` = '8876' WHERE `entry` = 48676; -- Ascended Windwalker
UPDATE `creature_template_addon` SET `auras` = '79446' WHERE `entry` = 48745; -- Azureborne Seer
UPDATE `creature_template_addon` SET `auras` = '79446 76340' WHERE `entry` = 48746; -- Azureborne Seer

-- The Bastion of Twilight (671), 25 players and heroic
UPDATE `creature_template_addon` SET `auras` = '88648 73878' WHERE `entry` = 50131; -- Cho'gall
UPDATE `creature_template_addon` SET `auras` = '88648 73878' WHERE `entry` = 50132; -- Cho'gall
UPDATE `creature_template_addon` SET `auras` = '88648 73878' WHERE `entry` = 50133; -- Cho'gall
UPDATE `creature_template_addon` SET `auras` = '86360 88520' WHERE `entry` = 49897; -- Valiona
UPDATE `creature_template_addon` SET `auras` = '86360 88520' WHERE `entry` = 49898; -- Valiona
UPDATE `creature_template_addon` SET `auras` = '86360 88520' WHERE `entry` = 49899; -- Valiona
UPDATE `creature_template_addon` SET `auras` = '86360 88520' WHERE `entry` = 49903; -- Theralion
UPDATE `creature_template_addon` SET `auras` = '86360 88520' WHERE `entry` = 49904; -- Theralion
UPDATE `creature_template_addon` SET `auras` = '86360 88520' WHERE `entry` = 49905; -- Theralion

-- Throne of the Four Winds (754), 25 players and heroic
UPDATE `creature_template_addon` SET `auras` = '92039' WHERE `entry` = 50203; -- Al'Akir
UPDATE `creature_template_addon` SET `auras` = '92039' WHERE `entry` = 50217; -- Al'Akir
UPDATE `creature_template_addon` SET `auras` = '92039' WHERE `entry` = 50231; -- Al'Akir

-- Lost City of the Tol'vir (755)
UPDATE `creature_template_addon` SET `auras` = '82671' WHERE `entry` = 49321; -- Oathsworn Myrmidon

-- Two Conflagrations on patrol: the row for their path hid the aura in every mode.
UPDATE `creature_addon` SET `auras` = '75083 75077' WHERE `guid` IN (9645121, 9645122);

-- ===== 4 of 29: Audit20261229/04_level130_raid_items.sql

-- Timbermaw Hold (819) and Emerald Sanctum (824): weapon damage and armour of their items
--
-- The items of the two level 130 raids kept old damage and armour values when the rest of the band moved to the Cataclysm curves:
-- a two-handed axe of item level 450 did 502 damage per second, an ordinary dungeon axe of item level 446 does 1402 (even one for
-- level 113 does 948). Cloth had about a third of the armour of other cloth, leather and mail about half.
-- 41 weapons and 116 pieces of armour now follow the same curve as every other item of the band. Stats stay as they are.
-- Items that players already own change as well. Can be run again. Works from the next server start.
-- Undo: 04_level130_raid_items_revert.sql.

UPDATE `item_template` SET `armor` = 1592 WHERE `entry` = 410000; -- Ursine Cowl
UPDATE `item_template` SET `armor` = 1989 WHERE `entry` = 410001; -- Bonecarved Helm
UPDATE `item_template` SET `armor` = 2714 WHERE `entry` = 410002; -- Denwarden's Faceguard
UPDATE `item_template` SET `armor` = 1470 WHERE `entry` = 410004; -- Ursine Mantle
UPDATE `item_template` SET `armor` = 1836 WHERE `entry` = 410005; -- Bonecarved Spaulders
UPDATE `item_template` SET `armor` = 2505 WHERE `entry` = 410006; -- Denwarden's Shoulderguards
UPDATE `item_template` SET `armor` = 1960 WHERE `entry` = 410008; -- Ursine Robes
UPDATE `item_template` SET `armor` = 2448 WHERE `entry` = 410009; -- Bonecarved Vest
UPDATE `item_template` SET `armor` = 3341 WHERE `entry` = 410010; -- Denwarden's Hauberk
UPDATE `item_template` SET `armor` = 1102 WHERE `entry` = 410012; -- Ursine Cord
UPDATE `item_template` SET `armor` = 1377 WHERE `entry` = 410013; -- Bonecarved Belt
UPDATE `item_template` SET `armor` = 1879 WHERE `entry` = 410014; -- Denwarden's Girdle
UPDATE `item_template` SET `armor` = 1715 WHERE `entry` = 410016; -- Ursine Leggings
UPDATE `item_template` SET `armor` = 2142 WHERE `entry` = 410017; -- Bonecarved Britches
UPDATE `item_template` SET `armor` = 2923 WHERE `entry` = 410018; -- Denwarden's Greaves
UPDATE `item_template` SET `armor` = 1347 WHERE `entry` = 410020; -- Ursine Slippers
UPDATE `item_template` SET `armor` = 1683 WHERE `entry` = 410021; -- Bonecarved Boots
UPDATE `item_template` SET `armor` = 2297 WHERE `entry` = 410022; -- Denwarden's Sabatons
UPDATE `item_template` SET `armor` = 857 WHERE `entry` = 410024; -- Ursine Cuffs
UPDATE `item_template` SET `armor` = 1071 WHERE `entry` = 410025; -- Bonecarved Bracers
UPDATE `item_template` SET `armor` = 1462 WHERE `entry` = 410026; -- Denwarden's Wristguards
UPDATE `item_template` SET `armor` = 1225 WHERE `entry` = 410028; -- Ursine Gloves
UPDATE `item_template` SET `armor` = 1530 WHERE `entry` = 410029; -- Bonecarved Grips
UPDATE `item_template` SET `armor` = 2088 WHERE `entry` = 410030; -- Denwarden's Gauntlets
UPDATE `item_template` SET `armor` = 980 WHERE `entry` = 410033; -- Ursine Cloak
UPDATE `item_template` SET `dmg_min1` = 1134, `dmg_max1` = 2104 WHERE `entry` = 410038; -- Denwarden's Axe
UPDATE `item_template` SET `dmg_min1` = 1283, `dmg_max1` = 2387 WHERE `entry` = 410039; -- Denwarden's Mace
UPDATE `item_template` SET `dmg_min1` = 1965, `dmg_max1` = 3648 WHERE `entry` = 410040; -- Ursine Blade
UPDATE `item_template` SET `dmg_min1` = 1358, `dmg_max1` = 2528 WHERE `entry` = 410041; -- Denwarden's Dagger
UPDATE `item_template` SET `dmg_min1` = 2245, `dmg_max1` = 3368 WHERE `entry` = 410042; -- Nightmare-Bound Claw
UPDATE `item_template` SET `dmg_min1` = 4074, `dmg_max1` = 6114 WHERE `entry` = 410043; -- Bonecarved Greataxe
UPDATE `item_template` SET `dmg_min1` = 4188, `dmg_max1` = 6290 WHERE `entry` = 410044; -- Nightmare-Bound Maul
UPDATE `item_template` SET `dmg_min1` = 4074, `dmg_max1` = 6114 WHERE `entry` = 410045; -- Ursine Halberd
UPDATE `item_template` SET `dmg_min1` = 3954, `dmg_max1` = 5942 WHERE `entry` = 410046; -- Ursine Greatsword
UPDATE `item_template` SET `dmg_min1` = 797, `dmg_max1` = 1470 WHERE `entry` = 410047; -- Ursine Staff
UPDATE `item_template` SET `dmg_min1` = 3193, `dmg_max1` = 5248 WHERE `entry` = 410050; -- Denwarden's Longbow
UPDATE `item_template` SET `dmg_min1` = 2319, `dmg_max1` = 3793 WHERE `entry` = 410051; -- Ursine Rifle
UPDATE `item_template` SET `dmg_min1` = 3688, `dmg_max1` = 5044 WHERE `entry` = 410052; -- Denwarden's Crossbow
UPDATE `item_template` SET `dmg_min1` = 3167, `dmg_max1` = 5882 WHERE `entry` = 410053; -- Ursine Wand
UPDATE `item_template` SET `armor` = 1592 WHERE `entry` = 410100; -- Verdant Cowl
UPDATE `item_template` SET `armor` = 1989 WHERE `entry` = 410101; -- Dreamscale Helm
UPDATE `item_template` SET `armor` = 2714 WHERE `entry` = 410102; -- Wakener's Faceguard
UPDATE `item_template` SET `armor` = 1470 WHERE `entry` = 410104; -- Verdant Mantle
UPDATE `item_template` SET `armor` = 1836 WHERE `entry` = 410105; -- Dreamscale Spaulders
UPDATE `item_template` SET `armor` = 2505 WHERE `entry` = 410106; -- Wakener's Shoulderguards
UPDATE `item_template` SET `armor` = 1960 WHERE `entry` = 410108; -- Verdant Robes
UPDATE `item_template` SET `armor` = 2448 WHERE `entry` = 410109; -- Dreamscale Vest
UPDATE `item_template` SET `armor` = 3341 WHERE `entry` = 410110; -- Wakener's Hauberk
UPDATE `item_template` SET `armor` = 1102 WHERE `entry` = 410112; -- Verdant Cord
UPDATE `item_template` SET `armor` = 1377 WHERE `entry` = 410113; -- Dreamscale Belt
UPDATE `item_template` SET `armor` = 1879 WHERE `entry` = 410114; -- Wakener's Girdle
UPDATE `item_template` SET `armor` = 1715 WHERE `entry` = 410116; -- Verdant Leggings
UPDATE `item_template` SET `armor` = 2142 WHERE `entry` = 410117; -- Dreamscale Britches
UPDATE `item_template` SET `armor` = 2923 WHERE `entry` = 410118; -- Wakener's Greaves
UPDATE `item_template` SET `armor` = 1347 WHERE `entry` = 410120; -- Verdant Slippers
UPDATE `item_template` SET `armor` = 1683 WHERE `entry` = 410121; -- Dreamscale Boots
UPDATE `item_template` SET `armor` = 2297 WHERE `entry` = 410122; -- Wakener's Sabatons
UPDATE `item_template` SET `armor` = 857 WHERE `entry` = 410124; -- Verdant Cuffs
UPDATE `item_template` SET `armor` = 1071 WHERE `entry` = 410125; -- Dreamscale Bracers
UPDATE `item_template` SET `armor` = 1462 WHERE `entry` = 410126; -- Wakener's Wristguards
UPDATE `item_template` SET `armor` = 1225 WHERE `entry` = 410128; -- Verdant Gloves
UPDATE `item_template` SET `armor` = 1530 WHERE `entry` = 410129; -- Dreamscale Grips
UPDATE `item_template` SET `armor` = 2088 WHERE `entry` = 410130; -- Wakener's Gauntlets
UPDATE `item_template` SET `armor` = 980 WHERE `entry` = 410133; -- Verdant Cloak
UPDATE `item_template` SET `dmg_min1` = 1134, `dmg_max1` = 2104 WHERE `entry` = 410138; -- Wakener's Axe
UPDATE `item_template` SET `dmg_min1` = 1283, `dmg_max1` = 2387 WHERE `entry` = 410139; -- Wakener's Mace
UPDATE `item_template` SET `dmg_min1` = 1965, `dmg_max1` = 3648 WHERE `entry` = 410140; -- Verdant Blade
UPDATE `item_template` SET `dmg_min1` = 1358, `dmg_max1` = 2528 WHERE `entry` = 410141; -- Wakener's Dagger
UPDATE `item_template` SET `dmg_min1` = 2245, `dmg_max1` = 3368 WHERE `entry` = 410142; -- Emerald Claw
UPDATE `item_template` SET `dmg_min1` = 4074, `dmg_max1` = 6114 WHERE `entry` = 410143; -- Dreamscale Greataxe
UPDATE `item_template` SET `dmg_min1` = 4188, `dmg_max1` = 6290 WHERE `entry` = 410144; -- Emerald Maul
UPDATE `item_template` SET `dmg_min1` = 4074, `dmg_max1` = 6114 WHERE `entry` = 410145; -- Verdant Halberd
UPDATE `item_template` SET `dmg_min1` = 3954, `dmg_max1` = 5942 WHERE `entry` = 410146; -- Verdant Greatsword
UPDATE `item_template` SET `dmg_min1` = 797, `dmg_max1` = 1470 WHERE `entry` = 410147; -- Verdant Staff
UPDATE `item_template` SET `dmg_min1` = 3193, `dmg_max1` = 5248 WHERE `entry` = 410150; -- Wakener's Longbow
UPDATE `item_template` SET `dmg_min1` = 2319, `dmg_max1` = 3793 WHERE `entry` = 410151; -- Verdant Rifle
UPDATE `item_template` SET `dmg_min1` = 3688, `dmg_max1` = 5044 WHERE `entry` = 410152; -- Wakener's Crossbow
UPDATE `item_template` SET `dmg_min1` = 3167, `dmg_max1` = 5882 WHERE `entry` = 410153; -- Verdant Wand
UPDATE `item_template` SET `armor` = 3094 WHERE `entry` = 410202; -- Timbermaw Defenders
UPDATE `item_template` SET `armor` = 2088 WHERE `entry` = 410204; -- Weaponmaster's Gauntlets
UPDATE `item_template` SET `armor` = 1225 WHERE `entry` = 410205; -- Furbolg Medicine Handwraps
UPDATE `item_template` SET `armor` = 2415 WHERE `entry` = 410206; -- Bramblehide Breastplate
UPDATE `item_template` SET `dmg_min1` = 1525, `dmg_max1` = 2843 WHERE `entry` = 410207; -- Claw of Reckless Abandon
UPDATE `item_template` SET `armor` = 1462 WHERE `entry` = 410208; -- Relentless Tracker's Wristguards
UPDATE `item_template` SET `armor` = 1377 WHERE `entry` = 410210; -- Tealeaf Waistwrap
UPDATE `item_template` SET `dmg_min1` = 25, `dmg_max1` = 7789 WHERE `entry` = 410211; -- Twig of Untamed Magics
UPDATE `item_template` SET `dmg_min1` = 1525, `dmg_max1` = 2843 WHERE `entry` = 410212; -- Denrender, Hatchet of the Subterranean Hunter
UPDATE `item_template` SET `armor` = 2566 WHERE `entry` = 410215; -- Spore-laden Girdle
UPDATE `item_template` SET `armor` = 993 WHERE `entry` = 410216; -- Drape of Contagion
UPDATE `item_template` SET `armor` = 1706 WHERE `entry` = 410217; -- Hazardous Environment Stompers
UPDATE `item_template` SET `armor` = 1715 WHERE `entry` = 410220; -- Leggings of Pulsating Pustules
UPDATE `item_template` SET `dmg_min1` = 4199, `dmg_max1` = 6279 WHERE `entry` = 410221; -- Corrosion
UPDATE `item_template` SET `armor` = 2751 WHERE `entry` = 410223; -- Visor of the Mending Cracks
UPDATE `item_template` SET `armor` = 1592 WHERE `entry` = 410226; -- Crown of Draenic Corruption
UPDATE `item_template` SET `armor` = 1366 WHERE `entry` = 410229; -- Furbolg Medicine Footwraps
UPDATE `item_template` SET `armor` = 993 WHERE `entry` = 410230; -- Drape of Bestial Ferocity
UPDATE `item_template` SET `armor` = 2540 WHERE `entry` = 410232; -- Mantle of the Den Watcher
UPDATE `item_template` SET `dmg_min1` = 1294, `dmg_max1` = 2160 WHERE `entry` = 410233; -- Beacon of the Emerald Dream
UPDATE `item_template` SET `armor` = 980 WHERE `entry` = 410235; -- Slumberweave Cloak
UPDATE `item_template` SET `armor` = 1242 WHERE `entry` = 410237; -- Earth Warder's Grasp
UPDATE `item_template` SET `armor` = 1396 WHERE `entry` = 410238; -- Sash of the Pathfinder
UPDATE `item_template` SET `armor` = 1861 WHERE `entry` = 410239; -- Moonblessed Spaulders
UPDATE `item_template` SET `dmg_min1` = 4048, `dmg_max1` = 6721 WHERE `entry` = 410243; -- Maw of Gluttony
UPDATE `item_template` SET `armor` = 1861 WHERE `entry` = 410244; -- Pauldrons of Sinister Intent
UPDATE `item_template` SET `armor` = 1366 WHERE `entry` = 410245; -- Treads of the Blighted Messenger
UPDATE `item_template` SET `dmg_min1` = 472, `dmg_max1` = 1147 WHERE `entry` = 410248; -- Fang of the First Called
UPDATE `item_template` SET `dmg_min1` = 3278, `dmg_max1` = 5745 WHERE `entry` = 410250; -- Recurve of the Last Stand
UPDATE `item_template` SET `armor` = 1879 WHERE `entry` = 410251; -- Crystal Encrusted Girdle
UPDATE `item_template` SET `armor` = 980 WHERE `entry` = 410253; -- Cloak of the Unfortunate
UPDATE `item_template` SET `armor` = 3422 WHERE `entry` = 410254; -- Digested Slayer's Pauldrons
UPDATE `item_template` SET `armor` = 1118 WHERE `entry` = 410255; -- Igniter's Scorchcloth
UPDATE `item_template` SET `dmg_min1` = 4071, `dmg_max1` = 6116 WHERE `entry` = 410256; -- Pysan's New Greatsword
UPDATE `item_template` SET `dmg_min1` = 2594, `dmg_max1` = 4809 WHERE `entry` = 410257; -- Elberetha's Scepter of Agitation
UPDATE `item_template` SET `dmg_min1` = 1884, `dmg_max1` = 3355 WHERE `entry` = 410258; -- Trifang Shredders
UPDATE `item_template` SET `armor` = 2409 WHERE `entry` = 410262; -- Dreamwind Threads
UPDATE `item_template` SET `armor` = 899 WHERE `entry` = 410263; -- Cuffs of the Enlightened
UPDATE `item_template` SET `dmg_min1` = 3476, `dmg_max1` = 6428 WHERE `entry` = 410264; -- Maw of Spewing Malignity
UPDATE `item_template` SET `armor` = 1926 WHERE `entry` = 410266; -- Spaulders of Unresolved Regrets
UPDATE `item_template` SET `armor` = 1285 WHERE `entry` = 410268; -- Gloves of Sudden Betrayal
UPDATE `item_template` SET `armor` = 1028 WHERE `entry` = 410269; -- Ironweave Chaincloak
UPDATE `item_template` SET `dmg_min1` = 4024, `dmg_max1` = 7478 WHERE `entry` = 410270; -- Vor'ethil, the Broken Shadow
UPDATE `item_template` SET `armor` = 3273 WHERE `entry` = 410271; -- Breastplate of the Wild God
UPDATE `item_template` SET `armor` = 1949 WHERE `entry` = 410272; -- Helmet of Natural Benevolence
UPDATE `item_template` SET `armor` = 2099 WHERE `entry` = 410273; -- Leggings of Untamed Strength
UPDATE `item_template` SET `armor` = 869 WHERE `entry` = 410277; -- Furbolg Medicine Wristwraps
UPDATE `item_template` SET `armor` = 2851 WHERE `entry` = 410278; -- Timbermaw Protectors
UPDATE `item_template` SET `armor` = 2963 WHERE `entry` = 410286; -- Legguards of the Den Watcher
UPDATE `item_template` SET `armor` = 1614 WHERE `entry` = 410287; -- Earth Warder's Visage
UPDATE `item_template` SET `armor` = 1086 WHERE `entry` = 410288; -- Moonblessed Bracers
UPDATE `item_template` SET `armor` = 1683 WHERE `entry` = 410289; -- Treads of the Pathfinder
UPDATE `item_template` SET `armor` = 1432 WHERE `entry` = 410292; -- Bracelet of the Visionary
UPDATE `item_template` SET `armor` = 1050 WHERE `entry` = 410293; -- Bracelet of the Ravager
UPDATE `item_template` SET `armor` = 840 WHERE `entry` = 410294; -- Bracelet of the Oracle
UPDATE `item_template` SET `armor` = 1592 WHERE `entry` = 410295; -- Guile of the Stag
UPDATE `item_template` SET `armor` = 1470 WHERE `entry` = 410296; -- Burden of the Stag
UPDATE `item_template` SET `armor` = 1960 WHERE `entry` = 410297; -- Embrace of the Stag
UPDATE `item_template` SET `armor` = 1225 WHERE `entry` = 410298; -- Grasp of the Stag
UPDATE `item_template` SET `armor` = 1715 WHERE `entry` = 410299; -- Vigor of the Stag
UPDATE `item_template` SET `armor` = 1347 WHERE `entry` = 410300; -- Path of the Stag
UPDATE `item_template` SET `armor` = 1989 WHERE `entry` = 410301; -- Guile of the Ursa
UPDATE `item_template` SET `armor` = 1836 WHERE `entry` = 410302; -- Burden of the Ursa
UPDATE `item_template` SET `armor` = 2448 WHERE `entry` = 410303; -- Embrace of the Ursa
UPDATE `item_template` SET `armor` = 1530 WHERE `entry` = 410304; -- Grasp of the Ursa
UPDATE `item_template` SET `armor` = 2142 WHERE `entry` = 410305; -- Vigor of the Ursa
UPDATE `item_template` SET `armor` = 1683 WHERE `entry` = 410306; -- Path of the Ursa
UPDATE `item_template` SET `armor` = 2714 WHERE `entry` = 410307; -- Guile of the Hippogryph
UPDATE `item_template` SET `armor` = 2505 WHERE `entry` = 410308; -- Burden of the Hippogryph
UPDATE `item_template` SET `armor` = 3341 WHERE `entry` = 410309; -- Embrace of the Hippogryph
UPDATE `item_template` SET `armor` = 2088 WHERE `entry` = 410310; -- Grasp of the Hippogryph
UPDATE `item_template` SET `armor` = 2923 WHERE `entry` = 410311; -- Vigor of the Hippogryph
UPDATE `item_template` SET `armor` = 2297 WHERE `entry` = 410312; -- Path of the Hippogryph
UPDATE `item_template` SET `armor` = 1592 WHERE `entry` = 410319; -- Guile of the Deer
UPDATE `item_template` SET `armor` = 1470 WHERE `entry` = 410320; -- Burden of the Deer
UPDATE `item_template` SET `armor` = 1960 WHERE `entry` = 410321; -- Embrace of the Deer
UPDATE `item_template` SET `armor` = 1225 WHERE `entry` = 410322; -- Grasp of the Deer
UPDATE `item_template` SET `armor` = 1715 WHERE `entry` = 410323; -- Vigor of the Deer
UPDATE `item_template` SET `armor` = 1347 WHERE `entry` = 410324; -- Path of the Deer

UPDATE `version` SET `cache_id` = `cache_id` + 1;

-- ===== 5 of 29: Audit20261229/05_nodes_on_the_ground.sql

-- Maps 750 and 751: ore veins and herbs that hung in the air or lay under the ground
--
-- These 196 nodes still had the height of the old ground of Kalimdor and the Eastern Kingdoms. Cataclysm's land is higher or lower there,
-- so 93 hung in the air (up to 90 yards) and 95 were buried (up to 55 yards), where nobody can see or reach them.
-- 188 get the height of the ground (server map files). 8 go: land herbs in the open sea, and one inside a mountain.
-- Can be run again. Works from the next server start. Undo: 05_nodes_on_the_ground_revert.sql.

-- Map 750
UPDATE `gameobject` SET `position_z` = 1257.41 WHERE `guid` = 9735147 AND `id` = 3802703; -- Bitterblossom, was 1256.3
UPDATE `gameobject` SET `position_z` = 899.71 WHERE `guid` = 12517015 AND `id` = 3601735; -- Iron Deposit, was 912.5
UPDATE `gameobject` SET `position_z` = 1149.82 WHERE `guid` = 12611127 AND `id` = 3802747; -- Cinderbloom, was 1148.5
UPDATE `gameobject` SET `position_z` = 23.36 WHERE `guid` = 15050066 AND `id` = 3601622; -- Bruiseweed, was 32.0
UPDATE `gameobject` SET `position_z` = 15.36 WHERE `guid` = 15050079 AND `id` = 3802749; -- Azshara's Veil, was 35.4
UPDATE `gameobject` SET `position_z` = -5.64 WHERE `guid` = 15050351 AND `id` = 3602045; -- Stranglekelp, was -10.3
UPDATE `gameobject` SET `position_z` = 911.01 WHERE `guid` = 15050666 AND `id` = 3775404; -- Rich Thorium Vein, was 912.4
UPDATE `gameobject` SET `position_z` = 567.58 WHERE `guid` = 15051063 AND `id` = 3802750; -- Heartblossom, was 580.5
UPDATE `gameobject` SET `position_z` = 554.23 WHERE `guid` = 15051064 AND `id` = 3802750; -- Heartblossom, was 551.9
UPDATE `gameobject` SET `position_z` = 486.91 WHERE `guid` = 15051078 AND `id` = 3776639; -- Dreamfoil, was 485.7
UPDATE `gameobject` SET `position_z` = 567.99 WHERE `guid` = 15051090 AND `id` = 3802747; -- Cinderbloom, was 575.9
UPDATE `gameobject` SET `position_z` = 565.23 WHERE `guid` = 15051092 AND `id` = 3776641; -- Plaguebloom, was 563.8
UPDATE `gameobject` SET `position_z` = 1130.41 WHERE `guid` = 15051093 AND `id` = 3802751; -- Twilight Jasmine, was 1127.0
UPDATE `gameobject` SET `position_z` = 23.63 WHERE `guid` = 15801178 AND `id` = 3901617; -- Silverleaf, was 25.1
UPDATE `gameobject` SET `position_z` = 24.3 WHERE `guid` = 15801179 AND `id` = 3802748; -- Stormvine, was 51.3
UPDATE `gameobject` SET `position_z` = 21.72 WHERE `guid` = 15801181 AND `id` = 3901617; -- Silverleaf, was 18.8
UPDATE `gameobject` SET `position_z` = 39.53 WHERE `guid` = 15801182 AND `id` = 3802749; -- Azshara's Veil, was 37.3
UPDATE `gameobject` SET `position_z` = 52.03 WHERE `guid` = 15801193 AND `id` = 3802748; -- Stormvine, was 45.1
UPDATE `gameobject` SET `position_z` = 49.67 WHERE `guid` = 15801220 AND `id` = 3901731; -- Copper Vein, was 47.9
UPDATE `gameobject` SET `position_z` = 1.66 WHERE `guid` = 15801224 AND `id` = 3901731; -- Copper Vein, was 3.5
UPDATE `gameobject` SET `position_z` = 433.86 WHERE `guid` = 15801268 AND `id` = 4076636; -- Sungrass, was 438.9
UPDATE `gameobject` SET `position_z` = 335.54 WHERE `guid` = 15801271 AND `id` = 4076637; -- Gromsblood, was 333.4
UPDATE `gameobject` SET `position_z` = 397.41 WHERE `guid` = 15801310 AND `id` = 4076640; -- Mountain Silversage, was 411.4
UPDATE `gameobject` SET `position_z` = 237.1 WHERE `guid` = 15801318 AND `id` = 3802750; -- Heartblossom, was 239.4
UPDATE `gameobject` SET `position_z` = 419.94 WHERE `guid` = 15801328 AND `id` = 3802747; -- Cinderbloom, was 416.5
UPDATE `gameobject` SET `position_z` = 437.48 WHERE `guid` = 15801348 AND `id` = 3802750; -- Heartblossom, was 433.9
UPDATE `gameobject` SET `position_z` = 231.56 WHERE `guid` = 15801380 AND `id` = 4076645; -- Mithril Deposit, was 230.4
UPDATE `gameobject` SET `position_z` = 231.56 WHERE `guid` = 15801403 AND `id` = 3802738; -- Elementium Vein, was 230.4
UPDATE `gameobject` SET `position_z` = 877.45 WHERE `guid` = 15801449 AND `id` = 3802752; -- Whiptail, was 874.8
UPDATE `gameobject` SET `position_z` = 176.81 WHERE `guid` = 15801660 AND `id` = 3802748; -- Stormvine, was 175.2
UPDATE `gameobject` SET `position_z` = 15.4 WHERE `guid` = 15850201 AND `id` = 4077750; -- Lunar Fungal Bloom, was 21.9
UPDATE `gameobject` SET `position_z` = 13.95 WHERE `guid` = 15850202 AND `id` = 4077750; -- Lunar Fungal Bloom, was 21.7
UPDATE `gameobject` SET `position_z` = 14.49 WHERE `guid` = 15850203 AND `id` = 4077750; -- Lunar Fungal Bloom, was 21.8
UPDATE `gameobject` SET `position_z` = 2.69 WHERE `guid` = 15850207 AND `id` = 4077750; -- Lunar Fungal Bloom, was 26.0
UPDATE `gameobject` SET `position_z` = 13.08 WHERE `guid` = 15850210 AND `id` = 4077750; -- Lunar Fungal Bloom, was 21.1
UPDATE `gameobject` SET `position_z` = 11.06 WHERE `guid` = 15850212 AND `id` = 4077750; -- Lunar Fungal Bloom, was 21.9
UPDATE `gameobject` SET `position_z` = 19.41 WHERE `guid` = 15850220 AND `id` = 4077750; -- Lunar Fungal Bloom, was 31.1
UPDATE `gameobject` SET `position_z` = 18.91 WHERE `guid` = 15850350 AND `id` = 3901617; -- Silverleaf, was 46.8
UPDATE `gameobject` SET `position_z` = 28.4 WHERE `guid` = 15850355 AND `id` = 3901617; -- Silverleaf, was 32.4
UPDATE `gameobject` SET `position_z` = 58.07 WHERE `guid` = 15850356 AND `id` = 3901617; -- Silverleaf, was 28.3
UPDATE `gameobject` SET `position_z` = 21.5 WHERE `guid` = 15850358 AND `id` = 3802748; -- Stormvine, was 30.2
UPDATE `gameobject` SET `position_z` = 27.22 WHERE `guid` = 15850359 AND `id` = 3901617; -- Silverleaf, was 33.2
UPDATE `gameobject` SET `position_z` = -7.14 WHERE `guid` = 15850361 AND `id` = 3802749; -- Azshara's Veil, was 40.1
UPDATE `gameobject` SET `position_z` = 0.45 WHERE `guid` = 15850363 AND `id` = 3802748; -- Stormvine, was 37.3
UPDATE `gameobject` SET `position_z` = 17.73 WHERE `guid` = 15850366 AND `id` = 3901617; -- Silverleaf, was 31.3
UPDATE `gameobject` SET `position_z` = 44.67 WHERE `guid` = 15850367 AND `id` = 3901617; -- Silverleaf, was 51.0
UPDATE `gameobject` SET `position_z` = 32.66 WHERE `guid` = 15850377 AND `id` = 3802748; -- Stormvine, was 37.6
UPDATE `gameobject` SET `position_z` = 0.91 WHERE `guid` = 15850380 AND `id` = 3901618; -- Peacebloom, was 36.9
UPDATE `gameobject` SET `position_z` = 26.23 WHERE `guid` = 15850382 AND `id` = 3802748; -- Stormvine, was 30.8
UPDATE `gameobject` SET `position_z` = 59.48 WHERE `guid` = 15850385 AND `id` = 3901618; -- Peacebloom, was 58.4
UPDATE `gameobject` SET `position_z` = 22.62 WHERE `guid` = 15850386 AND `id` = 3802748; -- Stormvine, was 34.2
UPDATE `gameobject` SET `position_z` = -53.48 WHERE `guid` = 15850387 AND `id` = 3802749; -- Azshara's Veil, was 36.1
UPDATE `gameobject` SET `position_z` = 0.43 WHERE `guid` = 15850389 AND `id` = 3802749; -- Azshara's Veil, was 40.5
UPDATE `gameobject` SET `position_z` = 0.25 WHERE `guid` = 15850393 AND `id` = 3901619; -- Earthroot, was 24.4
UPDATE `gameobject` SET `position_z` = 68.16 WHERE `guid` = 15850394 AND `id` = 3802748; -- Stormvine, was 71.7
UPDATE `gameobject` SET `position_z` = 0.82 WHERE `guid` = 15850395 AND `id` = 3901619; -- Earthroot, was 29.9
UPDATE `gameobject` SET `position_z` = 37.47 WHERE `guid` = 15850399 AND `id` = 3802748; -- Stormvine, was 41.4
UPDATE `gameobject` SET `position_z` = 17.14 WHERE `guid` = 15850401 AND `id` = 3802749; -- Azshara's Veil, was 44.6
UPDATE `gameobject` SET `position_z` = 84.36 WHERE `guid` = 15850403 AND `id` = 3802748; -- Stormvine, was 88.5
UPDATE `gameobject` SET `position_z` = 36.46 WHERE `guid` = 15850408 AND `id` = 3802748; -- Stormvine, was 47.8
UPDATE `gameobject` SET `position_z` = 2.76 WHERE `guid` = 15850409 AND `id` = 3802748; -- Stormvine, was 21.6
UPDATE `gameobject` SET `position_z` = 3.43 WHERE `guid` = 15850410 AND `id` = 3802749; -- Azshara's Veil, was 4.5
UPDATE `gameobject` SET `position_z` = -0.95 WHERE `guid` = 15850411 AND `id` = 3901620; -- Mageroyal, was 11.8
UPDATE `gameobject` SET `position_z` = -1.05 WHERE `guid` = 15850412 AND `id` = 3802748; -- Stormvine, was 16.2
UPDATE `gameobject` SET `position_z` = 24.07 WHERE `guid` = 15850414 AND `id` = 3901620; -- Mageroyal, was 13.3
UPDATE `gameobject` SET `position_z` = 10.16 WHERE `guid` = 15850416 AND `id` = 3901620; -- Mageroyal, was 16.1
UPDATE `gameobject` SET `position_z` = 2.93 WHERE `guid` = 15850419 AND `id` = 3802749; -- Azshara's Veil, was 20.1
UPDATE `gameobject` SET `position_z` = 4.88 WHERE `guid` = 15850421 AND `id` = 3802749; -- Azshara's Veil, was 15.3
UPDATE `gameobject` SET `position_z` = 67.69 WHERE `guid` = 15850422 AND `id` = 3802748; -- Stormvine, was 31.1
UPDATE `gameobject` SET `position_z` = 6.48 WHERE `guid` = 15850429 AND `id` = 3901620; -- Mageroyal, was 14.6
UPDATE `gameobject` SET `position_z` = 29.36 WHERE `guid` = 15850433 AND `id` = 3802748; -- Stormvine, was 33.7
UPDATE `gameobject` SET `position_z` = 6.14 WHERE `guid` = 15850435 AND `id` = 3901620; -- Mageroyal, was 7.2
UPDATE `gameobject` SET `position_z` = 15.08 WHERE `guid` = 15850436 AND `id` = 3802749; -- Azshara's Veil, was 17.7
UPDATE `gameobject` SET `position_z` = 19.98 WHERE `guid` = 15850437 AND `id` = 3901620; -- Mageroyal, was 24.1
UPDATE `gameobject` SET `position_z` = 11.33 WHERE `guid` = 15850438 AND `id` = 3802749; -- Azshara's Veil, was 14.3
UPDATE `gameobject` SET `position_z` = 2.44 WHERE `guid` = 15850441 AND `id` = 3901620; -- Mageroyal, was 41.9
UPDATE `gameobject` SET `position_z` = -3.92 WHERE `guid` = 15850442 AND `id` = 3802749; -- Azshara's Veil, was 28.8
UPDATE `gameobject` SET `position_z` = 68.84 WHERE `guid` = 15850444 AND `id` = 3802748; -- Stormvine, was 62.6
UPDATE `gameobject` SET `position_z` = 31.09 WHERE `guid` = 15850445 AND `id` = 3802748; -- Stormvine, was 38.8
UPDATE `gameobject` SET `position_z` = 34.42 WHERE `guid` = 15850446 AND `id` = 3802749; -- Azshara's Veil, was 32.9
UPDATE `gameobject` SET `position_z` = 4.0 WHERE `guid` = 15850447 AND `id` = 3802748; -- Stormvine, was 31.3
UPDATE `gameobject` SET `position_z` = 12.73 WHERE `guid` = 15850448 AND `id` = 3901621; -- Briarthorn, was 22.4
UPDATE `gameobject` SET `position_z` = 14.4 WHERE `guid` = 15850453 AND `id` = 3802749; -- Azshara's Veil, was 31.5
UPDATE `gameobject` SET `position_z` = -48.52 WHERE `guid` = 15850454 AND `id` = 3802748; -- Stormvine, was 45.3
UPDATE `gameobject` SET `position_z` = 17.22 WHERE `guid` = 15850458 AND `id` = 3802748; -- Stormvine, was 37.0
UPDATE `gameobject` SET `position_z` = 47.18 WHERE `guid` = 15850462 AND `id` = 3802748; -- Stormvine, was 52.2
UPDATE `gameobject` SET `position_z` = 42.84 WHERE `guid` = 15850465 AND `id` = 3802748; -- Stormvine, was 41.4
UPDATE `gameobject` SET `position_z` = 11.96 WHERE `guid` = 15850468 AND `id` = 3802748; -- Stormvine, was 21.0
UPDATE `gameobject` SET `position_z` = 20.61 WHERE `guid` = 15850469 AND `id` = 3802748; -- Stormvine, was 23.9
UPDATE `gameobject` SET `position_z` = 27.83 WHERE `guid` = 15850475 AND `id` = 3802749; -- Azshara's Veil, was 33.0
UPDATE `gameobject` SET `position_z` = 27.43 WHERE `guid` = 15850477 AND `id` = 3901622; -- Bruiseweed, was 33.7
UPDATE `gameobject` SET `position_z` = 1.72 WHERE `guid` = 15850478 AND `id` = 3802749; -- Azshara's Veil, was 3.2
UPDATE `gameobject` SET `position_z` = 24.1 WHERE `guid` = 15850479 AND `id` = 3802748; -- Stormvine, was 31.7
UPDATE `gameobject` SET `position_z` = -3.91 WHERE `guid` = 15850481 AND `id` = 3802749; -- Azshara's Veil, was -12.1
UPDATE `gameobject` SET `position_z` = -1.9 WHERE `guid` = 15850482 AND `id` = 3802749; -- Azshara's Veil, was -4.4
UPDATE `gameobject` SET `position_z` = -9.73 WHERE `guid` = 15850485 AND `id` = 3802748; -- Stormvine, was -15.8
UPDATE `gameobject` SET `position_z` = -0.88 WHERE `guid` = 15850486 AND `id` = 3802748; -- Stormvine, was -14.3
UPDATE `gameobject` SET `position_z` = 3.46 WHERE `guid` = 15850487 AND `id` = 3802749; -- Azshara's Veil, was -10.8
UPDATE `gameobject` SET `position_z` = 4.94 WHERE `guid` = 15850488 AND `id` = 3902045; -- Stranglekelp, was -8.5
UPDATE `gameobject` SET `position_z` = -8.7 WHERE `guid` = 15850489 AND `id` = 3802748; -- Stormvine, was -2.6
UPDATE `gameobject` SET `position_z` = -10.28 WHERE `guid` = 15850492 AND `id` = 3902045; -- Stranglekelp, was -16.7
UPDATE `gameobject` SET `position_z` = 2.39 WHERE `guid` = 15850493 AND `id` = 3802748; -- Stormvine, was -35.4
UPDATE `gameobject` SET `position_z` = -22.3 WHERE `guid` = 15850494 AND `id` = 3802748; -- Stormvine, was -38.6
UPDATE `gameobject` SET `position_z` = 10.7 WHERE `guid` = 15850495 AND `id` = 3802748; -- Stormvine, was -36.6
UPDATE `gameobject` SET `position_z` = -2.92 WHERE `guid` = 15850496 AND `id` = 3802749; -- Azshara's Veil, was -13.2
UPDATE `gameobject` SET `position_z` = -15.74 WHERE `guid` = 15850497 AND `id` = 3902045; -- Stranglekelp, was -14.2
UPDATE `gameobject` SET `position_z` = -1.73 WHERE `guid` = 15850499 AND `id` = 3902045; -- Stranglekelp, was -9.5
UPDATE `gameobject` SET `position_z` = -32.34 WHERE `guid` = 15850500 AND `id` = 3802748; -- Stormvine, was -34.9
UPDATE `gameobject` SET `position_z` = -10.19 WHERE `guid` = 15850502 AND `id` = 3902045; -- Stranglekelp, was -8.9
UPDATE `gameobject` SET `position_z` = 37.1 WHERE `guid` = 15850506 AND `id` = 3802748; -- Stormvine, was -6.9
UPDATE `gameobject` SET `position_z` = 8.15 WHERE `guid` = 15850507 AND `id` = 3802748; -- Stormvine, was -8.5
UPDATE `gameobject` SET `position_z` = 5.81 WHERE `guid` = 15850508 AND `id` = 3802748; -- Stormvine, was -3.7
UPDATE `gameobject` SET `position_z` = 0.43 WHERE `guid` = 15850511 AND `id` = 3802748; -- Stormvine, was -6.9
UPDATE `gameobject` SET `position_z` = -4.9 WHERE `guid` = 15850515 AND `id` = 3802748; -- Stormvine, was -7.7
UPDATE `gameobject` SET `position_z` = -3.37 WHERE `guid` = 15850526 AND `id` = 3802739; -- Rich Obsidium Deposit, was -1.8
UPDATE `gameobject` SET `position_z` = 5.0 WHERE `guid` = 15850534 AND `id` = 3901731; -- Copper Vein, was 6.4
UPDATE `gameobject` SET `position_z` = 37.7 WHERE `guid` = 15850543 AND `id` = 3901731; -- Copper Vein, was 41.6
UPDATE `gameobject` SET `position_z` = 50.5 WHERE `guid` = 15850560 AND `id` = 3901731; -- Copper Vein, was 47.6
UPDATE `gameobject` SET `position_z` = 13.02 WHERE `guid` = 15850585 AND `id` = 3802739; -- Rich Obsidium Deposit, was 32.3
UPDATE `gameobject` SET `position_z` = 7.09 WHERE `guid` = 15850652 AND `id` = 3802747; -- Cinderbloom, was 5.6
UPDATE `gameobject` SET `position_z` = 16.88 WHERE `guid` = 15850653 AND `id` = 3802747; -- Cinderbloom, was 7.4
UPDATE `gameobject` SET `position_z` = 5.06 WHERE `guid` = 15850658 AND `id` = 3901621; -- Briarthorn, was 3.7
UPDATE `gameobject` SET `position_z` = 8.08 WHERE `guid` = 15850670 AND `id` = 3901622; -- Bruiseweed, was 7.0
UPDATE `gameobject` SET `position_z` = 3.9 WHERE `guid` = 15850673 AND `id` = 3802748; -- Stormvine, was -1.4
UPDATE `gameobject` SET `position_z` = 4.07 WHERE `guid` = 15850684 AND `id` = 3802747; -- Cinderbloom, was 2.2
UPDATE `gameobject` SET `position_z` = 138.49 WHERE `guid` = 15850703 AND `id` = 3802739; -- Rich Obsidium Deposit, was 136.9
UPDATE `gameobject` SET `position_z` = 12.17 WHERE `guid` = 15850710 AND `id` = 3802739; -- Rich Obsidium Deposit, was 11.0
UPDATE `gameobject` SET `position_z` = 12.17 WHERE `guid` = 15850726 AND `id` = 3901733; -- Silver Vein, was 11.0

-- Map 751
UPDATE `gameobject` SET `position_z` = 110.82 WHERE `guid` = 15050008 AND `id` = 209313; -- Trillium Vein, was 112.0
UPDATE `gameobject` SET `position_z` = 111.75 WHERE `guid` = 15050019 AND `id` = 3600324; -- Small Thorium Vein, was 123.0
UPDATE `gameobject` SET `position_z` = 102.53 WHERE `guid` = 15050056 AND `id` = 209329; -- Rich Kyparite Deposit, was 96.1
UPDATE `gameobject` SET `position_z` = 69.15 WHERE `guid` = 15050131 AND `id` = 3601734; -- Gold Vein, was 77.3
UPDATE `gameobject` SET `position_z` = 69.15 WHERE `guid` = 15050183 AND `id` = 3601735; -- Iron Deposit, was 77.3
UPDATE `gameobject` SET `position_z` = 55.21 WHERE `guid` = 15050229 AND `id` = 209330; -- Rich Trillium Vein, was 53.7
UPDATE `gameobject` SET `position_z` = 57.75 WHERE `guid` = 15050230 AND `id` = 209330; -- Rich Trillium Vein, was 55.0
UPDATE `gameobject` SET `position_z` = 78.36 WHERE `guid` = 15050231 AND `id` = 209330; -- Rich Trillium Vein, was 56.6
UPDATE `gameobject` SET `position_z` = 61.81 WHERE `guid` = 15050232 AND `id` = 3602040; -- Mithril Deposit, was 53.9
UPDATE `gameobject` SET `position_z` = 73.51 WHERE `guid` = 15050233 AND `id` = 3602040; -- Mithril Deposit, was 55.0
UPDATE `gameobject` SET `position_z` = 69.77 WHERE `guid` = 15050241 AND `id` = 209313; -- Trillium Vein, was 27.2
UPDATE `gameobject` SET `position_z` = 76.02 WHERE `guid` = 15050242 AND `id` = 209313; -- Trillium Vein, was 20.8
UPDATE `gameobject` SET `position_z` = 76.19 WHERE `guid` = 15050243 AND `id` = 209330; -- Rich Trillium Vein, was 26.2
UPDATE `gameobject` SET `position_z` = 64.44 WHERE `guid` = 15050261 AND `id` = 209313; -- Trillium Vein, was 58.3
UPDATE `gameobject` SET `position_z` = 111.75 WHERE `guid` = 15050281 AND `id` = 3602040; -- Mithril Deposit, was 123.0
UPDATE `gameobject` SET `position_z` = 110.82 WHERE `guid` = 15050295 AND `id` = 209313; -- Trillium Vein, was 112.0
UPDATE `gameobject` SET `position_z` = 102.53 WHERE `guid` = 15050297 AND `id` = 209312; -- Kyparite Deposit, was 96.1
UPDATE `gameobject` SET `position_z` = 69.15 WHERE `guid` = 15050328 AND `id` = 3602040; -- Mithril Deposit, was 77.3
UPDATE `gameobject` SET `position_z` = 69.15 WHERE `guid` = 15050401 AND `id` = 3602047; -- Truesilver Deposit, was 77.3
UPDATE `gameobject` SET `position_z` = 55.21 WHERE `guid` = 15050425 AND `id` = 209313; -- Trillium Vein, was 53.7
UPDATE `gameobject` SET `position_z` = 57.75 WHERE `guid` = 15050426 AND `id` = 209313; -- Trillium Vein, was 55.0
UPDATE `gameobject` SET `position_z` = 78.36 WHERE `guid` = 15050427 AND `id` = 209313; -- Trillium Vein, was 56.6
UPDATE `gameobject` SET `position_z` = 61.81 WHERE `guid` = 15050428 AND `id` = 3602047; -- Truesilver Deposit, was 53.9
UPDATE `gameobject` SET `position_z` = 73.51 WHERE `guid` = 15050429 AND `id` = 3602047; -- Truesilver Deposit, was 55.0
UPDATE `gameobject` SET `position_z` = 69.77 WHERE `guid` = 15050437 AND `id` = 209330; -- Rich Trillium Vein, was 27.2
UPDATE `gameobject` SET `position_z` = 76.02 WHERE `guid` = 15050438 AND `id` = 209330; -- Rich Trillium Vein, was 20.8
UPDATE `gameobject` SET `position_z` = 76.19 WHERE `guid` = 15050439 AND `id` = 209330; -- Rich Trillium Vein, was 26.2
UPDATE `gameobject` SET `position_z` = 64.44 WHERE `guid` = 15050457 AND `id` = 209330; -- Rich Trillium Vein, was 58.3
UPDATE `gameobject` SET `position_z` = 111.75 WHERE `guid` = 15050477 AND `id` = 3602047; -- Truesilver Deposit, was 123.0
UPDATE `gameobject` SET `position_z` = 110.82 WHERE `guid` = 15050491 AND `id` = 209313; -- Trillium Vein, was 112.0
UPDATE `gameobject` SET `position_z` = 102.53 WHERE `guid` = 15050493 AND `id` = 209312; -- Kyparite Deposit, was 96.1
UPDATE `gameobject` SET `position_z` = 91.47 WHERE `guid` = 15050538 AND `id` = 209355; -- Fool's Cap, was 94.4
UPDATE `gameobject` SET `position_z` = 83.37 WHERE `guid` = 15050547 AND `id` = 209355; -- Fool's Cap, was 85.1
UPDATE `gameobject` SET `position_z` = 68.02 WHERE `guid` = 15050569 AND `id` = 209355; -- Fool's Cap, was 66.9
UPDATE `gameobject` SET `position_z` = 105.08 WHERE `guid` = 15050614 AND `id` = 209355; -- Fool's Cap, was 101.8
UPDATE `gameobject` SET `position_z` = 105.77 WHERE `guid` = 15050636 AND `id` = 209351; -- Snow Lily, was 107.1
UPDATE `gameobject` SET `position_z` = 100.0 WHERE `guid` = 15050638 AND `id` = 3742142; -- Sungrass, was 101.7
UPDATE `gameobject` SET `position_z` = 55.21 WHERE `guid` = 15050689 AND `id` = 209330; -- Rich Trillium Vein, was 53.7
UPDATE `gameobject` SET `position_z` = 57.75 WHERE `guid` = 15050690 AND `id` = 209313; -- Trillium Vein, was 55.0
UPDATE `gameobject` SET `position_z` = 78.36 WHERE `guid` = 15050691 AND `id` = 209313; -- Trillium Vein, was 56.6
UPDATE `gameobject` SET `position_z` = 61.81 WHERE `guid` = 15050692 AND `id` = 3775404; -- Rich Thorium Vein, was 53.9
UPDATE `gameobject` SET `position_z` = 73.51 WHERE `guid` = 15050693 AND `id` = 3775404; -- Rich Thorium Vein, was 55.0
UPDATE `gameobject` SET `position_z` = 69.77 WHERE `guid` = 15050701 AND `id` = 209313; -- Trillium Vein, was 27.2
UPDATE `gameobject` SET `position_z` = 76.02 WHERE `guid` = 15050702 AND `id` = 209313; -- Trillium Vein, was 20.8
UPDATE `gameobject` SET `position_z` = 76.19 WHERE `guid` = 15050703 AND `id` = 209313; -- Trillium Vein, was 26.2
UPDATE `gameobject` SET `position_z` = 64.44 WHERE `guid` = 15050719 AND `id` = 209313; -- Trillium Vein, was 58.3
UPDATE `gameobject` SET `position_z` = 126.93 WHERE `guid` = 15050757 AND `id` = 209355; -- Fool's Cap, was 112.1
UPDATE `gameobject` SET `position_z` = 125.69 WHERE `guid` = 15050759 AND `id` = 209355; -- Fool's Cap, was 122.7
UPDATE `gameobject` SET `position_z` = 73.95 WHERE `guid` = 15050763 AND `id` = 209355; -- Fool's Cap, was 75.6
UPDATE `gameobject` SET `position_z` = 128.59 WHERE `guid` = 15050773 AND `id` = 209355; -- Fool's Cap, was 107.0
UPDATE `gameobject` SET `position_z` = 133.45 WHERE `guid` = 15050855 AND `id` = 209355; -- Fool's Cap, was 138.2
UPDATE `gameobject` SET `position_z` = 92.94 WHERE `guid` = 15050866 AND `id` = 3776586; -- Mountain Silversage, was 91.1
UPDATE `gameobject` SET `position_z` = 111.73 WHERE `guid` = 15050869 AND `id` = 3776586; -- Mountain Silversage, was 132.3
UPDATE `gameobject` SET `position_z` = 122.37 WHERE `guid` = 15050924 AND `id` = 209355; -- Fool's Cap, was 102.4
UPDATE `gameobject` SET `position_z` = 129.19 WHERE `guid` = 15050936 AND `id` = 209355; -- Fool's Cap, was 125.6
UPDATE `gameobject` SET `position_z` = 76.97 WHERE `guid` = 15050957 AND `id` = 3776587; -- Plaguebloom, was 75.0
UPDATE `gameobject` SET `position_z` = 110.96 WHERE `guid` = 15050961 AND `id` = 209355; -- Fool's Cap, was 99.3
UPDATE `gameobject` SET `position_z` = 78.31 WHERE `guid` = 15050966 AND `id` = 209355; -- Fool's Cap, was 75.7
UPDATE `gameobject` SET `position_z` = 106.42 WHERE `guid` = 15051001 AND `id` = 3776587; -- Plaguebloom, was 103.7
UPDATE `gameobject` SET `position_z` = 103.2 WHERE `guid` = 15051003 AND `id` = 209355; -- Fool's Cap, was 108.4

-- 1 Cinderbloom, 5 Lunar Fungal Bloom, 1 Silverleaf, 1 Mageroyal
DELETE FROM `gameobject` WHERE `guid` IN (15801661, 15850204, 15850206, 15850208, 15850209, 15850211, 15850368, 15850418) AND `map` = 750;

-- ===== 6 of 29: Audit20261229/06_creatures_and_objects_on_the_ground.sql

-- Maps 750 and 751: creatures and objects that hung in the air or lay under the ground
--
-- The same fault as in 05_nodes_on_the_ground.sql, for 79 creatures and 58 objects: they still had the height of the old ground.
-- Among them the seven people of the Emerald Sanctuary in Felwood (3 to 9 yards up) and a spirit healer (25 yards up).
-- The new height keeps the old distance to the ground, so signs on one post stay in order.
-- Can be run again. Works from the next server start. Undo: 06_creatures_and_objects_on_the_ground_revert.sql.

-- Map 750, creatures
UPDATE `creature` SET `position_z` = 132.52 WHERE `guid` = 9020414 AND `id` = 6491; -- Spirit Healer, was 157.8
UPDATE `creature` SET `position_z` = 1561.28 WHERE `guid` = 9840474 AND `id` = 3649844; -- Silky Moth, was 1563.6
UPDATE `creature` SET `position_z` = 1558.39 WHERE `guid` = 9840766 AND `id` = 3649844; -- Silky Moth, was 1561.0
UPDATE `creature` SET `position_z` = 1487.0 WHERE `guid` = 9840894 AND `id` = 3649844; -- Silky Moth, was 1489.9
UPDATE `creature` SET `position_z` = 849.66 WHERE `guid` = 15600001 AND `id` = 3707428; -- Frostmaul Giant, was 844.9
UPDATE `creature` SET `position_z` = 245.74 WHERE `guid` = 15700022 AND `id` = 3711019; -- Jessir Moonbow, was 253.6
UPDATE `creature` SET `position_z` = 245.69 WHERE `guid` = 15700023 AND `id` = 3711024; -- Della, was 253.8
UPDATE `creature` SET `position_z` = 246.03 WHERE `guid` = 15700027 AND `id` = 3710920; -- Kelek Skykeeper, was 254.3
UPDATE `creature` SET `position_z` = 244.67 WHERE `guid` = 15700028 AND `id` = 3710922; -- Greta Mosshoof, was 251.2
UPDATE `creature` SET `position_z` = 238.99 WHERE `guid` = 15700030 AND `id` = 3710923; -- Tenell Leafrunner, was 241.5
UPDATE `creature` SET `position_z` = 246.03 WHERE `guid` = 15700031 AND `id` = 3710924; -- Ivy Leafrunner, was 254.4
UPDATE `creature` SET `position_z` = 245.45 WHERE `guid` = 15700032 AND `id` = 3722931; -- Gorrim, was 251.1
UPDATE `creature` SET `position_z` = 211.62 WHERE `guid` = 15700071 AND `id` = 3707097; -- Ironbeak Owl, was 215.2
UPDATE `creature` SET `position_z` = 211.67 WHERE `guid` = 15700081 AND `id` = 3708959; -- Felpaw Wolf, was 214.8
UPDATE `creature` SET `position_z` = 1.04 WHERE `guid` = 15800209 AND `id` = 3706669; -- The Threshwackonator 4100, was 3.4
UPDATE `creature` SET `position_z` = 32.7 WHERE `guid` = 15800210 AND `id` = 3702322; -- Foreststrider, was 44.8
UPDATE `creature` SET `position_z` = 2.29 WHERE `guid` = 15800211 AND `id` = 3702322; -- Foreststrider, was 49.7
UPDATE `creature` SET `position_z` = 35.34 WHERE `guid` = 15800212 AND `id` = 3702322; -- Foreststrider, was 38.7
UPDATE `creature` SET `position_z` = 26.84 WHERE `guid` = 15800217 AND `id` = 3702323; -- Giant Foreststrider, was 40.1
UPDATE `creature` SET `position_z` = 32.97 WHERE `guid` = 15800228 AND `id` = 3702069; -- Moonstalker, was 41.1
UPDATE `creature` SET `position_z` = 35.33 WHERE `guid` = 15800229 AND `id` = 3702069; -- Moonstalker, was 44.3
UPDATE `creature` SET `position_z` = 26.19 WHERE `guid` = 15800231 AND `id` = 3702071; -- Moonstalker Matriarch, was 38.1
UPDATE `creature` SET `position_z` = 34.93 WHERE `guid` = 15800232 AND `id` = 3702071; -- Moonstalker Matriarch, was 32.4
UPDATE `creature` SET `position_z` = 50.61 WHERE `guid` = 15800255 AND `id` = 3702336; -- Dark Strand Fanatic, was 46.0
UPDATE `creature` SET `position_z` = 50.82 WHERE `guid` = 15800256 AND `id` = 3702336; -- Dark Strand Fanatic, was 46.0
UPDATE `creature` SET `position_z` = 29.95 WHERE `guid` = 15800273 AND `id` = 3703661; -- Balthule Shadowstrike, was 34.6
UPDATE `creature` SET `position_z` = 32.15 WHERE `guid` = 15800279 AND `id` = 3702164; -- Rabid Thistle Bear, was 44.3
UPDATE `creature` SET `position_z` = 36.41 WHERE `guid` = 15800280 AND `id` = 3702164; -- Rabid Thistle Bear, was 51.5
UPDATE `creature` SET `position_z` = 35.82 WHERE `guid` = 15800281 AND `id` = 3702164; -- Rabid Thistle Bear, was 39.8
UPDATE `creature` SET `position_z` = 3.63 WHERE `guid` = 15800282 AND `id` = 3702168; -- Blackwood Warrior, was 43.1
UPDATE `creature` SET `position_z` = 43.07 WHERE `guid` = 15800373 AND `id` = 3702182; -- Stormscale Sorceress, was 38.4
UPDATE `creature` SET `position_z` = 50.02 WHERE `guid` = 15800378 AND `id` = 3702183; -- Stormscale Warrior, was 42.9
UPDATE `creature` SET `position_z` = 3.86 WHERE `guid` = 15800417 AND `id` = 3702236; -- Raging Reef Crawler, was 7.1
UPDATE `creature` SET `position_z` = 1.31 WHERE `guid` = 15800422 AND `id` = 3702236; -- Raging Reef Crawler, was 4.0
UPDATE `creature` SET `position_z` = 454.69 WHERE `guid` = 15800456 AND `id` = 3707098; -- Ironbeak Screecher, was 457.2
UPDATE `creature` SET `position_z` = 436.75 WHERE `guid` = 15800465 AND `id` = 3710017; -- Tainted Cockroach, was 439.3
UPDATE `creature` SET `position_z` = 402.8 WHERE `guid` = 15800490 AND `id` = 3708960; -- Felpaw Scavenger, was 407.7
UPDATE `creature` SET `position_z` = 381.25 WHERE `guid` = 15800513 AND `id` = 3710017; -- Tainted Cockroach, was 388.0
UPDATE `creature` SET `position_z` = 395.61 WHERE `guid` = 15800527 AND `id` = 3710017; -- Tainted Cockroach, was 399.2
UPDATE `creature` SET `position_z` = 403.65 WHERE `guid` = 15800550 AND `id` = 3710017; -- Tainted Cockroach, was 406.6
UPDATE `creature` SET `position_z` = 381.28 WHERE `guid` = 15800558 AND `id` = 3710016; -- Tainted Rat, was 394.4
UPDATE `creature` SET `position_z` = 344.49 WHERE `guid` = 15800581 AND `id` = 3707099; -- Ironbeak Hunter, was 346.5
UPDATE `creature` SET `position_z` = 449.27 WHERE `guid` = 15800587 AND `id` = 3708958; -- Angerclaw Mauler, was 440.3
UPDATE `creature` SET `position_z` = 480.13 WHERE `guid` = 15800615 AND `id` = 3708957; -- Angerclaw Grizzly, was 477.7
UPDATE `creature` SET `position_z` = 455.76 WHERE `guid` = 15800621 AND `id` = 3708961; -- Felpaw Ravager, was 462.4
UPDATE `creature` SET `position_z` = 444.93 WHERE `guid` = 15800623 AND `id` = 3708957; -- Angerclaw Grizzly, was 453.6
UPDATE `creature` SET `position_z` = 336.52 WHERE `guid` = 15800632 AND `id` = 3707092; -- Tainted Ooze, was 338.5
UPDATE `creature` SET `position_z` = 436.51 WHERE `guid` = 15800637 AND `id` = 3708957; -- Angerclaw Grizzly, was 439.9
UPDATE `creature` SET `position_z` = 237.47 WHERE `guid` = 15800719 AND `id` = 3708956; -- Angerclaw Bear, was 241.2
UPDATE `creature` SET `position_z` = 304.55 WHERE `guid` = 15800760 AND `id` = 3707105; -- Jadefire Satyr, was 301.8
UPDATE `creature` SET `position_z` = 304.11 WHERE `guid` = 15800763 AND `id` = 3707105; -- Jadefire Satyr, was 300.4
UPDATE `creature` SET `position_z` = 475.64 WHERE `guid` = 15800821 AND `id` = 3708961; -- Felpaw Ravager, was 477.7
UPDATE `creature` SET `position_z` = 407.99 WHERE `guid` = 15800858 AND `id` = 3708958; -- Angerclaw Mauler, was 411.0
UPDATE `creature` SET `position_z` = 415.06 WHERE `guid` = 15800860 AND `id` = 3708960; -- Felpaw Scavenger, was 423.8
UPDATE `creature` SET `position_z` = 434.14 WHERE `guid` = 15800876 AND `id` = 3707100; -- Warpwood Moss Flayer, was 438.6
UPDATE `creature` SET `position_z` = 460.06 WHERE `guid` = 15800909 AND `id` = 3707107; -- Jadefire Trickster, was 463.8
UPDATE `creature` SET `position_z` = 433.87 WHERE `guid` = 15800921 AND `id` = 3707100; -- Warpwood Moss Flayer, was 438.7
UPDATE `creature` SET `position_z` = 381.15 WHERE `guid` = 15800979 AND `id` = 3707139; -- Irontree Stomper, was 386.4
UPDATE `creature` SET `position_z` = 381.31 WHERE `guid` = 15800980 AND `id` = 3707139; -- Irontree Stomper, was 386.0
UPDATE `creature` SET `position_z` = 380.6 WHERE `guid` = 15800981 AND `id` = 3707139; -- Irontree Stomper, was 383.1
UPDATE `creature` SET `position_z` = 342.74 WHERE `guid` = 15801024 AND `id` = 3707092; -- Tainted Ooze, was 345.3
UPDATE `creature` SET `position_z` = 333.3 WHERE `guid` = 15801036 AND `id` = 3708960; -- Felpaw Scavenger, was 329.3
UPDATE `creature` SET `position_z` = 225.41 WHERE `guid` = 15801131 AND `id` = 3707153; -- Deadwood Warrior, was 222.0
UPDATE `creature` SET `position_z` = 339.68 WHERE `guid` = 15801157 AND `id` = 3708958; -- Angerclaw Mauler, was 325.3
UPDATE `creature` SET `position_z` = 477.41 WHERE `guid` = 15802686 AND `id` = 3714343; -- Olm the Wise, was 474.6
UPDATE `creature` SET `position_z` = 58.36 WHERE `guid` = 15861710 AND `id` = 3734306; -- Darkshore Wisp, was 60.1
UPDATE `creature` SET `position_z` = 31.69 WHERE `guid` = 15861719 AND `id` = 3734306; -- Darkshore Wisp, was 34.8
UPDATE `creature` SET `position_z` = 25.39 WHERE `guid` = 16370265 AND `id` = 3733407; -- Goblin Operator, was 28.5

-- Map 751, creatures
UPDATE `creature` SET `position_z` = 75.9 WHERE `guid` = 13063742 AND `id` = 3608607; -- Rotting Sludge, was 9.9
UPDATE `creature` SET `position_z` = 76.23 WHERE `guid` = 13071552 AND `id` = 3611620; -- Spectral Marauder, was 14.9
UPDATE `creature` SET `position_z` = 76.23 WHERE `guid` = 13071553 AND `id` = 3611620; -- Spectral Marauder, was 19.4
UPDATE `creature` SET `position_z` = 75.32 WHERE `guid` = 13071554 AND `id` = 3611620; -- Spectral Marauder, was 9.6
UPDATE `creature` SET `position_z` = 75.99 WHERE `guid` = 13071555 AND `id` = 3611620; -- Spectral Marauder, was 11.0
UPDATE `creature` SET `position_z` = 75.95 WHERE `guid` = 13071566 AND `id` = 3611621; -- Spectral Corpse, was 11.4
UPDATE `creature` SET `position_z` = 75.84 WHERE `guid` = 13071567 AND `id` = 3611621; -- Spectral Corpse, was 10.4
UPDATE `creature` SET `position_z` = 76.1 WHERE `guid` = 13071568 AND `id` = 3611621; -- Spectral Corpse, was 19.3
UPDATE `creature` SET `position_z` = 73.98 WHERE `guid` = 13071569 AND `id` = 3611621; -- Spectral Corpse, was 8.8
UPDATE `creature` SET `position_z` = 76.11 WHERE `guid` = 13071570 AND `id` = 3611621; -- Spectral Corpse, was 20.4
UPDATE `creature` SET `position_z` = 76.11 WHERE `guid` = 13071571 AND `id` = 3611621; -- Spectral Corpse, was 20.2

-- Map 750, objects
UPDATE `gameobject` SET `position_z` = 1.86 WHERE `guid` = 6900116 AND `id` = 5000169; -- Old Ship Wheel, was 32.2
UPDATE `gameobject` SET `position_z` = 50.86 WHERE `guid` = 6900117 AND `id` = 5000162; -- Frayed Cuffs, was 33.7
UPDATE `gameobject` SET `position_z` = 1152.04 WHERE `guid` = 9735317 AND `id` = 3802884; -- Scorched Soil, was 1154.6
UPDATE `gameobject` SET `position_z` = 1197.55 WHERE `guid` = 9735320 AND `id` = 3802884; -- Scorched Soil, was 1195.2
UPDATE `gameobject` SET `position_z` = 1154.07 WHERE `guid` = 9735382 AND `id` = 3802902; -- Flameward, was 1151.1
UPDATE `gameobject` SET `position_z` = 1156.29 WHERE `guid` = 9735448 AND `id` = 3802884; -- Scorched Soil, was 1152.8
UPDATE `gameobject` SET `position_z` = 245.89 WHERE `guid` = 15700069 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 253.1
UPDATE `gameobject` SET `position_z` = 158.6 WHERE `guid` = 15800419 AND `id` = 3903695; -- Food Crate, was 161.7
UPDATE `gameobject` SET `position_z` = 51.15 WHERE `guid` = 15800477 AND `id` = 4076294; -- Bonfire, was 45.9
UPDATE `gameobject` SET `position_z` = -12.74 WHERE `guid` = 15800528 AND `id` = 3919017; -- Giant Clam, was -10.7
UPDATE `gameobject` SET `position_z` = 224.43 WHERE `guid` = 15800540 AND `id` = 3903639; -- Campfire, was 221.7
UPDATE `gameobject` SET `position_z` = 21.21 WHERE `guid` = 15850126 AND `id` = 4080523; -- Apple Bob, was 8.9
UPDATE `gameobject` SET `position_z` = 1.76 WHERE `guid` = 15850170 AND `id` = 3961927; -- Bonfire, was 5.1
UPDATE `gameobject` SET `position_z` = 7.94 WHERE `guid` = 15850174 AND `id` = 4076198; -- Beached Sea Turtle, was 2.0
UPDATE `gameobject` SET `position_z` = 6.86 WHERE `guid` = 15850175 AND `id` = 3903662; -- Food Crate, was 0.1
UPDATE `gameobject` SET `position_z` = 18.96 WHERE `guid` = 15850182 AND `id` = 3902849; -- Battered Chest, was 33.7
UPDATE `gameobject` SET `position_z` = 29.15 WHERE `guid` = 15850183 AND `id` = 3961928; -- Bonfire, was 36.8
UPDATE `gameobject` SET `position_z` = 27.49 WHERE `guid` = 15850184 AND `id` = 4006319; -- Battered Chest, was 36.8
UPDATE `gameobject` SET `position_z` = 5.6 WHERE `guid` = 15850187 AND `id` = 4075226; -- Beached Sea Creature, was 0.3
UPDATE `gameobject` SET `position_z` = 6.11 WHERE `guid` = 15850189 AND `id` = 4076190; -- Beached Sea Turtle, was 3.0
UPDATE `gameobject` SET `position_z` = 8.05 WHERE `guid` = 15850190 AND `id` = 3903662; -- Food Crate, was -0.1
UPDATE `gameobject` SET `position_z` = 18.35 WHERE `guid` = 15850196 AND `id` = 3903705; -- Barrel of Milk, was 21.4
UPDATE `gameobject` SET `position_z` = 14.24 WHERE `guid` = 15850197 AND `id` = 3912903; -- Mathystra, was 23.7
UPDATE `gameobject` SET `position_z` = 14.79 WHERE `guid` = 15850198 AND `id` = 3912902; -- Bashal'Aran, was 24.2
UPDATE `gameobject` SET `position_z` = 14.8 WHERE `guid` = 15850199 AND `id` = 3912904; -- Ashenvale, was 24.2
UPDATE `gameobject` SET `position_z` = 27.27 WHERE `guid` = 15850222 AND `id` = 3991738; -- Campfire, was 34.8
UPDATE `gameobject` SET `position_z` = 4.16 WHERE `guid` = 15850232 AND `id` = 4077187; -- Tharnarun's Cure, was 11.7
UPDATE `gameobject` SET `position_z` = 17.57 WHERE `guid` = 15850233 AND `id` = 4075320; -- WANTED: Murkdeep!, was 8.1
UPDATE `gameobject` SET `position_z` = 16.78 WHERE `guid` = 15850234 AND `id` = 4077274; -- Moonwell, was 7.7
UPDATE `gameobject` SET `position_z` = 22.72 WHERE `guid` = 15850235 AND `id` = 4042111; -- Mailbox, was 7.7
UPDATE `gameobject` SET `position_z` = 16.53 WHERE `guid` = 15850236 AND `id` = 4077280; -- Moonwell, was 7.5
UPDATE `gameobject` SET `position_z` = 3.4 WHERE `guid` = 15850238 AND `id` = 3992490; -- Forge, was 7.5
UPDATE `gameobject` SET `position_z` = 2.94 WHERE `guid` = 15850240 AND `id` = 3992489; -- Anvil, was 7.6
UPDATE `gameobject` SET `position_z` = -16.29 WHERE `guid` = 15850249 AND `id` = 3986492; -- Crate of Elunite, was -37.0
UPDATE `gameobject` SET `position_z` = 4.95 WHERE `guid` = 15850250 AND `id` = 3919017; -- Giant Clam, was -3.7
UPDATE `gameobject` SET `position_z` = -32.92 WHERE `guid` = 15850268 AND `id` = 3986492; -- Crate of Elunite, was -39.8
UPDATE `gameobject` SET `position_z` = 16.78 WHERE `guid` = 15850305 AND `id` = 4074795; -- Auberdine Moonwell, was 8.0
UPDATE `gameobject` SET `position_z` = 363.96 WHERE `guid` = 15850311 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 368.4
UPDATE `gameobject` SET `position_z` = 10.97 WHERE `guid` = 15850312 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 18.6
UPDATE `gameobject` SET `position_z` = 9.09 WHERE `guid` = 15850313 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 15.9
UPDATE `gameobject` SET `position_z` = 10.41 WHERE `guid` = 15850314 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 15.2
UPDATE `gameobject` SET `position_z` = 11.5 WHERE `guid` = 15850315 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 18.2
UPDATE `gameobject` SET `position_z` = 10.7 WHERE `guid` = 15850316 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 16.3
UPDATE `gameobject` SET `position_z` = 9.69 WHERE `guid` = 15850317 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 18.0
UPDATE `gameobject` SET `position_z` = 8.72 WHERE `guid` = 15850318 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 17.1
UPDATE `gameobject` SET `position_z` = 8.57 WHERE `guid` = 15850321 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 17.4
UPDATE `gameobject` SET `position_z` = 22.88 WHERE `guid` = 15900656 AND `id` = 3716393; -- Ancient Flame, was 32.3
UPDATE `gameobject` SET `position_z` = 195.85 WHERE `guid` = 16329342 AND `id` = 3619025; -- Ancient Inscription, was 192.6

-- Map 751, objects
UPDATE `gameobject` SET `position_z` = 77.61 WHERE `guid` = 6900264 AND `id` = 5000045; -- Buried Shotgun, was 83.9
UPDATE `gameobject` SET `position_z` = 14.79 WHERE `guid` = 16401258 AND `id` = 4622563; -- Cozy Fire, was 17.3
UPDATE `gameobject` SET `position_z` = 14.77 WHERE `guid` = 16401259 AND `id` = 4622566; -- Cozy Fire, was 17.3
UPDATE `gameobject` SET `position_z` = 14.82 WHERE `guid` = 16401260 AND `id` = 4622565; -- Cozy Fire, was 17.3
UPDATE `gameobject` SET `position_z` = 40.94 WHERE `guid` = 16401569 AND `id` = 4602005; -- Campfire, was 38.8
UPDATE `gameobject` SET `position_z` = 39.21 WHERE `guid` = 16402330 AND `id` = 4601713; -- Hillsbrad Plains, was 35.6
UPDATE `gameobject` SET `position_z` = 39.71 WHERE `guid` = 16402331 AND `id` = 4601712; -- Ambermill, was 36.1
UPDATE `gameobject` SET `position_z` = 39.7 WHERE `guid` = 16402332 AND `id` = 4601711; -- Gilneas, was 36.1
UPDATE `gameobject` SET `position_z` = 39.69 WHERE `guid` = 16402333 AND `id` = 4601714; -- Pyrewood Village, was 36.1
UPDATE `gameobject` SET `position_z` = 39.19 WHERE `guid` = 16402334 AND `id` = 4601715; -- Shadowfang Keep, was 35.6

-- ===== 7 of 29: Audit20261229/07_quest_rewards.sql

-- Rewards of 32 quests that paid empty or starter items
--
-- On maps 750 and 751 and in Blackfathom Deeps (820) and Shadowfang Keep (825), these quests gave items without a level or stats,
-- or items of item level 5 to 36, at character level 78 to 146. Most are the Tirisfal quests at the start of map 751 (level 128).
-- Each reward now has the values of an existing item of the same slot, armour type and level band. Names and looks stay.
--
-- Part 1: 44 reward items that only these quests use get their values.
-- Part 2: 30 rewards are also given by old quests, so they get a spare item id with the same name; the quests point to the new id.
-- Can be run again. Works from the next server start. Undo: 07_quest_rewards_revert.sql.

-- Part 1
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `dmg_min1` = 3080, `dmg_max1` = 4167, `delay` = 3000, `ammo_type` = 2, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3604, `stat_type1` = 3, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 38, `stat_value3` = 124, `stat_type4` = 32, `stat_value4` = 91 WHERE `entry` = 57139; -- Night Web Crossbow
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1423, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 45, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 5, `stat_value3` = 124, `stat_type4` = 36, `stat_value4` = 122 WHERE `entry` = 57147; -- Xavren's Gloves
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 2899, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 4, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 32, `stat_value3` = 124, `stat_type4` = 36, `stat_value4` = 91 WHERE `entry` = 57148; -- Marrowpetal Boots
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 190957, `SellPrice` = 47739, `armor` = 794, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 5, `stat_value1` = 121, `stat_type2` = 32, `stat_value2` = 56, `stat_type3` = 31, `stat_value3` = 46, `stat_type4` = 45, `stat_value4` = 172 WHERE `entry` = 57145; -- Simmer's Bracers
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `dmg_min1` = 1980, `dmg_max1` = 2679, `delay` = 2600, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3604, `stat_type1` = 4, `stat_value1` = 229, `stat_type2` = 7, `stat_value2` = 200, `stat_type3` = 37, `stat_value3` = 165, `stat_type4` = 36, `stat_value4` = 122 WHERE `entry` = 57146; -- Scythe Blade
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 190957, `SellPrice` = 47739, `armor` = 1248, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 5, `stat_value1` = 161, `stat_type2` = 7, `stat_value2` = 175, `stat_type3` = 36, `stat_value3` = 88, `stat_type4` = 32, `stat_value4` = 72, `stat_type5` = 45, `stat_value5` = 172 WHERE `entry` = 57151; -- Gretchen's Slippers
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1992, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 45, `stat_value1` = 263, `stat_type2` = 7, `stat_value2` = 230, `stat_type3` = 5, `stat_value3` = 189, `stat_type4` = 36, `stat_value4` = 176 WHERE `entry` = 57152; -- Duskbat Pants
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 190957, `SellPrice` = 47739, `armor` = 1845, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 4, `stat_value1` = 121, `stat_type2` = 7, `stat_value2` = 115, `stat_type3` = 32, `stat_value3` = 56, `stat_type4` = 31, `stat_value4` = 46 WHERE `entry` = 57153; -- Death's Watch Bracer
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `dmg_min1` = 3696, `dmg_max1` = 5001, `delay` = 3600, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3604, `stat_type1` = 4, `stat_value1` = 229, `stat_type2` = 7, `stat_value2` = 200, `stat_type3` = 32, `stat_value3` = 165, `stat_type4` = 31, `stat_value4` = 122 WHERE `entry` = 57155; -- Worgen Slaying Sword
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 908, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 7, `stat_value1` = 172, `stat_type2` = 3, `stat_value2` = 150, `stat_type3` = 38, `stat_value3` = 124, `stat_type4` = 32, `stat_value4` = 98 WHERE `entry` = 57154; -- Executor's Cape
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1135, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 45, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 5, `stat_value3` = 124, `stat_type4` = 6, `stat_value4` = 122 WHERE `entry` = 57149; -- Cauldron Gloves
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 2372, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 4, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 12, `stat_value3` = 124, `stat_type4` = 13, `stat_value4` = 91 WHERE `entry` = 57150; -- Vile Fin Belt
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1281, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 38, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 3, `stat_value3` = 124, `stat_type4` = 32, `stat_value4` = 131 WHERE `entry` = 57143; -- Mountaineer's Belt
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 2635, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 4, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 12, `stat_value3` = 124, `stat_type4` = 13, `stat_value4` = 91 WHERE `entry` = 57144; -- Gallow's End Gauntlets
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 190957, `SellPrice` = 47739, `armor` = 1021, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 5, `stat_value1` = 161, `stat_type2` = 32, `stat_value2` = 72, `stat_type3` = 36, `stat_value3` = 59, `stat_type4` = 45, `stat_value4` = 172 WHERE `entry` = 57158; -- Foul Gnoll Belt
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1281, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 38, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 3, `stat_value3` = 124, `stat_type4` = 32, `stat_value4` = 131 WHERE `entry` = 57159; -- Belt of Brill
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 3689, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 4, `stat_value1` = 263, `stat_type2` = 7, `stat_value2` = 230, `stat_type3` = 32, `stat_value3` = 189, `stat_type4` = 36, `stat_value4` = 140 WHERE `entry` = 57160; -- Garren's Leggings
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1588, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 45, `stat_value1` = 263, `stat_type2` = 7, `stat_value2` = 230, `stat_type3` = 5, `stat_value3` = 189, `stat_type4` = 6, `stat_value4` = 176 WHERE `entry` = 57161; -- Agamand Family Leggings
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 996, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 38, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 3, `stat_value3` = 124, `stat_type4` = 32, `stat_value4` = 102 WHERE `entry` = 57162; -- Agamand Family Bracelet
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 2899, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 4, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 12, `stat_value3` = 124, `stat_type4` = 13, `stat_value4` = 91 WHERE `entry` = 57163; -- Agamand Family Riding Boots
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1815, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 45, `stat_value1` = 263, `stat_type2` = 7, `stat_value2` = 230, `stat_type3` = 5, `stat_value3` = 189, `stat_type4` = 6, `stat_value4` = 195 WHERE `entry` = 57164; -- Devlin's Shirt
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1565, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 38, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 3, `stat_value3` = 124, `stat_type4` = 32, `stat_value4` = 160 WHERE `entry` = 57165; -- Boots of Brill
UPDATE `item_template` SET `ItemLevel` = 454, `RequiredLevel` = 138, `bonding` = 1, `BuyPrice` = 1030580, `SellPrice` = 206116, `dmg_min1` = 2476, `dmg_max1` = 3350, `delay` = 2600, `sheath` = 4, `RequiredDisenchantSkill` = 575, `DisenchantID` = 3610, `stat_type1` = 4, `stat_value1` = 257, `stat_type2` = 7, `stat_value2` = 225, `stat_type3` = 32, `stat_value3` = 185, `stat_type4` = 31, `stat_value4` = 137 WHERE `entry` = 65667; -- Shovel of Mercy
UPDATE `item_template` SET `ItemLevel` = 484, `RequiredLevel` = 148, `BuyPrice` = 1171280, `SellPrice` = 234256, `armor` = 1100, `delay` = 0, `RequiredDisenchantSkill` = 650, `DisenchantID` = 3611, `stat_type1` = 7, `stat_value1` = 221, `stat_type2` = 5, `stat_value2` = 193, `stat_type3` = 45, `stat_value3` = 159, `stat_type4` = 32, `stat_value4` = 126 WHERE `entry` = 62167; -- Cloak of the Unrestful
UPDATE `item_template` SET `ItemLevel` = 484, `RequiredLevel` = 148, `bonding` = 1, `BuyPrice` = 1171280, `SellPrice` = 234256, `armor` = 15599, `delay` = 0, `RequiredDisenchantSkill` = 650, `DisenchantID` = 3611, `stat_type1` = 7, `stat_value1` = 221, `stat_type2` = 5, `stat_value2` = 193, `stat_type3` = 45, `stat_value3` = 159, `stat_type4` = 6, `stat_value4` = 117 WHERE `entry` = 62166; -- Spiritual Barrier
UPDATE `item_template` SET `ItemLevel` = 484, `RequiredLevel` = 148, `bonding` = 1, `BuyPrice` = 1171280, `SellPrice` = 234256, `armor` = 1238, `delay` = 0, `RequiredDisenchantSkill` = 650, `DisenchantID` = 3611, `stat_type1` = 45, `stat_value1` = 221, `stat_type2` = 7, `stat_value2` = 193, `stat_type3` = 5, `stat_value3` = 159, `stat_type4` = 6, `stat_value4` = 168 WHERE `entry` = 62165; -- Cryptkeeper's Belt
UPDATE `item_template` SET `ItemLevel` = 484, `RequiredLevel` = 148, `BuyPrice` = 1171280, `SellPrice` = 234256, `delay` = 0, `RequiredDisenchantSkill` = 650, `DisenchantID` = 3611, `stat_type1` = 7, `stat_value1` = 221, `stat_type2` = 3, `stat_value2` = 193, `stat_type3` = 38, `stat_value3` = 159, `stat_type4` = 32, `stat_value4` = 172 WHERE `entry` = 62164; -- Valorfist Band
UPDATE `item_template` SET `ItemLevel` = 285, `RequiredLevel` = 80, `bonding` = 1, `BuyPrice` = 406125, `SellPrice` = 81225, `dmg_min1` = 676, `dmg_max1` = 915, `delay` = 1800, `stat_type1` = 45, `stat_value1` = 71, `stat_type2` = 7, `stat_value2` = 62, `stat_type3` = 5, `stat_value3` = 51, `stat_type4` = 32, `stat_value4` = 38 WHERE `entry` = 53416; -- Hill's Eye Wand
UPDATE `item_template` SET `ItemLevel` = 275, `RequiredLevel` = 80, `bonding` = 1, `armor` = 586, `stat_type1` = 45, `stat_value1` = 66, `stat_type2` = 7, `stat_value2` = 58, `stat_type3` = 5, `stat_value3` = 48, `stat_type4` = 36, `stat_value4` = 44 WHERE `entry` = 57382; -- Apocryhphic Bindings
UPDATE `item_template` SET `ItemLevel` = 275, `RequiredLevel` = 80, `bonding` = 1, `armor` = 1832, `stat_type1` = 45, `stat_value1` = 102, `stat_type2` = 7, `stat_value2` = 89, `stat_type3` = 5, `stat_value3` = 73, `stat_type4` = 36, `stat_value4` = 84 WHERE `entry` = 57381; -- Chestguard of Inscrutability
UPDATE `item_template` SET `ItemLevel` = 275, `RequiredLevel` = 80, `bonding` = 1, `armor` = 1391, `stat_type1` = 4, `stat_value1` = 66, `stat_type2` = 7, `stat_value2` = 58, `stat_type3` = 12, `stat_value3` = 48, `stat_type4` = 13, `stat_value4` = 35 WHERE `entry` = 57380; -- Girdle of Gar'gol
UPDATE `item_template` SET `ItemLevel` = 388, `RequiredLevel` = 113, `Quality` = 2, `bonding` = 1, `BuyPrice` = 752720, `SellPrice` = 150544, `dmg_min1` = 1249, `dmg_max1` = 1691, `delay` = 1800, `sheath` = 3, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3604, `stat_type1` = 3, `stat_value1` = 138, `stat_type2` = 7, `stat_value2` = 121, `stat_type3` = 38, `stat_value3` = 99, `stat_type4` = 32, `stat_value4` = 73 WHERE `entry` = 57311; -- Firetail Dart
UPDATE `item_template` SET `ItemLevel` = 345, `RequiredLevel` = 96, `Quality` = 2, `bonding` = 1, `dmg_min1` = 837, `dmg_max1` = 1132, `delay` = 1800, `sheath` = 4, `RequiredDisenchantSkill` = 425, `DisenchantID` = 3602, `stat_type1` = 3, `stat_value1` = 108, `stat_type2` = 7, `stat_value2` = 94, `stat_type3` = 31, `stat_value3` = 77, `stat_type4` = 36, `stat_value4` = 57 WHERE `entry` = 65321; -- Stars of Felwood
UPDATE `item_template` SET `ItemLevel` = 362, `RequiredLevel` = 104, `Quality` = 2, `bonding` = 1, `dmg_min1` = 981, `dmg_max1` = 1327, `delay` = 1800, `sheath` = 4, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3604, `stat_type1` = 3, `stat_value1` = 119, `stat_type2` = 7, `stat_value2` = 104, `stat_type3` = 38, `stat_value3` = 86, `stat_type4` = 32, `stat_value4` = 63 WHERE `entry` = 67228; -- Jadrag's Slicers
UPDATE `item_template` SET `ItemLevel` = 450, `RequiredLevel` = 134, `bonding` = 1, `BuyPrice` = 1822500, `SellPrice` = 364500, `armor` = 4500, `delay` = 0, `RequiredDisenchantSkill` = 575, `DisenchantID` = 3613, `stat_type1` = 4, `stat_value1` = 341, `stat_type2` = 7, `stat_value2` = 299, `stat_type3` = 12, `stat_value3` = 245, `stat_type4` = 13, `stat_value4` = 181 WHERE `entry` = 65984; -- Breastplate of the Terrible Price
UPDATE `item_template` SET `ItemLevel` = 450, `RequiredLevel` = 134, `bonding` = 1, `BuyPrice` = 1822500, `SellPrice` = 364500, `armor` = 3375, `delay` = 0, `RequiredDisenchantSkill` = 575, `DisenchantID` = 3613, `stat_type1` = 4, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 260, `stat_type3` = 12, `stat_value3` = 213, `stat_type4` = 13, `stat_value4` = 158 WHERE `entry` = 66002; -- Packleader's Pauldrons
UPDATE `item_template` SET `ItemLevel` = 450, `RequiredLevel` = 134, `bonding` = 1, `BuyPrice` = 1822500, `SellPrice` = 364500, `armor` = 1836, `delay` = 0, `RequiredDisenchantSkill` = 575, `DisenchantID` = 3613, `stat_type1` = 45, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 260, `stat_type3` = 5, `stat_value3` = 213, `stat_type4` = 36, `stat_value4` = 158 WHERE `entry` = 65960; -- Shadowfang Shoulderpads
UPDATE `item_template` SET `ItemLevel` = 450, `RequiredLevel` = 134, `bonding` = 1, `BuyPrice` = 1822500, `SellPrice` = 364500, `armor` = 1683, `delay` = 0, `RequiredDisenchantSkill` = 575, `DisenchantID` = 3613, `stat_type1` = 38, `stat_value1` = 223, `stat_type2` = 7, `stat_value2` = 195, `stat_type3` = 3, `stat_value3` = 160, `stat_type4` = 32, `stat_value4` = 176 WHERE `entry` = 65936; -- Sandals of Sacrifice
UPDATE `item_template` SET `ItemLevel` = 450, `RequiredLevel` = 134, `bonding` = 1, `BuyPrice` = 1822500, `SellPrice` = 364500, `armor` = 1715, `delay` = 0, `RequiredDisenchantSkill` = 575, `DisenchantID` = 3613, `stat_type1` = 45, `stat_value1` = 341, `stat_type2` = 7, `stat_value2` = 299, `stat_type3` = 5, `stat_value3` = 245, `stat_type4` = 6, `stat_value4` = 181, `stat_type5` = 36, `stat_value5` = 106, `stat_type6` = 32, `stat_value6` = 87 WHERE `entry` = 65910; -- Godfrey's Britches
UPDATE `item_template` SET `ItemLevel` = 450, `RequiredLevel` = 134, `bonding` = 1, `BuyPrice` = 1822500, `SellPrice` = 364500, `armor` = 4500, `delay` = 0, `RequiredDisenchantSkill` = 575, `DisenchantID` = 3613, `stat_type1` = 4, `stat_value1` = 341, `stat_type2` = 7, `stat_value2` = 299, `stat_type3` = 12, `stat_value3` = 245, `stat_type4` = 13, `stat_value4` = 181 WHERE `entry` = 66038; -- Breastplate of the Terrible Price
UPDATE `item_template` SET `ItemLevel` = 450, `RequiredLevel` = 134, `bonding` = 1, `BuyPrice` = 1822500, `SellPrice` = 364500, `armor` = 3375, `delay` = 0, `RequiredDisenchantSkill` = 575, `DisenchantID` = 3613, `stat_type1` = 4, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 260, `stat_type3` = 12, `stat_value3` = 213, `stat_type4` = 13, `stat_value4` = 158 WHERE `entry` = 66044; -- Deathstalker Pauldrons
UPDATE `item_template` SET `ItemLevel` = 450, `RequiredLevel` = 134, `bonding` = 1, `BuyPrice` = 1822500, `SellPrice` = 364500, `armor` = 1836, `delay` = 0, `RequiredDisenchantSkill` = 575, `DisenchantID` = 3613, `stat_type1` = 45, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 260, `stat_type3` = 5, `stat_value3` = 213, `stat_type4` = 36, `stat_value4` = 158 WHERE `entry` = 66029; -- Shadowfang Shoulderpads
UPDATE `item_template` SET `ItemLevel` = 450, `RequiredLevel` = 134, `bonding` = 1, `BuyPrice` = 1822500, `SellPrice` = 364500, `armor` = 1683, `delay` = 0, `RequiredDisenchantSkill` = 575, `DisenchantID` = 3613, `stat_type1` = 45, `stat_value1` = 223, `stat_type2` = 7, `stat_value2` = 195, `stat_type3` = 5, `stat_value3` = 160, `stat_type4` = 36, `stat_value4` = 176 WHERE `entry` = 66020; -- Sandals of Sacrifice
UPDATE `item_template` SET `ItemLevel` = 450, `RequiredLevel` = 134, `bonding` = 1, `BuyPrice` = 1822500, `SellPrice` = 364500, `armor` = 1715, `delay` = 0, `RequiredDisenchantSkill` = 575, `DisenchantID` = 3613, `stat_type1` = 45, `stat_value1` = 341, `stat_type2` = 7, `stat_value2` = 299, `stat_type3` = 5, `stat_value3` = 245, `stat_type4` = 6, `stat_value4` = 181, `stat_type5` = 36, `stat_value5` = 106, `stat_type6` = 32, `stat_value6` = 87 WHERE `entry` = 66011; -- Godfrey's Britches

-- Part 2: the new items
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `dmg_min1` = 1371, `dmg_max1` = 1854, `delay` = 1800, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3604, `stat_type1` = 3, `stat_value1` = 229, `stat_type2` = 7, `stat_value2` = 200, `stat_type3` = 31, `stat_value3` = 165, `stat_type4` = 36, `stat_value4` = 122, `name` = 'Forsaken Dagger' WHERE `entry` = 49395; -- Forsaken Dagger
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `dmg_min1` = 1980, `dmg_max1` = 2679, `delay` = 2600, `sheath` = 4, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3604, `stat_type1` = 4, `stat_value1` = 229, `stat_type2` = 7, `stat_value2` = 200, `stat_type3` = 32, `stat_value3` = 165, `stat_type4` = 31, `stat_value4` = 122, `name` = 'Forsaken Maul' WHERE `entry` = 49712; -- Forsaken Maul
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `dmg_min1` = 1980, `dmg_max1` = 2679, `delay` = 2600, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3604, `stat_type1` = 4, `stat_value1` = 229, `stat_type2` = 7, `stat_value2` = 200, `stat_type3` = 32, `stat_value3` = 165, `stat_type4` = 31, `stat_value4` = 122 WHERE `entry` = 171608; -- Forsaken Bonecarver
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `dmg_min1` = 3696, `dmg_max1` = 5001, `delay` = 3600, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3604, `stat_type1` = 4, `stat_value1` = 229, `stat_type2` = 7, `stat_value2` = 200, `stat_type3` = 32, `stat_value3` = 165, `stat_type4` = 31, `stat_value4` = 122, `name` = 'Forsaken Bastard Sword' WHERE `entry` = 49560; -- Forsaken Bastard Sword
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `dmg_min1` = 1371, `dmg_max1` = 1854, `delay` = 3600, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3604, `stat_type1` = 45, `stat_value1` = 229, `stat_type2` = 7, `stat_value2` = 200, `stat_type3` = 5, `stat_value3` = 165, `stat_type4` = 36, `stat_value4` = 230 WHERE `entry` = 65479; -- Staff of Forsaken Faith
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 13131, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 7, `stat_value1` = 172, `stat_type2` = 4, `stat_value2` = 150, `stat_type3` = 12, `stat_value3` = 124, `stat_type4` = 13, `stat_value4` = 91, `name` = 'Deathguard Buckler' WHERE `entry` = 52656; -- Deathguard Buckler
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1815, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 45, `stat_value1` = 263, `stat_type2` = 7, `stat_value2` = 230, `stat_type3` = 5, `stat_value3` = 189, `stat_type4` = 32, `stat_value4` = 195, `name` = 'Flax Vest' WHERE `entry` = 52695; -- Flax Vest
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 3120, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 45, `stat_value1` = 263, `stat_type2` = 7, `stat_value2` = 230, `stat_type3` = 5, `stat_value3` = 189, `stat_type4` = 32, `stat_value4` = 195, `name` = 'Rugged Mail Vest' WHERE `entry` = 54748; -- Rugged Mail Vest
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1992, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 38, `stat_value1` = 263, `stat_type2` = 7, `stat_value2` = 230, `stat_type3` = 3, `stat_value3` = 189, `stat_type4` = 32, `stat_value4` = 176, `name` = 'Zombie Skin Leggings' WHERE `entry` = 49380; -- Zombie Skin Leggings
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1135, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 45, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 5, `stat_value3` = 124, `stat_type4` = 32, `stat_value4` = 122, `name` = 'Flax Gloves' WHERE `entry` = 49438; -- Flax Gloves
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 14497, `SellPrice` = 3624, `armor` = 908, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 5, `stat_value1` = 128, `stat_type2` = 7, `stat_value2` = 129, `stat_type3` = 36, `stat_value3` = 54, `stat_type4` = 32, `stat_value4` = 44, `stat_type5` = 45, `stat_value5` = 123, `name` = 'Battered Cloak' WHERE `entry` = 55202; -- Battered Cloak
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1021, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 45, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 5, `stat_value3` = 124, `stat_type4` = 32, `stat_value4` = 131, `name` = 'Flax Belt' WHERE `entry` = 54338; -- Flax Belt
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1365, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 38, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 3, `stat_value3` = 124, `stat_type4` = 31, `stat_value4` = 102, `name` = 'Rustmetal Bracers' WHERE `entry` = 55568; -- Rustmetal Bracers
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 140470, `SellPrice` = 35117, `armor` = 908, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 7, `stat_value1` = 129, `stat_type2` = 36, `stat_value2` = 106, `stat_type3` = 4, `stat_value3` = 128, `name` = 'Short Duskbat Cape' WHERE `entry` = 55206; -- Short Duskbat Cape
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 190957, `SellPrice` = 47739, `armor` = 1248, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 5, `stat_value1` = 161, `stat_type2` = 7, `stat_value2` = 175, `stat_type3` = 36, `stat_value3` = 88, `stat_type4` = 32, `stat_value4` = 72, `stat_type5` = 45, `stat_value5` = 172, `name` = 'Flax Boots' WHERE `entry` = 49411; -- Flax Boots
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 190957, `SellPrice` = 47739, `armor` = 2277, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 7, `stat_value1` = 221, `stat_type2` = 31, `stat_value2` = 199, `stat_type3` = 3, `stat_value3` = 193, `name` = 'Scavenger Tunic' WHERE `entry` = 49549; -- Scavenger Tunic
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 2730, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 38, `stat_value1` = 263, `stat_type2` = 7, `stat_value2` = 230, `stat_type3` = 3, `stat_value3` = 189, `stat_type4` = 31, `stat_value4` = 176 WHERE `entry` = 131519; -- Apothecary Chain Pants
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 190957, `SellPrice` = 47739, `armor` = 794, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 5, `stat_value1` = 121, `stat_type2` = 32, `stat_value2` = 56, `stat_type3` = 31, `stat_value3` = 46, `stat_type4` = 45, `stat_value4` = 172, `name` = 'Flax Bracers' WHERE `entry` = 49439; -- Flax Bracers
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1281, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 45, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 5, `stat_value3` = 124, `stat_type4` = 36, `stat_value4` = 131, `name` = 'Old Leather Belt' WHERE `entry` = 47169; -- Old Leather Belt
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1950, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 38, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 3, `stat_value3` = 124, `stat_type4` = 31, `stat_value4` = 122 WHERE `entry` = 131247; -- Gravedigger's Grips
UPDATE `item_template` SET `ItemLevel` = 430, `RequiredLevel` = 130, `Quality` = 2, `bonding` = 1, `BuyPrice` = 924500, `SellPrice` = 184900, `armor` = 1565, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603, `stat_type1` = 45, `stat_value1` = 172, `stat_type2` = 7, `stat_value2` = 150, `stat_type3` = 5, `stat_value3` = 124, `stat_type4` = 36, `stat_value4` = 160, `name` = 'Zombie Skin Boots' WHERE `entry` = 49591; -- Zombie Skin Boots
UPDATE `item_template` SET `ItemLevel` = 332, `RequiredLevel` = 92, `Quality` = 3, `bonding` = 1, `SellPrice` = 105211, `RequiredDisenchantSkill` = 425, `DisenchantID` = 3605, `stat_type1` = 45, `stat_value1` = 138, `stat_type2` = 7, `stat_value2` = 98, `stat_type3` = 5, `stat_value3` = 98, `stat_type4` = 32, `stat_value4` = 85, `stat_type5` = 36, `stat_value5` = 74, `name` = 'Sustaining Ring' WHERE `entry` = 80955; -- Sustaining Ring
UPDATE `item_template` SET `ItemLevel` = 332, `RequiredLevel` = 92, `Quality` = 3, `bonding` = 1, `SellPrice` = 105211, `armor` = 786, `RequiredDisenchantSkill` = 425, `DisenchantID` = 3605, `stat_type1` = 45, `stat_value1` = 138, `stat_type2` = 7, `stat_value2` = 98, `stat_type3` = 5, `stat_value3` = 98, `stat_type4` = 32, `stat_value4` = 85, `stat_type5` = 36, `stat_value5` = 74, `name` = 'Nimbus Boots' WHERE `entry` = 49415; -- Nimbus Boots
UPDATE `item_template` SET `ItemLevel` = 332, `RequiredLevel` = 92, `Quality` = 3, `bonding` = 1, `SellPrice` = 105211, `armor` = 857, `RequiredDisenchantSkill` = 425, `DisenchantID` = 3605, `stat_type1` = 38, `stat_value1` = 150, `stat_type2` = 3, `stat_value2` = 127, `stat_type3` = 7, `stat_value3` = 127, `stat_type4` = 32, `stat_value4` = 85, `stat_type5` = 37, `stat_value5` = 74, `name` = 'Heartwood Girdle' WHERE `entry` = 52609; -- Heartwood Girdle
UPDATE `item_template` SET `ItemLevel` = 332, `RequiredLevel` = 92, `bonding` = 1, `SellPrice` = 105211, `dmg_min1` = 1048, `dmg_max1` = 1418, `delay` = 1800, `sheath` = 0, `RequiredDisenchantSkill` = 425, `DisenchantID` = 3605, `stat_type1` = 45, `stat_value1` = 138, `stat_type2` = 7, `stat_value2` = 98, `stat_type3` = 5, `stat_value3` = 98, `stat_type4` = 32, `stat_value4` = 85, `stat_type5` = 36, `stat_value5` = 74, `name` = 'Gravestone Scepter' WHERE `entry` = 55823; -- Gravestone Scepter
UPDATE `item_template` SET `ItemLevel` = 332, `RequiredLevel` = 92, `Quality` = 3, `bonding` = 1, `BuyPrice` = 59760, `SellPrice` = 11952, `armor` = 11489, `block` = 280, `delay` = 0, `RequiredDisenchantSkill` = 425, `DisenchantID` = 3605, `stat_type1` = 7, `stat_value1` = 210, `stat_type2` = 12, `stat_value2` = 150, `stat_type3` = 13, `stat_value3` = 135, `stat_type4` = 14, `name` = 'Arctic Buckler' WHERE `entry` = 52657; -- Arctic Buckler
UPDATE `item_template` SET `ItemLevel` = 332, `RequiredLevel` = 92, `bonding` = 1, `SellPrice` = 105211, `armor` = 970, `RequiredDisenchantSkill` = 425, `DisenchantID` = 3605, `stat_type1` = 38, `stat_value1` = 150, `stat_type2` = 3, `stat_value2` = 127, `stat_type3` = 7, `stat_value3` = 127, `stat_type4` = 32, `stat_value4` = 85, `stat_type5` = 37, `stat_value5` = 74, `name` = 'Beetle Clasps' WHERE `entry` = 56485; -- Beetle Clasps
UPDATE `item_template` SET `ItemLevel` = 332, `RequiredLevel` = 92, `Quality` = 3, `bonding` = 1, `SellPrice` = 105211, `armor` = 572, `RequiredDisenchantSkill` = 425, `DisenchantID` = 3605, `stat_type1` = 45, `stat_value1` = 138, `stat_type2` = 7, `stat_value2` = 98, `stat_type3` = 5, `stat_value3` = 98, `stat_type4` = 32, `stat_value4` = 85, `stat_type5` = 36, `stat_value5` = 74, `name` = 'Prelacy Cape' WHERE `entry` = 55316; -- Prelacy Cape
UPDATE `item_template` SET `ItemLevel` = 332, `RequiredLevel` = 92, `Quality` = 3, `bonding` = 1, `SellPrice` = 105211, `RequiredDisenchantSkill` = 425, `DisenchantID` = 3605, `stat_type1` = 4, `stat_value1` = 136, `stat_type2` = 7, `stat_value2` = 146, `stat_type3` = 32, `stat_value3` = 85, `stat_type4` = 36, `stat_value4` = 74, `name` = 'Band of the Fist' WHERE `entry` = 80956; -- Band of the Fist
UPDATE `item_template` SET `ItemLevel` = 332, `RequiredLevel` = 92, `bonding` = 1, `SellPrice` = 116901, `armor` = 858, `RequiredDisenchantSkill` = 425, `DisenchantID` = 3605, `stat_type1` = 45, `stat_value1` = 138, `stat_type2` = 7, `stat_value2` = 98, `stat_type3` = 5, `stat_value3` = 98, `stat_type4` = 32, `stat_value4` = 85, `stat_type5` = 36, `stat_value5` = 74, `name` = 'Chestnut Mantle' WHERE `entry` = 52992; -- Chestnut Mantle

-- Part 2: the quests
UPDATE `quest_template` SET `RewardChoiceItemID1` = 49395, `RewardChoiceItemID2` = 49712, `RewardChoiceItemID3` = 171608, `RewardChoiceItemID4` = 49560 WHERE `ID` = 24970; -- No Better Than the Zombies
UPDATE `quest_template` SET `RewardChoiceItemID1` = 65479, `RewardChoiceItemID2` = 52656 WHERE `ID` = 24971; -- Assault on the Rotbrain Encampment
UPDATE `quest_template` SET `RewardChoiceItemID1` = 52695, `RewardChoiceItemID2` = 54748, `RewardChoiceItemID3` = 49380 WHERE `ID` = 24973; -- Night Web's Hollow
UPDATE `quest_template` SET `RewardChoiceItemID1` = 49438, `RewardChoiceItemID2` = 55202 WHERE `ID` = 26799; -- Those That Couldn't Be Saved
UPDATE `quest_template` SET `RewardChoiceItemID1` = 54338, `RewardChoiceItemID2` = 55568, `RewardChoiceItemID3` = 55206 WHERE `ID` = 26800; -- Recruitment
UPDATE `quest_template` SET `RewardChoiceItemID1` = 49411, `RewardChoiceItemID2` = 49549, `RewardChoiceItemID3` = 131519 WHERE `ID` = 26801; -- Scourge on our Perimeter
UPDATE `quest_template` SET `RewardChoiceItemID1` = 49439, `RewardChoiceItemID2` = 47169 WHERE `ID` = 26802; -- The Damned
UPDATE `quest_template` SET `RewardChoiceItemID1` = 131247, `RewardChoiceItemID2` = 49591 WHERE `ID` = 24997; -- Graverobbers
UPDATE `quest_template` SET `RewardItem1` = 80955 WHERE `ID` = 90001; -- Knowledge in the Deeps
UPDATE `quest_template` SET `RewardItem1` = 49415, `RewardItem2` = 52609 WHERE `ID` = 90003; -- Twilight Falls
UPDATE `quest_template` SET `RewardChoiceItemID1` = 55823, `RewardChoiceItemID2` = 52657 WHERE `ID` = 90004; -- Blackfathom Villainy
UPDATE `quest_template` SET `RewardChoiceItemID1` = 56485, `RewardChoiceItemID2` = 55316 WHERE `ID` = 90005; -- Researching the Corruption
UPDATE `quest_template` SET `RewardChoiceItemID1` = 55823, `RewardChoiceItemID2` = 52657 WHERE `ID` = 90006; -- Blackfathom Villainy
UPDATE `quest_template` SET `RewardChoiceItemID1` = 80956, `RewardChoiceItemID2` = 52992 WHERE `ID` = 90010; -- Allegiance to the Old Gods

-- ===== 8 of 29: Deepholm/50_creatures_attack.sql

-- Deepholm (map 646): creatures attack again
--
-- The import wrote 0 yards as the distance at which a creature notices somebody (305 of 312 kinds, 3,688 of 3,705 spawns). The core reads
-- less than 1 as "never", so nothing in the zone started a fight by itself, and the Gyreworms (quest 27046) never came out of the ground.
-- Other maps have 18 or 20. Not in the list: critters, invisible markers, and Red Mist (43370) and the summoned worm 42766. Nobody can hit
-- those two, so they would hold players in combat.
-- The zone becomes more dangerous. Run 51 together with this file.
-- Can be run again. Works from the next server start. Undo: 50_creatures_attack_revert.sql.

UPDATE `creature_template` SET `detection_range` = 20 WHERE `detection_range` < 1 AND `entry` IN (
  42465, 42466, 42467, 42468, 42469, 42470, 42471, 42472, 42475, 42479, 42521, 42522, 42523, 42524, 42525, 42527,
  42543, 42573, 42574, 42606, 42607, 42614, 42730, 42731, 42732, 42779, 42780, 42781, 42788, 42823, 42824, 42899,
  42900, 42914, 42916, 42917, 42918, 42921, 42923, 42924, 42925, 43026, 43032, 43036, 43038, 43048, 43065, 43071,
  43101, 43115, 43123, 43134, 43138, 43158, 43160, 43168, 43169, 43170, 43174, 43181, 43182, 43218, 43228, 43229,
  43232, 43233, 43234, 43250, 43254, 43258, 43319, 43339, 43344, 43356, 43358, 43367, 43368, 43372, 43373, 43374,
  43395, 43397, 43405, 43442, 43456, 43480, 43503, 43513, 43514, 43545, 43586, 43598, 43616, 43641, 43792, 43804,
  43805, 43806, 43807, 43809, 43810, 43818, 43835, 43836, 43837, 43871, 43897, 43898, 43952, 43954, 43960, 43966,
  43967, 43971, 43981, 43984, 43992, 43995, 44010, 44025, 44035, 44039, 44046, 44076, 44077, 44078, 44079, 44080,
  44081, 44124, 44126, 44131, 44135, 44143, 44148, 44151, 44152, 44153, 44189, 44204, 44218, 44220, 44221, 44222,
  44228, 44229, 44257, 44258, 44259, 44289, 44350, 44351, 44352, 44353, 44357, 44358, 44361, 44362, 44363, 44364,
  44371, 44372, 44425, 44619, 44631, 44633, 44634, 44642, 44644, 44646, 44647, 44649, 44666, 44667, 44668, 44669,
  44670, 44671, 44672, 44673, 44674, 44675, 44676, 44677, 44678, 44679, 44680, 44681, 44683, 44684, 44685, 44686,
  44768, 44769, 44772, 44799, 44802, 44818, 44823, 44830, 44835, 44847, 44849, 44855, 44875, 44879, 44885, 44886,
  44887, 44930, 44931, 44936, 44938, 44945, 44947, 44956, 44967, 44970, 44972, 44973, 44988, 44998, 45004, 45024,
  45033, 45034, 45035, 45036, 45037, 45038, 45039, 45043, 45064, 45084, 45091, 45289, 45290, 45293, 45294, 45297,
  45298, 45300, 45303, 45305, 45361, 45363, 45364, 45407, 45408, 45988, 47071, 47072, 47184, 47195, 47197, 48520,
  49815, 49816, 49822, 49956, 50041, 50059, 50060, 50061, 53738, 53739, 53894, 142522);

-- Five quest givers stand 12 to 17 yards from enemies and have no protection: enemies no longer attack them.
UPDATE `creature_template` SET `unit_flags` = `unit_flags` | 512 WHERE `entry` IN (42730, 43169, 43319, 44352, 44353);

-- One body of a Fungal Behemoth is not immune to players and would start to fight.
UPDATE `creature` SET `unit_flags` = 536888256 WHERE `guid` = 9708032 AND `id` = 42475;

-- The troggs around Stonehearth now also fight the Earthen by themselves. Blows between creatures do no damage to them, so
-- enough of them stay for We're Surrounded (26500) and Shatter Them! (26537).
DELETE FROM `creature_sparring` WHERE `GUID` IN (SELECT `guid` FROM `creature` WHERE `map` = 646 AND `id` IN (43134, 43228));
INSERT INTO `creature_sparring` (`GUID`, `SparringPCT`)
SELECT `guid`, 100 FROM `creature` WHERE `map` = 646 AND `id` IN (43134, 43228) AND `unit_flags` = 0;

-- ===== 9 of 29: Deepholm/51_living_and_dead.sql

-- Deepholm (map 646): 165 living enemies are no longer marked as dead bodies
--
-- Twilight Soulreaper (42916, 87), Stone Trogg Geomancer (43234, 14), Needlerock Rider (43250, 25) and Needlerock Mystic (43995, 39) could not be
-- selected or hit. The Stone March (26829) needs 15 Soulreapers, so the way to the third pillar fragment was closed.
-- Run it together with 50.
-- Can be run again. Works from the next server start. Undo: 51_living_and_dead_revert.sql.

UPDATE `creature_template` SET `unit_flags` = 32768, `unit_flags2` = `unit_flags2` & ~1, `dynamicflags` = 0
WHERE `entry` IN (42916, 43234, 43250, 43995);
-- The balance passes skipped them: they would hit 5 to 6 times as hard as their neighbours and carry no money. Values of
-- 44680, 44619 and 47184 (same level and class).
UPDATE `creature_template` SET `HealthModifier` = 0.994018, `DamageModifier` = 0.865697, `mingold` = 12600, `maxgold` = 22680 WHERE `entry` = 42916;
UPDATE `creature_template` SET `HealthModifier` = 1.29958, `DamageModifier` = 0.924196, `mingold` = 12400, `maxgold` = 22320 WHERE `entry` IN (43234, 43250);
UPDATE `creature_template` SET `HealthModifier` = 1.24095, `DamageModifier` = 0.866025, `mingold` = 12600, `maxgold` = 22680 WHERE `entry` = 43995;
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` IN (42916, 43228, 43234, 43250, 43995, 44886) AND `auras` = '29266';
UPDATE `creature_template_addon` SET `auras` = '83004' WHERE `entry` = 44885 AND `auras` = '83004 29266';

-- 33 others of them are really bodies on the ground. They stay dead.
UPDATE `creature` SET `dynamicflags` = 32 WHERE `map` = 646 AND `id` = 42916 AND `unit_flags` = 536904448;
UPDATE `creature` SET `dynamicflags` = 32 WHERE `map` = 646 AND `id` IN (43250, 43995) AND `unit_flags` = 570458880;
DELETE FROM `creature_addon` WHERE `guid` = 9805229;
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`)
VALUES (9805229, 0, 0, 0, 0, 0, 0, '29266');
UPDATE `creature_addon` a JOIN `creature` c ON c.`guid` = a.`guid` SET a.`bytes1` = (a.`bytes1` & ~255) | 7
WHERE c.`map` = 646 AND ((c.`id` = 42916 AND c.`unit_flags` = 536904448) OR (c.`id` IN (43250, 43995) AND c.`unit_flags` = 570458880));

-- ===== 10 of 29: Deepholm/52_abilities.sql

-- Deepholm (map 646): 40 abilities for 30 kinds of creatures (about 900 of them)
--
-- 16 of the kinds had no ability at all (Stone Trogg Ambusher, Jade Rager, Crimson Shale Spider, Fungal Terror and others), 14 lacked
-- some. 21 rows follow Neltharion's data, 19 follow SylvaniaCore's (both named in the comments). Every spell exists on our server and in
-- both clients. The hits are small (parts of a weapon hit, or flat values under 4,000) and the stuns last 4 seconds, with one exception:
-- Earth Spike (80117) sets off 90302 and hits for 19,500 to 23,000 of the 73,000 health a character has here. It takes 3 seconds and
-- strikes a spot one can leave. It therefore comes once in 20 to 26 seconds from ordinary enemies (the sources: every 7 to 15) and
-- once in 13 to 16 from Avalanchion, Golgarok and the Desecrated Earthrager.
-- Can be run again. Works from the next server start. Undo: 52_abilities_revert.sql.

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND (`entryorguid`, `id`) IN ((42525, 1), (42525, 2), (42607, 0), (42824, 0), (42824, 1), (42916, 2), (42917, 0), (42917, 1), (42917, 2), (42924, 0), (42924, 1), (43026, 0), (43134, 0), (43134, 1), (43134, 2), (43138, 4), (43234, 1), (43514, 1), (43616, 0), (43616, 1), (43954, 0), (44035, 1), (44076, 0), (44079, 0), (44151, 2), (44152, 3), (44220, 0), (44257, 3), (44259, 0), (44372, 2), (44372, 3), (44425, 0), (44668, 1), (44678, 1), (44683, 3), (44988, 0), (47071, 0), (47072, 0), (50059, 0), (50059, 1));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(42525, 0, 1, 0, 0, 0, 100, 0, 2000, 2000, 4000, 4000, 0, 0, 11, 86570, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42525 - ability 86570 (Neltharion)'),
(42525, 0, 2, 0, 0, 0, 100, 0, 5000, 5000, 10000, 10000, 0, 0, 11, 86571, 0, 0, 0, 0, 0, 17, 0, 20, 1, 0, 0, 0, 0, 0, 'Deepholm 42525 - ability 86571 (Neltharion)'),
(42607, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 12000, 15000, 0, 0, 11, 33912, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42607 - ability 33912 (SylvaniaCore)'),
(42824, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 12000, 15000, 0, 0, 11, 36513, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42824 - ability 36513 (SylvaniaCore)'),
(42824, 0, 1, 0, 0, 0, 100, 0, 10000, 10000, 16000, 19000, 0, 0, 11, 36631, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42824 - ability 36631 (SylvaniaCore)'),
(42916, 0, 2, 0, 0, 0, 40, 0, 5000, 7000, 5000, 7000, 0, 0, 11, 76622, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42916 - ability 76622 (Neltharion)'),
(42917, 0, 0, 0, 9, 0, 100, 0, 0, 0, 15000, 25000, 0, 5, 11, 32916, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42917 - ability 32916 (SylvaniaCore)'),
(42917, 0, 1, 0, 0, 0, 100, 0, 5000, 8000, 12000, 15000, 0, 0, 11, 11977, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42917 - ability 11977 (SylvaniaCore)'),
(42917, 0, 2, 0, 2, 0, 100, 0, 0, 40, 22000, 25000, 0, 0, 11, 86817, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42917 - ability 86817 (SylvaniaCore)'),
(42924, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3500, 4100, 0, 0, 11, 38557, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42924 - ability 38557 (SylvaniaCore)'),
(42924, 0, 1, 0, 9, 0, 100, 0, 0, 0, 15000, 16000, 0, 5, 11, 58461, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42924 - ability 58461 (SylvaniaCore)'),
(43026, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 12000, 15000, 0, 0, 11, 82841, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43026 - ability 82841 (SylvaniaCore)'),
(43134, 0, 0, 0, 0, 0, 100, 0, 8000, 8000, 20000, 22000, 0, 0, 11, 13730, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43134 - ability 13730 (SylvaniaCore)'),
(43134, 0, 1, 0, 9, 0, 100, 0, 0, 0, 15000, 25000, 0, 5, 11, 9080, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43134 - ability 9080 (SylvaniaCore)'),
(43134, 0, 2, 0, 0, 0, 100, 0, 5000, 8000, 12000, 15000, 0, 0, 11, 57846, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43134 - ability 57846 (SylvaniaCore)'),
(43138, 0, 4, 0, 0, 0, 100, 0, 5000, 8000, 13000, 18000, 0, 0, 11, 79872, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43138 - ability 79872 (Neltharion)'),
(43234, 0, 1, 0, 0, 0, 100, 0, 5000, 9000, 20000, 26000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43234 - ability 80117 (Neltharion)'),
(43514, 0, 1, 0, 0, 0, 100, 0, 6800, 8300, 13600, 19700, 0, 0, 11, 79797, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43514 - ability 79797 (Neltharion)'),
(43616, 0, 0, 0, 0, 0, 100, 0, 5000, 9000, 20000, 26000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43616 - ability 80117 (SylvaniaCore)'),
(43616, 0, 1, 0, 9, 0, 100, 0, 0, 0, 15000, 25000, 0, 20, 11, 6533, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43616 - ability 6533 (SylvaniaCore)'),
(43954, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 15000, 18000, 0, 0, 11, 35244, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43954 - ability 35244 (SylvaniaCore)'),
(44035, 0, 1, 0, 0, 0, 100, 0, 5000, 8000, 15000, 18000, 0, 0, 11, 35244, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44035 - ability 35244 (SylvaniaCore)'),
(44076, 0, 0, 0, 0, 0, 100, 0, 5000, 9000, 20000, 26000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44076 - ability 80117 (Neltharion)'),
(44079, 0, 0, 0, 0, 0, 100, 0, 20000, 25000, 21000, 26000, 0, 0, 11, 79872, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44079 - ability 79872 (Neltharion)'),
(44151, 0, 2, 0, 0, 0, 100, 0, 15000, 20000, 15000, 20000, 0, 0, 11, 83015, 1, 0, 0, 0, 0, 17, 5, 25, 1, 0, 0, 0, 0, 0, 'Deepholm 44151 - ability 83015 (Neltharion)'),
(44152, 0, 3, 0, 0, 0, 100, 0, 6500, 8900, 7300, 16500, 0, 0, 11, 79872, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44152 - ability 79872 (Neltharion)'),
(44220, 0, 0, 0, 0, 0, 100, 0, 8000, 9000, 20000, 26000, 0, 0, 11, 79872, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44220 - ability 79872 (Neltharion)'),
(44257, 0, 3, 0, 0, 0, 100, 0, 5000, 9000, 20000, 26000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44257 - ability 80117 (Neltharion)'),
(44259, 0, 0, 0, 0, 0, 100, 0, 5000, 9000, 20000, 26000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44259 - ability 80117 (Neltharion)'),
(44372, 0, 2, 0, 0, 0, 100, 0, 5000, 8000, 13000, 16000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44372 - ability 80117 (Neltharion)'),
(44372, 0, 3, 0, 0, 0, 100, 0, 15000, 20000, 12000, 20000, 0, 0, 11, 79872, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44372 - ability 79872 (Neltharion)'),
(44425, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 15000, 20000, 0, 0, 11, 86571, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44425 - ability 86571 (Neltharion)'),
(44668, 0, 1, 0, 0, 0, 100, 0, 5000, 5000, 8000, 15000, 0, 0, 11, 79925, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44668 - ability 79925 (Neltharion)'),
(44678, 0, 1, 0, 0, 0, 100, 0, 5000, 5000, 8000, 15000, 0, 0, 11, 79925, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44678 - ability 79925 (Neltharion)'),
(44683, 0, 3, 0, 0, 0, 100, 0, 5000, 8000, 13000, 16000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44683 - ability 80117 (Neltharion)'),
(44988, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3400, 4700, 0, 0, 11, 9613, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44988 - ability 9613 (SylvaniaCore)'),
(47071, 0, 0, 0, 0, 0, 100, 0, 10000, 14000, 10000, 14000, 0, 0, 11, 86571, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 47071 - ability 86571 (Neltharion)'),
(47072, 0, 0, 0, 0, 0, 100, 0, 4000, 10000, 14000, 15000, 0, 0, 11, 86571, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 47072 - ability 86571 (Neltharion)'),
(50059, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 13000, 16000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 50059 - ability 80117 (SylvaniaCore)'),
(50059, 0, 1, 0, 0, 0, 100, 0, 4000, 7000, 10000, 12000, 0, 0, 11, 80182, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 50059 - ability 80182 (SylvaniaCore)');
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `AIName` = '' AND `ScriptName` = '' AND `entry` IN (42525, 42607, 42824, 42917, 42924, 43026, 43134, 43616, 43954, 44076, 44220, 44425, 44988, 47071, 47072, 50059);

-- ===== 11 of 29: Deepholm/53_texts.sql

-- Deepholm (map 646): missing quest texts and creature lines
--
-- Reads the reference databases cata_world and nelt_world on the same MySQL server.
-- Can be run again. Works from the next server start. Undo: 53_texts_revert.sql.

-- 23 quests had no text for the unfinished quest (all 23 rows are missing on our side).
DELETE FROM `quest_request_items` WHERE `ID` IN (26258, 26411, 26499, 26501, 26537, 26632, 26752, 26770, 26792, 26836, 26857, 26861, 26971, 27007, 27010, 27046, 27049, 27050, 27136, 27932, 27935, 28390, 28391);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`)
SELECT `ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, 0 FROM `cata_world`.`quest_request_items` WHERE `ID` IN (26258, 26411, 26499, 26501, 26537, 26632, 26752, 26770, 26792, 26836, 26857, 26861, 26971, 27007, 27010, 27046, 27049, 27050, 27136, 27932, 27935, 28390, 28391);

-- Three quests had no text at the turn-in.
DELETE FROM `quest_offer_reward` WHERE `ID` IN (27936, 28391, 28488);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`)
SELECT `Id`, `OfferRewardText`, 0 FROM `nelt_world`.`quest_template` WHERE `Id` IN (27936, 28391, 28488);

-- 79 more lines that creatures pick from at random. BroadcastTextId stays 0: the numbers of the source mean other texts here.
DELETE FROM `creature_text` WHERE `CreatureID` IN (42788, 42900, 42916, 43138, 43170, 43229, 43456, 43836, 43984, 44352, 44353, 44631, 44633, 44647, 44835, 45034) AND `comment` = 'Deepholm more lines';
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`)
SELECT n.`entry`, n.`groupid`, n.`id`, n.`text`, n.`type`, n.`language`, n.`probability`, n.`emote`, n.`duration`, 0, 0, 0, 'Deepholm more lines'
FROM `nelt_world`.`creature_text` n LEFT JOIN `creature_text` o ON o.`CreatureID` = n.`entry` AND o.`GroupID` = n.`groupid` AND o.`ID` = n.`id`
WHERE n.`entry` IN (42788, 42900, 42916, 43138, 43170, 43229, 43456, 43836, 43984, 44352, 44353, 44631, 44633, 44647, 44835, 45034) AND o.`CreatureID` IS NULL;

-- ===== 12 of 29: Deepholm/54_quest_items_only_with_quest.sql

-- Deepholm (map 646): 22 quest item drops only for players who have the quest
--
-- They dropped for everybody.
-- Can be run again. Works from the next server start. Undo: 54_quest_items_only_with_quest_revert.sql.

UPDATE `creature_loot_template` SET `QuestRequired` = 1 WHERE (`Entry`, `Item`) IN (
(42524, 58845), (42527, 58168), (42606, 58501), (42607, 58501), (42780, 58168), (43123, 59062), (43181, 58959), (43218, 60264), (43339, 58959), (43367, 60767), (43367, 60768), (43368, 60767),
 (43368, 60768), (43372, 60768), (43456, 59144), (43598, 59323), (43992, 60383), (44220, 60487), (44221, 60383), (44847, 60745), (44849, 60745), (44855, 60745));

-- ===== 13 of 29: Deepholm/55_pebble_and_return_to_temple.sql

-- Deepholm (map 646): Pebble's quest "Clingy" and the two quests that nobody handed out
--
-- 26440 "Clingy" was never imported, so 26441 "So Big, So Round..." had no giver and Pebble's story ended after 28869.
-- 26255 "Return to the Temple of Earth" had no giver either: he stands on the gunship, a map we do not have.
-- Reads the reference database cata_world on the same MySQL server. Can be run again.
-- Works from the next server start. Undo: 55_pebble_and_return_to_temple_revert.sql.

-- The missing quest. Level, money and race mask follow its neighbours 26437-26439.
DELETE FROM `quest_template` WHERE `ID` = 26440;
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `Flags`,
`RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`,
`RewardFactionID1`, `RewardFactionValue1`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`,
`RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `ObjectiveText1`, `VerifiedBuild`)
SELECT `ID`, 2, -1, 118, 4922, 26441, `RewardXPDifficulty`, 86000, `Flags`, 61425, 1, 61424, 1, 61426, 1, 1171, 7, 2145390591,
`LogTitle`, `LogDescription`, `QuestDescription`, '', `QuestCompletionLog`, 43172, 1, `ObjectiveText1`, 0
FROM `cata_world`.`quest_template` WHERE `ID` = 26440;

DELETE FROM `quest_template_addon` WHERE `ID` IN (26255, 26440, 26441);
INSERT INTO `quest_template_addon` (`ID`, `PrevQuestID`) VALUES
(26255, 26247),
(26440, 28869),
(26441, 26440);

DELETE FROM `quest_offer_reward` WHERE `ID` = 26440;
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `RewardText`, `VerifiedBuild`)
SELECT `ID`, `Emote1`, `RewardText`, 0 FROM `cata_world`.`quest_offer_reward` WHERE `ID` = 26440;

DELETE FROM `quest_request_items` WHERE `ID` = 26440;
INSERT INTO `quest_request_items` (`ID`, `CompletionText`, `VerifiedBuild`)
SELECT `ID`, `CompletionText`, 0 FROM `cata_world`.`quest_request_items` WHERE `ID` = 26440;

-- Givers and takers. Mylra (44010) already takes the quest before 26255.
DELETE FROM `creature_queststarter` WHERE `quest` IN (26255, 26440, 26441);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(44010, 26255),
(49956, 26440),
(49956, 26441);

DELETE FROM `creature_questender` WHERE `quest` = 26440;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(49956, 26440);

-- The three rewards were empty shells (no item level, no stats). Values of the other item level 421 rewards of Deepholm.
UPDATE `item_template` SET `ItemLevel` = 421, `RequiredLevel` = 118, `bonding` = 1, `BuyPrice` = 480123, `SellPrice` = 96024, `armor` = 3080,
`stat_type1` = 4, `stat_value1` = 179, `stat_type2` = 7, `stat_value2` = 268, `stat_type3` = 32, `stat_value3` = 121, `stat_type4` = 36, `stat_value4` = 116,
`RequiredDisenchantSkill` = 475, `DisenchantID` = 3603 WHERE `entry` = 61424;
UPDATE `item_template` SET `ItemLevel` = 421, `RequiredLevel` = 118, `bonding` = 1, `BuyPrice` = 179823, `SellPrice` = 35964, `armor` = 760,
`stat_type1` = 5, `stat_value1` = 134, `stat_type2` = 7, `stat_value2` = 201, `stat_type3` = 32, `stat_value3` = 85, `stat_type4` = 36, `stat_value4` = 92,
`stat_type5` = 45, `stat_value5` = 164, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3603 WHERE `entry` = 61425;
UPDATE `item_template` SET `ItemLevel` = 421, `RequiredLevel` = 118, `bonding` = 1, `BuyPrice` = 266517, `SellPrice` = 66629,
`stat_type1` = 3, `stat_value1` = 134, `stat_type2` = 7, `stat_value2` = 202, `stat_type3` = 32, `stat_value3` = 92, `stat_type4` = 31, `stat_value4` = 85,
`RequiredDisenchantSkill` = 475, `DisenchantID` = 3603 WHERE `entry` = 61426;

-- Marker at the crystals: whoever has the quest and comes within 20 yards gets the credit.
DELETE FROM `creature_template` WHERE `entry` = 43172;
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`, `unit_class`, `unit_flags2`, `type`, `AIName`, `flags_extra`, `VerifiedBuild`) VALUES
(43172, 'Pebble Crystal Event Credit', 80, 80, 2, 35, 1, 1.14286, 1, 2048, 10, 'SmartAI', 128, 0);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 43172;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(43172, 0, 16480, 1, 1, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 43172 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(43172, 0, 0, 0, 10, 0, 100, 0, 2, 20, 10000, 10000, 1, 33, 43172, 7, 'Pebble Crystal Event Credit - player with quest 26440 within 20 yd - kill credit');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 43172 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 1, 43172, 0, 0, 9, 0, 26440, 0, 0, 0, 'Pebble Crystal Event Credit: quest 26440 taken');

-- Pebble stood only near the basilisks and in the Crumbling Depths, 650 yards from the spires that 28869 names.
-- One now stands beside Berracite, where the quest before ends, and one at the crystals with the marker.
DELETE FROM `creature` WHERE `guid` BETWEEN 9809036 AND 9809038;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `curhealth`, `Comment`) VALUES
(9809036, 49956, 646, 1, 1, 1595, 1300, 29.4, 0.6, 300, 1, 'Deepholm 55: Pebble at the Shuddering Spires (28869, 26440)'),
(9809037, 49956, 646, 1, 1, 1202.19, 1523.81, 40.1, 4.9, 300, 1, 'Deepholm 55: Pebble at the crystals (26440, 26441)'),
(9809038, 43172, 646, 1, 1, 1202.19, 1523.81, 41.5, 0, 300, 1, 'Deepholm 55: marker 26440 at the crystals');

DELETE FROM `creature_text` WHERE `CreatureID` = 49956 AND `GroupID` IN (10, 11);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(49956, 10, 0, 'Pebble races in circles, clearly happy.', 16, 0, 100, 0, 0, 0, 0, 0, 'Pebble - 26440 turned in'),
(49956, 11, 0, 'Pebble bobbles around appreciatively.', 16, 0, 100, 0, 0, 0, 0, 0, 'Pebble - 26507 turned in');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 49956 AND `source_type` = 0 AND `id` IN (40, 41);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(49956, 0, 40, 0, 20, 0, 100, 0, 26440, 1, 10, 1, 'Pebble - quest 26440 turned in - say line'),
(49956, 0, 41, 0, 20, 0, 100, 0, 26507, 1, 11, 1, 'Pebble - quest 26507 turned in - say line');

-- Map markers.
UPDATE `quest_poi_points` SET `X` = 1595, `Y` = 1300 WHERE `QuestID` = 28869;

DELETE FROM `quest_poi` WHERE `QuestID` = 26440;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(26440, 0, 0, 646, 640, 0, 0, 7, 0),
(26440, 1, -1, 646, 640, 0, 0, 7, 0);

DELETE FROM `quest_poi_points` WHERE `QuestID` = 26440;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(26440, 0, 0, 1202, 1524, 0),
(26440, 1, 0, 1202, 1524, 0);

-- ===== 14 of 29: Deepholm/56_therazane_vendor.sql

-- Deepholm (map 646): the goods of Therazane's quartermaster, D'lom the Collector (45408)
--
-- His four rings for "revered" were item level 346 for level 101, while the zone's quests pay 416 to 429 for level 118 to 120.
-- They get the values of the zone's blue rings (item level 429, level 120), with their own stats.
-- His eight shoulder inscriptions do nothing here: their enchantments do not exist in 3.3.5. He no longer sells them.
-- Can be run again. Works from the next server start. Undo: 56_therazane_vendor_revert.sql.

UPDATE `item_template` SET `ItemLevel` = 429, `RequiredLevel` = 120, `BuyPrice` = 332955, `SellPrice` = 83239, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3606,
`stat_value1` = 166, `stat_value2` = 249, `stat_value3` = 213 WHERE `entry` IN (62348, 62351);
UPDATE `item_template` SET `ItemLevel` = 429, `RequiredLevel` = 120, `BuyPrice` = 332955, `SellPrice` = 83239, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3606,
`stat_value1` = 166, `stat_value2` = 249, `stat_value3` = 92, `stat_value4` = 121 WHERE `entry` = 62350;
UPDATE `item_template` SET `ItemLevel` = 429, `RequiredLevel` = 120, `BuyPrice` = 332955, `SellPrice` = 83239, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3606,
`stat_value1` = 166, `stat_value2` = 249, `stat_value3` = 92, `stat_value4` = 121, `stat_value5` = 172 WHERE `entry` = 62352;

DELETE FROM `npc_vendor` WHERE `entry` = 45408 AND `item` IN (62321, 62333, 62342, 62343, 62344, 62345, 62346, 62347);

-- ===== 15 of 29: Deepholm/57_empty_items.sql

-- Deepholm (map 646): eight dropped items without level and stats
--
-- Golgarok's Tenderized Treads drop at every kill of the rare Golgarok; the other seven are rare drops of common creatures.
-- Each gets the values of a quest reward of the zone with the same slot and armour type (item level 421, or 429 for the blue ones).
-- Can be run again. Works from the next server start. Undo: 57_empty_items_revert.sql.

UPDATE `item_template` SET `ItemLevel` = 421, `RequiredLevel` = 118, `bonding` = 1, `BuyPrice` = 845875, `SellPrice` = 169175, `dmg_min1` = 2736, `dmg_max1` = 3702, `delay` = 2800, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3604, `stat_type1` = 3, `stat_value1` = 159, `stat_type2` = 7, `stat_value2` = 240, `stat_type3` = 32, `stat_value3` = 120, `stat_type4` = 36, `stat_value4` = 83 WHERE `entry` = 55303; -- Splinterspear Bow
UPDATE `item_template` SET `ItemLevel` = 421, `RequiredLevel` = 118, `bonding` = 1, `BuyPrice` = 845875, `SellPrice` = 169175, `dmg_min1` = 2736, `dmg_max1` = 3702, `delay` = 2800, `sheath` = 4, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3604, `stat_type1` = 3, `stat_value1` = 159, `stat_type2` = 7, `stat_value2` = 240, `stat_type3` = 32, `stat_value3` = 120, `stat_type4` = 36, `stat_value4` = 83 WHERE `entry` = 55321; -- Splinterspear Crossbow
UPDATE `item_template` SET `ItemLevel` = 429, `RequiredLevel` = 120, `bonding` = 1, `BuyPrice` = 367863, `SellPrice` = 73572, `armor` = 1807, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3606, `stat_type1` = 5, `stat_value1` = 217, `stat_type2` = 6, `stat_value2` = 156, `stat_type3` = 7, `stat_value3` = 324, `stat_type4` = 36, `stat_value4` = 123, `stat_type5` = 45, `stat_value5` = 262 WHERE `entry` = 66919; -- Robes of Whispering Sands
UPDATE `item_template` SET `ItemLevel` = 429, `RequiredLevel` = 120, `bonding` = 1, `BuyPrice` = 697308, `SellPrice` = 139461, `dmg_min1` = 2222, `dmg_max1` = 3006, `delay` = 1600, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3606, `stat_type1` = 5, `stat_value1` = 141, `stat_type2` = 7, `stat_value2` = 209, `stat_type3` = 36, `stat_value3` = 184, `stat_type4` = 45, `stat_value4` = 171 WHERE `entry` = 66920; -- Cyu's Ornate Wand
UPDATE `item_template` SET `ItemLevel` = 429, `RequiredLevel` = 120, `bonding` = 1, `BuyPrice` = 333240, `SellPrice` = 66648, `armor` = 2890, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3606, `stat_type1` = 5, `stat_value1` = 139, `stat_type2` = 6, `stat_value2` = 93, `stat_type3` = 7, `stat_value3` = 209, `stat_type4` = 36, `stat_value4` = 93, `stat_type5` = 45, `stat_value5` = 171 WHERE `entry` = 66986; -- Troubled Steps
UPDATE `item_template` SET `ItemLevel` = 429, `RequiredLevel` = 120, `bonding` = 1, `BuyPrice` = 332955, `SellPrice` = 83239, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3606, `stat_type1` = 3, `stat_value1` = 166, `stat_type2` = 7, `stat_value2` = 249, `stat_type3` = 32, `stat_value3` = 92, `stat_type4` = 36, `stat_value4` = 121 WHERE `entry` = 66987; -- Band of the Virtuous
UPDATE `item_template` SET `ItemLevel` = 429, `RequiredLevel` = 120, `bonding` = 1, `BuyPrice` = 263684, `SellPrice` = 52736, `armor` = 1355, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3606, `stat_type1` = 5, `stat_value1` = 186, `stat_type2` = 7, `stat_value2` = 279, `stat_type3` = 32, `stat_value3` = 121, `stat_type4` = 36, `stat_value4` = 126, `stat_type5` = 45, `stat_value5` = 228 WHERE `entry` = 67117; -- Woundsealer Spaulders
UPDATE `item_template` SET `ItemLevel` = 429, `RequiredLevel` = 120, `bonding` = 1, `BuyPrice` = 327972, `SellPrice` = 65594, `armor` = 1242, `delay` = 0, `RequiredDisenchantSkill` = 475, `DisenchantID` = 3606, `stat_type1` = 5, `stat_value1` = 164, `stat_type2` = 7, `stat_value2` = 246, `stat_type3` = 32, `stat_value3` = 109, `stat_type4` = 36, `stat_value4` = 109, `stat_type5` = 45, `stat_value5` = 201 WHERE `entry` = 67237; -- Golgarok's Tenderized Treads

-- ===== 16 of 29: Stonecore/16_rock_borer_ai.sql

-- The Stonecore (map 725): Rock Borers bore
--
-- The 49 Rock Borers (42845) only hit, because they had neither SmartAI nor a script. In Cataclysm they put Rock Bore (80028) on
-- their target: 1,000 damage every 3 seconds, stacks up to ten times (heroic 92630: 4,000). First after 4.5-6 s, then every 18.5-22 s.
-- Can be run again. Works from the next server start. Undo: 16_rock_borer_ai_revert.sql.

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 42845;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 42845 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
`event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`,
`action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
`target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(42845, 0, 0, 0, 0, 0, 100, 0, 4500, 6000, 18500, 22000, 0, 0, 11, 80028, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rock Borer - In Combat - Cast Rock Bore');

-- ===== 17 of 29: Stonecore/17_trash_auras_in_every_mode.sql

-- The Stonecore (map 725): Bruisers and Earth Ragers get their permanent auras, also in heroic and Mythic
--
-- Beat Down (80222): each hit of a Stonecore Bruiser adds 5 % damage taken, up to 20 times. Fracture (81710): each hit of an Unbound
-- Earth Rager takes 5 % armour. The server reads one addon row only, that of the spawn or else that of the mode. So the auras
-- were missing on 4 of the 5 Bruisers in every mode (their patrol row hid them) and on all of them in heroic, Mythic and keys.
-- The Earth Ragers had a timer that cast Fracture as a stopgap. It would count double now, so it goes.
-- Tanks take more damage from these two than before, as meant.
-- Can be run again. Works from the next server start. Undo: 17_trash_auras_in_every_mode_revert.sql.

UPDATE `creature_addon` SET `auras` = '80222' WHERE `guid` = 340678;
UPDATE `creature_addon` SET `auras` = '80222' WHERE `guid` = 340693;
UPDATE `creature_addon` SET `auras` = '80222' WHERE `guid` = 340719;
UPDATE `creature_addon` SET `auras` = '80222' WHERE `guid` = 340732;
UPDATE `creature_addon` SET `auras` = '81710' WHERE `guid` = 340450;

UPDATE `creature_template_addon` SET `auras` = '80222' WHERE `entry` = 49661; -- Stonecore Bruiser
UPDATE `creature_template_addon` SET `auras` = '81710' WHERE `entry` = 49669; -- Unbound Earth Rager
UPDATE `creature_template_addon` SET `auras` = '85654' WHERE `entry` = 49624; -- High Priestess Azil, look only
UPDATE `creature_template_addon` SET `auras` = '81237' WHERE `entry` = 49642; -- Corborus, look only

UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 43662;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 43662 AND `source_type` = 0;

-- ===== 18 of 29: Stonecore/18_heroic_chaos_orb.sql

-- The Stonecore (map 725): heroic High Priestess Azil drops a Chaos Orb (52078)
--
-- The last heroic bosses of the other Cataclysm dungeons drop one. When this loot was imported, the item did not exist here yet.
-- Can be run again. Works from the next server start. Undo: 18_heroic_chaos_orb_revert.sql.

DELETE FROM `creature_loot_template` WHERE `Entry` = 49624 AND `Item` = 52078;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(49624, 52078, 0, 100, 0, 1, 0, 1, 1, 'High Priestess Azil (heroic) - Chaos Orb');

-- ===== 19 of 29: ShadowfangKeepCata/29_spell_interrupts_and_stacks.sql

-- Shadowfang Keep (map 825): casts can be interrupted and effects stack, as in Cataclysm
--
-- The spell import read Spell.dbc and SpellEffect.dbc only. Cataclysm keeps interrupts and stack sizes in two side tables, so all 49 spells
-- below had 0 there. Two results: no cast in the dungeon could be interrupted, and Lord Springvale waits for three stacks of
-- Unholy Power (93686, heroic 93735) that never came, so he never used his strongest abilities.
-- Values from the Cataclysm 4.3.4 tables, cut to the bits this core knows (same rule as Deepholm/tools/spell_subtable_backfill.py).
-- Cooldowns are left out on purpose: they could block the timers of the scripts.
-- Still to do: the same values in Spell.csv and the clients (the cast bar shows a shield until then).
-- Can be run again. Works from the next server start. Undo: 29_spell_interrupts_and_stacks_undo.sql.

UPDATE `spell_dbc` SET `InterruptFlags` = 9 WHERE
  `ID` IN (91099, 91213, 91220, 91324, 91622, 91624, 93468, 93520, 93581, 93605, 93629, 93687, 93705, 93712, 93720,
  93757, 93761, 93857, 93863, 93952, 94199);
UPDATE `spell_dbc` SET `InterruptFlags` = 15 WHERE `ID` IN (91291, 91623, 91678, 93505, 93697, 93931, 95300);
UPDATE `spell_dbc` SET `InterruptFlags` = 31 WHERE `ID` IN (93956);
UPDATE `spell_dbc` SET `InterruptFlags` = 41 WHERE `ID` IN (93562, 93693, 93722);
UPDATE `spell_dbc` SET `InterruptFlags` = 47 WHERE `ID` IN (93844);
UPDATE `spell_dbc` SET `InterruptFlags` = 59 WHERE `ID` IN (93930);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 8 WHERE `ID` IN (93562, 93564, 93707);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 12 WHERE `ID` IN (93527, 93543);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 24 WHERE `ID` IN (93520);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 4104 WHERE `ID` IN (93863, 93930);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 4108 WHERE `ID` IN (91419, 93423, 93581, 93705, 93712, 93812);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 4124 WHERE `ID` IN (93693, 93722);
UPDATE `spell_dbc` SET `ChannelInterruptFlags` = 31788 WHERE `ID` IN (91291);
UPDATE `spell_dbc` SET `AuraInterruptFlags` = 524288 WHERE `ID` IN (91563, 91624);
UPDATE `spell_dbc` SET `AuraInterruptFlags` = 2147483648 WHERE `ID` IN (93931);
UPDATE `spell_dbc` SET `AuraInterruptFlags` = 2151677952 WHERE `ID` IN (93852);
UPDATE `spell_dbc` SET `AuraInterruptFlags` = 2152202240 WHERE `ID` IN (93720, 93810);
UPDATE `spell_dbc` SET `CumulativeAura` = 3 WHERE `ID` IN (93617, 93686, 93735);
UPDATE `spell_dbc` SET `CumulativeAura` = 5 WHERE `ID` IN (93931);
UPDATE `spell_dbc` SET `CumulativeAura` = 10 WHERE `ID` IN (93675);
UPDATE `spell_dbc` SET `CumulativeAura` = 15 WHERE `ID` IN (91348);
UPDATE `spell_dbc` SET `CumulativeAura` = 100 WHERE `ID` IN (93720, 93810);

-- ===== 20 of 29: ShadowfangKeepCata/30_valentine_only_in_season.sql

-- Shadowfang Keep (map 825): the Valentine's decoration and its boss only during "Love is in the Air"
--
-- The import did not copy the event links, so Apothecary Hummel, his helpers, 55 hostile marker creatures and 93 objects (perfume, cages,
-- tables, wagons) stood in the dungeon all year. In the stock dungeon (map 33) all of them belong to event 8.
-- Can be run again. Works from the next server start. Undo: 30_valentine_only_in_season_undo.sql.

DELETE FROM `game_event_creature` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `map` = 825 AND `id` IN (5023033, 5036296, 5036530, 5036885));
INSERT INTO `game_event_creature` (`eventEntry`, `guid`)
SELECT 8, `guid` FROM `creature` WHERE `map` = 825 AND `id` IN (5023033, 5036296, 5036530, 5036885);

DELETE FROM `game_event_gameobject` WHERE `guid` IN (SELECT `guid` FROM `gameobject` WHERE `map` = 825 AND `spawnMask` = 1);
INSERT INTO `game_event_gameobject` (`eventEntry`, `guid`)
SELECT 8, `guid` FROM `gameobject` WHERE `map` = 825 AND `spawnMask` = 1
AND (`id` BETWEEN 5400020 AND 5400022 OR `id` BETWEEN 5400024 AND 5400037);

-- ===== 21 of 29: ShadowfangKeepCata/31_walden_stacks_script.sql

-- Shadowfang Keep (map 825), Lord Walden: the script of Toxic Coagulant on the debuff that stacks
--
-- The debuff on the players is 93617: three stacks, then it turns into a root. The script that watches the stacks was bound to 93572,
-- the aura on Walden himself, which never stacks, so nobody was ever rooted.
-- Run it together with the build that carries the new boss_lord_walden.cpp: with the old one the server refuses the script at the start
-- (a line in the error log, nothing worse). Needs 29_spell_interrupts_and_stacks.sql for the three stacks.
-- Can be run again. Works from the next server start. Undo: 31_walden_stacks_script_undo.sql.

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_walden_toxic_coagulent';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(93617, 'spell_walden_toxic_coagulent');

-- ===== 22 of 29: CrescentGrove/24_exit_all_modes.sql

-- Crescent Grove (map 823): a way out in heroic and Mythic
--
-- The dungeon has no exit trigger. Its teleporter, the only way out, stood in normal mode only.
-- Can be run again. Works from the next server start. Undo: 24_exit_all_modes_undo.sql.

UPDATE `creature` SET `spawnMask` = 7 WHERE `guid` = 16622010 AND `id` = 800002 AND `map` = 823;

-- ===== 23 of 29: CrescentGrove/25_boss_swings.sql

-- Crescent Grove (map 823): weaker swings of the bosses
--
-- The damage was set for level 96. At level 130 (heroic, Mythic, keys) a boss swung for 47,000 to 69,000, Master Raxxieth for up to
-- 104,000 in Mythic (before armour), against about 75,000 health of a tank: more than a boss of the raid Timbermaw Hold.
-- 24 of 25 key runs failed; in the last one all 12 deaths came from A'lathea. Bosses go from 12 to 5, Raxxieth from 15 to 6, the
-- two elders from 8 to 4. That is about 20,000 to 29,000 per swing at level 130, still two to three times Stonecore's bosses.
-- Normal mode gets easier by the same share. After a new run of 05_templates.sql run this file again.
-- Can be run again. Works from the next server start. Undo: 25_boss_swings_undo.sql.

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` IN (4020001, 4020002, 4020005, 4020006);
UPDATE `creature_template` SET `DamageModifier` = 6 WHERE `entry` = 4020007;
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` IN (4020003, 4020004);

-- ===== 24 of 29: HyjalCata/344_quest_bosses_health.sql

-- Hyjal (map 750): three quest bosses lose health until their helpers work
--
-- Garnoth (quest 25310), Sethria (25776) and King Moltron (25550) keep the Cataclysm health that counts on help: the talisman, rocket or
-- drums of the quest should call it, but these items have no spell here yet. Ordinary quest elites of this level have a modifier of 3.9.
-- Of the bots that took the three quests, 42 of 171, 75 of 565 and 19 of 38 finished them. The new values are my estimate, no source.
-- Keep the values when the items work: bots never use such quest items.
-- Can be run again. Works from the next server start. Undo: 344_quest_bosses_health_revert.sql.

UPDATE `creature_template` SET `HealthModifier` = 8 WHERE `entry` = 3639726; -- Garnoth, Fist of the Legion (30)
UPDATE `creature_template` SET `HealthModifier` = 5 WHERE `entry` = 3641255; -- Sethria (10)
UPDATE `creature_template` SET `HealthModifier` = 6 WHERE `entry` = 3640998; -- King Moltron (15)

-- ===== 25 of 29: HyjalCata/347_two_spells_follow_the_level.sql

-- Twilight Bolt (78129) and Flame Stomp (80600) follow the level of the caster
--
-- Both carry the flag "scales with the creature's level", but came without the level their amounts belong to (20, as in the later
-- clients), so they did 40 and 23 damage at level 117-172. Now about 2,900 and 1,700 at level 117, 5 % of a player's health.
-- Used by Twilight Dragonkin Armorers, Magma Giants and King Moltron in Hyjal, Twilight Dragonstalkers in Deepholm and Mo'grosh
-- Earthbenders in the Twilight Highlands. Can be run again. Works from the next server start.
-- Undo: 347_two_spells_follow_the_level_revert.sql.

UPDATE `spell_dbc` SET `SpellLevel` = 20 WHERE `ID` IN (78129, 80600);

-- ===== 26 of 29: EmeraldSanctum/25_weekly_boss_credit_exit_vault.sql

-- Emerald Sanctum (map 824): quest credit for all four Wakeners, a way out in every mode, Great Vault item level
--
-- 1. The boss of the week changes on Tuesday 2026-12-29 15:00 CET from Ysondre to Lethon, then Emeriss, then Taerar. Quest 700804
--    "This Week's Wakener" asks for Ysondre (4030002) only, so three weeks out of four it could not be finished.
--    Now the other three count as Ysondre for quests. The encounter credit (instance_encounters) needs the next build.
-- 2. The teleporter inside, the only way out of the raid, stood in one mode of three.
-- 3. The Great Vault had no item level for this raid and offered item level 264 (level 80 gear). The raid's own items in
--    dc_vault_loot_table cover 430 to 470.
-- Can be run again. Works from the next server start. Undo: 25_weekly_boss_credit_exit_vault_undo.sql.

UPDATE `creature_template` SET `KillCredit1` = 4030002 WHERE `entry` IN (4030003, 4030004, 4030005) AND `KillCredit1` = 0;

UPDATE `creature` SET `spawnMask` = 7 WHERE `guid` = 16622011 AND `id` = 800002 AND `map` = 824;

DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 824;
INSERT INTO `dc_vault_raid_item_level` (`map_id`, `difficulty`, `item_level`, `comment`) VALUES
(824, 0, 450, 'Emerald Sanctum, first mode'),
(824, 1, 450, 'Emerald Sanctum, second mode'),
(824, 2, 450, 'Emerald Sanctum, third mode');

-- ===== 27 of 29: TimbermawHold/19_exit_and_vault.sql

-- Timbermaw Hold (map 819): teleporter in every mode, Great Vault item level
--
-- The teleporter at the entrance stood in one mode of three. The Great Vault had no item level for this raid and offered item
-- level 264 (level 80 gear); the raid's own items in dc_vault_loot_table cover 440 to 470.
-- Can be run again. Works from the next server start. Undo: 19_exit_and_vault_undo.sql.

UPDATE `creature` SET `spawnMask` = 7 WHERE `guid` = 16712042 AND `id` = 800002 AND `map` = 819;

DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 819;
INSERT INTO `dc_vault_raid_item_level` (`map_id`, `difficulty`, `item_level`, `comment`) VALUES
(819, 0, 450, 'Timbermaw Hold, first mode'),
(819, 1, 450, 'Timbermaw Hold, second mode'),
(819, 2, 450, 'Timbermaw Hold, third mode');

-- ===== 28 of 29: StratholmeDC/11_exit_and_lunar_elder.sql

-- Stratholme (map 821): a way out in heroic and Mythic, Elder Farwhisper only during the Lunar Festival
--
-- 1. The exit (5520003) and the teleporter stood in normal mode only.
-- 2. The import did not copy the event links. Elder Farwhisper (5500058) stood there all year; in the stock dungeon he belongs to
--    event 7, the Lunar Festival.
-- Can be run again. Works from the next server start. Undo: 11_exit_and_lunar_elder_undo.sql.

UPDATE `creature` SET `spawnMask` = 7 WHERE `guid` = 16741003 AND `id` = 5520003 AND `map` = 821;
UPDATE `creature` SET `spawnMask` = 7 WHERE `guid` = 16741006 AND `id` = 800002 AND `map` = 821;

DELETE FROM `game_event_creature` WHERE `guid` = 16740461;
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(7, 16740461);

-- ===== 29 of 29: BlackfathomAshenvale/10_creature_strength.sql

-- Blackfathom Deeps, Ashenvale copy (map 820): bosses and trash with the strength of a level 90-96 dungeon (balance change)
--
-- The creatures got their new level but kept the classic strength: Aku'mai (level 96) had 108,560 health, about 11 seconds for a group, and
-- hit for 575-883. Crescent Grove (823) at the same level has trash with 57,000-95,000 health that hits for 2,000-2,900.
-- New: bosses about 40-50 seconds, trash twice the health and three times the swing. Heroic and Mythic scale from these values.
-- The column `exp` stays 0: stock spells take their strength from it.
-- Computed, not played: do one bot run afterwards.
-- Can be run again. Works from the next server start. Undo: 10_creature_strength_undo.sql.

UPDATE `creature_template` SET `HealthModifier` = 40, `DamageModifier` = 9 WHERE `entry` = 3904829; -- Aku'mai
UPDATE `creature_template` SET `HealthModifier` = 50, `DamageModifier` = 9 WHERE `entry` = 3904832; -- Twilight Lord Kelris
UPDATE `creature_template` SET `HealthModifier` = 45, `DamageModifier` = 9 WHERE `entry` = 3904831; -- Lady Sarevess
UPDATE `creature_template` SET `HealthModifier` = 35, `DamageModifier` = 9 WHERE `entry` = 3904830; -- Old Serra'kis
UPDATE `creature_template` SET `HealthModifier` = 35, `DamageModifier` = 9 WHERE `entry` = 3906243; -- Gelihast
UPDATE `creature_template` SET `HealthModifier` = 35, `DamageModifier` = 9 WHERE `entry` = 3904887; -- Ghamoo-ra
UPDATE `creature_template` SET `HealthModifier` = 25, `DamageModifier` = 9 WHERE `entry` = 3912902; -- Lorgus Jett

UPDATE `creature_template` SET `HealthModifier` = 6, `DamageModifier` = 5 WHERE
  `entry` IN (3904798, 3904799, 3904805, 3904809, 3904810, 3904811, 3904812, 3904813, 3904814, 3904815, 3904818,
  3904819, 3904820, 3904821, 3904822, 3904824, 3904825, 3904827, 3904978);
UPDATE `creature_template` SET `HealthModifier` = 9, `DamageModifier` = 5 WHERE `entry` IN (3904807);
UPDATE `creature_template` SET `HealthModifier` = 4.6, `DamageModifier` = 5 WHERE `entry` IN (3904823);

-- Ghamoo-ra was the only boss without the immunities of the others.
UPDATE `creature_template` SET `CreatureImmunitiesId` = -229 WHERE `entry` = 3904887;
