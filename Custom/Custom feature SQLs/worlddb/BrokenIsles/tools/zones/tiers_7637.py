"""Suramar, levels 248-255: subzone -> tier (legion_band.TIER_BASE), from legion_tiers.py and by hand. Quest XP in millions,
Alliance / Horde, 2026-12-23: tier 0 (248-249) 13.08 / 13.08 of 4.04;
tier 1 (250-251) 10.79 / 10.75 of 4.08;
tier 2 (252-254) 4.81 / 4.81 of 6.19."""
AREA_TIER = {
    # 0: The Ruins of Elune'eth and Shal'Aran, Meredil, Falanaar, the Moon Guard, Ambervale, the ley stations of the west.
    7928: 0,  # Shal'Aran (61 quests)
    7840: 0,  # Meredil (22 quests)
    8173: 0,  # Ruins of Elune'eth (21 quests)
    8160: 0,  # Falanaar Arcway (11 quests)
    8419: 0,  # Den of the Demented (8 quests)
    8219: 0,  # Moonfall Roost (7 quests)
    8334: 0,  # Moonfall Overlook (7 quests)
    7637: 0,  # Suramar (5 quests)
    7984: 0,  # Ambervale (3 quests)
    8087: 0,  # Crimson Thicket (3 quests)
    8163: 0,  # Temple of Fal'adora (3 quests)
    7988: 0,  # Oculeth's Test Chamber (2 quests)
    8218: 0,  # Starweaver's Sanctum (2 quests)
    8232: 0,  # Dappled Hollow (2 quests)
    8329: 0,  # Anora Hollow (2 quests)
    8158: 0,  # Shattered Locus (1 quests)
    8399: 0,  # Elor'shan (1 quests)
    8400: 0,  # Kel'balor (1 quests)
    8401: 0,  # Ley Station Moonfall (1 quests)
    7842: 0,  # Moon Guard Stronghold
    7843: 0,  # Falanaar
    7964: 0,  # The Drift
    7965: 0,  # Warpwind Cliffs
    7966: 0,  # Oculeth's Workshop
    8018: 0,  # Ley Station Anora
    8220: 0,  # Moonfall Approach
    8231: 0,  # Feathermane Hunting Grounds
    8233: 0,  # Moonwhisper Gulch
    8246: 0,  # Absolon's Vigil
    8405: 0,  # Teloth'aran
    8417: 0,  # Nal'ryssa's Encampment
    8434: 1,  # Starcaller Retreat
    # (the Moon Guard Stronghold's inside, 8221-8224 and 8369 further down, belongs here too: its story starts at 248)
    # 1: The outer city (Waning Crescent, Evermoon, Lunastre, Astravar), the Twilight Vineyards, Tel'anor, Irongrove,
    # Jandvik and the bay.
    8230: 1,  # Irongrove Retreat (15 quests)
    8382: 1,  # The Waning Crescent (13 quests)
    7841: 1,  # Tel'anor (11 quests)
    7940: 1,  # Jandvik (10 quests)
    8395: 1,  # Astravar Harbor (10 quests)
    7970: 1,  # Evermoon Commons (8 quests)
    8149: 1,  # Twilight Vineyards (8 quests)
    8021: 1,  # Lunastre Estate (7 quests)
    8487: 1,  # Evermoon Terrace (7 quests)
    7917: 1,  # Azuregale Bay (4 quests)
    8009: 1,  # Sashj'tar Grotto (4 quests)
    8326: 1,  # Sundered Shoals (4 quests)
    7995: 1,  # Moonshade Sanctum (2 quests)
    8379: 1,  # The Gilded Market (2 quests)
    8384: 1,  # Siren's Vigil (1 quests)
    8402: 1,  # Ley Station Aethenar (1 quests)
    7916: 1,  # Sashj'tar Ruins
    7939: 1,  # Azuregale Cove
    7991: 1,  # Koralune Manor
    8015: 1,  # Forgalash's Den
    8024: 1,  # Azuregale Hollow
    8033: 1,  # Azuregale Cove
    8378: 1,  # Moonlit Landing
    8380: 1,  # Midnight Court
    8381: 1,  # The Jeweled Estate
    8383: 1,  # Artisan's Gallery
    8385: 1,  # Evermoon Bazaar
    8386: 1,  # Shimmershade Garden
    8436: 1,  # Sunset Park
    # 2: Felsoul Hold, the Grand Promenade and the inner city up to the Nighthold.
    7844: 2,  # Felsoul Hold (16 quests)
    7963: 2,  # The Grand Promenade (13 quests)
    8351: 2,  # The Menagerie (3 quests)
    8481: 2,  # Felsoul Advance (3 quests)
    8148: 2,  # Suramar City (2 quests)
    8431: 2,  # Sanctum of Order (2 quests)
    8345: 1,  # Estate of the First Arcanist (1 quests)
    8398: 2,  # Terrace of Order (1 quests)
    8039: 2,  # Muddledeep Cavern
    8055: 2,  # Felmaw Cavern
    8215: 2,  # The Arcway Vaults
    8221: 0,  # Lower Gardens
    8222: 0,  # The Athenaeum
    8223: 0,  # Highmist Terrace
    8224: 0,  # The Lunar Crucible
    8349: 2,  # Cliffclutch Roost
    8352: 2,  # Su'esh's Lair
    8353: 2,  # Concourse of Destiny
    8355: 2,  # The Aetherium
    8369: 0,  # The Lightbreaker
    8397: 2,  # Terrace of Enlightenment
    8441: 2,  # Moonbeam Causeway
    8461: 2,  # Sanctum of Enlightenment
    8503: 2,  # Felborne Outpost
    8504: 2,  # The Cliffroost
    8505: 2,  # Seaspray Cliffs
    9502: 2,  # The Nighthold
}
