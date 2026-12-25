-- Crafted items of level 131-229: spell power. 362 pieces with intellect get what a drop of the same slot and item level has; 44 necks and rings without a main stat get intellect and spell power, or agility and attack power.
-- Why: 3.3.5 gives no spell power for intellect, and these pieces had only intellect. Nothing they have is taken away. The 19 crafted staves, wands and one-handed weapons for casters have it already.
-- For the database acore_world. Can be run again. Effect at the next restart; players clear the client folder Cache/WDB. Undo: 2026_12_24_02_crafted_spell_power_undo.sql

UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 77533; -- Lightweight Retinal Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 77535; -- Camouflage Retinal Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 77537; -- Energized Retinal Armor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 77538; -- Specialized Retinal Armor
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 239 WHERE `entry` = 79333; -- Inscribed Fan
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 354 WHERE `entry` = 79334; -- Inscribed Jade Fan
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 354 WHERE `entry` = 79335; -- Inscribed Red Fan
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 82397; -- Windwool Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 82399; -- Windwool Tunic
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 270 WHERE `entry` = 82401; -- Windwool Pants
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 176 WHERE `entry` = 82403; -- Windwool Boots
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 543 WHERE `entry` = 82437; -- Spelltwister's Grand Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 354 WHERE `entry` = 82438; -- Spelltwister's Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 82439; -- Robes of Creation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 354 WHERE `entry` = 82440; -- Gloves of Creation
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 277 WHERE `entry` = 82911; -- Lightsteel Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 277 WHERE `entry` = 82913; -- Lightsteel Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 407 WHERE `entry` = 82935; -- Masterwork Lightsteel Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 318 WHERE `entry` = 82936; -- Masterwork Lightsteel Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 407 WHERE `entry` = 82937; -- Masterwork Lightsteel Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 221 WHERE `entry` = 82938; -- Masterwork Lightsteel Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 338 WHERE `entry` = 82939; -- Masterwork Lightsteel Legplates
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 221 WHERE `entry` = 82941; -- Masterwork Lightsteel Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 221 WHERE `entry` = 82942; -- Masterwork Lightsteel Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 191 WHERE `entry` = 82968; -- Masterwork Lightsteel Shield
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 82977; -- Living Steel Breastplate
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 354 WHERE `entry` = 82978; -- Living Steel Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 191 WHERE `entry` = 83800; -- Lionsfall Ring
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 191 WHERE `entry` = 83801; -- Band of Blood
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 191 WHERE `entry` = 83805; -- Skymage Circle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 191 WHERE `entry` = 83806; -- Tiger Opal Pendant
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 354 WHERE `entry` = 85821; -- Fists of Lightning
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 354 WHERE `entry` = 85825; -- Lifekeeper's Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 85826; -- Lifekeeper's Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 354 WHERE `entry` = 85827; -- Liferuned Leather Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 85829; -- Nightfire Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 85840; -- Stormbreaker Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 289 WHERE `entry` = 85844; -- Stormscale Chestguard
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 277 WHERE `entry` = 85846; -- Stormscale Helm
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 300 WHERE `entry` = 85847; -- Stormscale Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 235 WHERE `entry` = 85848; -- Stormscale Shoulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 354 WHERE `entry` = 85849; -- Wildblood Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 85850; -- Wildblood Vest
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 86311; -- Robe of Eternal Rule
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 86312; -- Legacy of the Emperor
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 354 WHERE `entry` = 86313; -- Imperial Silk Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 354 WHERE `entry` = 86314; -- Touch of the Light
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 543 WHERE `entry` = 87403; -- Chestplate of Limitless Faith
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 354 WHERE `entry` = 87404; -- Gauntlets of Unbound Devotion
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 271 WHERE `entry` = 108062; -- Draenic Steel Bulwark
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 321 WHERE `entry` = 108158; -- Hardened Draenic Steel Bulwark
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 321 WHERE `entry` = 108242; -- Peerless Draenic Steel Bulwark
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 684 WHERE `entry` = 109171; -- Night-Vision Mechshades
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 684 WHERE `entry` = 109172; -- Plasma Mechshades
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 684 WHERE `entry` = 109173; -- Cybergenetic Mechshades
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 684 WHERE `entry` = 109174; -- Razorguard Mechshades
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 321 WHERE `entry` = 112317; -- Winged Hourglass
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 321 WHERE `entry` = 112320; -- Sandman's Pouch
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 377 WHERE `entry` = 113270; -- Shadowtome
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 684 WHERE `entry` = 114230; -- Truesteel Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 595 WHERE `entry` = 114231; -- Truesteel Pauldrons
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 684 WHERE `entry` = 114232; -- Truesteel Breastplate
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 446 WHERE `entry` = 114233; -- Truesteel Waistguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 684 WHERE `entry` = 114234; -- Truesteel Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 446 WHERE `entry` = 114235; -- Truesteel Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 446 WHERE `entry` = 114236; -- Truesteel Armguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 446 WHERE `entry` = 114237; -- Truesteel Gauntlets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 595 WHERE `entry` = 114809; -- Hexweave Mantle
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 684 WHERE `entry` = 114810; -- Hexweave Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 684 WHERE `entry` = 114811; -- Hexweave Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 446 WHERE `entry` = 114812; -- Hexweave Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 684 WHERE `entry` = 114813; -- Hexweave Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 446 WHERE `entry` = 114814; -- Hexweave Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 446 WHERE `entry` = 114815; -- Hexweave Slippers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 446 WHERE `entry` = 114816; -- Hexweave Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 321 WHERE `entry` = 114819; -- Brilliant Hexweave Cloak
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 577 WHERE `entry` = 114828; -- Sumptuous Cowl
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 577 WHERE `entry` = 114829; -- Sumptuous Robes
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 577 WHERE `entry` = 114831; -- Sumptuous Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 321 WHERE `entry` = 115798; -- Whispering Taladite Ring
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 321 WHERE `entry` = 115801; -- Whispering Taladite Pendant
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 115989; -- Whispering Iron Band
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 115992; -- Whispering Iron Choker
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 271 WHERE `entry` = 115995; -- Whispering Blackrock Band
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 577 WHERE `entry` = 116164; -- Journeying Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 577 WHERE `entry` = 116165; -- Journeying Robes
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 577 WHERE `entry` = 116166; -- Journeying Slacks
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 577 WHERE `entry` = 116167; -- Traveling Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 577 WHERE `entry` = 116168; -- Traveling Tunic
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 577 WHERE `entry` = 116169; -- Traveling Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 321 WHERE `entry` = 116175; -- Brilliant Burnished Cloak
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 595 WHERE `entry` = 116176; -- Supple Shoulderguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 684 WHERE `entry` = 116177; -- Supple Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 684 WHERE `entry` = 116178; -- Supple Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 446 WHERE `entry` = 116179; -- Supple Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 684 WHERE `entry` = 116180; -- Supple Vest
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 446 WHERE `entry` = 116181; -- Supple Bracers
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 446 WHERE `entry` = 116182; -- Supple Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 446 WHERE `entry` = 116183; -- Supple Waistguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 595 WHERE `entry` = 116187; -- Wayfaring Shoulderguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 684 WHERE `entry` = 116188; -- Wayfaring Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 684 WHERE `entry` = 116189; -- Wayfaring Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 446 WHERE `entry` = 116190; -- Wayfaring Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 684 WHERE `entry` = 116191; -- Wayfaring Tunic
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 446 WHERE `entry` = 116192; -- Wayfaring Bracers
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 446 WHERE `entry` = 116193; -- Wayfaring Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 446 WHERE `entry` = 116194; -- Wayfaring Belt
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 577 WHERE `entry` = 116425; -- Smoldering Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 577 WHERE `entry` = 116426; -- Smoldering Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 577 WHERE `entry` = 116427; -- Smoldering Breastplate
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 321 WHERE `entry` = 116647; -- Steelforged Shield
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 271 WHERE `entry` = 118601; -- Ocean Tarot
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 271 WHERE `entry` = 118602; -- Laughing Tarot
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 271 WHERE `entry` = 118603; -- Savage Tarot
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 321 WHERE `entry` = 120261; -- Steelforged Aegis
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 713 WHERE `entry` = 123891; -- Leystone Breastplate
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 465 WHERE `entry` = 123892; -- Leystone Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 465 WHERE `entry` = 123893; -- Leystone Gauntlets
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 713 WHERE `entry` = 123894; -- Leystone Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 713 WHERE `entry` = 123895; -- Leystone Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 620 WHERE `entry` = 123896; -- Leystone Pauldrons
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 465 WHERE `entry` = 123897; -- Leystone Waistguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 465 WHERE `entry` = 123898; -- Leystone Armguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 123910; -- Demonsteel Breastplate
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 549 WHERE `entry` = 123911; -- Demonsteel Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 549 WHERE `entry` = 123912; -- Demonsteel Gauntlets
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 123913; -- Demonsteel Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 123914; -- Demonsteel Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 733 WHERE `entry` = 123915; -- Demonsteel Pauldrons
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 549 WHERE `entry` = 123916; -- Demonsteel Waistguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 549 WHERE `entry` = 123917; -- Demonsteel Armguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 713 WHERE `entry` = 126987; -- Silkweave Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 465 WHERE `entry` = 126988; -- Silkweave Slippers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 465 WHERE `entry` = 126989; -- Silkweave Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 713 WHERE `entry` = 126990; -- Silkweave Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 713 WHERE `entry` = 126991; -- Silkweave Pantaloons
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 620 WHERE `entry` = 126992; -- Silkweave Epaulets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 465 WHERE `entry` = 126993; -- Silkweave Cinch
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 465 WHERE `entry` = 126994; -- Silkweave Bracers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 842 WHERE `entry` = 126995; -- Imbued Silkweave Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 549 WHERE `entry` = 126996; -- Imbued Silkweave Slippers
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 549 WHERE `entry` = 126997; -- Imbued Silkweave Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 842 WHERE `entry` = 126998; -- Imbued Silkweave Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 842 WHERE `entry` = 126999; -- Imbued Silkweave Pantaloons
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 733 WHERE `entry` = 127000; -- Imbued Silkweave Epaulets
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 549 WHERE `entry` = 127001; -- Imbued Silkweave Cinch
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 549 WHERE `entry` = 127002; -- Imbued Silkweave Bracers
UPDATE `item_template` SET `stat_type7` = 45, `stat_value7` = 334 WHERE `entry` = 127016; -- Silkweave Cover
UPDATE `item_template` SET `stat_type7` = 45, `stat_value7` = 334 WHERE `entry` = 127017; -- Silkweave Drape
UPDATE `item_template` SET `stat_type7` = 45, `stat_value7` = 395 WHERE `entry` = 127019; -- Imbued Silkweave Cover
UPDATE `item_template` SET `stat_type7` = 45, `stat_value7` = 395 WHERE `entry` = 127020; -- Imbued Silkweave Drape
UPDATE `item_template` SET `stat_type7` = 45, `stat_value7` = 334 WHERE `entry` = 127031; -- Silkweave Shade
UPDATE `item_template` SET `stat_type7` = 45, `stat_value7` = 334 WHERE `entry` = 127032; -- Silkweave Flourish
UPDATE `item_template` SET `stat_type7` = 45, `stat_value7` = 395 WHERE `entry` = 127033; -- Imbued Silkweave Shade
UPDATE `item_template` SET `stat_type7` = 45, `stat_value7` = 395 WHERE `entry` = 127034; -- Imbued Silkweave Flourish
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 395 WHERE `entry` = 128709; -- Darkmoon Deck: Hellfire
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 395 WHERE `entry` = 128710; -- Darkmoon Deck: Promises
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 713 WHERE `entry` = 128876; -- Warhide Jerkin
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 465 WHERE `entry` = 128877; -- Warhide Footpads
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 465 WHERE `entry` = 128878; -- Warhide Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 713 WHERE `entry` = 128879; -- Warhide Mask
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 713 WHERE `entry` = 128880; -- Warhide Pants
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 620 WHERE `entry` = 128881; -- Warhide Shoulderguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 465 WHERE `entry` = 128882; -- Warhide Belt
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 465 WHERE `entry` = 128883; -- Warhide Bindings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 128884; -- Dreadleather Jerkin
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 549 WHERE `entry` = 128885; -- Dreadleather Footpads
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 549 WHERE `entry` = 128886; -- Dreadleather Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 128887; -- Dreadleather Mask
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 128888; -- Dreadleather Pants
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 733 WHERE `entry` = 128889; -- Dreadleather Shoulderguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 549 WHERE `entry` = 128890; -- Dreadleather Belt
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 549 WHERE `entry` = 128891; -- Dreadleather Bindings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 713 WHERE `entry` = 128892; -- Battlebound Hauberk
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 465 WHERE `entry` = 128893; -- Battlebound Treads
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 465 WHERE `entry` = 128894; -- Battlebound Grips
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 713 WHERE `entry` = 128895; -- Battlebound Warhelm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 713 WHERE `entry` = 128896; -- Battlebound Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 620 WHERE `entry` = 128897; -- Battlebound Spaulders
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 465 WHERE `entry` = 128898; -- Battlebound Girdle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 465 WHERE `entry` = 128899; -- Battlebound Armbands
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 128900; -- Gravenscale Hauberk
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 549 WHERE `entry` = 128901; -- Gravenscale Treads
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 549 WHERE `entry` = 128902; -- Gravenscale Grips
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 128903; -- Gravenscale Warhelm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 128904; -- Gravenscale Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 733 WHERE `entry` = 128905; -- Gravenscale Spaulders
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 549 WHERE `entry` = 128906; -- Gravenscale Girdle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 549 WHERE `entry` = 128907; -- Gravenscale Armbands
UPDATE `item_template` SET `stat_type3` = 3, `stat_value3` = 277, `stat_type4` = 38, `stat_value4` = 334 WHERE `entry` = 130223; -- Deep Amber Loop
UPDATE `item_template` SET `stat_type3` = 5, `stat_value3` = 277, `stat_type4` = 45, `stat_value4` = 334 WHERE `entry` = 130224; -- Skystone Loop
UPDATE `item_template` SET `stat_type3` = 3, `stat_value3` = 277, `stat_type4` = 38, `stat_value4` = 334 WHERE `entry` = 130225; -- Azsunite Loop
UPDATE `item_template` SET `stat_type3` = 5, `stat_value3` = 305, `stat_type4` = 45, `stat_value4` = 334 WHERE `entry` = 130226; -- Deep Amber Pendant
UPDATE `item_template` SET `stat_type3` = 3, `stat_value3` = 305, `stat_type4` = 38, `stat_value4` = 334 WHERE `entry` = 130227; -- Skystone Pendant
UPDATE `item_template` SET `stat_type3` = 5, `stat_value3` = 305, `stat_type4` = 45, `stat_value4` = 334 WHERE `entry` = 130228; -- Azsunite Pendant
UPDATE `item_template` SET `stat_type3` = 3, `stat_value3` = 327, `stat_type4` = 38, `stat_value4` = 395 WHERE `entry` = 130229; -- Prophetic Band
UPDATE `item_template` SET `stat_type3` = 5, `stat_value3` = 327, `stat_type4` = 45, `stat_value4` = 395 WHERE `entry` = 130230; -- Maelstrom Band
UPDATE `item_template` SET `stat_type3` = 3, `stat_value3` = 327, `stat_type4` = 38, `stat_value4` = 395 WHERE `entry` = 130231; -- Dawnlight Band
UPDATE `item_template` SET `stat_type4` = 5, `stat_value4` = 361, `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 130233; -- Sorcerous Shadowruby Pendant
UPDATE `item_template` SET `stat_type4` = 5, `stat_value4` = 305, `stat_type5` = 45, `stat_value5` = 334 WHERE `entry` = 130234; -- Blessed Dawnlight Medallion
UPDATE `item_template` SET `stat_type4` = 5, `stat_value4` = 361, `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 130235; -- Twisted Pandemonite Choker
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 361, `stat_type5` = 38, `stat_value5` = 395 WHERE `entry` = 130236; -- Subtle Shadowruby Pendant
UPDATE `item_template` SET `stat_type4` = 5, `stat_value4` = 361, `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 130237; -- Tranquil Necklace of Prophecy
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 361, `stat_type5` = 38, `stat_value5` = 395 WHERE `entry` = 130238; -- Vindictive Pandemonite Choker
UPDATE `item_template` SET `stat_type4` = 5, `stat_value4` = 361, `stat_type5` = 45, `stat_value5` = 395 WHERE `entry` = 130239; -- Sylvan Maelstrom Amulet
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 361, `stat_type5` = 38, `stat_value5` = 395 WHERE `entry` = 130240; -- Intrepid Necklace of Prophecy
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 361, `stat_type5` = 38, `stat_value5` = 395 WHERE `entry` = 130241; -- Ancient Maelstrom Amulet
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 361, `stat_type5` = 38, `stat_value5` = 395 WHERE `entry` = 130242; -- Righteous Dawnlight Medallion
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 361, `stat_type5` = 38, `stat_value5` = 395 WHERE `entry` = 130243; -- Raging Furystone Gorget
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 361, `stat_type5` = 38, `stat_value5` = 395 WHERE `entry` = 130244; -- Grim Furystone Gorget
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 713 WHERE `entry` = 132500; -- Blink-Trigger Headgun
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 713 WHERE `entry` = 132501; -- Tactical Headgun
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 713 WHERE `entry` = 132502; -- Bolt-Action Headgun
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 713 WHERE `entry` = 132503; -- Reinforced Headgun
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 842 WHERE `entry` = 132504; -- Semi-Automagic Cranial Cannon
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 132505; -- Sawed-Off Cranial Cannon
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 132506; -- Double-Barreled Cranial Cannon
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 132507; -- Ironsight Cranial Cannon
UPDATE `item_template` SET `stat_type3` = 3, `stat_value3` = 277, `stat_type4` = 38, `stat_value4` = 334 WHERE `entry` = 136711; -- Queen's Opal Loop
UPDATE `item_template` SET `stat_type3` = 5, `stat_value3` = 305, `stat_type4` = 45, `stat_value4` = 334 WHERE `entry` = 136712; -- Queen's Opal Pendant
UPDATE `item_template` SET `stat_type3` = 3, `stat_value3` = 327, `stat_type4` = 38, `stat_value4` = 395 WHERE `entry` = 136713; -- Shadowruby Band
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 842 WHERE `entry` = 151571; -- Lightweave Breeches
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 151576; -- Empyrial Breastplate
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 733 WHERE `entry` = 151577; -- Fiendish Shoulderguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 733 WHERE `entry` = 151578; -- Fiendish Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 842 WHERE `entry` = 151587; -- Empyrial Cosmic Crown
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 151588; -- Empyrial Deep Crown
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 151589; -- Empyrial Elemental Crown
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 842 WHERE `entry` = 151590; -- Empyrial Titan Crown
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 717 WHERE `entry` = 152802; -- Monel-Hardened Breastplate
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 468 WHERE `entry` = 152803; -- Monel-Hardened Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 468 WHERE `entry` = 152804; -- Monel-Hardened Gauntlets
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 717 WHERE `entry` = 152805; -- Monel-Hardened Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 717 WHERE `entry` = 152806; -- Monel-Hardened Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 623 WHERE `entry` = 152807; -- Monel-Hardened Pauldrons
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 467 WHERE `entry` = 152808; -- Monel-Hardened Waistguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 468 WHERE `entry` = 152809; -- Monel-Hardened Armguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 336 WHERE `entry` = 152818; -- Monel-Hardened Shield
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 405 WHERE `entry` = 152819; -- Stormsteel Shield
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 564 WHERE `entry` = 153643; -- Inscribed Vessel of Mysticism
UPDATE `item_template` SET `stat_type3` = 3, `stat_value3` = 335, `stat_type4` = 38, `stat_value4` = 405 WHERE `entry` = 153683; -- Royal Quartz Loop
UPDATE `item_template` SET `stat_type3` = 5, `stat_value3` = 335, `stat_type4` = 45, `stat_value4` = 405 WHERE `entry` = 153684; -- Tidal Amethyst Loop
UPDATE `item_template` SET `stat_type3` = 3, `stat_value3` = 335, `stat_type4` = 38, `stat_value4` = 405 WHERE `entry` = 153685; -- Owlseye Loop
UPDATE `item_template` SET `stat_type3` = 5, `stat_value3` = 335, `stat_type4` = 45, `stat_value4` = 405 WHERE `entry` = 153686; -- Amberblaze Loop
UPDATE `item_template` SET `stat_type3` = 3, `stat_value3` = 278, `stat_type4` = 38, `stat_value4` = 336 WHERE `entry` = 153687; -- Kyanite Ring
UPDATE `item_template` SET `stat_type3` = 5, `stat_value3` = 278, `stat_type4` = 45, `stat_value4` = 336 WHERE `entry` = 153688; -- Kubiline Ring
UPDATE `item_template` SET `stat_type3` = 3, `stat_value3` = 278, `stat_type4` = 38, `stat_value4` = 336 WHERE `entry` = 153689; -- Golden Beryl Ring
UPDATE `item_template` SET `stat_type3` = 5, `stat_value3` = 278, `stat_type4` = 45, `stat_value4` = 336 WHERE `entry` = 153690; -- Solstone Ring
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 717 WHERE `entry` = 154138; -- Coarse Leather Vest
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 468 WHERE `entry` = 154139; -- Coarse Leather Treads
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 468 WHERE `entry` = 154140; -- Coarse Leather Gauntlets
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 717 WHERE `entry` = 154141; -- Coarse Leather Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 717 WHERE `entry` = 154142; -- Coarse Leather Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 623 WHERE `entry` = 154143; -- Coarse Leather Pauldrons
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 467 WHERE `entry` = 154144; -- Coarse Leather Waistguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 468 WHERE `entry` = 154145; -- Coarse Leather Armguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 717 WHERE `entry` = 154146; -- Shimmerscale Vest
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 468 WHERE `entry` = 154147; -- Shimmerscale Treads
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 468 WHERE `entry` = 154148; -- Shimmerscale Gauntlets
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 717 WHERE `entry` = 154149; -- Shimmerscale Helm
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 717 WHERE `entry` = 154150; -- Shimmerscale Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 623 WHERE `entry` = 154151; -- Shimmerscale Pauldrons
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 467 WHERE `entry` = 154152; -- Shimmerscale Waistguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 468 WHERE `entry` = 154153; -- Shimmerscale Armguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 717 WHERE `entry` = 154685; -- Tidespray Linen Robe
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 468 WHERE `entry` = 154686; -- Tidespray Linen Sandals
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 468 WHERE `entry` = 154687; -- Tidespray Linen Mittens
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 717 WHERE `entry` = 154688; -- Tidespray Linen Hood
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 717 WHERE `entry` = 154689; -- Tidespray Linen Pants
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 623 WHERE `entry` = 154690; -- Tidespray Linen Spaulders
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 467 WHERE `entry` = 154691; -- Tidespray Linen Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 468 WHERE `entry` = 154692; -- Tidespray Linen Bracers
UPDATE `item_template` SET `stat_type7` = 45, `stat_value7` = 336 WHERE `entry` = 154697; -- Tidespray Linen Cloak
UPDATE `item_template` SET `stat_type7` = 45, `stat_value7` = 405 WHERE `entry` = 154700; -- Embroidered Deep Sea Cloak
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 477 WHERE `entry` = 159126; -- Darkmoon Deck: Squalls
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 477 WHERE `entry` = 159127; -- Darkmoon Deck: Tides
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 405 WHERE `entry` = 159851; -- Honorable Combatant's Shield
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 564 WHERE `entry` = 159860; -- Honorable Combatant's Plate Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 564 WHERE `entry` = 159861; -- Honorable Combatant's Plate Gauntlets
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 864 WHERE `entry` = 159863; -- Honorable Combatant's Plate Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 564 WHERE `entry` = 159865; -- Honorable Combatant's Plate Waistguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 564 WHERE `entry` = 159866; -- Honorable Combatant's Plate Armguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 564 WHERE `entry` = 159884; -- Honorable Combatant's Leather Treads
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 564 WHERE `entry` = 159885; -- Honorable Combatant's Leather Gauntlets
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 864 WHERE `entry` = 159886; -- Honorable Combatant's Leather Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 564 WHERE `entry` = 159887; -- Honorable Combatant's Leather Waistguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 564 WHERE `entry` = 159888; -- Honorable Combatant's Leather Armguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 564 WHERE `entry` = 159889; -- Honorable Combatant's Mail Treads
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 564 WHERE `entry` = 159890; -- Honorable Combatant's Mail Gauntlets
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 864 WHERE `entry` = 159891; -- Honorable Combatant's Mail Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 564 WHERE `entry` = 159892; -- Honorable Combatant's Mail Waistguard
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 564 WHERE `entry` = 159893; -- Honorable Combatant's Mail Armguards
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 564 WHERE `entry` = 159912; -- Honorable Combatant's Satin Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 564 WHERE `entry` = 159913; -- Honorable Combatant's Satin Mittens
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 864 WHERE `entry` = 159914; -- Honorable Combatant's Satin Pants
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 564 WHERE `entry` = 159915; -- Honorable Combatant's Satin Belt
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 564 WHERE `entry` = 159916; -- Honorable Combatant's Satin Bracers
UPDATE `item_template` SET `stat_type7` = 45, `stat_value7` = 405 WHERE `entry` = 159917; -- Honorable Combatant's Satin Cloak
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 564 WHERE `entry` = 159940; -- Honorable Combatant's Etched Vessel
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1018 WHERE `entry` = 161888; -- Stormsteel Legguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 664 WHERE `entry` = 161889; -- Stormsteel Girdle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 664 WHERE `entry` = 161946; -- Hardened Tempest Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1018 WHERE `entry` = 161947; -- Hardened Tempest Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 664 WHERE `entry` = 161961; -- Mistscale Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1018 WHERE `entry` = 161962; -- Mistscale Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 664 WHERE `entry` = 161985; -- Embroidered Deep Sea Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 1018 WHERE `entry` = 161986; -- Embroidered Deep Sea Breeches
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1043 WHERE `entry` = 162464; -- Emblazoned Stormsteel Legguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 680 WHERE `entry` = 162466; -- Emblazoned Stormsteel Girdle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 680 WHERE `entry` = 162468; -- Emblazoned Tempest Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1043 WHERE `entry` = 162470; -- Emblazoned Tempest Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 680 WHERE `entry` = 162472; -- Emblazoned Mistscale Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1043 WHERE `entry` = 162474; -- Emblazoned Mistscale Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 680 WHERE `entry` = 162476; -- Emblazoned Deep Sea Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1043 WHERE `entry` = 162478; -- Emblazoned Deep Sea Breeches
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 664 WHERE `entry` = 162487; -- Imbued Deep Sea Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1018 WHERE `entry` = 162488; -- Imbued Deep Sea Breeches
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 664 WHERE `entry` = 162489; -- Imbued Mistscale Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1018 WHERE `entry` = 162490; -- Imbued Mistscale Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1018 WHERE `entry` = 162491; -- Imbued Stormsteel Legguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 664 WHERE `entry` = 162492; -- Imbued Stormsteel Girdle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 664 WHERE `entry` = 162493; -- Imbued Tempest Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1018 WHERE `entry` = 162494; -- Imbued Tempest Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 1043 WHERE `entry` = 165377; -- Enhanced Deep Sea Breeches
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1043 WHERE `entry` = 165379; -- Enhanced Stormsteel Legguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1043 WHERE `entry` = 165382; -- Enhanced Mistscale Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1043 WHERE `entry` = 165383; -- Enhanced Tempest Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 1065 WHERE `entry` = 165385; -- Fortified Deep Sea Breeches
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1065 WHERE `entry` = 165388; -- Fortified Mistscale Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1065 WHERE `entry` = 165389; -- Fortified Stormsteel Legguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1065 WHERE `entry` = 165391; -- Fortified Tempest Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 1113 WHERE `entry` = 165393; -- Tempered Deep Sea Breeches
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1113 WHERE `entry` = 165396; -- Tempered Mistscale Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1113 WHERE `entry` = 165397; -- Tempered Stormsteel Legguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1113 WHERE `entry` = 165399; -- Tempered Tempest Leggings
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 680 WHERE `entry` = 165402; -- Enhanced Deep Sea Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 680 WHERE `entry` = 165404; -- Enhanced Mistscale Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 680 WHERE `entry` = 165406; -- Enhanced Stormsteel Girdle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 680 WHERE `entry` = 165408; -- Enhanced Tempest Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 695 WHERE `entry` = 165410; -- Fortified Deep Sea Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 695 WHERE `entry` = 165412; -- Fortified Mistscale Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 695 WHERE `entry` = 165414; -- Fortified Stormsteel Girdle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 695 WHERE `entry` = 165416; -- Fortified Tempest Boots
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 726 WHERE `entry` = 165418; -- Tempered Deep Sea Gloves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 726 WHERE `entry` = 165420; -- Tempered Mistscale Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 726 WHERE `entry` = 165422; -- Tempered Stormsteel Girdle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 726 WHERE `entry` = 165424; -- Tempered Tempest Boots
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 395, `stat_type5` = 38, `stat_value5` = 477 WHERE `entry` = 166519; -- Kraken's Eye Loop
UPDATE `item_template` SET `stat_type4` = 5, `stat_value4` = 395, `stat_type5` = 45, `stat_value5` = 477 WHERE `entry` = 166520; -- Imbued Kraken's Eye Loop
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 405, `stat_type5` = 38, `stat_value5` = 489 WHERE `entry` = 166521; -- Emblazoned Kraken's Eye Loop
UPDATE `item_template` SET `stat_type4` = 5, `stat_value4` = 405, `stat_type5` = 45, `stat_value5` = 489 WHERE `entry` = 166522; -- Tidal Kraken's Eye Loop
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 414, `stat_type5` = 38, `stat_value5` = 499 WHERE `entry` = 166523; -- Spirited Kraken's Eye Loop
UPDATE `item_template` SET `stat_type4` = 5, `stat_value4` = 432, `stat_type5` = 45, `stat_value5` = 522 WHERE `entry` = 166524; -- Eternal Kraken's Eye Loop
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1091 WHERE `entry` = 168677; -- Osmenite Legguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1139 WHERE `entry` = 168678; -- Reinforced Osmenite Legguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1162 WHERE `entry` = 168679; -- Banded Osmenite Legguards
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 423, `stat_type5` = 38, `stat_value5` = 511 WHERE `entry` = 168701; -- Leviathan's Eye Loop
UPDATE `item_template` SET `stat_type4` = 5, `stat_value4` = 442, `stat_type5` = 45, `stat_value5` = 534 WHERE `entry` = 168702; -- Crushing Leviathan's Eye Loop
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 451, `stat_type5` = 38, `stat_value5` = 545 WHERE `entry` = 168703; -- Ascended Leviathan's Eye Loop
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 711 WHERE `entry` = 168704; -- Dredged Leather Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 743 WHERE `entry` = 168705; -- Reinforced Dredged Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 758 WHERE `entry` = 168706; -- Banded Dredged Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1091 WHERE `entry` = 168707; -- Dredged Leather Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1139 WHERE `entry` = 168708; -- Reinforced Dredged Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1162 WHERE `entry` = 168709; -- Banded Dredged Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 711 WHERE `entry` = 168716; -- Cragscale Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 743 WHERE `entry` = 168717; -- Reinforced Cragscale Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 758 WHERE `entry` = 168718; -- Banded Cragscale Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1091 WHERE `entry` = 168719; -- Cragscale Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1139 WHERE `entry` = 168720; -- Reinforced Cragscale Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1162 WHERE `entry` = 168721; -- Banded Cragscale Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 711 WHERE `entry` = 168728; -- Gilded Seaweave Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 743 WHERE `entry` = 168729; -- Reinforced Seaweave Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 758 WHERE `entry` = 168730; -- Banded Seaweave Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 1091 WHERE `entry` = 168731; -- Gilded Seaweave Breeches
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 1139 WHERE `entry` = 168732; -- Reinforced Seaweave Breeches
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 1162 WHERE `entry` = 168733; -- Banded Seaweave Breeches
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 499 WHERE `entry` = 169301; -- Highborne Compendium of Swirling Tides
UPDATE `item_template` SET `stat_type4` = 45, `stat_value4` = 499 WHERE `entry` = 169328; -- Highborne Compendium of Storms
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1162 WHERE `entry` = 170386; -- Unsettling Osmenite Legguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1189 WHERE `entry` = 170387; -- Maddening Osmenite Legguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1212 WHERE `entry` = 170388; -- Eldritch Osmenite Legguards
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 758 WHERE `entry` = 170389; -- Unsettling Osmenite Girdle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 775 WHERE `entry` = 170390; -- Maddening Osmenite Girdle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 791 WHERE `entry` = 170391; -- Eldritch Osmenite Girdle
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 758 WHERE `entry` = 170432; -- Unsettling Dredged Leather Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 775 WHERE `entry` = 170433; -- Maddening Dredged Leather Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 791 WHERE `entry` = 170434; -- Eldritch Dredged Leather Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1162 WHERE `entry` = 170435; -- Unsettling Dredged Leather Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1189 WHERE `entry` = 170436; -- Maddening Dredged Leather Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1212 WHERE `entry` = 170437; -- Eldritch Dredged Leather Leggings
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 758 WHERE `entry` = 170438; -- Unsettling Cragscale Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 775 WHERE `entry` = 170439; -- Maddening Cragscale Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 791 WHERE `entry` = 170440; -- Eldritch Cragscale Boots
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1162 WHERE `entry` = 170441; -- Unsettling Cragscale Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1189 WHERE `entry` = 170442; -- Maddening Cragscale Greaves
UPDATE `item_template` SET `stat_type6` = 45, `stat_value6` = 1212 WHERE `entry` = 170443; -- Eldritch Cragscale Greaves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 758 WHERE `entry` = 170456; -- Unsettling Seaweave Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 775 WHERE `entry` = 170457; -- Maddening Seaweave Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 791 WHERE `entry` = 170458; -- Eldritch Seaweave Gloves
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 1162 WHERE `entry` = 170459; -- Unsettling Seaweave Breeches
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 1189 WHERE `entry` = 170460; -- Maddening Seaweave Breeches
UPDATE `item_template` SET `stat_type5` = 45, `stat_value5` = 1212 WHERE `entry` = 170461; -- Eldritch Seaweave Breeches
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 471, `stat_type5` = 38, `stat_value5` = 568 WHERE `entry` = 171075; -- Peerless Leviathan's Eye Loop
UPDATE `item_template` SET `stat_type4` = 5, `stat_value4` = 462, `stat_type5` = 45, `stat_value5` = 557 WHERE `entry` = 171076; -- Awakened Leviathan's Eye Loop
UPDATE `item_template` SET `stat_type4` = 3, `stat_value4` = 451, `stat_type5` = 38, `stat_value5` = 545 WHERE `entry` = 171077; -- Unbound Leviathan's Eye Loop
