"""Court of Stars (map 1571): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py, d_import.py and
d_rules.py; the method and the state stand in BrokenIsles/CourtOfStars/."""
MAP = 1571
ZONE = 8079

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
QUESTS = {43314: "Court of Stars: Beware the Fury of a Patient Elf"}
_EVENT = "belongs to a world quest that this port does not have"
_KEYSTONE = "belongs to retail's keystone run"
_CAUGHT = "a script summons it; the dump caught it in the middle of a run"
LEFT_OUT = {("creature", 104278): "Talixae's three Enforcers stand where LegionCore has them (HAND): the dump holds one of them twice",
            ("creature", 108740): _EVENT, ("creature", 108796): _EVENT, ("gameobject", 246805): _EVENT,
            ("gameobject", 252410): _EVENT, ("gameobject", 251316): _EVENT, ("gameobject", 251323): _EVENT,
            ("creature", 110443): "Melandrus' script brings Elisande for the talk before the fight",
            ("creature", 107141): "the boat over the canal, caught on its way: the lantern's script brings it",
            ("creature", 107442): "an invisible helper that drew the looks of the party guests: instance_court_of_stars_dc does its work",
            ("creature", 107564): "an invisible helper of retail's conversations",
            ("gameobject", 246779): _KEYSTONE, ("gameobject", 252686): _KEYSTONE, ("gameobject", 239323): _KEYSTONE,
            ("gameobject", 251446): "an invisible wall of another build", ("gameobject", 252551): "no source has a template for it"}
FROM = {("creature", 104218): "reforged",        # bfa's sniff ended before the terrace
        ("creature", 105117): "reforged", ("creature", 105160): "reforged", ("creature", 106112): "reforged",
        ("creature", 106113): "reforged", ("creature", 105157): "argus"}
DOORS = {251849: (1, "the Waypoint Door out of the plaza: open once Gerdo is dead"),
         251847: (1, "the Manor Door: open once Talixae is dead"),
         251848: (1, "the Skyward Terrace: open once the spy is dead, shut while Melandrus fights"),
         251846: (1, "a house that never opens"), 253922: (1, "a house that never opens"),
         249386: (1, "an arcane barrier at the edge of the court"), 266919: (1, "the way into the Nighthold")}
ZONES_BEFORE = (7334, 7558, 7503, 7541, 7637)          # Suramar is live before it: the door, the quest giver and some spells are the zone's
SOURCE_SLIPS = [("UPDATE quest_template SET Level = -1 WHERE Id = 43314", "113 is above the level of the source's zone: as high as the player, like the other instances' quests"),
                ("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1571 AND spawntimesecs < 86400",
                 "Legion's hour: a finished boss would come back while the group is inside, and its first Reset takes the DONE away"),
                ("UPDATE gameobject SET state = 1 WHERE map = 1571 AND id IN (265469, 265470)", "two gondolas far out: state 24 is a stop frame that 3.3.5 does not know"),
                ("DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid = 105264", "Legion's boat for one rider: its paths are not in the source, our boat is 107141"),
                ("UPDATE creature_template SET AIName = '' WHERE entry = 105264", "see above"),
                ("UPDATE creature_addon SET auras = trim(replace(' ' || auras || ' ', ' 29266 ', ' ')) WHERE auras LIKE '%29266%' AND guid IN "
                 "(SELECT guid FROM creature WHERE map = 1571 AND id = 104246)", "a guard among his sabers that lay dead for ever and was still a foe"),
                ("DELETE FROM conditions WHERE SourceTypeOrReferenceId = 19 AND SourceEntry = 43314 AND ConditionTypeOrReference = 17",
                 "asks for Legion's achievement 11124, which 3.3.5 does not have: the server would drop the row with an error"),
                ("UPDATE quest_template SET OfferRewardText = '<Thalyssra closes her hand tightly around the spellstone.>$b$bHe brought this on "
                 "himself.$b$bI have no wish to live in the past. Without him Elisande is weaker, and we are one step closer to undoing the "
                 "harm that was done to the shal''dorei.' WHERE Id = 43314", "the source has a machine's translation with wrong names")]
SCRIPTS = {"scripts": {}, "stock_bindings": {}, "arrival": {}, "spell_script_names": [], "template_fixes": {},
           "needs": {"tracking_quests": {"ids": []}}, "smart_scripts_ac": {}, "spellclick_ac": {}, "new_spawns": {}, "loot": {},
           "import_items": {"items": []},
           "import_creatures": {"items": [dict(entry=e, zone="CourtOfStars", why=w) for e, w in {
               104278: "Talixae: her Enforcers", 104918: "Gerdo: a Vigilant Duskwatch for every beacon that still burns",
               110403: "Gerdo: the Streetsweeper", 107141: "the boat over the canal", 105296: "Ly'leth on the boat",
               112668: "Talixae: the imps of the Infernal Eruption", 105754: "Melandrus: his image",
               112687: "Melandrus: the Enveloping Winds", 110443: "Melandrus: Elisande before the fight",
               108151: "the spy shows who they are"}.items()]}}
# what the masks turn a guest into (213213 and the sixteen costumes 213080-213108): nobody spawns them, but the spell reads their look
SUMMONED = (102537, 107393, 107404, 107406, 107408, 107409, 107410, 107411, 107412, 107413, 107414, 107416, 107417, 107418, 107419,
            107422, 107424)


def fixes():
    """Talixae's three Enforcers by hand; numbers 5,980,001 up."""
    import gen_pandaria_import as G
    rows = G.HAND_SPAWNS.setdefault(ZONE, [])
    for n, at in enumerate(((1161.85, 3279.33, 20.0, 3.82), (1041.14, 3388.77, 19.96, 3.27), (1182.30, 3350.27, 20.0, 1.57)), 1):
        rows.append(dict(guid=5980000 + n, id=104278, area=8183, at=at, secs=86400, quest=0, why="Talixae's Enforcer (LegionCore's place)"))
    return {}


