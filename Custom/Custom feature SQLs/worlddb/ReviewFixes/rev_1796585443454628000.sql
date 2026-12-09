-- Dungeon quest containers loot for the whole group. Port of CoA e3d4803816, checked against this world DB on
-- 2026-12-06: every entry below exists, only rows whose value differs are listed.

-- Group loot rules (chest Data15): every grouped player on the quest gets their own copy. All 58 were 0. Three
-- also spawn in the open world (Serpentbloom 13891 on map 1, Magenta Cap Clusters 126049/128293 on map 0); the
-- rest spawn only on stock instance maps. The DC copies 5600079 (Malor's Strongbox) and 5800030 (Frostwhisper's
-- Embalming Fluid) are not changed.
UPDATE `gameobject_template` SET `Data15` = 1 WHERE `type` = 3 AND `Data15` <> 1 AND `entry` IN (
     13891, -- Serpentbloom
     13949, -- Pitted Iron Chest
     19283, -- Compendium of the Fallen
     19284, -- Mythology of the Titans
     20726, -- Beginnings of the Undead Threat
     20920, -- Blueleaf Tuber
     36738, -- The Book of Ur
     91138, -- Jordan's Hammer
    103664, -- Rituals of Power
    113757, -- Shadowforge Cache
    125477, -- Conspicuous Urn
    126049, -- Magenta Cap Clusters
    128293, -- Magenta Cap Clusters
    142088, -- Tablet of Will
    142344, -- Artificial Extrapolator
    142477, -- Thermaplugg's Safe
    165554, -- Heart of the Mountain
    175334, -- Bijou's Belongings
    175382, -- Doomrigger's Coffer
    175385, -- Darkstone Tablet
    175588, -- Spire Spider Egg
    175606, -- Spire Spider Egg
    175785, -- Inconspicuous Documents
    175949, -- Fifth Mosh'aru Tablet
    175950, -- Sixth Mosh'aru Tablet
    175965, -- Frostwhisper's Embalming Fluid (Scholomance)
    175966, -- Enchanted Scarlet Thread
    175970, -- Unforged Runic Breastplate
    176089, -- Unfired Plate Gauntlets (Blackrock Spire)
    176112, -- Malor's Strongbox (Stratholme)
    176248, -- Premium Siabi Tobacco
    176249, -- Scourge Data
    176484, -- The Deed to Brill
    176485, -- The Deed to Caer Darrow
    176486, -- The Deed to Southshore
    176487, -- The Deed to Tarren Mill
    177287, -- Unfinished Painting
    177964, -- Fathom Stone
    179545, -- The Prince's Chest
    179553, -- Core Fragment
    181671, -- Fel Horde Banner
    182011, -- Crate of Ingots
    182054, -- The Underspore
    182199, -- Keanna's Log
    182940, -- Soul Device
    183050, -- The Saga of Terokk
    183441, -- Soul Mirror
    185015, -- Overcharged Manacell
    186733, -- The Map of Zul'Aman
    192788, -- Berinand's Research
    192826, -- Drakkari History Tablet
    192941, -- Untarnished Silver Bar
    192942, -- Shiny Bauble
    192943, -- Shiny Bauble
    192944, -- Golden Goblet
    192945, -- Jade Statue
    193059, -- Vrykul Weapons
    201592  -- Infused Saronite Bars
);

-- Unfired Plate Gauntlets (12812) drop only for players on Fiery Plate Gauntlets (5124, and its clone 105124). Loot
-- 13574 belongs to gameobject 176089 alone. CoA's other two rows (13381/12736 Frostwhisper's Embalming Fluid,
-- 13580/12845 Medallion of Faith, both to 0) are already 0 here.
UPDATE `gameobject_loot_template` SET `QuestRequired` = 1
WHERE `Entry` = 13574 AND `Item` = 12812 AND `Reference` = 0 AND `QuestRequired` = 0;

-- Party loot (ITEM_FLAG_MULTI_DROP, 2048): looting does not remove the item, so every eligible member gets a copy.
-- All four had Flags 0.
UPDATE `item_template` SET `Flags` = `Flags` | 2048 WHERE (`Flags` & 2048) = 0 AND `entry` IN (
    12736, -- Frostwhisper's Embalming Fluid
    12806, -- Unforged Rune Covered Breastplate
    12812, -- Unfired Plate Gauntlets
    12845  -- Medallion of Faith
);

