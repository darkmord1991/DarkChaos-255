"""Suramar: which of LegionCore-Reforged's phases become a bit, a condition or nothing (legion_phases.py explains the rules).
A rule is written as the tool prints it. An area list lets two rules share a bit where nobody sees both (250 yards)."""

# rule -> (bit, what stands there). Enemies and crowds.
BITS = {
    "40391 compl|rew OR 40632 compl|rew": (1, "the army of the allies at Meredil, the Promenade and the harbour"),
    "45064 !none": (1, "the Felborne at their outpost"),
    "41463 compl|rew": (1, "the nightmare in the Dappled Hollow"),
    "44725 compl|rew": (1, "the soul engine at the Felsoul Advance"),
    "44919 !none": (2, "the attack on the Lunastre Estate"),
    "44832 !none": (2, "guards of the Sanctum of Order"),
    "44724 !none": (2, "the harvest of souls in Astravar Harbor"),
    "40009 taken": (2, "the keepers of Shal'Aran"),
    "43582 taken": (3, "the loyalists at the Gilded Market"),
    "44964 !none": (3, "the channelers at the three waygates"),
    "38695 !none": (3, "the lockdown of the Waning Crescent"),
    "44752 rew": (4, "the Legion on the Grand Promenade"),
    "40972 compl|rew": (4, "refugees and repairs in Shal'Aran"),
    "41877 !none": (5, "the uproar in the Evermoon Commons"),
    "44790 taken": (5, "the raid on Meredil"),
    "45066 taken": (5, "the rifts in Oculeth's Test Chamber"),
    "45209 taken": (6, "the guards at the Terrace of Enlightenment"),
    "41215 taken": (6, "the hunt in the Crimson Thicket"),
    "44738 none|taken": (7, "the guards of Astravar Harbor"),
    "40747 in log": (7, "the Nightborne at the Warpwind Cliffs"),
}
_ANY_TIME = ("38695 none|compl & 42487 rew OR 39987 taken OR 40010 rew & 41138 none|compl OR %s40747 rew OR 42226 in log OR "
             "42226 rew & 42227 !rew OR 42227 compl OR 42227 rew & 42228 !rew OR 42228 taken OR 42230 compl|rew OR 44672 taken%s")
# rule or (entry, rule) -> another rule, "always" or "leave"
RULES = {
    # seen in nearly every phase of the story: Reforged's list of all phases a recording had, not a phase of its own
    _ANY_TIME % ("", ""): "always",
    _ANY_TIME % ("", " OR 44754 taken"): "always",
    # everyday life: citizens before the lockdown, animals after the first chapter
    "38695 !taken": "always",
    "42229 compl|rew": "always",
    "38695 taken|rew": "38695 !none",
    # single enemies of a quest stand there at any time: a bit for one creature is not worth it
    "40901 taken": "always",                            # Grimwing
    "40964 taken OR 41231 !rew": "always",              # Beakbuck, Su'esh, Graedis Oenthar
    (102837, "40901 compl|rew"): "always",              # Servant of Azoran
    "43317 in log OR 43317 rew & 43318 !rew": "always",  # Coryn
    "44754 taken": "always",                            # Thoramir
    "44844 taken": "always",                            # Overseer Ingra
    "44842 taken": "always",                            # Arcshaper Thorendis
    "44845 !none": "always",                            # Arm of the Magistrix
    (107333, "42792 taken"): "always",                  # Overseer Durant
    (115799, "44919 taken"): "44919 !none",             # Andaris Narassin
    (115809, "44919 taken"): "44919 !none",             # his Felborne Marauder
    "41607 !none OR 44831 !none": "always",             # the elves at the shield
    # quests that are not here
    "44814 compl OR 44814 rew & 45277 !rew": "44814 compl|rew",
    "44058 taken": "leave",                             # Volpin, Herald Gevedaun
    "44176 taken": "leave",                             # Traveler's Banking Chests
    "44176 compl|rew": "leave",
}
# never brought here: holidays, class halls, professions, pet battles, world quests, world bosses; chairs; herbs and ore
LEAVE = {
    "creature": {16781, 26258, 114518, 114519, 110664, 110915, 107465, 111553, 110714, 109469, 110657, 117155, 118435, 118436, 120459,
                 97709, 116538, 103484, 103482, 116007, 116058, 116060, 116061, 116062, 116529, 116531, 93893, 93894, 93895, 93774,
                 105352, 105353, 105355, 105356, 109943, 112005, 115561, 115562, 115566, 115550, 115547, 115249, 115216, 112423,
                 112424, 113765},
    "gameobject": {181355, 181302, 188020, 181306, 181605, 259926, 259927, 139900, 139901, 139902, 139903, 139904, 267657, 267658,
                   245189, 254144, 259844, 259845, 600004, 800001, 253085, 253086, 253087, 253088, 252111, 252112, 252113, 252114,
                   252115, 247608, 245324, 244775, 241641, 252802, 252691}}