# ---- d_rules.py, d_import.py: creatures ------------------------------------------------------------------------------
# Retail's keystone run had 30 minutes.
# Legion's own angles. Resonant Slash behind him: the script turns him round for it. Piercing Gale has 3 degrees and a missile's
# width in Legion; ours asks for the middle of a player, so it needs more
CONES = {206574: 60, 206580: 60, 207979: 90, 209027: 60, 209628: 10, 212031: 20, 214688: 80}
INSTANCE = {"script": "instance_court_of_stars", "short": "COS", "timer": 1800}
BOSSES = {104215: "Patrol Captain Gerdo", 104217: "Talixae Flamewreath", 104218: "Advisor Melandrus"}
FIGHTS = {108151, 104918, 104278, 112668}
LEVELLED = {105754, 110403, 112687}
_STILL = "a thing to click, nobody's enemy"
_CIVIL = {"faction": (35, "a guest of the party: nobody's enemy")}
_THING = {"faction": (35, _STILL), "rank": (0, _STILL), "unit_flags": (0x2 | 0x100 | 0x200, _STILL), "npcflag": (1, "the script's menu")}
TEMPLATE = {e: _THING for e in (104245, 105117, 105157, 105160, 105215, 105249, 105729, 106024, 106110, 106113)}
TEMPLATE[106112] = _THING
TEMPLATE[108151] = {"faction": (16, "the source has 35 and lets a script turn it: here Gerenth comes only to fight")}
_FOE = {"faction": (16, "the source has 35: it takes the summoner's side there")}
for _e in (104918, 110403, 112668, 105754, 112687, 106584, 106585):        # the last two: the oculus that Searing Glare calls (12-24)
    TEMPLATE[_e] = dict(_FOE)
_SEAT = "a seat for a scene of retail: a click on it would do nothing here"
for _e in (104215, 104218, 105754, 107141):
    TEMPLATE.setdefault(_e, {}).update(npcflag=(0, _SEAT), VehicleId=(0, _SEAT))
TEMPLATE[107141]["faction"] = (35, "scenery")
for _e in (104217, 104273, 104274, 104275):
    TEMPLATE.setdefault(_e, {})["speed_run"] = (1.42857, "20 yards a second in the sniff, caught on a charge: nobody gets away from that")
SCRIPT_NAMES = {"boss_patrol_captain_gerdo_dc": 104215, "npc_cos_vigilant_duskwatch": 104918, "npc_cos_streetsweeper": 110403,
                "npc_cos_arcane_beacon": 104245, "npc_cos_duskwatch_sentry": 104251,
                "boss_talixae_flamewreath_dc": 104217, "npc_cos_talixae_guard": (104273, 104274, 104275),
                "npc_cos_felbound_enforcer": 104278, "npc_cos_felfire_imp": 112668,
                "boss_advisor_melandrus_dc": 104218, "npc_cos_image_of_melandrus": 105754, "npc_cos_enveloping_winds": 112687,
                "npc_cos_signal_lantern": 105729, "npc_cos_nightborne_boat": 107141, "npc_cos_lyleth": 106468,
                "npc_cos_suspicious_noble": 107435, "npc_cos_gerenth_the_vile": 108151,
                "npc_cos_diversion": (105117, 105157, 105160, 105215, 105249, 106024, 106110, 106112, 106113)}
SPELLS = {s: "" for s in (
    # Gerdo, his beacons and sentries
    207261, 206574, 206580, 207278, 207806, 210435, 207815, 219475, 219477, 219483, 219498, 215204, 210253, 210257, 210261, 209036,
    # Talixae
    207906, 207907, 208165, 207881, 207887, 211457, 209722, 207850, 209719, 209713, 209378, 207980, 207981, 207979, 211464, 211477,
    224374, 224375, 224377,
    # Melandrus
    209628, 209676, 209678, 209741, 209742, 209602, 209667, 209614, 224330, 224333,
    # the party and the things to click
    213213, 213233, 213304, 214688, 214690, 214692, 211081, 211102, 211093, 211084, 209524, 56745)}
# ground areas (legion_spells.py): spell -> (yards, the spell whose damage goes in). Sizes: Reforged's areatrigger_template
GROUND = {211387: (3, 211391), 209495: (4, 209512)}
_BOND = {"why": "+100% damage and health each is for a group that has sent the guards away: 25% keeps the fight possible beside all three",
         "effects": {i: {"EffectBasePoints": 25} for i in range(3)}}
_CONE = {"why": "target 60 asks the conditions table and hits friends too: 104 is the plain cone before the caster",
         "effects": {i: {"ImplicitTarget_0": 104} for i in range(2)}}
SPELL_FIX = {207850: _BOND, 209713: _BOND, 209719: _BOND, 209722: _BOND, 206574: _CONE, 206580: _CONE,
             219498: {"why": "the script finds who stands in the beam and hits each of them: one enemy instead of everybody within 100 yards",
                      "effects": {0: {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0, "EffectRadiusIndex_1": 0}}, "SpellMisc": {"RangeIndex": 13}},
             209512: {"why": "a pool: a quarter of a player's health every two seconds, 13% now, bots need a moment to step out",
                      "effects": {0: {"EffectBasePoints": 200000}}}}
SPELL_FIX[209495] = {"why": "the pool of the same spell", "effects": {1: {"EffectBasePoints": 200000}}}
WORN = {219477: "the line the Streetsweeper will burn", 224330: "Melandrus: the winds that drift about"}
