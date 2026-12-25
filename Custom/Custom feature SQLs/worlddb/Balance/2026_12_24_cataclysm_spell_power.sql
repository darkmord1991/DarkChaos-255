-- Cataclysm items for casters: spell power. 2456 items with intellect get the spell power that other items of the same slot, quality and item level have.
-- Why: 3.3.5 gives no spell power for intellect, and these items had only intellect. Nothing they have is taken away; items of level 80 and below are not touched.
-- For the database acore_world. Can be run again. Effect at the next restart; players clear the client folder Cache/WDB. Undo: 2026_12_24_cataclysm_spell_power_undo.sql

UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 82 WHERE `entry` = 52307; -- Alicite Pendant
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 52319; -- Ring of Warring Elements
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 137 WHERE `entry` = 52322; -- Eye of Many Deaths
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 230 WHERE `entry` = 52353; -- Figurine - Jeweled Serpent
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 230 WHERE `entry` = 52354; -- Figurine - Dream Owl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 114 WHERE `entry` = 54471; -- Deathsilk Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 185 WHERE `entry` = 54472; -- Deathsilk Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 114 WHERE `entry` = 54473; -- Deathsilk Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 151 WHERE `entry` = 54474; -- Deathsilk Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 230 WHERE `entry` = 54475; -- Deathsilk Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 185 WHERE `entry` = 54476; -- Deathsilk Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 114 WHERE `entry` = 54477; -- Deathsilk Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 150 WHERE `entry` = 54478; -- Deathsilk Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 213 WHERE `entry` = 54479; -- Spiritmend Shoulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 120 WHERE `entry` = 54480; -- Spiritmend Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 120 WHERE `entry` = 54481; -- Spiritmend Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 128 WHERE `entry` = 54482; -- Spiritmend Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 197 WHERE `entry` = 54483; -- Spiritmend Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 128 WHERE `entry` = 54484; -- Spiritmend Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 54485; -- Spiritmend Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 209 WHERE `entry` = 54486; -- Spiritmend Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 228 WHERE `entry` = 54503; -- Dreamless Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 228 WHERE `entry` = 54504; -- Belt of the Depths
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 349 WHERE `entry` = 54505; -- Breeches of Mended Nightmares
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 349 WHERE `entry` = 54506; -- Flame-Ascended Pantaloons
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 114 WHERE `entry` = 55033; -- Stormforged Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 142 WHERE `entry` = 55034; -- Stormforged Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 120 WHERE `entry` = 55035; -- Stormforged Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 120 WHERE `entry` = 55036; -- Stormforged Boots
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 213 WHERE `entry` = 55037; -- Stormforged Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 245 WHERE `entry` = 55038; -- Stormforged Legguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 260 WHERE `entry` = 55039; -- Stormforged Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 209 WHERE `entry` = 55040; -- Stormforged Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 92 WHERE `entry` = 55042; -- Stormforged Shield
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 349 WHERE `entry` = 55062; -- Light Elementium Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 228 WHERE `entry` = 55063; -- Light Elementium Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 55070; -- Elementium Stormshield
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 424 WHERE `entry` = 55264; -- Armbands of Change
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 424 WHERE `entry` = 55267; -- Corla's Baton
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 650 WHERE `entry` = 55269; -- Heat Wave Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 305 WHERE `entry` = 55271; -- Quicksilver Amulet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 424 WHERE `entry` = 55275; -- Beauty's Silken Ribbon
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 305 WHERE `entry` = 55276; -- Kibble
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 424 WHERE `entry` = 55277; -- Beauty's Favorite Bone
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 650 WHERE `entry` = 55278; -- Inquisition Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 424 WHERE `entry` = 55279; -- Manacles of Pain
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 424 WHERE `entry` = 55784; -- Clutches of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 650 WHERE `entry` = 55785; -- Willowy Crown
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 565 WHERE `entry` = 55786; -- Kyrstel Mantle
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 768 WHERE `entry` = 55787; -- Witching Hourglass
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 305 WHERE `entry` = 55788; -- Crepuscular Shield
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 275 WHERE `entry` = 55792; -- Cinnabar Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 206 WHERE `entry` = 55793; -- Dolomite Adorned Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 206 WHERE `entry` = 55798; -- Deep Delving Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 148 WHERE `entry` = 55799; -- Rose Quartz Band
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 206 WHERE `entry` = 55803; -- Belt of the Ringworm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 206 WHERE `entry` = 55817; -- Slippers of the Twilight Prophet
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 316 WHERE `entry` = 55818; -- Cowl of the Unseen World
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 373 WHERE `entry` = 55819; -- Tear of Blood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 206 WHERE `entry` = 55820; -- Prophet's Scepter
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 324 WHERE `entry` = 55830; -- Stratosphere Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 433 WHERE `entry` = 55832; -- Fallen Snow Shoulderguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 433 WHERE `entry` = 55838; -- Mantle of Bestilled Winds
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 233 WHERE `entry` = 55840; -- Amulet of Tender Breath
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 497 WHERE `entry` = 55848; -- Lunar Halo
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 497 WHERE `entry` = 55849; -- Leggings of Iridescent Clouds
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 233 WHERE `entry` = 55850; -- Shadow of Perfect Bliss
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 233 WHERE `entry` = 55851; -- Ring of Frozen Rain
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 233 WHERE `entry` = 55852; -- Captured Lightning
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 336 WHERE `entry` = 55857; -- Ionic Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 241 WHERE `entry` = 55859; -- Spirit Creeper Ring
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 336 WHERE `entry` = 55862; -- Greaves of Wu the Younger
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 241 WHERE `entry` = 55864; -- Tauntka's Necklace
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 336 WHERE `entry` = 55866; -- Sand Silk Wristband
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 241 WHERE `entry` = 55869; -- Veneficial Band
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 448 WHERE `entry` = 55876; -- Mantle of Master Cho
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 515 WHERE `entry` = 55877; -- Leggings of the Path
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 336 WHERE `entry` = 55878; -- Evelyn's Belt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 241 WHERE `entry` = 55880; -- Zora's Ward
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 344 WHERE `entry` = 55887; -- Belt of Petrified Tears
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 344 WHERE `entry` = 55890; -- Awakening Footfalls
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 527 WHERE `entry` = 55993; -- Legwraps of Astral Rain
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 527 WHERE `entry` = 55998; -- Robes of Rampant Growth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 247 WHERE `entry` = 56000; -- Band of Life Energy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 344 WHERE `entry` = 56094; -- Underworld Cord
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 527 WHERE `entry` = 56104; -- Legguards of Noon
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 344 WHERE `entry` = 56105; -- Hekatic Slippers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 247 WHERE `entry` = 56106; -- Band of Rays
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 247 WHERE `entry` = 56107; -- Solar Wind Cloak
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 630 WHERE `entry` = 56113; -- Cursed Skardyn Vest
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 411 WHERE `entry` = 56119; -- Dark Iron Chain Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 411 WHERE `entry` = 56122; -- Wand of Untainted Power
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 411 WHERE `entry` = 56125; -- Crimsonborne Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 295 WHERE `entry` = 56126; -- Azureborne Cloak
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 630 WHERE `entry` = 56133; -- Crown of Enfeebled Bodies
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 411 WHERE `entry` = 56135; -- Bracers of Umbral Mending
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 91 WHERE `entry` = 56267; -- Periwinkle Cloak
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 195 WHERE `entry` = 56269; -- Aurelian Miter
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 56272; -- Harp Shell Pauldrons
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 195 WHERE `entry` = 56274; -- Chromis Chestpiece
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 91 WHERE `entry` = 56276; -- Anthia's Ring
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 56277; -- Decapod Slippers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 56286; -- Mnemiopsis Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 91 WHERE `entry` = 56288; -- Pipefish Cord
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 56289; -- Bioluminescent Lamp
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 195 WHERE `entry` = 56291; -- Abalone Plate Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 91 WHERE `entry` = 56293; -- Ring of the Great Whale
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 450 WHERE `entry` = 56296; -- Corla's Baton
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 450 WHERE `entry` = 56297; -- Armbands of Change
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 323 WHERE `entry` = 56300; -- Quicksilver Amulet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 689 WHERE `entry` = 56303; -- Heat Wave Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 450 WHERE `entry` = 56305; -- Beauty's Silken Ribbon
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 450 WHERE `entry` = 56306; -- Beauty's Favorite Bone
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 323 WHERE `entry` = 56307; -- Kibble
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 689 WHERE `entry` = 56311; -- Inquisition Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 450 WHERE `entry` = 56313; -- Manacles of Pain
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 815 WHERE `entry` = 56320; -- Witching Hourglass
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 689 WHERE `entry` = 56321; -- Willowy Crown
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 323 WHERE `entry` = 56322; -- Crepuscular Shield
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 450 WHERE `entry` = 56323; -- Clutches of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 600 WHERE `entry` = 56324; -- Kyrstel Mantle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 91 WHERE `entry` = 56327; -- Acanthia's Lost Pendant
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 293 WHERE `entry` = 56330; -- Cinnabar Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 56331; -- Dolomite Adorned Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 56333; -- Rose Quartz Band
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 56334; -- Deep Delving Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 56341; -- Belt of the Ringworm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 56348; -- Slippers of the Twilight Prophet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 56349; -- Prophet's Scepter
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 398 WHERE `entry` = 56351; -- Tear of Blood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 336 WHERE `entry` = 56352; -- Cowl of the Unseen World
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 56354; -- Wand of Dark Worship
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 363 WHERE `entry` = 56356; -- Stratosphere Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 484 WHERE `entry` = 56359; -- Fallen Snow Shoulderguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 484 WHERE `entry` = 56361; -- Mantle of Bestilled Winds
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 56362; -- Amulet of Tender Breath
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 56371; -- Shadow of Perfect Bliss
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 56372; -- Captured Lightning
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 56373; -- Ring of Frozen Rain
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 556 WHERE `entry` = 56374; -- Lunar Halo
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 556 WHERE `entry` = 56375; -- Leggings of Iridescent Clouds
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 56380; -- Spirit Creeper Ring
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 363 WHERE `entry` = 56383; -- Ionic Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 56385; -- Tauntka's Necklace
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 363 WHERE `entry` = 56387; -- Greaves of Wu the Younger
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 363 WHERE `entry` = 56389; -- Sand Silk Wristband
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 56391; -- Veneficial Band
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 484 WHERE `entry` = 56399; -- Mantle of Master Cho
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 556 WHERE `entry` = 56401; -- Leggings of the Path
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 261 WHERE `entry` = 56402; -- Zora's Ward
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 363 WHERE `entry` = 56403; -- Evelyn's Belt
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 127 WHERE `entry` = 56405; -- Armbands of Change
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 363 WHERE `entry` = 56408; -- Awakening Footfalls
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 363 WHERE `entry` = 56410; -- Belt of Petrified Tears
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 556 WHERE `entry` = 56413; -- Legwraps of Astral Rain
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 556 WHERE `entry` = 56417; -- Robes of Rampant Growth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 56418; -- Band of Life Energy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 363 WHERE `entry` = 56423; -- Underworld Cord
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 56432; -- Band of Rays
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 56434; -- Solar Wind Cloak
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 556 WHERE `entry` = 56435; -- Legguards of Noon
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 363 WHERE `entry` = 56436; -- Hekatic Slippers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 91 WHERE `entry` = 56437; -- Charm of the Muse
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 689 WHERE `entry` = 56442; -- Cursed Skardyn Vest
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 450 WHERE `entry` = 56446; -- Wand of Untainted Power
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 450 WHERE `entry` = 56448; -- Dark Iron Chain Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 323 WHERE `entry` = 56450; -- Azureborne Cloak
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 450 WHERE `entry` = 56453; -- Crimsonborne Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 689 WHERE `entry` = 56460; -- Crown of Enfeebled Bodies
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 450 WHERE `entry` = 56464; -- Bracers of Umbral Mending
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 91 WHERE `entry` = 56465; -- Abandoned Dark Iron Ring
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 195 WHERE `entry` = 56466; -- Leggings of Iridescent Clouds
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 120 WHERE `entry` = 56481; -- Tsunami Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 120 WHERE `entry` = 56482; -- Tsunami Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 128 WHERE `entry` = 56490; -- Tsunami Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 114 WHERE `entry` = 56494; -- Tsunami Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 56498; -- Tsunami Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 56504; -- Tsunami Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 197 WHERE `entry` = 56508; -- Tsunami Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 209 WHERE `entry` = 56512; -- Tsunami Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 228 WHERE `entry` = 56536; -- Lightning Lash
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 228 WHERE `entry` = 56538; -- Stormleather Sash
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 349 WHERE `entry` = 56561; -- Chestguard of Nature's Fury
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 349 WHERE `entry` = 56563; -- Twilight Scale Chestguard
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 188 WHERE `entry` = 57170; -- Lilian's Staff
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 527 WHERE `entry` = 57856; -- Omega Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 459 WHERE `entry` = 57858; -- Mantle of Soft Shadows
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 527 WHERE `entry` = 57860; -- Anraphet's Regalia
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 527 WHERE `entry` = 57862; -- Chaotic Wrappings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 527 WHERE `entry` = 57864; -- Helm of the Typhonic Beast
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 484 WHERE `entry` = 57866; -- Mantle of Soft Shadows
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 556 WHERE `entry` = 57868; -- Anraphet's Regalia
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 556 WHERE `entry` = 57869; -- Omega Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 556 WHERE `entry` = 57871; -- Helm of the Typhonic Beast
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 556 WHERE `entry` = 57875; -- Chaotic Wrappings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 57915; -- Belt of Barred Clouds
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 127 WHERE `entry` = 57917; -- Belt of the Still Stream
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 57919; -- Thatch Eave Vines
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 57921; -- Incense-Infused Cummerbund
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 127 WHERE `entry` = 57922; -- Belt of the Falling Rain
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 57923; -- Hermit's Lamp
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 57924; -- Apple-Bent Bough
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 91 WHERE `entry` = 57925; -- Shield of the Mists
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 91 WHERE `entry` = 57933; -- String of Beaded Bubbles
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 91 WHERE `entry` = 57934; -- Celadon Pendant
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 58106; -- Chestguard of Dancing Waves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 195 WHERE `entry` = 58107; -- Legguards of the Gentle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 58108; -- Crown of the Blazing Sun
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 58109; -- Pauldrons of the Forlorn
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 58110; -- Gloves of Curious Conscience
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 58126; -- Vest of the Waking Dream
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 58127; -- Leggings of Soothing Silence
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 58128; -- Helm of the Inward Eye
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 170 WHERE `entry` = 58129; -- Seafoam Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 58130; -- Gleaning Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 58139; -- Chestguard of Forgetfulness
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 195 WHERE `entry` = 58140; -- Leggings of Late Blooms
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 58150; -- Cluster of Stars
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 170 WHERE `entry` = 58151; -- Somber Shawl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 58152; -- Blessed Hands of Elune
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 195 WHERE `entry` = 58153; -- Robes of Embalmed Darkness
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 58154; -- Pensive Legwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 58155; -- Cowl of Pleasant Gloom
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 170 WHERE `entry` = 58157; -- Meadow Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 58158; -- Gloves of the Painless Midnight
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 58159; -- Musk Rose Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 58160; -- Leggings of Charity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 58161; -- Mask of New Snow
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 58162; -- Summer Song Shoulderwraps
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 127 WHERE `entry` = 58163; -- Gloves of Purification
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 287 WHERE `entry` = 58184; -- Core of Ripeness
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 114 WHERE `entry` = 58188; -- Band of Secret Names
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 114 WHERE `entry` = 58189; -- Twined Band of Flowers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 114 WHERE `entry` = 58193; -- Haunt of Flies
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 114 WHERE `entry` = 58194; -- Heavenly Breeze
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 58198; -- Eternal Pathfinders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 58481; -- Boots of the Perilous Seas
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 58484; -- Fading Violet Sandals
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 58485; -- Melodious Slippers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 58486; -- Slippers of Moving Waters
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 208 WHERE `entry` = 58979; -- Silver Stream Shield
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 290 WHERE `entry` = 58982; -- Foreman Gloves
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 387 WHERE `entry` = 58984; -- Stonesplinter Staff
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 445 WHERE `entry` = 58988; -- Unbound Leggings
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 290 WHERE `entry` = 58989; -- Belt of the Valley of Kings
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 290 WHERE `entry` = 58991; -- Star Shooter
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 290 WHERE `entry` = 58994; -- Trogg-Slayer Boots
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 290 WHERE `entry` = 58995; -- Bonesnapper Bracers
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 387 WHERE `entry` = 58997; -- Carved Stone Mace
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 313 WHERE `entry` = 59160; -- Trelane's Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 204 WHERE `entry` = 59161; -- Belt of Refuge
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 313 WHERE `entry` = 59165; -- Genavie's Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 204 WHERE `entry` = 59166; -- Adulterous Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 146 WHERE `entry` = 59168; -- Stromgarde Surcoat
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 146 WHERE `entry` = 59171; -- Bloodstone-Studded Cloak
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 204 WHERE `entry` = 59174; -- Dustfall Bracers
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 204 WHERE `entry` = 59175; -- Sandals of Sorrow
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 204 WHERE `entry` = 59178; -- Ramshackle Bracers
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 204 WHERE `entry` = 59179; -- Extra Credit Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 59184; -- Demon-Trafficker's Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 313 WHERE `entry` = 59185; -- Vest of Dark Rumors
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 59188; -- Belt of Affront
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 313 WHERE `entry` = 59189; -- Mistspray Vest
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 204 WHERE `entry` = 59190; -- Slippers of Sorrowful Tidings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 59191; -- Yellow Ribbon Armbands
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 204 WHERE `entry` = 59194; -- Sandals of Satisfaction
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 59195; -- Bracers of Sensations
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 146 WHERE `entry` = 59198; -- Draxlegauge Ring
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 59203; -- Hammerfall Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 272 WHERE `entry` = 59205; -- Folly's Spar
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 249 WHERE `entry` = 59209; -- Eldritch Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 332 WHERE `entry` = 59210; -- Earthbound Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 313 WHERE `entry` = 59212; -- O'Breen's Dress Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59216; -- Life Force Chargers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59217; -- X-Tron Duct Tape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 59218; -- Passive Resistor Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59219; -- Power Generator Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 382 WHERE `entry` = 59220; -- Security Measure Alpha
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 531 WHERE `entry` = 59234; -- Quickstep Galoshes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 326 WHERE `entry` = 59236; -- Gryphon-Down Scarf
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 212 WHERE `entry` = 59237; -- Gryphon Master's Belt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 212 WHERE `entry` = 59239; -- Wand of Oomph
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 212 WHERE `entry` = 59243; -- Theresa's Bracers
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 212 WHERE `entry` = 59244; -- Stormfeather Boots
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 283 WHERE `entry` = 59246; -- Blood Drinker Staff
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 59250; -- Necklace of Evil Faces
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 326 WHERE `entry` = 59253; -- Sandrene's Invisible Vest
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 326 WHERE `entry` = 59257; -- Leggings of Secret Rituals
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 212 WHERE `entry` = 59258; -- Gloves of Strange Words
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 283 WHERE `entry` = 59260; -- Shadraspawn Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 326 WHERE `entry` = 59262; -- Cloudcaller Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 397 WHERE `entry` = 59269; -- Veil of Aerie Peak
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 397 WHERE `entry` = 59270; -- Headguard of Aerie Peak
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 326 WHERE `entry` = 59274; -- Katoom's Mask
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 212 WHERE `entry` = 59275; -- Stomachache Belt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 212 WHERE `entry` = 59277; -- Research Assistant's Wand
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 212 WHERE `entry` = 59281; -- Elder's Wristwraps
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 212 WHERE `entry` = 59282; -- Encroaching Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 326 WHERE `entry` = 59285; -- Leggings of Secret Rituals
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 212 WHERE `entry` = 59286; -- Gloves of Strange Words
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 59289; -- Necklace of Evil Faces
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 283 WHERE `entry` = 59291; -- Blood Drinker Staff
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 326 WHERE `entry` = 59295; -- Sandrene's Invisible Vest
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 283 WHERE `entry` = 59298; -- Surlis' Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 326 WHERE `entry` = 59299; -- Apothecary Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 397 WHERE `entry` = 59306; -- Darkcleric's Veil
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 397 WHERE `entry` = 59307; -- Virulent Headguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59310; -- Chaos Beast Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 59311; -- Burden of Mortality
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59312; -- Helm of the Blind Seer
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59313; -- Brackish Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59314; -- Pip's Solution Agitator
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59321; -- Belt of the Nightmare
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59322; -- Bracers of the Burningeye
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59324; -- Gloves of Cacophony
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 59325; -- Mantle of Roaring Flames
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 382 WHERE `entry` = 59327; -- Kingdom's Heart
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59334; -- Lifecycle Waistguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59335; -- Scorched Wormling Vest
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59336; -- Flame Pillar Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 59337; -- Mantle of Nefarius
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59340; -- Breastplate of Avenging Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59349; -- Belt of Arcane Storms
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59350; -- Treads of Flawless Creation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59351; -- Legwraps of the Greatest Son
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59352; -- Flash Freeze Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59353; -- Leggings of Consuming Flames
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 349 WHERE `entry` = 59448; -- Specialized Bio-Optic Killshades
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 349 WHERE `entry` = 59449; -- Lightweight Bio-Optic Killshades
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59450; -- Belt of the Blackhand
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59451; -- Manacles of the Sleeping Beast
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59452; -- Crown of Burning Waters
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 349 WHERE `entry` = 59453; -- Camouflage Bio-Optic Killshades
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59454; -- Shadowblaze Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 382 WHERE `entry` = 59457; -- Shadow of Dread
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 349 WHERE `entry` = 59458; -- Energized Bio-Optic Killshades
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 158 WHERE `entry` = 59460; -- Theresa's Booklight
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 158 WHERE `entry` = 59465; -- Corehammer's Riveted Girdle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 211 WHERE `entry` = 59467; -- Hide of Chromaggus
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 59468; -- Shadowforge's Lightbound Smock
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 531 WHERE `entry` = 59475; -- Bracers of the Bronze Flight
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59476; -- Legguards of the Emerald Brood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59481; -- Helm of the Nether Scion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59482; -- Robes of the Burning Acolyte
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 382 WHERE `entry` = 59483; -- Wyrmbreaker's Amulet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59484; -- Book of Binding Will
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59495; -- Treads of Hideous Transformation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59497; -- Shackles of the End of Days
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59498; -- Hands of the Twilight Council
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59499; -- Kilt of the Forgotten Battle
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 963 WHERE `entry` = 59500; -- Fall of Mortality
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 382 WHERE `entry` = 59501; -- Signet of the Fifth Circle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59508; -- Treads of Liquid Ice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 59509; -- Glaciated Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 59510; -- Feludius' Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59511; -- Hydrolance Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 382 WHERE `entry` = 59512; -- Valiona's Medallion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 59513; -- Scepter of Ice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 382 WHERE `entry` = 59516; -- Drape of the Twins
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 963 WHERE `entry` = 59519; -- Theralion's Mirror
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60201; -- Phase-Twister Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 60211; -- Bracers of the Dark Pool
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 403 WHERE `entry` = 60232; -- Shroud of Endless Grief
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 560 WHERE `entry` = 60234; -- Bindings of Bleak Betrayal
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 560 WHERE `entry` = 60235; -- Boots of Az'galada
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 560 WHERE `entry` = 60236; -- Nightmare Rider's Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 859 WHERE `entry` = 60237; -- Crown of the Twilight Queen
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 560 WHERE `entry` = 60238; -- Bracers of the Dark Mother
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 815 WHERE `entry` = 60243; -- Firelord's Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60244; -- Firelord's Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60245; -- Firelord's Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 60246; -- Firelord's Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 158 WHERE `entry` = 60247; -- Firelord's Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 158 WHERE `entry` = 60248; -- Shadowflame Handwraps
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 815 WHERE `entry` = 60249; -- Shadowflame Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60250; -- Shadowflame Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60251; -- Shadowflame Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 60252; -- Shadowflame Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 60253; -- Mercurial Shoulderwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60254; -- Mercurial Vestment
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60255; -- Mercurial Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 815 WHERE `entry` = 60256; -- Mercurial Hood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 158 WHERE `entry` = 60257; -- Mercurial Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 60258; -- Mercurial Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60259; -- Mercurial Robes
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 243 WHERE `entry` = 60261; -- Mercurial Legwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 60262; -- Mercurial Mantle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 158 WHERE `entry` = 60275; -- Mercurial Handwraps
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 243 WHERE `entry` = 60276; -- Stormrider's Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 60277; -- Stormrider's Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60278; -- Stormrider's Legwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 60279; -- Stormrider's Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 60280; -- Stormrider's Handwraps
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 243 WHERE `entry` = 60281; -- Stormrider's Vestment
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 60282; -- Stormrider's Cover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60283; -- Stormrider's Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 709 WHERE `entry` = 60284; -- Stormrider's Shoulderwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 60285; -- Stormrider's Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 60308; -- Faceguard of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60309; -- Tunic of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60310; -- Legwraps of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 60311; -- Mantle of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 60312; -- Handwraps of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60313; -- Hauberk of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 60314; -- Gloves of the Raging Elements
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 815 WHERE `entry` = 60315; -- Headpiece of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60316; -- Kilt of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 60317; -- Shoulderwraps of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 60359; -- Reinforced Sapphirium Headguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 243 WHERE `entry` = 60360; -- Reinforced Sapphirium Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 60361; -- Reinforced Sapphirium Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 709 WHERE `entry` = 60362; -- Reinforced Sapphirium Mantle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 158 WHERE `entry` = 60363; -- Reinforced Sapphirium Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60428; -- Vicious Gladiator's Ringmail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60429; -- Vicious Gladiator's Ringmail Gauntlets
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 60430; -- Vicious Gladiator's Ringmail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60431; -- Vicious Gladiator's Ringmail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 60432; -- Vicious Gladiator's Ringmail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60438; -- Vicious Gladiator's Mail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60439; -- Vicious Gladiator's Mail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60440; -- Vicious Gladiator's Mail Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 60441; -- Vicious Gladiator's Mail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 60442; -- Vicious Gladiator's Mail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60448; -- Vicious Gladiator's Kodohide Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 60449; -- Vicious Gladiator's Kodohide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60450; -- Vicious Gladiator's Kodohide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60451; -- Vicious Gladiator's Kodohide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 60452; -- Vicious Gladiator's Kodohide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60453; -- Vicious Gladiator's Wyrmhide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60454; -- Vicious Gladiator's Wyrmhide Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 60455; -- Vicious Gladiator's Wyrmhide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60456; -- Vicious Gladiator's Wyrmhide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 60457; -- Vicious Gladiator's Wyrmhide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60463; -- Vicious Gladiator's Silk Handguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 60464; -- Vicious Gladiator's Silk Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60465; -- Vicious Gladiator's Silk Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60466; -- Vicious Gladiator's Silk Robe
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 219 WHERE `entry` = 60467; -- Vicious Gladiator's Silk Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60468; -- Vicious Gladiator's Mooncloth Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 60469; -- Vicious Gladiator's Mooncloth Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60470; -- Vicious Gladiator's Mooncloth Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60471; -- Vicious Gladiator's Mooncloth Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 60472; -- Vicious Gladiator's Mooncloth Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60473; -- Vicious Gladiator's Satin Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60474; -- Vicious Gladiator's Satin Hood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 60475; -- Vicious Gladiator's Satin Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60476; -- Vicious Gladiator's Satin Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 60477; -- Vicious Gladiator's Satin Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60478; -- Vicious Gladiator's Felweave Handguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 60479; -- Vicious Gladiator's Felweave Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60480; -- Vicious Gladiator's Felweave Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60481; -- Vicious Gladiator's Felweave Raiment
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 219 WHERE `entry` = 60482; -- Vicious Gladiator's Felweave Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60505; -- Vicious Gladiator's Clasp of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60506; -- Vicious Gladiator's Greaves of Salvation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60507; -- Vicious Gladiator's Bracers of Salvation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60515; -- Vicious Gladiator's Bracers of Salvation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60516; -- Vicious Gladiator's Greaves of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60517; -- Vicious Gladiator's Girdle of Salvation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 60518; -- Vicious Gladiator's Girdle of Salvation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 60519; -- Vicious Gladiator's Greaves of Salvation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 60520; -- Vicious Gladiator's Bracers of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60533; -- Vicious Gladiator's Waistguard of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60534; -- Vicious Gladiator's Sabatons of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60535; -- Vicious Gladiator's Armbands of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60536; -- Vicious Gladiator's Waistguard of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60537; -- Vicious Gladiator's Sabatons of Dominance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60538; -- Vicious Gladiator's Wristguards of Dominance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60539; -- Vicious Gladiator's Clasp of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60540; -- Vicious Gladiator's Greaves of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60541; -- Vicious Gladiator's Bracers of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60566; -- Vicious Gladiator's Waistguard of Salvation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60567; -- Vicious Gladiator's Sabatons of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60568; -- Vicious Gladiator's Wristguards of Salvation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 60569; -- Vicious Gladiator's Armbands of Prowess
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 60570; -- Vicious Gladiator's Sabatons of Salvation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 60571; -- Vicious Gladiator's Waistguard of Salvation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60580; -- Vicious Gladiator's Belt of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60581; -- Vicious Gladiator's Footguards of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60582; -- Vicious Gladiator's Bindings of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60583; -- Vicious Gladiator's Belt of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60584; -- Vicious Gladiator's Boots of Dominance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60585; -- Vicious Gladiator's Armwraps of Dominance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60601; -- Vicious Gladiator's Ornamented Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60602; -- Vicious Gladiator's Ornamented Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 60603; -- Vicious Gladiator's Ornamented Headcover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 60604; -- Vicious Gladiator's Ornamented Legplates
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 60605; -- Vicious Gladiator's Ornamented Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60606; -- Vicious Gladiator's Belt of Dominance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60607; -- Vicious Gladiator's Footguards of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60608; -- Vicious Gladiator's Armwraps of Dominance
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 60609; -- Vicious Gladiator's Belt of Dominance
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 60610; -- Vicious Gladiator's Boots of Dominance
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 60611; -- Vicious Gladiator's Bindings of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60612; -- Vicious Gladiator's Cord of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60613; -- Vicious Gladiator's Treads of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60614; -- Vicious Gladiator's Cuffs of Dominance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60626; -- Vicious Gladiator's Cord of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60627; -- Vicious Gladiator's Treads of Dominance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60628; -- Vicious Gladiator's Cuffs of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60629; -- Vicious Gladiator's Cuffs of Dominance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60630; -- Vicious Gladiator's Treads of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60631; -- Vicious Gladiator's Cord of Dominance
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 60632; -- Vicious Gladiator's Cord of Dominance
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 60633; -- Vicious Gladiator's Treads of Dominance
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 60634; -- Vicious Gladiator's Cuffs of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60635; -- Vicious Gladiator's Cuffs of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60636; -- Vicious Gladiator's Treads of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 60637; -- Vicious Gladiator's Cord of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 60645; -- Vicious Gladiator's Band of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 60647; -- Vicious Gladiator's Band of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 60649; -- Vicious Gladiator's Band of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 60661; -- Vicious Gladiator's Pendant of Diffusion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 60662; -- Vicious Gladiator's Pendant of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 60664; -- Vicious Gladiator's Pendant of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 60784; -- Vicious Gladiator's Cloak of Dominance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 60785; -- Vicious Gladiator's Cloak of Dominance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 60786; -- Vicious Gladiator's Drape of Diffusion
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 118 WHERE `entry` = 60787; -- Vicious Gladiator's Drape of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 60788; -- Vicious Gladiator's Drape of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 61350; -- Vicious Gladiator's Touch of Defeat
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 61351; -- Vicious Gladiator's Baton of Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 61357; -- Vicious Gladiator's Endgame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 61358; -- Vicious Gladiator's Reprieve
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 114 WHERE `entry` = 61360; -- Vicious Gladiator's Barrier
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 114 WHERE `entry` = 61361; -- Vicious Gladiator's Redoubt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 201 WHERE `entry` = 61397; -- Pillarbind Waistguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 160 WHERE `entry` = 61400; -- Size-Cutting Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 61407; -- Rune-Scribed Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 61408; -- Lorthuna's Broken Shackles
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 298 WHERE `entry` = 61411; -- Stonemother's Kiss
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 201 WHERE `entry` = 61413; -- Mushroom Stompers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 61416; -- Girdle of Bolete Explosion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 61417; -- Spore-Soaked Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 61419; -- Stonescale Robes
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 61422; -- Basilisk Eye Wand
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 61423; -- Brightpolish Shield
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 61430; -- Stonebound Legplates
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 61431; -- Giantbutcher's Discarded Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 61434; -- Firm Grips
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 61435; -- Trustworthy Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 61438; -- Starscraper Signet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 61441; -- Starscraper Signet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 61442; -- Tonguecarver Greathelm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 61444; -- Bondshatter Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 61445; -- Helm of Silenced Blathering
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 61447; -- Wardfire Shoulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 61449; -- Liberator's Girdle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 61450; -- Shattered Bond Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 61453; -- Gloves of Troggslaying
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 61455; -- Earthen Embrace
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 61456; -- Broken Emergency Brake
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 61457; -- Troggzor's Crystalline Plate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 61459; -- Earthinating Peasant Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 115 WHERE `entry` = 61461; -- Re-Wound Cogspring
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 160 WHERE `entry` = 61467; -- Flayer-Crush Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 245 WHERE `entry` = 61468; -- Legs of Ringing Echoes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 160 WHERE `entry` = 61470; -- Burning Bind Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 213 WHERE `entry` = 61471; -- Wound-Cauterizing Spaulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 144 WHERE `entry` = 61473; -- Stonebinder's Cloak
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 245 WHERE `entry` = 61476; -- Trapspring Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 245 WHERE `entry` = 61480; -- Sparklight Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 245 WHERE `entry` = 61482; -- Rippling Ooze Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 160 WHERE `entry` = 61488; -- Bondbreaker Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 245 WHERE `entry` = 61492; -- Blood-Collector Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 160 WHERE `entry` = 61504; -- Furyquench Bracers
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 287 WHERE `entry` = 62050; -- Darkmoon Card: Tsunami
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 123 WHERE `entry` = 62160; -- Vandis' Band
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 263 WHERE `entry` = 62162; -- Territorial Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 172 WHERE `entry` = 62169; -- Dithering Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 123 WHERE `entry` = 62170; -- Plague Cauldron Lid
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 159 WHERE `entry` = 62176; -- Redpine Cloak
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 150 WHERE `entry` = 62231; -- Book of Blood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 150 WHERE `entry` = 62233; -- Lord Rottington's Pressed Wisp Book
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 62234; -- Dungeoneering Guide
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 62235; -- Divine Companion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 62236; -- Battle Tome
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 91 WHERE `entry` = 62352; -- Diamant's Ring of Temperance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 91 WHERE `entry` = 62357; -- Cloak of Ancient Wisdom
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 62358; -- Leggings of Clutching Roots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 62359; -- Peacemaker's Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 62363; -- Earthmender's Boots
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 158 WHERE `entry` = 62364; -- Flamebloom Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 62365; -- World Keeper's Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 62380; -- Wilderness Legguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 62381; -- Aessina-Blessed Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 158 WHERE `entry` = 62386; -- Cord of the Raven Queen
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 91 WHERE `entry` = 62415; -- Band of Lamentation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 114 WHERE `entry` = 62416; -- Yellow Smoke Pendant
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 62420; -- Withered Dream Belt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 91 WHERE `entry` = 62427; -- Band of Singing Grass
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 62431; -- Belt of the Untamed
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 114 WHERE `entry` = 62434; -- Lightning Flash Pendant
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 62441; -- Robes of Orsis
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 62445; -- Sash of Prophecy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 62448; -- Sun King's Girdle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 62450; -- Desert Walker Sandals
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 182 WHERE `entry` = 62838; -- Nub's Wand
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 279 WHERE `entry` = 62844; -- Suppository Preventors
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 182 WHERE `entry` = 62849; -- Skitterweb Glovelettes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 172 WHERE `entry` = 62860; -- Watched Watcher's Slippers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 172 WHERE `entry` = 62864; -- Bracers of the Final Transmission
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 123 WHERE `entry` = 62872; -- Cloak of Secret Purpose
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 62876; -- Relios's Mace
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 182 WHERE `entry` = 62877; -- Forsaken Ball
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 243 WHERE `entry` = 62881; -- Dawnweaver's Dagger
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 167 WHERE `entry` = 62992; -- Pendant of the Ill-Advised
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 290 WHERE `entry` = 63151; -- Wooly Goat Punchers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 445 WHERE `entry` = 63152; -- Goat Skin Mask
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 290 WHERE `entry` = 63158; -- Boots of Delivery
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 445 WHERE `entry` = 63159; -- Parcel Bearer's Breastplate
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 290 WHERE `entry` = 63160; -- Boots of Duress
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 445 WHERE `entry` = 63161; -- Vest of Restraint
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 387 WHERE `entry` = 63162; -- Coercive Pauldrons
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 445 WHERE `entry` = 63164; -- Dustwind Cowl
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 208 WHERE `entry` = 63165; -- Dust Bowl Shield
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 471 WHERE `entry` = 63169; -- Sunglow Cowl
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 221 WHERE `entry` = 63170; -- Dust Bowl Shield
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 290 WHERE `entry` = 63175; -- Hieronymus' Belt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 290 WHERE `entry` = 63178; -- Hieronymus' Belt
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 387 WHERE `entry` = 63181; -- Shrug of Disappointment
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 445 WHERE `entry` = 63183; -- Hooligan's Pantaloons
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 445 WHERE `entry` = 63185; -- Counterfeit Chainmail
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 471 WHERE `entry` = 63187; -- Hooligan's Pantaloons
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 471 WHERE `entry` = 63189; -- Counterfeit Chainmail
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 208 WHERE `entry` = 63192; -- Tosselwrench's Shrinker
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 307 WHERE `entry` = 63196; -- Holdout Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 307 WHERE `entry` = 63201; -- Holdout Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 471 WHERE `entry` = 63209; -- Glassweb Robes
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 471 WHERE `entry` = 63210; -- Snakeoil Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 471 WHERE `entry` = 63211; -- Medical Officer Legguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 221 WHERE `entry` = 63212; -- Ash Feather Cloak
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 307 WHERE `entry` = 63217; -- Oilfist Globe
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 409 WHERE `entry` = 63219; -- Mantle of the White Sheep
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 471 WHERE `entry` = 63220; -- Essential Pantaloons
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 471 WHERE `entry` = 63222; -- Steamsmith Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 221 WHERE `entry` = 63223; -- Gretel's Pendant
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 233 WHERE `entry` = 63228; -- Rendan's Signet
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 498 WHERE `entry` = 63230; -- Fire-Gizzard Robes
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 325 WHERE `entry` = 63231; -- Lizard Skin Boots
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 307 WHERE `entry` = 63235; -- Slag Pit Bracers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 325 WHERE `entry` = 63237; -- Sootsmoke Wand
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 325 WHERE `entry` = 63239; -- Belt of Turning Tides
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 496 WHERE `entry` = 63243; -- Hammer of the Thorium Brotherhood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 195 WHERE `entry` = 63433; -- Robes of Arugal
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 127 WHERE `entry` = 63437; -- Baron Ashbury's Cuffs
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 63439; -- Gloves of the Uplifted Cup
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 63440; -- Boots of Lingering Sorrow
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 91 WHERE `entry` = 63441; -- Pendant of the Keep
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 195 WHERE `entry` = 63447; -- Breastplate of the Stilled Heart
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 91 WHERE `entry` = 63448; -- Springvale's Cloak
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 170 WHERE `entry` = 63452; -- Burden of Lost Humanity
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 195 WHERE `entry` = 63455; -- Blinders of the Follower
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 195 WHERE `entry` = 63462; -- Helm of Untold Stories
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 170 WHERE `entry` = 63463; -- Mantle of the Eastern Lords
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 63464; -- Greaves of the Misguided
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 170 WHERE `entry` = 63465; -- Mantle of Loss
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 63466; -- Band of the One Hundred and One
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 63471; -- Vest of the Curious Visitor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 63472; -- Golgarok's Tenderized Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 63475; -- Old Friend's Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 63476; -- Gearbreaker's Bindings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 63482; -- Daughter's Hands
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 127 WHERE `entry` = 63483; -- Guildmaster's Greaves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 63484; -- Armbands of Exiled Architects
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 195 WHERE `entry` = 63485; -- Cowl of Rebellion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 63486; -- Shackles of the Betrayed
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 63534; -- Helm of Eldritch Authority
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 531 WHERE `entry` = 63535; -- Waistguard of Hatred
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 815 WHERE `entry` = 63540; -- Circuit Design Breastplate
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 637 WHERE `entry` = 63704; -- Overly Intelligent Robes
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 637 WHERE `entry` = 63708; -- Overly Intelligent Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 343 WHERE `entry` = 63710; -- Widener's Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 343 WHERE `entry` = 63711; -- Magma-Proof Sandals
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 526 WHERE `entry` = 63713; -- Shard-Keeper Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 246 WHERE `entry` = 63714; -- Giltstone Necklace
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 457 WHERE `entry` = 63716; -- Soulgrowth Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 457 WHERE `entry` = 63719; -- Soulgrowth Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 246 WHERE `entry` = 63723; -- Redistributed Signet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 246 WHERE `entry` = 63726; -- Redistributed Signet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 526 WHERE `entry` = 63728; -- Dame's Scaled Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 526 WHERE `entry` = 63729; -- Rose-Scented Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 526 WHERE `entry` = 63731; -- Dame's Scaled Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 526 WHERE `entry` = 63732; -- Rose-Scented Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 343 WHERE `entry` = 63735; -- Darklight Torch
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 343 WHERE `entry` = 63737; -- Wound-Heart Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 343 WHERE `entry` = 63738; -- Needle-Threader Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 343 WHERE `entry` = 63740; -- Muffled Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 343 WHERE `entry` = 63741; -- Fencer's Nimblefingers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 233 WHERE `entry` = 63743; -- Skull Carrier
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 433 WHERE `entry` = 63744; -- Spaulders of Gruesome Glory
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 233 WHERE `entry` = 63746; -- Skull Carrier
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 433 WHERE `entry` = 63747; -- Spaulders of Gruesome Accomplishment
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 325 WHERE `entry` = 63754; -- Waistguard of Twilight Finality
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 498 WHERE `entry` = 63755; -- Hood of Lost Solitude
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 325 WHERE `entry` = 63756; -- Bracers of Final Memories
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 498 WHERE `entry` = 63759; -- Dragonwing Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 298 WHERE `entry` = 63761; -- Red Dragonheart Ring
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 246 WHERE `entry` = 63765; -- Cloak of Valorous Direction
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 208 WHERE `entry` = 63768; -- Cloak of Grand Leadership
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 246 WHERE `entry` = 63769; -- Spearwarden's Unlucky Charm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 246 WHERE `entry` = 63772; -- Spearwarden's "Lucky" Charm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 325 WHERE `entry` = 63777; -- Flashseal Sandals
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 325 WHERE `entry` = 63780; -- Dragonmender Waistguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 471 WHERE `entry` = 63782; -- Weeping Scar Cover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 471 WHERE `entry` = 63783; -- Woundseal Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 471 WHERE `entry` = 63784; -- Heartsmoke Legplates
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 307 WHERE `entry` = 63785; -- Smoking Stride Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 471 WHERE `entry` = 63786; -- Fleshburned Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 208 WHERE `entry` = 63794; -- Eye of Reversal
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 208 WHERE `entry` = 63797; -- Eye of Despair
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 352 WHERE `entry` = 63800; -- Clear-Eyed Waistguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 352 WHERE `entry` = 63801; -- Gauntlets of Dragonwrath
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 540 WHERE `entry` = 63802; -- Bastion-Clearing Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 352 WHERE `entry` = 63805; -- Furybound Waistplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 352 WHERE `entry` = 63806; -- Ale Soaked Grips
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 540 WHERE `entry` = 63807; -- Narkrall's Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63811; -- Diamond Clutching Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63814; -- Corruption Resistant Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 445 WHERE `entry` = 63815; -- Wound-Binder Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63816; -- Alefire Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 445 WHERE `entry` = 63818; -- Blundy's Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63819; -- Keg-Stealer Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 387 WHERE `entry` = 63821; -- Dead-Dwarf Shoulderpads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63822; -- Belt of Smashed Feathers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63823; -- Hammered Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 387 WHERE `entry` = 63824; -- Orc-Shock Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63825; -- Belt of Bloody Dreams
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63826; -- Trophy-Taker Bracers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 352 WHERE `entry` = 63830; -- Air Raid Beacon
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 372 WHERE `entry` = 63834; -- Skyflight Beacon
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 307 WHERE `entry` = 63836; -- Barrel-Belly Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 471 WHERE `entry` = 63837; -- Bubble-Brew Hood
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 557 WHERE `entry` = 63839; -- Harmlight Token
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 445 WHERE `entry` = 63852; -- Sharkshield Cover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 471 WHERE `entry` = 63855; -- Beak's Torn Feedbag
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 307 WHERE `entry` = 63856; -- Crazed Pilot's Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 471 WHERE `entry` = 63857; -- Techie's Hard Hat
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 471 WHERE `entry` = 63858; -- Cartographer's Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 307 WHERE `entry` = 63859; -- Stormhammer Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 471 WHERE `entry` = 63860; -- Hammerhead Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 471 WHERE `entry` = 63861; -- Keegan's Windswept Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 307 WHERE `entry` = 63862; -- Tool-Bracing Armguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 307 WHERE `entry` = 63864; -- Gunnery Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 325 WHERE `entry` = 63865; -- Weapon-Bearer Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 325 WHERE `entry` = 63867; -- Forge-Hold Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 325 WHERE `entry` = 63872; -- Loyalty-Seeker Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 433 WHERE `entry` = 63873; -- Clan-Heart Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 307 WHERE `entry` = 63879; -- Waistguard of Salvaged Happiness
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 409 WHERE `entry` = 63880; -- Fire-Dodged Shoulderpads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63882; -- Treads of the Common Man
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 387 WHERE `entry` = 63884; -- Merchant-Rise Shoulderguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63885; -- Tank-Defending Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 387 WHERE `entry` = 63887; -- Tread-Bind Spaulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 290 WHERE `entry` = 63889; -- Shackle-Shatter Wand
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 290 WHERE `entry` = 63892; -- Beach-Sweeper Wand
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63896; -- Blood-Bind Sandals
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63899; -- Water-Drill Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 445 WHERE `entry` = 63901; -- Leggings of Shredded Protection
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 445 WHERE `entry` = 63902; -- Mechano-Assembler Headguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 445 WHERE `entry` = 63904; -- Mast-Bound Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 445 WHERE `entry` = 63905; -- Wax-Filled Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63908; -- Bracers of the Fallen Fathom-Lord
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 290 WHERE `entry` = 63911; -- Myrmidon-Slaying Bracers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 233 WHERE `entry` = 64496; -- Hatchlings' Protector
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 233 WHERE `entry` = 64499; -- Hatchlings' Protector
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 498 WHERE `entry` = 64505; -- Obsidian-Flecked Cowl
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 498 WHERE `entry` = 64506; -- Obsidian-Flecked Cowl
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 433 WHERE `entry` = 64509; -- Unburdened Pauldrons
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 433 WHERE `entry` = 64513; -- Unburdened Pauldrons
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 498 WHERE `entry` = 64515; -- Leggings of the Steppes
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 498 WHERE `entry` = 64518; -- Leggings of the Steppes
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 325 WHERE `entry` = 64522; -- Bracers of Friendly Favors
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 498 WHERE `entry` = 64523; -- Combat Training Vest
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 233 WHERE `entry` = 64525; -- Magma Lord Cloak
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 233 WHERE `entry` = 64529; -- Magma Lord Cloak
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 433 WHERE `entry` = 64534; -- Kubit's Dagger
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 325 WHERE `entry` = 64535; -- Belt of Preparation
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 325 WHERE `entry` = 64536; -- Gauntlets of Completion
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 498 WHERE `entry` = 64537; -- Breastplate of the Mobile Batallion
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 433 WHERE `entry` = 64539; -- Kubit's Dagger
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 325 WHERE `entry` = 64540; -- Belt of Preparation
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 325 WHERE `entry` = 64541; -- Blackrock Shaman's Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 498 WHERE `entry` = 64542; -- Worn Argent Crusader's Breastplate
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 325 WHERE `entry` = 64547; -- Pawn's Bracers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 325 WHERE `entry` = 64552; -- Belly Rubbers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 433 WHERE `entry` = 64553; -- Flamefly Spaulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 325 WHERE `entry` = 64554; -- Gor'Tesh's Boots
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 325 WHERE `entry` = 64556; -- Petting Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 433 WHERE `entry` = 64557; -- Flamefly Spaulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 325 WHERE `entry` = 64558; -- Lava Boots
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 325 WHERE `entry` = 64565; -- Faux Warlock Slippers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 325 WHERE `entry` = 64566; -- Sly Slider Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 433 WHERE `entry` = 64567; -- Mischievous Spaulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 283 WHERE `entry` = 64569; -- Obsidian-Flecked Cape
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 394 WHERE `entry` = 64570; -- Cracked Orb of Dominion
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 283 WHERE `entry` = 64571; -- Xi'lun's Signet
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 283 WHERE `entry` = 64575; -- Obsidian-Flecked Cape
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 394 WHERE `entry` = 64576; -- Cracked Orb of Dominion
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 283 WHERE `entry` = 64577; -- Xi'lun's Signet
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 287 WHERE `entry` = 64645; -- Tyrande's Favorite Doll
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64681; -- Bloodthirsty Gladiator's Armbands of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 132 WHERE `entry` = 64682; -- Bloodthirsty Gladiator's Armbands of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 95 WHERE `entry` = 64690; -- Bloodthirsty Gladiator's Band of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 95 WHERE `entry` = 64691; -- Bloodthirsty Gladiator's Band of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 95 WHERE `entry` = 64692; -- Bloodthirsty Gladiator's Band of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 95 WHERE `entry` = 64693; -- Bloodthirsty Gladiator's Barrier
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 64694; -- Bloodthirsty Gladiator's Baton of Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64696; -- Bloodthirsty Gladiator's Belt of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64697; -- Bloodthirsty Gladiator's Belt of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64698; -- Bloodthirsty Gladiator's Bindings of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 132 WHERE `entry` = 64699; -- Bloodthirsty Gladiator's Bindings of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64704; -- Bloodthirsty Gladiator's Bracers of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 132 WHERE `entry` = 64705; -- Bloodthirsty Gladiator's Bracers of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64715; -- Bloodthirsty Gladiator's Clasp of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64716; -- Bloodthirsty Gladiator's Clasp of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64720; -- Bloodthirsty Gladiator's Cord of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64721; -- Bloodthirsty Gladiator's Cord of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64722; -- Bloodthirsty Gladiator's Cord of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64723; -- Bloodthirsty Gladiator's Cuffs of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64724; -- Bloodthirsty Gladiator's Cuffs of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 132 WHERE `entry` = 64725; -- Bloodthirsty Gladiator's Cuffs of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 95 WHERE `entry` = 64732; -- Bloodthirsty Gladiator's Drape of Diffusion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 95 WHERE `entry` = 64733; -- Bloodthirsty Gladiator's Drape of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 95 WHERE `entry` = 64734; -- Bloodthirsty Gladiator's Drape of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 133 WHERE `entry` = 64743; -- Bloodthirsty Gladiator's Endgame
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 176 WHERE `entry` = 64745; -- Bloodthirsty Gladiator's Felweave Amice
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64746; -- Bloodthirsty Gladiator's Felweave Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64747; -- Bloodthirsty Gladiator's Felweave Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64748; -- Bloodthirsty Gladiator's Felweave Raiment
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64749; -- Bloodthirsty Gladiator's Felweave Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64750; -- Bloodthirsty Gladiator's Footguards of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64751; -- Bloodthirsty Gladiator's Footguards of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64756; -- Bloodthirsty Gladiator's Greaves of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64757; -- Bloodthirsty Gladiator's Greaves of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64764; -- Bloodthirsty Gladiator's Kodohide Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64765; -- Bloodthirsty Gladiator's Kodohide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64766; -- Bloodthirsty Gladiator's Kodohide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64767; -- Bloodthirsty Gladiator's Kodohide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 64768; -- Bloodthirsty Gladiator's Kodohide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64784; -- Bloodthirsty Gladiator's Mail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64785; -- Bloodthirsty Gladiator's Mail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64786; -- Bloodthirsty Gladiator's Mail Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64787; -- Bloodthirsty Gladiator's Mail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 64788; -- Bloodthirsty Gladiator's Mail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64795; -- Bloodthirsty Gladiator's Mooncloth Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64796; -- Bloodthirsty Gladiator's Mooncloth Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64797; -- Bloodthirsty Gladiator's Mooncloth Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 64798; -- Bloodthirsty Gladiator's Mooncloth Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64799; -- Bloodthirsty Gladiator's Mooncloth Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64802; -- Bloodthirsty Gladiator's Ornamented Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64803; -- Bloodthirsty Gladiator's Ornamented Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64804; -- Bloodthirsty Gladiator's Ornamented Headcover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64805; -- Bloodthirsty Gladiator's Ornamented Legplates
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 64806; -- Bloodthirsty Gladiator's Ornamented Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 95 WHERE `entry` = 64807; -- Bloodthirsty Gladiator's Pendant of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 95 WHERE `entry` = 64808; -- Bloodthirsty Gladiator's Pendant of Diffusion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 95 WHERE `entry` = 64809; -- Bloodthirsty Gladiator's Pendant of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 95 WHERE `entry` = 64818; -- Bloodthirsty Gladiator's Redoubt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 133 WHERE `entry` = 64823; -- Bloodthirsty Gladiator's Reprieve
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64827; -- Bloodthirsty Gladiator's Ringmail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64828; -- Bloodthirsty Gladiator's Ringmail Gauntlets
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64829; -- Bloodthirsty Gladiator's Ringmail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64830; -- Bloodthirsty Gladiator's Ringmail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 64831; -- Bloodthirsty Gladiator's Ringmail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64835; -- Bloodthirsty Gladiator's Sabatons of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64837; -- Bloodthirsty Gladiator's Sabatons of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64838; -- Bloodthirsty Gladiator's Satin Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64839; -- Bloodthirsty Gladiator's Satin Hood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64840; -- Bloodthirsty Gladiator's Satin Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 64841; -- Bloodthirsty Gladiator's Satin Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64842; -- Bloodthirsty Gladiator's Satin Robe
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 176 WHERE `entry` = 64853; -- Bloodthirsty Gladiator's Silk Amice
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64854; -- Bloodthirsty Gladiator's Silk Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64855; -- Bloodthirsty Gladiator's Silk Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64856; -- Bloodthirsty Gladiator's Silk Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64857; -- Bloodthirsty Gladiator's Silk Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 64861; -- Bloodthirsty Gladiator's Touch of Defeat
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64862; -- Bloodthirsty Gladiator's Treads of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64863; -- Bloodthirsty Gladiator's Treads of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64864; -- Bloodthirsty Gladiator's Treads of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64867; -- Bloodthirsty Gladiator's Waistguard of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64868; -- Bloodthirsty Gladiator's Waistguard of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64874; -- Bloodthirsty Gladiator's Wyrmhide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64875; -- Bloodthirsty Gladiator's Wyrmhide Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64876; -- Bloodthirsty Gladiator's Wyrmhide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64877; -- Bloodthirsty Gladiator's Wyrmhide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 64878; -- Bloodthirsty Gladiator's Wyrmhide Spaulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 114 WHERE `entry` = 64904; -- Ring of the Boy Emperor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 64923; -- Gladiator's Wyrmhide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64924; -- Gladiator's Wyrmhide Robes
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64925; -- Gladiator's Wyrmhide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64926; -- Gladiator's Wyrmhide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64927; -- Gladiator's Wyrmhide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64928; -- Gladiator's Silk Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64929; -- Gladiator's Silk Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64930; -- Gladiator's Silk Handguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64931; -- Gladiator's Silk Cowl
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 176 WHERE `entry` = 64932; -- Gladiator's Silk Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64938; -- Gladiator's Satin Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 64939; -- Gladiator's Satin Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64940; -- Gladiator's Satin Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64941; -- Gladiator's Satin Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64942; -- Gladiator's Satin Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 64948; -- Gladiator's Ornamented Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64949; -- Gladiator's Ornamented Legplates
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64950; -- Gladiator's Ornamented Headcover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64951; -- Gladiator's Ornamented Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64952; -- Gladiator's Ornamented Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64953; -- Gladiator's Mooncloth Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 64954; -- Gladiator's Mooncloth Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64955; -- Gladiator's Mooncloth Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64956; -- Gladiator's Mooncloth Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64957; -- Gladiator's Mooncloth Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 64968; -- Gladiator's Kodohide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64969; -- Gladiator's Kodohide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64970; -- Gladiator's Kodohide Legguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64971; -- Gladiator's Kodohide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64972; -- Gladiator's Kodohide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64973; -- Gladiator's Felweave Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 64974; -- Gladiator's Felweave Raiment
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 64975; -- Gladiator's Felweave Handguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 64976; -- Gladiator's Felweave Cowl
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 176 WHERE `entry` = 64977; -- Gladiator's Felweave Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65004; -- Circuit Design Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 262 WHERE `entry` = 65008; -- Shadowflame Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 228 WHERE `entry` = 65009; -- Passive Resistor Spaulders
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 171 WHERE `entry` = 65011; -- Belt of the Blackhand
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 171 WHERE `entry` = 65016; -- Theresa's Booklight
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 392 WHERE `entry` = 65018; -- Shadow of Dread
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65019; -- Shadowblaze Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65020; -- Crown of Burning Waters
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65021; -- Manacles of the Sleeping Beast
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65022; -- Belt of the Blackhand
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65030; -- Leggings of Consuming Flames
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65031; -- Flash Freeze Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65032; -- Legwraps of the Greatest Son
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65033; -- Treads of Flawless Creation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65034; -- Belt of Arcane Storms
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65042; -- Breastplate of Avenging Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65043; -- Mantle of Nefarius
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65044; -- Flame Pillar Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65045; -- Scorched Wormling Vest
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65046; -- Lifecycle Waistguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 392 WHERE `entry` = 65052; -- Kingdom's Heart
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65054; -- Mantle of Roaring Flames
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65055; -- Gloves of Cacophony
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65056; -- Bracers of the Burningeye
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65057; -- Belt of the Nightmare
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65064; -- Pip's Solution Agitator
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65065; -- Brackish Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65066; -- Helm of the Blind Seer
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65067; -- Burden of Mortality
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65068; -- Chaos Beast Bracers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 546 WHERE `entry` = 65069; -- Quickstep Galoshes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 392 WHERE `entry` = 65076; -- Security Measure Alpha
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65077; -- Power Generator Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65078; -- Passive Resistor Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65079; -- X-Tron Duct Tape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65080; -- Life Force Chargers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65092; -- Waistguard of Hatred
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65093; -- Helm of Eldritch Authority
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 262 WHERE `entry` = 65100; -- Kilt of the Forgotten Battle
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 989 WHERE `entry` = 65105; -- Theralion's Mirror
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 392 WHERE `entry` = 65108; -- Drape of the Twins
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65111; -- Scepter of Ice
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 392 WHERE `entry` = 65112; -- Valiona's Medallion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65113; -- Hydrolance Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65114; -- Feludius' Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65115; -- Glaciated Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65116; -- Treads of Liquid Ice
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 392 WHERE `entry` = 65123; -- Signet of the Fifth Circle
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 989 WHERE `entry` = 65124; -- Fall of Mortality
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65125; -- Kilt of the Forgotten Battle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65126; -- Hands of the Twilight Council
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65127; -- Shackles of the End of Days
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65128; -- Treads of Hideous Transformation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65133; -- Book of Binding Will
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 392 WHERE `entry` = 65134; -- Wyrmbreaker's Amulet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65135; -- Robes of the Burning Acolyte
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65136; -- Helm of the Nether Scion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65137; -- Legguards of the Emerald Brood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 546 WHERE `entry` = 65138; -- Bracers of the Bronze Flight
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 65147; -- Gladiator's Ringmail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 65148; -- Gladiator's Ringmail Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 65149; -- Gladiator's Ringmail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 65150; -- Gladiator's Ringmail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 65151; -- Gladiator's Ringmail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 65152; -- Gladiator's Mail Spaulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 65153; -- Gladiator's Mail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 65154; -- Gladiator's Mail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 65155; -- Gladiator's Mail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 65156; -- Gladiator's Mail Armor
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 91 WHERE `entry` = 65169; -- Lavishly Jeweled Ring
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 65172; -- Cookie's Stirring Rod
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 195 WHERE `entry` = 65174; -- Corsair's Overshirt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65194; -- Stormrider's Handwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65195; -- Stormrider's Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65196; -- Stormrider's Legwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65197; -- Stormrider's Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65198; -- Stormrider's Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65199; -- Stormrider's Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65200; -- Stormrider's Cover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65201; -- Stormrider's Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65202; -- Stormrider's Vestment
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 728 WHERE `entry` = 65203; -- Stormrider's Shoulderwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65209; -- Firelord's Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 837 WHERE `entry` = 65210; -- Firelord's Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65211; -- Firelord's Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65212; -- Firelord's Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65213; -- Firelord's Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65219; -- Reinforced Sapphirium Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65220; -- Reinforced Sapphirium Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65221; -- Reinforced Sapphirium Headguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65222; -- Reinforced Sapphirium Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65223; -- Reinforced Sapphirium Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65229; -- Mercurial Handwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65230; -- Mercurial Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65231; -- Mercurial Legwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65232; -- Mercurial Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65233; -- Mercurial Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65234; -- Mercurial Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 837 WHERE `entry` = 65235; -- Mercurial Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65236; -- Mercurial Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65237; -- Mercurial Vestment
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65238; -- Mercurial Shoulderwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65244; -- Tunic of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65245; -- Handwraps of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65246; -- Faceguard of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65247; -- Legwraps of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65248; -- Mantle of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65254; -- Hauberk of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65255; -- Gloves of the Raging Elements
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 837 WHERE `entry` = 65256; -- Headpiece of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65257; -- Kilt of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65258; -- Shoulderwraps of the Raging Elements
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 546 WHERE `entry` = 65259; -- Shadowflame Handwraps
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 837 WHERE `entry` = 65260; -- Shadowflame Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65261; -- Shadowflame Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 837 WHERE `entry` = 65262; -- Shadowflame Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 728 WHERE `entry` = 65263; -- Shadowflame Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 65518; -- Vicious Gladiator's Ornamented Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65519; -- Vicious Gladiator's Ornamented Legplates
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 65520; -- Vicious Gladiator's Ornamented Headcover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65521; -- Vicious Gladiator's Ornamented Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65522; -- Vicious Gladiator's Ornamented Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 65523; -- Vicious Gladiator's Mail Spaulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 65524; -- Vicious Gladiator's Mail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65525; -- Vicious Gladiator's Mail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65526; -- Vicious Gladiator's Mail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65527; -- Vicious Gladiator's Mail Armor
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 219 WHERE `entry` = 65528; -- Vicious Gladiator's Felweave Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65529; -- Vicious Gladiator's Felweave Raiment
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65530; -- Vicious Gladiator's Felweave Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65531; -- Vicious Gladiator's Wyrmhide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65532; -- Vicious Gladiator's Wyrmhide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 65533; -- Vicious Gladiator's Kodohide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65534; -- Vicious Gladiator's Kodohide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65535; -- Vicious Gladiator's Kodohide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65536; -- Vicious Gladiator's Ringmail Armor
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 65539; -- Vicious Gladiator's Kodohide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65540; -- Vicious Gladiator's Kodohide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 65550; -- Vicious Gladiator's Wyrmhide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65551; -- Vicious Gladiator's Wyrmhide Robes
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 65552; -- Vicious Gladiator's Wyrmhide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65553; -- Vicious Gladiator's Mooncloth Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65554; -- Vicious Gladiator's Mooncloth Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 65555; -- Vicious Gladiator's Mooncloth Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65556; -- Vicious Gladiator's Mooncloth Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 219 WHERE `entry` = 65557; -- Vicious Gladiator's Silk Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65558; -- Vicious Gladiator's Silk Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65564; -- Vicious Gladiator's Silk Trousers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 65565; -- Vicious Gladiator's Silk Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65566; -- Vicious Gladiator's Silk Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 65567; -- Vicious Gladiator's Ringmail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65568; -- Vicious Gladiator's Ringmail Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 65569; -- Vicious Gladiator's Ringmail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65570; -- Vicious Gladiator's Ringmail Gauntlets
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 65571; -- Vicious Gladiator's Felweave Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65572; -- Vicious Gladiator's Felweave Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 65573; -- Vicious Gladiator's Satin Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65574; -- Vicious Gladiator's Satin Robe
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 251 WHERE `entry` = 65575; -- Vicious Gladiator's Satin Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 251 WHERE `entry` = 65576; -- Vicious Gladiator's Satin Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65577; -- Vicious Gladiator's Satin Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 65578; -- Vicious Gladiator's Mooncloth Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65598; -- Vicious Gladiator's Treads of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65599; -- Vicious Gladiator's Treads of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65600; -- Vicious Gladiator's Treads of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65601; -- Vicious Gladiator's Footguards of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65602; -- Vicious Gladiator's Footguards of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65605; -- Vicious Gladiator's Greaves of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65606; -- Vicious Gladiator's Greaves of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65611; -- Vicious Gladiator's Sabatons of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 65612; -- Vicious Gladiator's Sabatons of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 296 WHERE `entry` = 65666; -- Botanist's Britches
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 193 WHERE `entry` = 65668; -- Officer's Armbands
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 152 WHERE `entry` = 65669; -- Keyton's Sash
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65670; -- Spider-Handler's Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 257 WHERE `entry` = 65676; -- Helcular's Other Rod
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 296 WHERE `entry` = 65679; -- Hinott's Outer Robe
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 186 WHERE `entry` = 65680; -- Belt of the Hero
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 193 WHERE `entry` = 65682; -- Bel'varil's Armbands
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 193 WHERE `entry` = 65683; -- Sofera's Belt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 257 WHERE `entry` = 65686; -- Mantle of Haunting
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 193 WHERE `entry` = 65689; -- Brazie's Plant Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 139 WHERE `entry` = 65694; -- Clerk Whitesteed's Cloak
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 186 WHERE `entry` = 65701; -- Gloves of the Hero
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 314 WHERE `entry` = 65707; -- Discontinuer's Hammer
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 235 WHERE `entry` = 65708; -- Tarren Orb
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 139 WHERE `entry` = 65711; -- Portable Lap Desk
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 152 WHERE `entry` = 65716; -- Daggerspine Ball
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 169 WHERE `entry` = 65723; -- Cloak of Treason
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 169 WHERE `entry` = 65726; -- Shield of Uncurbed Appetite
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 328 WHERE `entry` = 65740; -- Fallen Brotherhood Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 503 WHERE `entry` = 65741; -- Wrap of the Fallen City
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 313 WHERE `entry` = 65774; -- Fireball Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 417 WHERE `entry` = 65775; -- Spaulders of Rolling Incineration
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 480 WHERE `entry` = 65776; -- Kata-Mary Crown
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65787; -- Harrison's Climbing Hook
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 185 WHERE `entry` = 65791; -- Shield of the Returning Prince
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65792; -- Girdle of the Rescuer
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65793; -- Hamatep Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65794; -- Marshseeker Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65800; -- Bracers of the Dark Pyramid
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65802; -- Shining Scorpid Eye
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 567 WHERE `entry` = 65804; -- Talisman of Sinister Order
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 395 WHERE `entry` = 65807; -- Hood of the Scorpion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65809; -- Gloves of the Stela
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65810; -- Asp-Clasp Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 194 WHERE `entry` = 65814; -- Sekhemet's Seal
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 360 WHERE `entry` = 65817; -- Grave Protector Shoulderplates
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65819; -- Kavem's Trimmed Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65820; -- Keythief Handwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 185 WHERE `entry` = 65824; -- Corrupted Eggshell Drape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65825; -- Helm of the Siltwater Slayer
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65826; -- Sandals of Corrupted Water
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 343 WHERE `entry` = 65827; -- Vir'naal Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 313 WHERE `entry` = 65832; -- Girdle of the Ancient One
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 480 WHERE `entry` = 65833; -- Leggings of Promise
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65835; -- Chestguard of the Bleak Scarab
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 257 WHERE `entry` = 65836; -- Stolen Neferset Waistguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65837; -- Legplates of Heilopolis
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 343 WHERE `entry` = 65838; -- Cartouche-Inscribed Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65839; -- Sarcophagus Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65845; -- Misappropriated Girdle of Khartut
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65846; -- Bracers of the Verdant Cradle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65847; -- Robes of Khintaset
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65853; -- Tank Director's Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65854; -- Substitute Gunner's Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 343 WHERE `entry` = 65857; -- Shoulders of the Obelisk
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65858; -- Bullet-Pierced Chestplate
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 257 WHERE `entry` = 65859; -- Waistguard of Fallen Hearts
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65860; -- Impeccable Uniform Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 225 WHERE `entry` = 65864; -- Eye of the Stars
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65866; -- Flenser's Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 343 WHERE `entry` = 65867; -- Pristine Coyote Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 185 WHERE `entry` = 65870; -- Confiscated Dog Tags
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65872; -- Helm of Broken Bones
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65873; -- Titanic Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65874; -- Rediscovered Delta Walkers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65876; -- Leggings of the Vir'naal
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65878; -- Charbelching Wand
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 185 WHERE `entry` = 65879; -- Cannon Stabilizer
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65883; -- Tailgunner's Flight Suit
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65885; -- Gauntlets of Ahmtul
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 257 WHERE `entry` = 65886; -- Rope-Grip Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 65889; -- Shardfinder Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 89 WHERE `entry` = 66641; -- Vonica's Gauntlets
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 161 WHERE `entry` = 66879; -- Bottled Lightning
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 125 WHERE `entry` = 66882; -- Skeletalized Shoulderpads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 67 WHERE `entry` = 66883; -- Vertigo Cloak
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 650 WHERE `entry` = 66885; -- Diamond-Studded Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 650 WHERE `entry` = 66886; -- Acid-Eaten Vest
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 305 WHERE `entry` = 66889; -- Beauty's Cootie-Ridden Blankie
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 305 WHERE `entry` = 66890; -- Auto-Decoding Band
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 206 WHERE `entry` = 66892; -- Band of the One Hundred and One
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 148 WHERE `entry` = 66893; -- High Priestess' Signet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 316 WHERE `entry` = 66894; -- Leggings of the Lost Child
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 67 WHERE `entry` = 66895; -- Don Gonzales' Shiny Shield
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 497 WHERE `entry` = 66899; -- Leggings of the Vortex Pinnacle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 233 WHERE `entry` = 66902; -- Token of Gratitude
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 233 WHERE `entry` = 66903; -- Caliph's Band
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 152 WHERE `entry` = 66904; -- Gartic's Resplendent Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 336 WHERE `entry` = 66906; -- Bracers of the Lost City
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 448 WHERE `entry` = 66907; -- Captain Hadan's Pauldrons
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 448 WHERE `entry` = 66910; -- Blight-Lifter's Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 344 WHERE `entry` = 66913; -- Repository Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 344 WHERE `entry` = 66917; -- True Archaeologist's Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 527 WHERE `entry` = 66921; -- Helm of Reorigination
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 105 WHERE `entry` = 66924; -- Petrified Camel Haunch
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 171 WHERE `entry` = 66931; -- Mercury-Coated Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 80 WHERE `entry` = 66932; -- Kuang's Locket of Secrets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 411 WHERE `entry` = 66934; -- Gloves of Baleflame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 411 WHERE `entry` = 66937; -- Sandals of the Courier
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 548 WHERE `entry` = 66938; -- Tooranu's Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 117 WHERE `entry` = 66941; -- Triple-Loop Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 84 WHERE `entry` = 66942; -- Immaculate Br'etc Signet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 89 WHERE `entry` = 67088; -- Falling Snow Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 89 WHERE `entry` = 67099; -- Waistguard of New Days
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 67102; -- Kilt of Elemental Mending
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 94 WHERE `entry` = 67103; -- Belt of Redeemed Fate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 94 WHERE `entry` = 67104; -- Torchlight Wand
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 94 WHERE `entry` = 67105; -- Elementbinder Grips
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 144 WHERE `entry` = 67106; -- Robes of Broken Dreams
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 94 WHERE `entry` = 67109; -- Gauntlets of Chattering Valves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 71 WHERE `entry` = 67111; -- Soulsurge Necklace
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 132 WHERE `entry` = 67112; -- Brittany's Ceremonial Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 99 WHERE `entry` = 67113; -- Medic's Bloodstained Sandals
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 99 WHERE `entry` = 67114; -- Girdle of Chained Thunder
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 105 WHERE `entry` = 67115; -- Soulheart Bindings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 75 WHERE `entry` = 67116; -- Heartbinder Ring
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 80 WHERE `entry` = 67119; -- Thousand Bandage Drape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 171 WHERE `entry` = 67121; -- Chestguard of the Caring Ursine
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 171 WHERE `entry` = 67122; -- Helm of Holy Visions
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 180 WHERE `entry` = 67123; -- Sinman's Helm of Succor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 84 WHERE `entry` = 67124; -- Zulian Swirling Shield
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 117 WHERE `entry` = 67125; -- Bone-Inlaid Sarcophagus Key
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 117 WHERE `entry` = 67126; -- Roffle's Ruffly Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 117 WHERE `entry` = 67127; -- Bracers of Caustic Purification
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 114 WHERE `entry` = 67129; -- Signet of High Arcanist Savor
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 114 WHERE `entry` = 67130; -- Dorian's Lost Necklace
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 114 WHERE `entry` = 67131; -- Ritssyn's Ruminous Drape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 67132; -- Grips of the Failed Immortal
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 243 WHERE `entry` = 67133; -- Dizze's Whirling Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 158 WHERE `entry` = 67146; -- Woundsplicer Handwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 67147; -- Je'Tze's Sparkling Tiara
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 243 WHERE `entry` = 67148; -- Kilt of Trollish Dreams
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 158 WHERE `entry` = 67149; -- Heartbound Tome
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 67233; -- Sussurating Treads of Shok'sharak
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 195 WHERE `entry` = 67236; -- Blazewing's Furious Kilt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 195 WHERE `entry` = 67244; -- Sunderfury's Sundries
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 67245; -- Tarvus's Poison-Scarred Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 171 WHERE `entry` = 67464; -- Vicious Gladiator's Baton of Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 171 WHERE `entry` = 67465; -- Vicious Gladiator's Touch of Defeat
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 123 WHERE `entry` = 67475; -- Vicious Gladiator's Redoubt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 123 WHERE `entry` = 67476; -- Vicious Gladiator's Barrier
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 171 WHERE `entry` = 67478; -- Vicious Gladiator's Reprieve
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 171 WHERE `entry` = 67479; -- Vicious Gladiator's Endgame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 91 WHERE `entry` = 68175; -- Winking Eye of Love
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 91 WHERE `entry` = 68176; -- Heartbreak Charm
UPDATE `item_template` SET `stat_type3` = 45, `stat_value3` = 164 WHERE `entry` = 68777; -- Vibrant Alchemist Stone
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 331 WHERE `entry` = 68925; -- Variable Pulse Lightning Capacitor
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 320 WHERE `entry` = 68926; -- Jaws of Defeat
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 320 WHERE `entry` = 68982; -- Necromantic Focus
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 320 WHERE `entry` = 68983; -- Eye of Blazing Power
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 355 WHERE `entry` = 69110; -- Variable Pulse Lightning Capacitor
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 344 WHERE `entry` = 69111; -- Jaws of Defeat
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 344 WHERE `entry` = 69139; -- Necromantic Focus
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 344 WHERE `entry` = 69149; -- Eye of Blazing Power
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 234 WHERE `entry` = 69550; -- Leggings of Ancient Magics
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 69551; -- Feathers of Akil'zon
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 69552; -- Bracers of Hidden Purpose
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 153 WHERE `entry` = 69555; -- Boots of the Ursine
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 69556; -- Armbands of the Bear Spirit
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 69560; -- Jan'alai's Spaulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 153 WHERE `entry` = 69561; -- Hawkscale Waistguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 69562; -- Boots of Bad Mojo
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 110 WHERE `entry` = 69566; -- Shimmerclaw Band
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 153 WHERE `entry` = 69567; -- Wristwraps of Departed Spirits
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 69568; -- Shadowmender Wristguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 110 WHERE `entry` = 69571; -- Soul Drain Signet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 69577; -- Collar of Bones
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 234 WHERE `entry` = 69578; -- Hexing Robes
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 234 WHERE `entry` = 69579; -- Amani Headdress
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 69580; -- Mask of Restless Spirits
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 69585; -- Wristwraps of Madness
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 69586; -- Two-Toed Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 69590; -- Mojo-Mender's Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 153 WHERE `entry` = 69594; -- T'wansi's Handwraps
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 234 WHERE `entry` = 69595; -- Fetish Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 69598; -- Robes of Dissention
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 69599; -- Pauldrons of Ambition
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 69601; -- Serpentine Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 110 WHERE `entry` = 69602; -- Signet of Venoxis
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 234 WHERE `entry` = 69603; -- Breastplate of Serenity
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 110 WHERE `entry` = 69606; -- Hakkari Loa Drape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 69607; -- Touch of Discord
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 69611; -- Sash of Anguish
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 69612; -- Claw-Fringe Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 69613; -- Leggings of the Pride
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 69616; -- Spiritbinder Spaulders
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 234 WHERE `entry` = 69617; -- Plumed Medicine Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 69622; -- The Hexxer's Mask
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 234 WHERE `entry` = 69623; -- Vestments of the Soulflayer
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 110 WHERE `entry` = 69627; -- Zulian Ward
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 153 WHERE `entry` = 69631; -- Zulian Voodoo Stick
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 69632; -- Lost Bag of Whammies
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 69640; -- Kilt of Forgotten Rites
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 69641; -- Troll Skull Chestplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 110 WHERE `entry` = 69768; -- Shroud of Winter's Chill
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 110 WHERE `entry` = 69769; -- Cloak of the Frigid Winds
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 110 WHERE `entry` = 69796; -- Spiritcaller Cloak
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 153 WHERE `entry` = 69797; -- Charmbinder Grips
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 254 WHERE `entry` = 69938; -- Holy Flame Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 254 WHERE `entry` = 69941; -- Gloves of Unforgiving Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 254 WHERE `entry` = 69943; -- Heavenly Gloves of the Moon
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 254 WHERE `entry` = 69944; -- Grips of Altered Reality
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 254 WHERE `entry` = 69945; -- Don Tayo's Inferno Mittens
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 254 WHERE `entry` = 69948; -- Emberforged Elementium Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 254 WHERE `entry` = 69950; -- Footwraps of Quenched Fire
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 254 WHERE `entry` = 69952; -- Ethereal Footfalls
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 254 WHERE `entry` = 69953; -- Endless Dream Walkers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 254 WHERE `entry` = 69954; -- Boots of the Black Flame
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 210 WHERE `entry` = 70012; -- Bloodthirsty Ornate Pyrium Breastplate
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 137 WHERE `entry` = 70013; -- Bloodthirsty Ornate Pyrium Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70014; -- Bloodthirsty Ornate Pyrium Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 70015; -- Bloodthirsty Ornate Pyrium Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 70016; -- Bloodthirsty Ornate Pyrium Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 182 WHERE `entry` = 70017; -- Bloodthirsty Ornate Pyrium Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70018; -- Bloodthirsty Ornate Pyrium Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70019; -- Bloodthirsty Ornate Pyrium Bracers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 137 WHERE `entry` = 70028; -- Bloodthirsty Wyrmhide Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70029; -- Bloodthirsty Wyrmhide Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70030; -- Bloodthirsty Wyrmhide Bracers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 210 WHERE `entry` = 70031; -- Bloodthirsty Wyrmhide Chest
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70032; -- Bloodthirsty Wyrmhide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 70033; -- Bloodthirsty Wyrmhide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 70034; -- Bloodthirsty Wyrmhide Legs
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 182 WHERE `entry` = 70035; -- Bloodthirsty Wyrmhide Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70044; -- Bloodthirsty Charscale Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70045; -- Bloodthirsty Charscale Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70046; -- Bloodthirsty Charscale Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 70047; -- Bloodthirsty Charscale Chest
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70048; -- Bloodthirsty Charscale Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 70049; -- Bloodthirsty Charscale Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 70050; -- Bloodthirsty Charscale Legs
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 182 WHERE `entry` = 70051; -- Bloodthirsty Charscale Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70052; -- Bloodthirsty Fireweave Belt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 137 WHERE `entry` = 70053; -- Bloodthirsty Fireweave Boots
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 137 WHERE `entry` = 70054; -- Bloodthirsty Fireweave Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 70055; -- Bloodthirsty Fireweave Cowl
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 137 WHERE `entry` = 70056; -- Bloodthirsty Fireweave Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 70057; -- Bloodthirsty Fireweave Pants
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 70058; -- Bloodthirsty Fireweave Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 182 WHERE `entry` = 70059; -- Bloodthirsty Fireweave Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 70060; -- Bloodthirsty Embersilk Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70061; -- Bloodthirsty Embersilk Boots
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 137 WHERE `entry` = 70062; -- Bloodthirsty Embersilk Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70063; -- Bloodthirsty Embersilk Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 182 WHERE `entry` = 70064; -- Bloodthirsty Embersilk Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 137 WHERE `entry` = 70065; -- Bloodthirsty Embersilk Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 210 WHERE `entry` = 70066; -- Bloodthirsty Embersilk Pants
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 70067; -- Bloodthirsty Embersilk Cowl
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 98 WHERE `entry` = 70070; -- Bloodthirsty Embersilk Cape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 98 WHERE `entry` = 70072; -- Bloodthirsty Amberjewel Band
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 98 WHERE `entry` = 70075; -- Bloodthirsty Amberjewel Pendant
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 118 WHERE `entry` = 70106; -- Nightweaver's Amulet
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 70112; -- Globe of Moonlight
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 70114; -- Fireplume Girdle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 70115; -- Fiery Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 70116; -- Gauntlets of Living Obsidium
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 164 WHERE `entry` = 70117; -- Belt of Living Obsidium
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 70118; -- Widow's Clutches
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 118 WHERE `entry` = 70124; -- Spirit Fragment Band
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 297 WHERE `entry` = 70142; -- Moonwell Chalice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 70195; -- Ruthless Gladiator's Baton of Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 70196; -- Ruthless Gladiator's Touch of Defeat
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 70206; -- Ruthless Gladiator's Redoubt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 70207; -- Ruthless Gladiator's Barrier
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 70209; -- Ruthless Gladiator's Reprieve
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 70210; -- Ruthless Gladiator's Endgame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 70234; -- Ruthless Gladiator's Touch of Defeat
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 70235; -- Ruthless Gladiator's Baton of Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 70239; -- Ruthless Gladiator's Endgame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 70240; -- Ruthless Gladiator's Reprieve
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 70242; -- Ruthless Gladiator's Barrier
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 70243; -- Ruthless Gladiator's Redoubt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70264; -- Ruthless Gladiator's Ringmail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70265; -- Ruthless Gladiator's Ringmail Gauntlets
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70266; -- Ruthless Gladiator's Ringmail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70267; -- Ruthless Gladiator's Ringmail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70268; -- Ruthless Gladiator's Ringmail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70274; -- Ruthless Gladiator's Mail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70275; -- Ruthless Gladiator's Mail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70276; -- Ruthless Gladiator's Mail Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70277; -- Ruthless Gladiator's Mail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70278; -- Ruthless Gladiator's Mail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70284; -- Ruthless Gladiator's Kodohide Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70285; -- Ruthless Gladiator's Kodohide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70286; -- Ruthless Gladiator's Kodohide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70287; -- Ruthless Gladiator's Kodohide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70288; -- Ruthless Gladiator's Kodohide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70289; -- Ruthless Gladiator's Wyrmhide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70290; -- Ruthless Gladiator's Wyrmhide Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70291; -- Ruthless Gladiator's Wyrmhide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70292; -- Ruthless Gladiator's Wyrmhide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70293; -- Ruthless Gladiator's Wyrmhide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70299; -- Ruthless Gladiator's Silk Handguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70300; -- Ruthless Gladiator's Silk Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70301; -- Ruthless Gladiator's Silk Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70302; -- Ruthless Gladiator's Silk Robe
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 244 WHERE `entry` = 70303; -- Ruthless Gladiator's Silk Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70304; -- Ruthless Gladiator's Mooncloth Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70305; -- Ruthless Gladiator's Mooncloth Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70306; -- Ruthless Gladiator's Mooncloth Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70307; -- Ruthless Gladiator's Mooncloth Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70308; -- Ruthless Gladiator's Mooncloth Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70309; -- Ruthless Gladiator's Satin Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70310; -- Ruthless Gladiator's Satin Hood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70311; -- Ruthless Gladiator's Satin Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70312; -- Ruthless Gladiator's Satin Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70313; -- Ruthless Gladiator's Satin Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70314; -- Ruthless Gladiator's Felweave Handguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70315; -- Ruthless Gladiator's Felweave Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70316; -- Ruthless Gladiator's Felweave Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70317; -- Ruthless Gladiator's Felweave Raiment
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 244 WHERE `entry` = 70318; -- Ruthless Gladiator's Felweave Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70319; -- Ruthless Gladiator's Clasp of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70324; -- Ruthless Gladiator's Greaves of Alacrity
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 183 WHERE `entry` = 70325; -- Ruthless Gladiator's Bracers of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70328; -- Ruthless Gladiator's Waistguard of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70329; -- Ruthless Gladiator's Sabatons of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70330; -- Ruthless Gladiator's Armbands of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70331; -- Ruthless Gladiator's Waistguard of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70332; -- Ruthless Gladiator's Clasp of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70333; -- Ruthless Gladiator's Greaves of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70334; -- Ruthless Gladiator's Bracers of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70341; -- Ruthless Gladiator's Sabatons of Alacrity
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 183 WHERE `entry` = 70342; -- Ruthless Gladiator's Armbands of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70343; -- Ruthless Gladiator's Belt of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70344; -- Ruthless Gladiator's Footguards of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70345; -- Ruthless Gladiator's Bindings of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70346; -- Ruthless Gladiator's Belt of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70353; -- Ruthless Gladiator's Ornamented Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70354; -- Ruthless Gladiator's Ornamented Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70355; -- Ruthless Gladiator's Ornamented Headcover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70356; -- Ruthless Gladiator's Ornamented Legplates
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70357; -- Ruthless Gladiator's Ornamented Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70358; -- Ruthless Gladiator's Footguards of Alacrity
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 183 WHERE `entry` = 70359; -- Ruthless Gladiator's Bindings of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70360; -- Ruthless Gladiator's Cord of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70361; -- Ruthless Gladiator's Treads of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70362; -- Ruthless Gladiator's Cord of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70363; -- Ruthless Gladiator's Cuffs of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70364; -- Ruthless Gladiator's Treads of Alacrity
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 183 WHERE `entry` = 70365; -- Ruthless Gladiator's Cuffs of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70366; -- Ruthless Gladiator's Cuffs of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70367; -- Ruthless Gladiator's Treads of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70368; -- Ruthless Gladiator's Cord of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 70369; -- Ruthless Gladiator's Band of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 70370; -- Ruthless Gladiator's Band of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 70371; -- Ruthless Gladiator's Band of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 70376; -- Ruthless Gladiator's Pendant of Diffusion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 70377; -- Ruthless Gladiator's Pendant of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 70378; -- Ruthless Gladiator's Pendant of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 70387; -- Ruthless Gladiator's Drape of Diffusion
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 131 WHERE `entry` = 70388; -- Ruthless Gladiator's Drape of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 70389; -- Ruthless Gladiator's Drape of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70415; -- Ruthless Gladiator's Ornamented Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70416; -- Ruthless Gladiator's Ornamented Legplates
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70417; -- Ruthless Gladiator's Ornamented Headcover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70418; -- Ruthless Gladiator's Ornamented Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70419; -- Ruthless Gladiator's Ornamented Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70420; -- Ruthless Gladiator's Mail Spaulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70421; -- Ruthless Gladiator's Mail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70422; -- Ruthless Gladiator's Mail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70423; -- Ruthless Gladiator's Mail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70424; -- Ruthless Gladiator's Mail Armor
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 244 WHERE `entry` = 70425; -- Ruthless Gladiator's Felweave Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70426; -- Ruthless Gladiator's Felweave Raiment
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70427; -- Ruthless Gladiator's Felweave Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70428; -- Ruthless Gladiator's Wyrmhide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70429; -- Ruthless Gladiator's Wyrmhide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70430; -- Ruthless Gladiator's Kodohide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70431; -- Ruthless Gladiator's Kodohide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70432; -- Ruthless Gladiator's Kodohide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70433; -- Ruthless Gladiator's Ringmail Armor
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70436; -- Ruthless Gladiator's Kodohide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70437; -- Ruthless Gladiator's Kodohide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70447; -- Ruthless Gladiator's Wyrmhide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70448; -- Ruthless Gladiator's Wyrmhide Robes
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70449; -- Ruthless Gladiator's Wyrmhide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70450; -- Ruthless Gladiator's Mooncloth Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70451; -- Ruthless Gladiator's Mooncloth Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70452; -- Ruthless Gladiator's Mooncloth Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70453; -- Ruthless Gladiator's Mooncloth Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 244 WHERE `entry` = 70454; -- Ruthless Gladiator's Silk Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70455; -- Ruthless Gladiator's Silk Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70461; -- Ruthless Gladiator's Silk Trousers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70462; -- Ruthless Gladiator's Silk Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70463; -- Ruthless Gladiator's Silk Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70464; -- Ruthless Gladiator's Ringmail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70465; -- Ruthless Gladiator's Ringmail Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70466; -- Ruthless Gladiator's Ringmail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70467; -- Ruthless Gladiator's Ringmail Gauntlets
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70468; -- Ruthless Gladiator's Felweave Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70469; -- Ruthless Gladiator's Felweave Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70470; -- Ruthless Gladiator's Satin Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70471; -- Ruthless Gladiator's Satin Robe
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 70472; -- Ruthless Gladiator's Satin Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 70473; -- Ruthless Gladiator's Satin Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70474; -- Ruthless Gladiator's Satin Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 70475; -- Ruthless Gladiator's Mooncloth Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70495; -- Ruthless Gladiator's Treads of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70496; -- Ruthless Gladiator's Treads of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70497; -- Ruthless Gladiator's Treads of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70498; -- Ruthless Gladiator's Footguards of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70499; -- Ruthless Gladiator's Footguards of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70502; -- Ruthless Gladiator's Greaves of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70503; -- Ruthless Gladiator's Greaves of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70508; -- Ruthless Gladiator's Sabatons of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 70509; -- Ruthless Gladiator's Sabatons of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70511; -- Vicious Gladiator's Armbands of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 170 WHERE `entry` = 70512; -- Vicious Gladiator's Armbands of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 122 WHERE `entry` = 70520; -- Vicious Gladiator's Band of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 122 WHERE `entry` = 70521; -- Vicious Gladiator's Band of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 122 WHERE `entry` = 70522; -- Vicious Gladiator's Band of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70523; -- Vicious Gladiator's Belt of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70524; -- Vicious Gladiator's Belt of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70525; -- Vicious Gladiator's Bindings of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 170 WHERE `entry` = 70526; -- Vicious Gladiator's Bindings of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70529; -- Vicious Gladiator's Bracers of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 170 WHERE `entry` = 70530; -- Vicious Gladiator's Bracers of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70540; -- Vicious Gladiator's Clasp of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70541; -- Vicious Gladiator's Clasp of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70544; -- Vicious Gladiator's Cord of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70545; -- Vicious Gladiator's Cord of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70546; -- Vicious Gladiator's Cord of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70547; -- Vicious Gladiator's Cuffs of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70548; -- Vicious Gladiator's Cuffs of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 170 WHERE `entry` = 70549; -- Vicious Gladiator's Cuffs of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 122 WHERE `entry` = 70555; -- Vicious Gladiator's Drape of Diffusion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 122 WHERE `entry` = 70556; -- Vicious Gladiator's Drape of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 122 WHERE `entry` = 70557; -- Vicious Gladiator's Drape of Prowess
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 226 WHERE `entry` = 70566; -- Vicious Gladiator's Felweave Amice
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 260 WHERE `entry` = 70567; -- Vicious Gladiator's Felweave Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70568; -- Vicious Gladiator's Felweave Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70569; -- Vicious Gladiator's Felweave Raiment
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70570; -- Vicious Gladiator's Felweave Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70571; -- Vicious Gladiator's Footguards of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70572; -- Vicious Gladiator's Footguards of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70575; -- Vicious Gladiator's Greaves of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70576; -- Vicious Gladiator's Greaves of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70580; -- Vicious Gladiator's Kodohide Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 260 WHERE `entry` = 70581; -- Vicious Gladiator's Kodohide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70582; -- Vicious Gladiator's Kodohide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70583; -- Vicious Gladiator's Kodohide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 226 WHERE `entry` = 70584; -- Vicious Gladiator's Kodohide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70597; -- Vicious Gladiator's Mail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70598; -- Vicious Gladiator's Mail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70599; -- Vicious Gladiator's Mail Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 260 WHERE `entry` = 70600; -- Vicious Gladiator's Mail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 226 WHERE `entry` = 70601; -- Vicious Gladiator's Mail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70608; -- Vicious Gladiator's Mooncloth Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 260 WHERE `entry` = 70609; -- Vicious Gladiator's Mooncloth Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70610; -- Vicious Gladiator's Mooncloth Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 226 WHERE `entry` = 70611; -- Vicious Gladiator's Mooncloth Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70612; -- Vicious Gladiator's Mooncloth Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70615; -- Vicious Gladiator's Ornamented Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70616; -- Vicious Gladiator's Ornamented Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 260 WHERE `entry` = 70617; -- Vicious Gladiator's Ornamented Headcover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70618; -- Vicious Gladiator's Ornamented Legplates
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 226 WHERE `entry` = 70619; -- Vicious Gladiator's Ornamented Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 122 WHERE `entry` = 70620; -- Vicious Gladiator's Pendant of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 122 WHERE `entry` = 70621; -- Vicious Gladiator's Pendant of Diffusion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 122 WHERE `entry` = 70622; -- Vicious Gladiator's Pendant of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70632; -- Vicious Gladiator's Ringmail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70633; -- Vicious Gladiator's Ringmail Gauntlets
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 260 WHERE `entry` = 70634; -- Vicious Gladiator's Ringmail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70635; -- Vicious Gladiator's Ringmail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 226 WHERE `entry` = 70636; -- Vicious Gladiator's Ringmail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70640; -- Vicious Gladiator's Sabatons of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70642; -- Vicious Gladiator's Sabatons of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70643; -- Vicious Gladiator's Satin Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70644; -- Vicious Gladiator's Satin Hood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 260 WHERE `entry` = 70645; -- Vicious Gladiator's Satin Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 226 WHERE `entry` = 70646; -- Vicious Gladiator's Satin Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70647; -- Vicious Gladiator's Satin Robe
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 226 WHERE `entry` = 70655; -- Vicious Gladiator's Silk Amice
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 260 WHERE `entry` = 70656; -- Vicious Gladiator's Silk Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70657; -- Vicious Gladiator's Silk Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70658; -- Vicious Gladiator's Silk Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70659; -- Vicious Gladiator's Silk Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70660; -- Vicious Gladiator's Treads of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70661; -- Vicious Gladiator's Treads of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70662; -- Vicious Gladiator's Treads of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70665; -- Vicious Gladiator's Waistguard of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70666; -- Vicious Gladiator's Waistguard of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 70671; -- Vicious Gladiator's Wyrmhide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70672; -- Vicious Gladiator's Wyrmhide Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 260 WHERE `entry` = 70673; -- Vicious Gladiator's Wyrmhide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 260 WHERE `entry` = 70674; -- Vicious Gladiator's Wyrmhide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 226 WHERE `entry` = 70675; -- Vicious Gladiator's Wyrmhide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 236 WHERE `entry` = 70985; -- Craterflame Spaulders
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 177 WHERE `entry` = 70986; -- Clawshaper Gauntlets
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 177 WHERE `entry` = 70987; -- Phoenix-Down Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 70988; -- Clutch of the Firemother
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 70989; -- Leggings of Billowing Fire
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 70990; -- Wings of Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71007; -- Grips of the Raging Giant
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71009; -- Lava Line Wristbands
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71010; -- Incendic Chestguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 127 WHERE `entry` = 71012; -- Heartstone of Rhyolith
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71022; -- Goblet of Anger
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71023; -- Coalwalker Sandals
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 71024; -- Crystal Prison Band
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 177 WHERE `entry` = 71026; -- Bracers of the Dread Hunter
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71027; -- Treads of Implicit Obedience
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71028; -- Legplates of Absolute Control
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 71038; -- Ward of the Red Widow
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71040; -- Cowl of the Clicking Menace
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 71041; -- Robes of Smoldering Devastation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71042; -- Thoracic Flame Kilt
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 236 WHERE `entry` = 71043; -- Spaulders of Manifold Eyes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71044; -- Cindersilk Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71091; -- Immolation Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71092; -- Immolation Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71093; -- Immolation Headguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71094; -- Immolation Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 236 WHERE `entry` = 71095; -- Immolation Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 177 WHERE `entry` = 71102; -- Obsidian Arborweave Handwraps
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 271 WHERE `entry` = 71103; -- Obsidian Arborweave Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 271 WHERE `entry` = 71104; -- Obsidian Arborweave Legwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71105; -- Obsidian Arborweave Tunic
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 236 WHERE `entry` = 71106; -- Obsidian Arborweave Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71107; -- Obsidian Arborweave Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 71108; -- Obsidian Arborweave Cover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71109; -- Obsidian Arborweave Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 71110; -- Obsidian Arborweave Vestment
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 236 WHERE `entry` = 71111; -- Obsidian Arborweave Shoulderwraps
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 177 WHERE `entry` = 71150; -- Scorchvine Wand
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71151; -- Trail of Embers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 71210; -- Crystalline Brimstone Ring
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 71211; -- Soothing Brimstone Circle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 71213; -- Amulet of Burning Brilliance
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 127 WHERE `entry` = 71214; -- Firemind Pendant
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 71217; -- Infernal Signet of the Avengers
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 127 WHERE `entry` = 71229; -- Flowing Flamewrath Cape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 71230; -- Rippling Flamewrath Drape
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 136 WHERE `entry` = 71237; -- Quicksilver Signet of the Avengers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71249; -- Firescar Sash
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71253; -- Belt of the Seven Seals
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71254; -- Firemend Cinch
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71258; -- Embereye Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71260; -- Bracers of Imperious Truths
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71262; -- Smolderskull Bindings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 177 WHERE `entry` = 71263; -- Bracers of Misting Ash
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 177 WHERE `entry` = 71265; -- Emberflame Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71266; -- Firesoul Wristguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71271; -- Handwraps of the Cleansing Flame
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 271 WHERE `entry` = 71272; -- Cowl of the Cleansing Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71273; -- Legwraps of the Cleansing Flame
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 271 WHERE `entry` = 71274; -- Robes of the Cleansing Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 236 WHERE `entry` = 71275; -- Mantle of the Cleansing Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71276; -- Gloves of the Cleansing Flame
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 71277; -- Hood of the Cleansing Flame
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 71278; -- Leggings of the Cleansing Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71279; -- Vestment of the Cleansing Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 236 WHERE `entry` = 71280; -- Shoulderwraps of the Cleansing Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71281; -- Balespider's Handwraps
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 71282; -- Balespider's Hood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 71283; -- Balespider's Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71284; -- Balespider's Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 236 WHERE `entry` = 71285; -- Balespider's Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71286; -- Firehawk Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 71287; -- Firehawk Hood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 71288; -- Firehawk Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71289; -- Firehawk Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 236 WHERE `entry` = 71290; -- Firehawk Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 71291; -- Erupting Volcanic Hauberk
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71292; -- Erupting Volcanic Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71293; -- Erupting Volcanic Headpiece
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 71294; -- Erupting Volcanic Kilt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 236 WHERE `entry` = 71295; -- Erupting Volcanic Shoulderwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71296; -- Erupting Volcanic Tunic
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71297; -- Erupting Volcanic Handwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71298; -- Erupting Volcanic Faceguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 271 WHERE `entry` = 71299; -- Erupting Volcanic Legwraps
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 236 WHERE `entry` = 71300; -- Erupting Volcanic Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71323; -- Molten Scream
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 71328; -- The Horseman's Signet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 118 WHERE `entry` = 71329; -- Wicked Witch's Ring
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 297 WHERE `entry` = 71336; -- Petrified Pickled Egg
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 271 WHERE `entry` = 71340; -- Gatekeeper's Embrace
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71341; -- Glowing Wing Bracers
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 271 WHERE `entry` = 71342; -- Casque of Flame
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 236 WHERE `entry` = 71343; -- Mantle of Closed Doors
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 177 WHERE `entry` = 71347; -- Stinger of the Flaming Scorpion
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 71348; -- Flowform Choker
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 71349; -- Firecat Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71350; -- Wristwraps of Arrogant Doom
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 71351; -- Treads of the Penitent Man
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 71356; -- Crown of Flame
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 183 WHERE `entry` = 71357; -- Majordomo's Chain of Office
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 71358; -- Fingers of Incineration
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 71389; -- Rippling Flamewrath Drape
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 136 WHERE `entry` = 71390; -- Flowing Flamewrath Cape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71393; -- Arcanofire Wrap
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71398; -- Waistguard of the Infernal Eye
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 291 WHERE `entry` = 71407; -- Robes of Smoldering Devastation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 71408; -- Ward of the Red Widow
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71410; -- Cindersilk Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71411; -- Cowl of the Clicking Menace
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71412; -- Thoracic Flame Kilt
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 253 WHERE `entry` = 71413; -- Spaulders of Manifold Eyes
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 136 WHERE `entry` = 71423; -- Heartstone of Rhyolith
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71424; -- Incendic Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71425; -- Lava Line Wristbands
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71426; -- Grips of the Raging Giant
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 136 WHERE `entry` = 71434; -- Wings of Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71435; -- Leggings of Billowing Fire
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 190 WHERE `entry` = 71436; -- Phoenix-Down Treads
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 190 WHERE `entry` = 71437; -- Clawshaper Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 253 WHERE `entry` = 71438; -- Craterflame Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71439; -- Clutch of the Firemother
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71447; -- Coalwalker Sandals
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71448; -- Goblet of Anger
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 136 WHERE `entry` = 71449; -- Crystal Prison Band
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71451; -- Treads of Implicit Obedience
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 190 WHERE `entry` = 71452; -- Bracers of the Dread Hunter
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71453; -- Legplates of Absolute Control
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 253 WHERE `entry` = 71461; -- Mantle of Closed Doors
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71462; -- Molten Scream
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71463; -- Glowing Wing Bracers
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 291 WHERE `entry` = 71464; -- Gatekeeper's Embrace
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 291 WHERE `entry` = 71465; -- Casque of Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71471; -- Wristwraps of Arrogant Doom
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 136 WHERE `entry` = 71472; -- Flowform Choker
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 190 WHERE `entry` = 71473; -- Stinger of the Flaming Scorpion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71474; -- Firecat Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71475; -- Treads of the Penitent Man
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 190 WHERE `entry` = 71491; -- Obsidian Arborweave Handwraps
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 291 WHERE `entry` = 71492; -- Obsidian Arborweave Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 291 WHERE `entry` = 71493; -- Obsidian Arborweave Legwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71494; -- Obsidian Arborweave Tunic
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 253 WHERE `entry` = 71495; -- Obsidian Arborweave Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71496; -- Obsidian Arborweave Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 291 WHERE `entry` = 71497; -- Obsidian Arborweave Cover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71498; -- Obsidian Arborweave Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 291 WHERE `entry` = 71499; -- Obsidian Arborweave Vestment
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 253 WHERE `entry` = 71500; -- Obsidian Arborweave Shoulderwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71507; -- Firehawk Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 291 WHERE `entry` = 71508; -- Firehawk Hood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 291 WHERE `entry` = 71509; -- Firehawk Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71510; -- Firehawk Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 253 WHERE `entry` = 71511; -- Firehawk Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71517; -- Immolation Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71518; -- Immolation Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71519; -- Immolation Headguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71520; -- Immolation Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 253 WHERE `entry` = 71521; -- Immolation Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71527; -- Handwraps of the Cleansing Flame
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 291 WHERE `entry` = 71528; -- Cowl of the Cleansing Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71529; -- Legwraps of the Cleansing Flame
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 291 WHERE `entry` = 71530; -- Robes of the Cleansing Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 253 WHERE `entry` = 71531; -- Mantle of the Cleansing Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71532; -- Gloves of the Cleansing Flame
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 291 WHERE `entry` = 71533; -- Hood of the Cleansing Flame
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 291 WHERE `entry` = 71534; -- Leggings of the Cleansing Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71535; -- Vestment of the Cleansing Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 253 WHERE `entry` = 71536; -- Shoulderwraps of the Cleansing Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71542; -- Erupting Volcanic Tunic
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71543; -- Erupting Volcanic Handwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71544; -- Erupting Volcanic Faceguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 291 WHERE `entry` = 71545; -- Erupting Volcanic Legwraps
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 253 WHERE `entry` = 71546; -- Erupting Volcanic Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 291 WHERE `entry` = 71552; -- Erupting Volcanic Hauberk
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71553; -- Erupting Volcanic Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71554; -- Erupting Volcanic Headpiece
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 291 WHERE `entry` = 71555; -- Erupting Volcanic Kilt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 253 WHERE `entry` = 71556; -- Erupting Volcanic Shoulderwraps
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 190 WHERE `entry` = 71571; -- Emberflame Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 71573; -- Amulet of Burning Brilliance
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 136 WHERE `entry` = 71574; -- Crystalline Brimstone Ring
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71575; -- Trail of Embers
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 136 WHERE `entry` = 71576; -- Firemind Pendant
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 71578; -- Soothing Brimstone Circle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 190 WHERE `entry` = 71579; -- Scorchvine Wand
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71581; -- Smolderskull Bindings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 190 WHERE `entry` = 71582; -- Bracers of Misting Ash
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71583; -- Bracers of Imperious Truths
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 190 WHERE `entry` = 71594; -- Balespider's Handwraps
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 291 WHERE `entry` = 71595; -- Balespider's Hood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 291 WHERE `entry` = 71596; -- Balespider's Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 291 WHERE `entry` = 71597; -- Balespider's Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 253 WHERE `entry` = 71598; -- Balespider's Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 71613; -- Majordomo's Chain of Office
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 71614; -- Fingers of Incineration
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 71616; -- Crown of Flame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 71980; -- Lavaquake Legwraps
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 301 WHERE `entry` = 71981; -- World Mender's Pants
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 71982; -- Pyrium Legplates of Purified Evil
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 71986; -- Leggings of Nature's Champion
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 301 WHERE `entry` = 71988; -- Deathscale Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 71989; -- Bracers of Unconquered Power
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 71990; -- Dreamwraps of the Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 71991; -- Soul Redeemer Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 71995; -- Bracers of Flowing Serenity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 71997; -- Thundering Deathscale Wristguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72313; -- Ruthless Gladiator's Cord of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72314; -- Ruthless Gladiator's Cord of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72315; -- Ruthless Gladiator's Cord of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72316; -- Ruthless Gladiator's Treads of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72317; -- Ruthless Gladiator's Treads of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72318; -- Ruthless Gladiator's Treads of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72319; -- Ruthless Gladiator's Cuffs of Accuracy
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 189 WHERE `entry` = 72320; -- Ruthless Gladiator's Cuffs of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72321; -- Ruthless Gladiator's Cuffs of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 136 WHERE `entry` = 72322; -- Ruthless Gladiator's Drape of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 72323; -- Ruthless Gladiator's Drape of Diffusion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 72324; -- Ruthless Gladiator's Drape of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 72325; -- Ruthless Gladiator's Pendant of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 72326; -- Ruthless Gladiator's Pendant of Diffusion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 72327; -- Ruthless Gladiator's Pendant of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 72328; -- Ruthless Gladiator's Relic of Dominance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 72329; -- Ruthless Gladiator's Band of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 72330; -- Ruthless Gladiator's Band of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 72331; -- Ruthless Gladiator's Band of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72342; -- Ruthless Gladiator's Belt of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72343; -- Ruthless Gladiator's Footguards of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72344; -- Ruthless Gladiator's Bindings of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72345; -- Ruthless Gladiator's Kodohide Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 289 WHERE `entry` = 72346; -- Ruthless Gladiator's Kodohide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72347; -- Ruthless Gladiator's Kodohide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72348; -- Ruthless Gladiator's Kodohide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 72349; -- Ruthless Gladiator's Kodohide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72350; -- Ruthless Gladiator's Belt of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72351; -- Ruthless Gladiator's Footguards of Alacrity
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 189 WHERE `entry` = 72352; -- Ruthless Gladiator's Bindings of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72353; -- Ruthless Gladiator's Wyrmhide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72354; -- Ruthless Gladiator's Wyrmhide Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 289 WHERE `entry` = 72355; -- Ruthless Gladiator's Wyrmhide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72356; -- Ruthless Gladiator's Wyrmhide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 72357; -- Ruthless Gladiator's Wyrmhide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 136 WHERE `entry` = 72358; -- Ruthless Gladiator's Relic of Salvation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72373; -- Ruthless Gladiator's Silk Handguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 289 WHERE `entry` = 72374; -- Ruthless Gladiator's Silk Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72375; -- Ruthless Gladiator's Silk Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72376; -- Ruthless Gladiator's Silk Robe
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 252 WHERE `entry` = 72377; -- Ruthless Gladiator's Silk Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72383; -- Ruthless Gladiator's Clasp of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72384; -- Ruthless Gladiator's Clasp of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72385; -- Ruthless Gladiator's Greaves of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72386; -- Ruthless Gladiator's Greaves of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 189 WHERE `entry` = 72387; -- Ruthless Gladiator's Bracers of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72388; -- Ruthless Gladiator's Bracers of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72389; -- Ruthless Gladiator's Ornamented Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72390; -- Ruthless Gladiator's Ornamented Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 289 WHERE `entry` = 72391; -- Ruthless Gladiator's Ornamented Headcover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72392; -- Ruthless Gladiator's Ornamented Legplates
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 72393; -- Ruthless Gladiator's Ornamented Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72400; -- Ruthless Gladiator's Mooncloth Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 289 WHERE `entry` = 72401; -- Ruthless Gladiator's Mooncloth Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72402; -- Ruthless Gladiator's Mooncloth Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72403; -- Ruthless Gladiator's Mooncloth Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 72404; -- Ruthless Gladiator's Mooncloth Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72405; -- Ruthless Gladiator's Satin Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72406; -- Ruthless Gladiator's Satin Hood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 289 WHERE `entry` = 72407; -- Ruthless Gladiator's Satin Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72408; -- Ruthless Gladiator's Satin Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 72409; -- Ruthless Gladiator's Satin Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72427; -- Ruthless Gladiator's Waistguard of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72428; -- Ruthless Gladiator's Sabatons of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72429; -- Ruthless Gladiator's Sabatons of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 189 WHERE `entry` = 72430; -- Ruthless Gladiator's Armbands of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72431; -- Ruthless Gladiator's Armbands of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72432; -- Ruthless Gladiator's Ringmail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72433; -- Ruthless Gladiator's Ringmail Gauntlets
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 289 WHERE `entry` = 72434; -- Ruthless Gladiator's Ringmail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72435; -- Ruthless Gladiator's Ringmail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 72436; -- Ruthless Gladiator's Ringmail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72442; -- Ruthless Gladiator's Waistguard of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72443; -- Ruthless Gladiator's Mail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72444; -- Ruthless Gladiator's Mail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72445; -- Ruthless Gladiator's Mail Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 289 WHERE `entry` = 72446; -- Ruthless Gladiator's Mail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 252 WHERE `entry` = 72447; -- Ruthless Gladiator's Mail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 72459; -- Ruthless Gladiator's Felweave Handguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 289 WHERE `entry` = 72460; -- Ruthless Gladiator's Felweave Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72461; -- Ruthless Gladiator's Felweave Trousers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 72462; -- Ruthless Gladiator's Felweave Raiment
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 252 WHERE `entry` = 72463; -- Ruthless Gladiator's Felweave Amice
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 177 WHERE `entry` = 72798; -- Cord of Lost Hope
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 72802; -- Time Traveler's Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 72806; -- Echoing Headguard
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 127 WHERE `entry` = 72809; -- Ward of Incantations
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 271 WHERE `entry` = 72813; -- Whisperwind Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 72816; -- Distortion Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 72817; -- Time Altered Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 72823; -- Timeway Headgear
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 236 WHERE `entry` = 72825; -- Mantle of Time
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 72826; -- Robes of Fate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 72829; -- Orb of the First Satyrs
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 72831; -- Horned Band
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 72836; -- Slippers of Wizardry
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 72839; -- Cowl of Highborne Sorcerers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 236 WHERE `entry` = 72840; -- Spaulders of Eternity
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 72841; -- Demonsbane Chestguard
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 271 WHERE `entry` = 72843; -- Helm of Power
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 177 WHERE `entry` = 72850; -- Surestride Boots
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 177 WHERE `entry` = 72851; -- Chillbane Belt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 177 WHERE `entry` = 72852; -- Archivist's Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 236 WHERE `entry` = 72856; -- Pauldrons of Midnight Whispers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 72857; -- Leggings of Blinding Speed
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 72858; -- Safeguard Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 236 WHERE `entry` = 72864; -- Pauldrons of Conviction
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 236 WHERE `entry` = 72865; -- Mantle of False Virtue
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 72871; -- Crescent Wand
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 72874; -- Boots of the Forked Road
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 72877; -- Chain of the Demon Hunter
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 177 WHERE `entry` = 72878; -- Demonic Skull
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 72879; -- Boots of the Treacherous Path
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 72882; -- Chronicler's Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 72883; -- Historian's Sash
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 72884; -- Writhing Wand
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 72888; -- Ring of the Loyal Companion
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 320 WHERE `entry` = 72898; -- Foul Gift of the Demon Lord
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 73417; -- Cataclysmic Gladiator's Baton of Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 151 WHERE `entry` = 73425; -- Cataclysmic Gladiator's Redoubt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 73431; -- Cataclysmic Gladiator's Touch of Defeat
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 73432; -- Cataclysmic Gladiator's Reprieve
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 151 WHERE `entry` = 73435; -- Cataclysmic Gladiator's Barrier
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 73436; -- Cataclysmic Gladiator's Endgame
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 73450; -- Cataclysmic Gladiator's Baton of Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 141 WHERE `entry` = 73458; -- Cataclysmic Gladiator's Redoubt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 73464; -- Cataclysmic Gladiator's Touch of Defeat
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 73465; -- Cataclysmic Gladiator's Reprieve
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 141 WHERE `entry` = 73468; -- Cataclysmic Gladiator's Barrier
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 73469; -- Cataclysmic Gladiator's Endgame
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 270 WHERE `entry` = 73483; -- Cataclysmic Gladiator's Felweave Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73484; -- Cataclysmic Gladiator's Felweave Raiment
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73485; -- Cataclysmic Gladiator's Felweave Trousers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73486; -- Cataclysmic Gladiator's Felweave Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73487; -- Cataclysmic Gladiator's Felweave Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73502; -- Cataclysmic Gladiator's Mail Spaulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73503; -- Cataclysmic Gladiator's Mail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73504; -- Cataclysmic Gladiator's Mail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73505; -- Cataclysmic Gladiator's Mail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73506; -- Cataclysmic Gladiator's Mail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73507; -- Cataclysmic Gladiator's Waistguard of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73513; -- Cataclysmic Gladiator's Ringmail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73514; -- Cataclysmic Gladiator's Ringmail Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73515; -- Cataclysmic Gladiator's Ringmail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73516; -- Cataclysmic Gladiator's Ringmail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73517; -- Cataclysmic Gladiator's Ringmail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73518; -- Cataclysmic Gladiator's Armbands of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 73519; -- Cataclysmic Gladiator's Armbands of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73520; -- Cataclysmic Gladiator's Sabatons of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73521; -- Cataclysmic Gladiator's Sabatons of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73522; -- Cataclysmic Gladiator's Waistguard of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73540; -- Cataclysmic Gladiator's Satin Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73541; -- Cataclysmic Gladiator's Satin Robe
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73542; -- Cataclysmic Gladiator's Satin Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73543; -- Cataclysmic Gladiator's Satin Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73544; -- Cataclysmic Gladiator's Satin Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73545; -- Cataclysmic Gladiator's Mooncloth Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73546; -- Cataclysmic Gladiator's Mooncloth Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73547; -- Cataclysmic Gladiator's Mooncloth Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73548; -- Cataclysmic Gladiator's Mooncloth Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73549; -- Cataclysmic Gladiator's Mooncloth Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73556; -- Cataclysmic Gladiator's Ornamented Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73557; -- Cataclysmic Gladiator's Ornamented Legplates
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73558; -- Cataclysmic Gladiator's Ornamented Headcover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73559; -- Cataclysmic Gladiator's Ornamented Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73560; -- Cataclysmic Gladiator's Ornamented Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73561; -- Cataclysmic Gladiator's Bracers of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 73562; -- Cataclysmic Gladiator's Bracers of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73563; -- Cataclysmic Gladiator's Greaves of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73564; -- Cataclysmic Gladiator's Greaves of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73565; -- Cataclysmic Gladiator's Clasp of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73566; -- Cataclysmic Gladiator's Clasp of Cruelty
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 270 WHERE `entry` = 73572; -- Cataclysmic Gladiator's Silk Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73573; -- Cataclysmic Gladiator's Silk Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73574; -- Cataclysmic Gladiator's Silk Trousers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73575; -- Cataclysmic Gladiator's Silk Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73576; -- Cataclysmic Gladiator's Silk Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 145 WHERE `entry` = 73594; -- Cataclysmic Gladiator's Relic of Salvation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73595; -- Cataclysmic Gladiator's Wyrmhide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73596; -- Cataclysmic Gladiator's Wyrmhide Robes
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73597; -- Cataclysmic Gladiator's Wyrmhide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73598; -- Cataclysmic Gladiator's Wyrmhide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73599; -- Cataclysmic Gladiator's Wyrmhide Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 73600; -- Cataclysmic Gladiator's Bindings of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73601; -- Cataclysmic Gladiator's Footguards of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73602; -- Cataclysmic Gladiator's Belt of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73603; -- Cataclysmic Gladiator's Kodohide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73604; -- Cataclysmic Gladiator's Kodohide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73605; -- Cataclysmic Gladiator's Kodohide Legguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73606; -- Cataclysmic Gladiator's Kodohide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73607; -- Cataclysmic Gladiator's Kodohide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73608; -- Cataclysmic Gladiator's Bindings of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73609; -- Cataclysmic Gladiator's Footguards of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73610; -- Cataclysmic Gladiator's Belt of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 145 WHERE `entry` = 73621; -- Cataclysmic Gladiator's Band of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 145 WHERE `entry` = 73622; -- Cataclysmic Gladiator's Band of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 145 WHERE `entry` = 73623; -- Cataclysmic Gladiator's Band of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 145 WHERE `entry` = 73624; -- Cataclysmic Gladiator's Relic of Dominance
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 145 WHERE `entry` = 73625; -- Cataclysmic Gladiator's Pendant of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 145 WHERE `entry` = 73626; -- Cataclysmic Gladiator's Pendant of Diffusion
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 145 WHERE `entry` = 73627; -- Cataclysmic Gladiator's Pendant of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 145 WHERE `entry` = 73628; -- Cataclysmic Gladiator's Drape of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 145 WHERE `entry` = 73629; -- Cataclysmic Gladiator's Drape of Diffusion
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 145 WHERE `entry` = 73630; -- Cataclysmic Gladiator's Drape of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73631; -- Cataclysmic Gladiator's Cuffs of Meditation
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 202 WHERE `entry` = 73632; -- Cataclysmic Gladiator's Cuffs of Prowess
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73633; -- Cataclysmic Gladiator's Cuffs of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73634; -- Cataclysmic Gladiator's Treads of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73635; -- Cataclysmic Gladiator's Treads of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73636; -- Cataclysmic Gladiator's Treads of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73637; -- Cataclysmic Gladiator's Cord of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73638; -- Cataclysmic Gladiator's Cord of Accuracy
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73639; -- Cataclysmic Gladiator's Cord of Cruelty
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 270 WHERE `entry` = 73656; -- Cataclysmic Gladiator's Felweave Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73657; -- Cataclysmic Gladiator's Felweave Raiment
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73658; -- Cataclysmic Gladiator's Felweave Trousers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73659; -- Cataclysmic Gladiator's Felweave Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73660; -- Cataclysmic Gladiator's Felweave Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73661; -- Cataclysmic Gladiator's Mail Spaulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73662; -- Cataclysmic Gladiator's Mail Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73663; -- Cataclysmic Gladiator's Mail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73664; -- Cataclysmic Gladiator's Mail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73665; -- Cataclysmic Gladiator's Mail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73671; -- Cataclysmic Gladiator's Ringmail Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73672; -- Cataclysmic Gladiator's Ringmail Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73673; -- Cataclysmic Gladiator's Ringmail Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73674; -- Cataclysmic Gladiator's Ringmail Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73675; -- Cataclysmic Gladiator's Ringmail Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73676; -- Cataclysmic Gladiator's Sabatons of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73677; -- Cataclysmic Gladiator's Sabatons of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73685; -- Cataclysmic Gladiator's Satin Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73686; -- Cataclysmic Gladiator's Satin Robe
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73687; -- Cataclysmic Gladiator's Satin Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73688; -- Cataclysmic Gladiator's Satin Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73689; -- Cataclysmic Gladiator's Satin Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73690; -- Cataclysmic Gladiator's Mooncloth Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73691; -- Cataclysmic Gladiator's Mooncloth Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73692; -- Cataclysmic Gladiator's Mooncloth Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73693; -- Cataclysmic Gladiator's Mooncloth Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73694; -- Cataclysmic Gladiator's Mooncloth Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73697; -- Cataclysmic Gladiator's Ornamented Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73698; -- Cataclysmic Gladiator's Ornamented Legplates
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73699; -- Cataclysmic Gladiator's Ornamented Headcover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73700; -- Cataclysmic Gladiator's Ornamented Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73701; -- Cataclysmic Gladiator's Ornamented Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73702; -- Cataclysmic Gladiator's Greaves of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73703; -- Cataclysmic Gladiator's Greaves of Alacrity
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 270 WHERE `entry` = 73709; -- Cataclysmic Gladiator's Silk Amice
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73710; -- Cataclysmic Gladiator's Silk Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73711; -- Cataclysmic Gladiator's Silk Trousers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73712; -- Cataclysmic Gladiator's Silk Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73713; -- Cataclysmic Gladiator's Silk Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73721; -- Cataclysmic Gladiator's Wyrmhide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73722; -- Cataclysmic Gladiator's Wyrmhide Robes
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73723; -- Cataclysmic Gladiator's Wyrmhide Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73724; -- Cataclysmic Gladiator's Wyrmhide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73725; -- Cataclysmic Gladiator's Wyrmhide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73726; -- Cataclysmic Gladiator's Footguards of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 73727; -- Cataclysmic Gladiator's Kodohide Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73728; -- Cataclysmic Gladiator's Kodohide Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 310 WHERE `entry` = 73729; -- Cataclysmic Gladiator's Kodohide Legguards
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 310 WHERE `entry` = 73730; -- Cataclysmic Gladiator's Kodohide Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73731; -- Cataclysmic Gladiator's Kodohide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73732; -- Cataclysmic Gladiator's Footguards of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73743; -- Cataclysmic Gladiator's Treads of Meditation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73744; -- Cataclysmic Gladiator's Treads of Alacrity
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 73745; -- Cataclysmic Gladiator's Treads of Cruelty
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 75061; -- Vicious Charscale Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 75062; -- Vicious Fireweave Cowl
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 153 WHERE `entry` = 75063; -- Vicious Fireweave Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 75064; -- Vicious Embersilk Shoulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 110 WHERE `entry` = 75065; -- Vicious Embersilk Cape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 110 WHERE `entry` = 75068; -- Vicious Amberjewel Band
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75070; -- Vicious Embersilk Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 234 WHERE `entry` = 75072; -- Vicious Embersilk Pants
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 75073; -- Vicious Embersilk Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 110 WHERE `entry` = 75075; -- Vicious Amberjewel Pendant
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 75080; -- Vicious Wyrmhide Legs
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 75082; -- Vicious Fireweave Pants
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75083; -- Vicious Charscale Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 75084; -- Vicious Charscale Chest
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75085; -- Vicious Charscale Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75086; -- Vicious Fireweave Belt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 153 WHERE `entry` = 75087; -- Vicious Fireweave Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 75088; -- Vicious Fireweave Robe
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 153 WHERE `entry` = 75089; -- Vicious Fireweave Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 75090; -- Vicious Charscale Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 75091; -- Vicious Fireweave Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75092; -- Vicious Charscale Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 75093; -- Vicious Embersilk Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75094; -- Vicious Charscale Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75095; -- Vicious Embersilk Boots
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 153 WHERE `entry` = 75096; -- Vicious Embersilk Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 75097; -- Vicious Charscale Legs
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75098; -- Vicious Embersilk Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 75099; -- Vicious Wyrmhide Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75101; -- Vicious Wyrmhide Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75106; -- Vicious Wyrmhide Bracers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 234 WHERE `entry` = 75107; -- Vicious Wyrmhide Chest
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75109; -- Vicious Wyrmhide Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 75111; -- Vicious Wyrmhide Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 153 WHERE `entry` = 75117; -- Vicious Wyrmhide Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75118; -- Vicious Ornate Pyrium Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75121; -- Vicious Ornate Pyrium Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 153 WHERE `entry` = 75125; -- Vicious Ornate Pyrium Bracers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 234 WHERE `entry` = 75128; -- Vicious Ornate Pyrium Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 75129; -- Vicious Ornate Pyrium Helm
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 153 WHERE `entry` = 75132; -- Vicious Ornate Pyrium Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 234 WHERE `entry` = 75133; -- Vicious Ornate Pyrium Legguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 204 WHERE `entry` = 75134; -- Vicious Ornate Pyrium Shoulders
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 177 WHERE `entry` = 76150; -- Evergreen Wristbands
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 127 WHERE `entry` = 76151; -- Cloak of Subtle Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 76152; -- Cowl of Destiny
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 76153; -- Signet of the Twilight Prophet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 76154; -- Breastplate of Despair
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 76157; -- Waterworn Handguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 76158; -- Courtier's Slippers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 127 WHERE `entry` = 76160; -- Drapes of the Dragonshrine
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 177 WHERE `entry` = 76161; -- Gauntlets of the Twilight Hour
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 76212; -- Time Lord's Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 76213; -- Time Lord's Hood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 301 WHERE `entry` = 76214; -- Time Lord's Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 76215; -- Time Lord's Robes
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 261 WHERE `entry` = 76216; -- Time Lord's Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 261 WHERE `entry` = 76339; -- Mantle of the Faceless Shroud
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 76340; -- Robes of the Faceless Shroud
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 301 WHERE `entry` = 76341; -- Leggings of the Faceless Shroud
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 76342; -- Hood of the Faceless Shroud
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 76343; -- Gloves of the Faceless Shroud
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 261 WHERE `entry` = 76344; -- Mantle of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 76345; -- Robes of Dying Light
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 301 WHERE `entry` = 76346; -- Leggings of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 76347; -- Hood of Dying Light
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 196 WHERE `entry` = 76348; -- Gloves of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 76357; -- Handwraps of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 76358; -- Cowl of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 76359; -- Legwraps of Dying Light
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 301 WHERE `entry` = 76360; -- Robes of Dying Light
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 261 WHERE `entry` = 76361; -- Mantle of Dying Light
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 196 WHERE `entry` = 76749; -- Deep Earth Handwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 76750; -- Deep Earth Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 301 WHERE `entry` = 76751; -- Deep Earth Legwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 76752; -- Deep Earth Robes
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 261 WHERE `entry` = 76753; -- Deep Earth Mantle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 301 WHERE `entry` = 76756; -- Spiritwalker's Tunic
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 76757; -- Spiritwalker's Handwraps
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 301 WHERE `entry` = 76758; -- Spiritwalker's Faceguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 76759; -- Spiritwalker's Legwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 76760; -- Spiritwalker's Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 76765; -- Breastplate of Radiant Glory
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 76766; -- Gloves of Radiant Glory
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 301 WHERE `entry` = 76767; -- Headguard of Radiant Glory
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 301 WHERE `entry` = 76768; -- Greaves of Radiant Glory
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 76769; -- Mantle of Radiant Glory
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 77018; -- Deep Earth Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 77019; -- Deep Earth Cover
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 301 WHERE `entry` = 77020; -- Deep Earth Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 301 WHERE `entry` = 77021; -- Deep Earth Vestment
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 77022; -- Deep Earth Shoulderwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 77035; -- Spiritwalker's Shoulderwraps
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 301 WHERE `entry` = 77036; -- Spiritwalker's Kilt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 301 WHERE `entry` = 77037; -- Spiritwalker's Headpiece
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 77038; -- Spiritwalker's Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 77039; -- Spiritwalker's Hauberk
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77078; -- Scintillating Rods
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 77079; -- Hungermouth Wand
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 141 WHERE `entry` = 77088; -- Opal of the Secret Order
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 141 WHERE `entry` = 77089; -- Threadlinked Chain
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 141 WHERE `entry` = 77096; -- Woundlicker Cover
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 141 WHERE `entry` = 77098; -- Nanoprecise Cape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 141 WHERE `entry` = 77108; -- Seal of the Grand Architect
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 141 WHERE `entry` = 77109; -- Band of Reconstruction
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 77121; -- Lightwarper Vestments
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 77122; -- Robes of Searing Shadow
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 77123; -- Shining Carapace of Glory
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 77125; -- Ghostworld Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 77127; -- Decaying Herbalist's Robes
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 301 WHERE `entry` = 77146; -- Soulgaze Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 77147; -- Hood of Hidden Flesh
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 301 WHERE `entry` = 77149; -- Helmet of Perpetual Rebirth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 77151; -- Wolfdream Circlet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 77153; -- Glowing Wings of Hope
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 196 WHERE `entry` = 77157; -- The Hands of Gilly
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77159; -- Clockwinder's Immaculate Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77160; -- Fungus-Born Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77163; -- Gloves of Ghostly Dreams
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 196 WHERE `entry` = 77164; -- Gleaming Grips of Mending
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77169; -- Silver Sabatons of Fury
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77172; -- Boots of Fungoid Growth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77174; -- Sabatons of the Graceful Spirit
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77176; -- Kavan's Forsaken Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77177; -- Splinterfoot Sandals
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 77179; -- Tentacular Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77181; -- Belt of Universal Curing
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 196 WHERE `entry` = 77183; -- Girdle of Shamanic Fury
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 196 WHERE `entry` = 77184; -- Blinding Girdle of Truth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77187; -- Vestal's Irrepressible Girdle
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 367 WHERE `entry` = 77199; -- Heart of Unliving
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 355 WHERE `entry` = 77203; -- Insignia of the Corrupted Mind
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 355 WHERE `entry` = 77204; -- Seal of the Seven Signs
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 355 WHERE `entry` = 77208; -- Cunning of the Cruel
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 355 WHERE `entry` = 77209; -- Windward Heart
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 77216; -- Finger of Zon'ozz
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 141 WHERE `entry` = 77227; -- Timepiece of the Bronze Flight
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 141 WHERE `entry` = 77228; -- Infinite Loop
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 141 WHERE `entry` = 77229; -- Signet of Suturing
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77234; -- Janglespur Jackboots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 77235; -- Gauntlets of the Golden Thorn
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 77237; -- Belt of Shattered Elementium
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 261 WHERE `entry` = 77242; -- Imperfect Specimens 27 and 28
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77243; -- Treads of Sordid Screams
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77244; -- Dragonfracture Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77245; -- Ledger of Revolting Rituals
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 196 WHERE `entry` = 77248; -- Girdle of the Grotesque
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 77249; -- Bracers of the Banished
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 196 WHERE `entry` = 77252; -- Mindstrainer Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77253; -- Heartblood Wristplates
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77255; -- Cord of the Slain Champion
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 196 WHERE `entry` = 77257; -- Grotesquely Writhing Bracers
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 196 WHERE `entry` = 77261; -- Mycosynth Wristguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 141 WHERE `entry` = 77262; -- Petrified Fungal Heart
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 301 WHERE `entry` = 77263; -- Robe of Glowing Stone
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77265; -- Pillarfoot Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77266; -- Girdle of Shattered Stone
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 261 WHERE `entry` = 77267; -- Mosswrought Shoulderguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 196 WHERE `entry` = 77316; -- Flashing Bracers of Warmth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77319; -- Bracers of the Spectral Wolf
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77320; -- Luminescent Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 77323; -- Bracers of the Black Dream
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 77324; -- Chronoboost Bracers
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 77938; -- Dragonfire Orb
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 331 WHERE `entry` = 77969; -- Seal of the Seven Signs
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 331 WHERE `entry` = 77971; -- Insignia of the Corrupted Mind
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 342 WHERE `entry` = 77976; -- Heart of Unliving
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 331 WHERE `entry` = 77980; -- Cunning of the Cruel
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 331 WHERE `entry` = 77981; -- Windward Heart
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 381 WHERE `entry` = 77989; -- Seal of the Seven Signs
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 381 WHERE `entry` = 77991; -- Insignia of the Corrupted Mind
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 392 WHERE `entry` = 77996; -- Heart of Unliving
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 381 WHERE `entry` = 78000; -- Cunning of the Cruel
UPDATE `item_template` SET `stat_type2` = 45, `stat_value2` = 381 WHERE `entry` = 78001; -- Windward Heart
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 141 WHERE `entry` = 78012; -- Ring of the Riven
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 202 WHERE `entry` = 78357; -- Gloves of Liquid Smoke
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78361; -- Pillarfoot Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 151 WHERE `entry` = 78364; -- Petrified Fungal Heart
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78365; -- Robe of Glowing Stone
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78366; -- Mosswrought Shoulderguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78370; -- Girdle of Shattered Stone
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 210 WHERE `entry` = 78372; -- Mycosynth Wristguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78380; -- Robe of Glowing Stone
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 78381; -- Mosswrought Shoulderguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 78382; -- Petrified Fungal Heart
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 183 WHERE `entry` = 78384; -- Mycosynth Wristguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78385; -- Girdle of Shattered Stone
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78386; -- Pillarfoot Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78391; -- Cord of the Slain Champion
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 210 WHERE `entry` = 78392; -- Finger of Zon'ozz
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 210 WHERE `entry` = 78393; -- Grotesquely Writhing Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78398; -- Cord of the Slain Champion
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 183 WHERE `entry` = 78399; -- Finger of Zon'ozz
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 183 WHERE `entry` = 78400; -- Grotesquely Writhing Bracers
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 210 WHERE `entry` = 78405; -- Mindstrainer Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78406; -- Heartblood Wristplates
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 183 WHERE `entry` = 78411; -- Mindstrainer Treads
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78412; -- Heartblood Wristplates
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 210 WHERE `entry` = 78417; -- Bracers of the Banished
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 151 WHERE `entry` = 78419; -- Ring of the Riven
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 210 WHERE `entry` = 78420; -- Girdle of the Grotesque
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 183 WHERE `entry` = 78425; -- Bracers of the Banished
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 131 WHERE `entry` = 78427; -- Ring of the Riven
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 183 WHERE `entry` = 78428; -- Girdle of the Grotesque
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78433; -- Ledger of Revolting Rituals
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78434; -- Treads of Sordid Screams
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 78435; -- Imperfect Specimens 27 and 28
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78436; -- Dragonfracture Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78441; -- Ledger of Revolting Rituals
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78442; -- Treads of Sordid Screams
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 244 WHERE `entry` = 78443; -- Imperfect Specimens 27 and 28
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78444; -- Dragonfracture Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78449; -- Janglespur Jackboots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 151 WHERE `entry` = 78450; -- Timepiece of the Bronze Flight
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78457; -- Janglespur Jackboots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 78458; -- Timepiece of the Bronze Flight
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 217 WHERE `entry` = 78461; -- Gloves of Liquid Smoke
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 217 WHERE `entry` = 78463; -- Belt of Shattered Elementium
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 217 WHERE `entry` = 78464; -- Gauntlets of the Golden Thorn
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 78466; -- Gloves of Liquid Smoke
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 78468; -- Belt of Shattered Elementium
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 189 WHERE `entry` = 78469; -- Gauntlets of the Golden Thorn
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 151 WHERE `entry` = 78490; -- Infinite Loop
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 151 WHERE `entry` = 78491; -- Signet of Suturing
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 78495; -- Infinite Loop
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 78496; -- Signet of Suturing
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78502; -- Ghostworld Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78503; -- Shining Carapace of Glory
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78505; -- Decaying Herbalist's Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 151 WHERE `entry` = 78508; -- Woundlicker Cover
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 151 WHERE `entry` = 78510; -- Nanoprecise Cape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78513; -- Sabatons of the Graceful Spirit
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78514; -- Silver Sabatons of Fury
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78517; -- Boots of Fungoid Growth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 151 WHERE `entry` = 78522; -- Seal of the Grand Architect
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 151 WHERE `entry` = 78523; -- Band of Reconstruction
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78528; -- Gloves of Ghostly Dreams
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 210 WHERE `entry` = 78529; -- Gleaming Grips of Mending
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78531; -- Fungus-Born Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78532; -- Clockwinder's Immaculate Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 210 WHERE `entry` = 78533; -- The Hands of Gilly
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78537; -- Wolfdream Circlet
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78538; -- Glowing Wings of Hope
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 322 WHERE `entry` = 78540; -- Helmet of Perpetual Rebirth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78541; -- Hood of Hidden Flesh
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 322 WHERE `entry` = 78542; -- Soulgaze Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 151 WHERE `entry` = 78545; -- Threadlinked Chain
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 151 WHERE `entry` = 78547; -- Opal of the Secret Order
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78555; -- Robes of Searing Shadow
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78556; -- Lightwarper Vestments
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 210 WHERE `entry` = 78562; -- Girdle of Shamanic Fury
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 210 WHERE `entry` = 78563; -- Blinding Girdle of Truth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78566; -- Belt of Universal Curing
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 210 WHERE `entry` = 78567; -- Embrace of the Great Dark Beyond
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78572; -- Bracers of the Spectral Wolf
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 210 WHERE `entry` = 78573; -- Flashing Bracers of Warmth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78575; -- Luminescent Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78578; -- Shining Carapace of Glory
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78582; -- Decaying Herbalist's Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 78585; -- Woundlicker Cover
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 131 WHERE `entry` = 78588; -- Nanoprecise Cape
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78592; -- Boots of Fungoid Growth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78593; -- Silver Sabatons of Fury
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78595; -- Headshrinker's Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 78600; -- Seal of the Grand Architect
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 131 WHERE `entry` = 78601; -- Band of Reconstruction
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78604; -- Fungus-Born Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 183 WHERE `entry` = 78607; -- The Hands of Gilly
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78608; -- Clockwinder's Immaculate Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78611; -- Headshrinker's Grips
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 183 WHERE `entry` = 78612; -- Gleaming Grips of Mending
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78613; -- Headshrinker's Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78616; -- Faceless Follower's Guise
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 280 WHERE `entry` = 78618; -- Helmet of Perpetual Rebirth
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 280 WHERE `entry` = 78620; -- Soulgaze Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78621; -- Glowing Wings of Hope
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 78624; -- Opal of the Secret Order
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 131 WHERE `entry` = 78626; -- Threadlinked Chain
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78634; -- Faceless Follower's Vestments
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78635; -- Lightwarper Vestments
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 135 WHERE `entry` = 78639; -- Faceless Follower's Waistcord
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78641; -- Belt of Universal Curing
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 183 WHERE `entry` = 78643; -- Belt of Shattered Elementium
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 183 WHERE `entry` = 78644; -- Blinding Girdle of Truth
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 183 WHERE `entry` = 78648; -- Flashing Bracers of Warmth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78651; -- Grotesquely Writhing Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78652; -- Luminescent Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78660; -- Deep Earth Robes
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 322 WHERE `entry` = 78662; -- Deep Earth Vestment
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 210 WHERE `entry` = 78666; -- Spiritwalker's Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 210 WHERE `entry` = 78671; -- Time Lord's Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78672; -- Spiritwalker's Handwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78673; -- Gloves of Radiant Glory
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 210 WHERE `entry` = 78676; -- Deep Earth Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 210 WHERE `entry` = 78680; -- Deep Earth Handwraps
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 210 WHERE `entry` = 78681; -- Gloves of the Faceless Shroud
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 210 WHERE `entry` = 78682; -- Gloves of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 210 WHERE `entry` = 78683; -- Handwraps of Dying Light
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 322 WHERE `entry` = 78685; -- Spiritwalker's Headpiece
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78690; -- Deep Earth Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 322 WHERE `entry` = 78691; -- Spiritwalker's Faceguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 322 WHERE `entry` = 78692; -- Headguard of Radiant Glory
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78696; -- Deep Earth Cover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78700; -- Cowl of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78701; -- Time Lord's Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78702; -- Hood of the Faceless Shroud
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78703; -- Hood of Dying Light
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 322 WHERE `entry` = 78710; -- Deep Earth Legwraps
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 322 WHERE `entry` = 78711; -- Spiritwalker's Kilt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 322 WHERE `entry` = 78714; -- Deep Earth Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 322 WHERE `entry` = 78717; -- Greaves of Radiant Glory
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78718; -- Spiritwalker's Legwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78719; -- Legwraps of Dying Light
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 322 WHERE `entry` = 78720; -- Time Lord's Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 322 WHERE `entry` = 78721; -- Leggings of the Faceless Shroud
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 322 WHERE `entry` = 78722; -- Leggings of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78723; -- Spiritwalker's Hauberk
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 322 WHERE `entry` = 78725; -- Spiritwalker's Tunic
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78726; -- Breastplate of Radiant Glory
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 322 WHERE `entry` = 78728; -- Robes of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78729; -- Time Lord's Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78730; -- Robes of the Faceless Shroud
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 322 WHERE `entry` = 78731; -- Robes of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78739; -- Spiritwalker's Mantle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 280 WHERE `entry` = 78740; -- Deep Earth Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78741; -- Spiritwalker's Shoulderwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78744; -- Deep Earth Shoulderwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78746; -- Mantle of Radiant Glory
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 280 WHERE `entry` = 78747; -- Mantle of Dying Light
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 78748; -- Time Lord's Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 78749; -- Mantle of the Faceless Shroud
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 78750; -- Mantle of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78755; -- Deep Earth Robes
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 280 WHERE `entry` = 78757; -- Deep Earth Vestment
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 183 WHERE `entry` = 78761; -- Spiritwalker's Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 183 WHERE `entry` = 78766; -- Time Lord's Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78767; -- Spiritwalker's Handwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78768; -- Gloves of Radiant Glory
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 183 WHERE `entry` = 78771; -- Deep Earth Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 183 WHERE `entry` = 78775; -- Deep Earth Handwraps
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 183 WHERE `entry` = 78776; -- Gloves of the Faceless Shroud
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 183 WHERE `entry` = 78777; -- Gloves of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 183 WHERE `entry` = 78778; -- Handwraps of Dying Light
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 78780; -- Spiritwalker's Headpiece
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78785; -- Deep Earth Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 280 WHERE `entry` = 78786; -- Spiritwalker's Faceguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 280 WHERE `entry` = 78787; -- Headguard of Radiant Glory
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78791; -- Deep Earth Cover
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78795; -- Cowl of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78796; -- Time Lord's Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78797; -- Hood of the Faceless Shroud
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78798; -- Hood of Dying Light
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 280 WHERE `entry` = 78805; -- Deep Earth Legwraps
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 280 WHERE `entry` = 78806; -- Spiritwalker's Kilt
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 78809; -- Deep Earth Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 280 WHERE `entry` = 78812; -- Greaves of Radiant Glory
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78813; -- Spiritwalker's Legwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78814; -- Legwraps of Dying Light
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 78815; -- Time Lord's Leggings
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 78816; -- Leggings of the Faceless Shroud
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 280 WHERE `entry` = 78817; -- Leggings of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78818; -- Spiritwalker's Hauberk
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 280 WHERE `entry` = 78820; -- Spiritwalker's Tunic
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78821; -- Breastplate of Radiant Glory
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 280 WHERE `entry` = 78823; -- Robes of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78824; -- Time Lord's Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78825; -- Robes of the Faceless Shroud
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 280 WHERE `entry` = 78826; -- Robes of Dying Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 78834; -- Spiritwalker's Mantle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 244 WHERE `entry` = 78835; -- Deep Earth Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 78836; -- Spiritwalker's Shoulderwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 78839; -- Deep Earth Shoulderwraps
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 244 WHERE `entry` = 78841; -- Mantle of Radiant Glory
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 244 WHERE `entry` = 78842; -- Mantle of Dying Light
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 244 WHERE `entry` = 78843; -- Time Lord's Mantle
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 244 WHERE `entry` = 78844; -- Mantle of the Faceless Shroud
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 244 WHERE `entry` = 78845; -- Mantle of Dying Light
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 196 WHERE `entry` = 78879; -- Sash of Relentless Truth
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 78884; -- Girdle of Fungal Dreams
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 78886; -- Belt of Ghostly Graces
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 196 WHERE `entry` = 78887; -- Girdle of Soulful Mending
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 82398; -- Windwool Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 155 WHERE `entry` = 82400; -- Windwool Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 155 WHERE `entry` = 82402; -- Windwool Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 82404; -- Windwool Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 219 WHERE `entry` = 82912; -- Lightsteel Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 155 WHERE `entry` = 82914; -- Lightsteel Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 238 WHERE `entry` = 82915; -- Lightsteel Legplates
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 155 WHERE `entry` = 82916; -- Lightsteel Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 155 WHERE `entry` = 82917; -- Lightsteel Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 155 WHERE `entry` = 82918; -- Lightsteel Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 208 WHERE `entry` = 82940; -- Masterwork Lightsteel Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 122 WHERE `entry` = 82961; -- Lightsteel Shield
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 111 WHERE `entry` = 83794; -- Shadowfire Necklace
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 161 WHERE `entry` = 85841; -- Stormscale Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 164 WHERE `entry` = 85842; -- Stormscale Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 155 WHERE `entry` = 85843; -- Stormscale Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 170 WHERE `entry` = 85845; -- Stormscale Gloves
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 190 WHERE `entry` = 92726; -- Bipsi's Gloves