_SEATS = ((254156, 254157), (254302, 254345), (254452, 254467), (254570, 254580), (254689, 254690), (254802, 254803),
          (254829, 254834), (255098, 255104), (255173, 255173), (258004, 258007))
# entries whose always visible spawns of the other source go: here the story decides where they stand
ONLY_PHASED = {"creature": set(), "gameobject": set()}


def wanted(kind, r):
    """A spawn without a phase whose entry the first source does not have in the zone."""
    return kind == "creature" or not any(a <= r["id"] <= b for a, b in _SEATS)

# ---- the hub's portals and the people who move on with the story ------------------------------------------------------------
# (kind, entry) -> exactly these spawns, each with its rule; every other spawn of the entry goes
_HOME = "42487 compl|rew"
WINDOWS = {
    # portals out of Shal'Aran (SmartAI in fixes_7637.py): a way opens with the quest that finds its beacon
    ("gameobject", 254129): [(1782.6, 4640.7, "40956 rew")],                            # Ruins of Elune'eth
    ("gameobject", 254131): [(1752.7, 4653.6, "41575 rew")],                            # Felsoul Hold
    ("gameobject", 254133): [(1759.5, 4665.2, "42230 compl|rew")],                      # Falanaar
    ("gameobject", 254134): [(1778.2, 4651.0, "43811 compl|rew OR 44742 !none OR 44919 !none")],   # Lunastre Estate
    ("gameobject", 254135): [(1770.4, 4659.1, "43808 rew")],                            # Moon Guard Stronghold
    ("gameobject", 254136): [(1792.0, 4608.6, "43809 rew")],                            # Tel'anor
    ("gameobject", 254137): [(1789.2, 4632.1, "42487 compl|rew & 42889 none|taken")],   # Waning Crescent
    ("gameobject", 254139): [(1779.9, 4607.6, "44084 compl|rew")],                      # Twilight Vineyards
    ("gameobject", 254143): [(1792.4, 4621.1, "43813 rew OR 44832 !none")],                            # Sanctum of Order
    ("gameobject", 265956): [(1789.2, 4632.0, "42889 compl|rew")],                      # Evermoon Terrace
    ("gameobject", 266030): [(1778.3, 4616.9, "44740 compl|rew")],                      # Astravar Harbor
    # and home again
    ("gameobject", 260260): [(1697.0, 4654.1, "40956 rew")],
    ("gameobject", 260263): [],                                                         # a double of 260264 in Felsoul Hold
    ("gameobject", 260264): [(511.6, 4232.6, "42079 compl|rew"), (2141.6, 4325.3, "43809 rew"), (3037.2, 4946.5, "43808 rew"),
                             (622.4, 4477.2, "41575 rew")],
    ("gameobject", 260265): [(1204.1, 4248.2, "43813 rew")],
    ("gameobject", 260268): [(1209.2, 3105.0, "44084 compl|rew")],
    ("gameobject", 260269): [(433.5, 4007.5, _HOME)],
    ("gameobject", 260270): [],                                                         # a double of 260269
    ("gameobject", 265529): [(530.4, 3772.0, "42889 compl|rew")],
    ("gameobject", 266031): [(875.5, 3633.4, "44740 compl|rew")],
    ("gameobject", 266828): [(2107.1, 3379.3, "45066 !none")],
    # Thalyssra, Valtrois and Oculeth: each has a second entry for the time of the insurrection
    ("creature", 107712): [(1758.7, 4540.7, "40972 compl|rew & 42486 rew")],                # Verene
    ("creature", 108063): [(741.1, 4204.0, "40745 in log"), (738.0, 4198.5, "40745 rew & 42486 none|taken"),
                           (428.2, 4013.9, "42486 compl|rew & 40972 none|taken"), (1757.2, 4541.1, "40972 compl|rew & 42486 rew")],
    ("creature", 107126): [(2040.9, 5691.9, "42230 none|taken"), (1875.9, 5473.8, "always"), (1722.4, 4612.2, "42230 compl|rew")],   # Farodin
    ("creature", 97140): [(1709.1, 4627.5, "42229 compl OR 42229 rew & 40325 none"), (1734.2, 4598.5, "40325 !none & 42889 none|taken")],
    ("creature", 115736): [(1749.1, 4632.3, "42889 compl|rew")],
    ("creature", 103155): [(1732.5, 4603.7, "41138 compl|rew & 42889 none|taken"), (1707.3, 4630.6, "41138 taken")],
    ("creature", 115371): [(1722.5, 4604.0, "42889 compl|rew")],
    ("creature", 98548): [(1707.0, 4625.9, "40830 compl|rew & 40956 none|taken"), (1776.4, 4624.7, "40956 compl|rew & 38649 none|taken")],
    ("creature", 115710): [(1777.2, 4624.0, "38649 compl|rew")],
}
# the transport devices of Oculeth's workshop: they work at any time, or whoever is inside is locked in
for _e in (245925, 245926, 245927, 245954, 245942, 245948, 245947, 245928, 245950):
    RULES[_e, "40747 in log"] = "always"