-- Listed lootable objects that despawn on loot stay gone for the rest of the run: one-day respawn, only for spawns
-- with a respawn under an hour on these stock instance maps (262 rows on 2026-12-06). The map list keeps DC custom
-- instances and maps 750/751 out whatever instance_template holds:
--   33 Shadowfang Keep, 70 Uldaman, 189 Scarlet Monastery, 229 Lower Blackrock Spire, 230 Blackrock Depths,
--   309 Zul'Gurub (raid), 349 Maraudon, 574 Utgarde Keep, 575 Utgarde Pinnacle, 576 The Nexus, 578 The Oculus,
--   599 Halls of Stone, 600 Drak'Tharon Keep, 601 Azjol-Nerub, 603 Ulduar (raid), 604 Gundrak,
--   619 Ahn'kahet: The Old Kingdom
-- All 17 maps are in instance_template. CoA's 173232 and 173234 (Blacksmithing Plans) have no such spawn here and
-- are left out. The 262 spawns are also listed by guid (the SQL linter requires guid on gameobject updates); a world
-- DB with other guids is simply not changed.
UPDATE `gameobject` SET `spawntimesecs` = 86400
WHERE `spawntimesecs` BETWEEN 0 AND 3599
  AND `map` IN (33, 70, 189, 229, 230, 309, 349, 574, 575, 576, 578, 599, 600, 601, 603, 604, 619)
  AND `id` IN (
       2040, -- Mithril Deposit
       2047, -- Truesilver Deposit
      20726, -- Beginnings of the Undead Threat
      36738, -- The Book of Ur
     103664, -- Rituals of Power
     160836, -- Relic Coffer
     160845, -- Dark Coffer
     161495, -- Secret Safe
     165554, -- Heart of the Mountain
     165738, -- Dark Iron Ale Mug
     165739, -- Grim Guzzler Boar
     175245, -- Father Flame
     175382, -- Doomrigger's Coffer
     175385, -- Darkstone Tablet
     175588, -- Spire Spider Egg
     175606, -- Spire Spider Egg
     175886, -- Roughshod Pike
     175949, -- Fifth Mosh'aru Tablet
     175950, -- Sixth Mosh'aru Tablet
     175970, -- Unforged Runic Breastplate
     176089, -- Unfired Plate Gauntlets
     180229, -- Jinxed Hoodoo Pile
     180392, -- Full Jug
     182011, -- Crate of Ingots
     189973, -- Goldclover
     190169, -- Tiger Lily
     190170, -- Talandra's Rose
     190171, -- Lichbloom
     190172, -- Icethorn
     190174, -- Frozen Herb
     190176, -- Frost Lotus
     190586, -- Tribunal Chest
     191019, -- Adder's Tongue
     192826, -- Drakkari History Tablet
     192941, -- Untarnished Silver Bar
     192942, -- Shiny Bauble
     192943, -- Shiny Bauble
     192944, -- Golden Goblet
     192945, -- Jade Statue
     193059, -- Vrykul Weapons
     193996  -- Tribunal Chest
  )
  AND `guid` IN (
      40667, 40669,                                                                         -- map 33
      33280, 33281,                                                                         -- map 70
      11901, 32237,                                                                         -- map 189
      81163, 87846, 87847, 87856, 87913, 87914, 87915, 87916, 87917, 87918, 87919, 87920,   -- map 229
      87921, 87922, 87923, 87924, 87925, 87926, 87927, 87928, 87929, 87930, 87931, 87932,
      87933, 87934, 87935, 87936, 87942, 87943, 87944, 87945, 87946, 87947, 87948, 87949,
      57, 9468, 9469, 9470, 9471, 9472, 43109, 43110, 43111, 43120, 43121, 43122,           -- map 230
      43123, 43124, 43125, 43126, 43127, 43128, 43129, 43134, 43135, 43136, 43137,
      28677, 28679, 28684, 28686, 28690, 28692, 28722, 28723, 28725, 28726, 28727, 28729,   -- map 309
      28731, 28735, 28739, 28743,
      32922,                                                                                -- map 349
      65380, 65381, 65382, 65383, 65384, 65385, 65386, 65387, 65388, 65389, 65390, 65391,   -- map 574
      65392, 65393, 65394, 65395, 65396, 65397, 65398, 65399, 65400, 65401, 65402, 65403,
      65404, 65405, 65406, 65407,
      65441, 65442, 65443, 65444, 65445, 65446, 65447, 65448, 65449, 65450, 65451, 65452,   -- map 575
      65453, 65454, 65455, 65456, 65457, 65458, 65459, 65460, 65461, 65462, 65463, 65464,
      65465, 65466, 65467, 65468, 65469, 65470, 65471, 65473, 65474, 65475, 65476, 65477,
      65478, 65479, 65480, 65481, 65482, 65484, 65485, 65486, 65487, 65488, 65489, 65490,
      65491, 65492, 65493, 65494, 65495, 65496, 65498, 65499, 65500, 65501, 65502, 65503,
      65504, 65505, 65506, 65507, 65508, 65509, 65510, 65511, 65514, 65515, 65516, 65517,
      65518, 65519, 65523, 65524,
      65552, 65553,                                                                         -- map 576
      4343, 4402,                                                                           -- map 578
      65564, 151790,                                                                        -- map 599
      65695, 65696, 65706,                                                                  -- map 600
      67338, 67441,                                                                         -- map 601
      34940, 34945, 34961, 34968, 34982, 34984, 35023, 35302, 35303, 35305, 35341, 35342,   -- map 603
      35343, 35371, 55197, 55211, 55215, 55216, 55226, 55231, 55232, 55247, 55329, 55343,
      55345, 55348, 55420, 55630,
      65592, 65593, 65600, 65601, 65602, 65603, 65604, 65605, 65606, 65607, 65608, 65609,   -- map 604
      65610, 65611, 65612, 65613, 65614, 65615, 65616, 65617, 65618, 65619, 65620, 65621,
      65622, 65623, 65624, 65625, 65626, 65627, 65628, 65629, 65641,
      67328, 67329, 67335, 67336                                                            -- map 619
  );