RULES.update({
    (114958, "44724 !none"): "44738 none|taken",                                    # the subjugators are 44723's as well
    (115067, "44725 compl OR 44725 rew & 44814 none|taken"): "44725 !none & 44814 none|taken",   # Silgryn waits at the Felsoul
    (115018, "38694 none|compl & 38720 rew OR 38720 compl"): "38720 compl|rew & 38694 !rew OR 38692 compl|rew & 38694 !rew",     # Silgryn at the boat
    # who gives or takes a second quest that is done on its own
    (99575, "40306 compl|rew"): "40306 compl|rew OR 40578 !none",                   # Thaedris at the tombs
    (99093, "40266 compl|rew"): "40266 compl|rew OR 40744 compl|rew",               # Thaedris at Tel'anor: each side has its quest
    (102410, "41426 compl|rew"): "41426 compl|rew OR 41709 !none",                  # Toryl
    (101848, "40972 compl|rew"): "40972 compl|rew OR 44738 rew",                    # Absolon and Noressa: 45056 needs no Moon Guard
    (114948, "38695 in log OR 38695 rew & 38720 !rew"): "38695 in log OR 38695 rew & 38694 none",
    (102600, _ANY_TIME % ("40745 taken OR ", "")): "41138 none|taken",              # Valtrois at the ley station
})
# the script of the disguise (stage cpp/BrokenIsles/suramar_disguise_dc.cpp) goes with the same build
AFTER_BUILD = [("spell_script_names: the disguise of the city (suramar_disguise_dc.cpp)",
                "DELETE FROM `spell_script_names` WHERE `spell_id` = 202477 AND `ScriptName` = 'spell_suramar_masquerade_dc';\n",
                "INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES\n(202477,'spell_suramar_masquerade_dc');\n")]
