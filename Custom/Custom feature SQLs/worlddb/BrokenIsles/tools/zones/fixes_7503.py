"""Highmountain: hand-made repairs (see fixes_7334.py for the shape). Each answers one line of the credit audit or a finding of
the walk through the chains; what Legion did was read in LegionCore-7.3.5, ArgusCore and LegionCore-Reforged. Why a quest differs
from Legion is told in ../../05_HIGHMOUNTAIN.md. Every place was checked on the staged server maps (floor and walking part)."""
from legion_fix_tools import *  # noqa: F401,F403
import legion_band as LB
import legion_zones as LZ
import runpy

Z = HIGHMOUNTAIN
COND, SPAWN, GO_SPAWN, _place = tables(Z)
REWARDED, AURA, NEAR = 8, 1, 29                 # condition types: quest rewarded, aura, creature near the player
_IMMUNE = 0x300                                 # nobody can attack it
_THREE = (3000, 3000, 20000, 20000)
_CLOSE, _TALK = (72, (), 7, (), None), 0x8000

# ---- numbers that are taken here ---------------------------------------------------------------------------------------
PC.FOREIGN_ENTRIES[Z] = {"c": {95013: "First Aid", 95017: "Hunter"}}
_WORMHOOK, _SPRAYED = 5395013, 5395017          # Drogbar Wormhook, "Drogbar sprayed"


def _los(npc, yards, credit, quest, wait=1000):
    """Credit when a player with the quest comes near (walking, in sight)."""
    return _credit(npc, 10, (2, yards, wait, wait, 1), credit, quest)


def _hello(npc, credit, quest, *more):
    """A click on the NPC counts; more = further rows linked to it."""
    return _chain(_credit(npc, 64, (), credit, quest), _sr(0, 61, 72, "%s - Linked - Close Gossip" % npc, tgt=7), *more)


def _say(npc, group, tgt=1, wait=0):
    return _sr(0, 61, 1, "%s - Linked - Say Line %d" % (npc, group), ap=(group, wait), tgt=tgt)


def _leave(npc, ms, secs):
    return _sr(0, 61, 41, "%s - Linked - Despawn, back after %d s" % (npc, secs), ap=(ms, secs))


def _shown_after(entry, quest, name):
    return [30, 0, entry, 0, 0, REWARDED, 0, quest, 0, 0, 0, 0, 0, "", "%s - only visible after quest %d (DC)" % (name, quest)]


def _option_if(menu, option, name, *conds):
    for v in conds:
        t, a, b, c, neg = (tuple(v) + (0, 0, 0, 0))[:5]
        COND.append([15, menu, option, 0, 0, t, 0, a, b, c, neg, 0, 0, "", "%s - option %d (DC)" % (name, option)])


# ---- the order of the quests --------------------------------------------------------------------------------------------
# the table stands in source_7503.py, because the rows of the source name the next quest as well
_ORDER = runpy.run_path(LZ.path("source", Z, "py"))["ORDER"]
G.CHAIN_FIXES.update({k: ({"PrevQuestID": a, "NextQuestID": b, "ExclusiveGroup": g}, "the zone's story order (_ORDER)")
                      for k, (a, b, g) in _ORDER.items()})
G.BREADCRUMBS.update({39386: (39670, "sends the player to Razik"), 40217: (40170, "sends the player to Hemet"),
                      39417: (40170, "sends the player to Hemet")})

# ---- Thunder Totem, the Rivermane ---------------------------------------------------------------------------------------
# 38907: Oro 106244 waits on the roof, where Legion's flight lands. Whoever walks reaches Mayla below first: she counts as well
G.SMART_MORE[(93826, 0)] = [(None, _near("Mayla Highmountain", "Keepers of the Hammer", 106244, 15))]

# 39272: four idols, each its own entry; the click smashes one
for _e in (99433, 99434, 99435, 99436):
    G.SMART_FIXES[(_e, 0)] = _chain(_credit("Poison Idol", 73, (), 94965, "Poisoned Crops"), _leave("Poison Idol", 500, 15))

# 39614: Legion waits until the kicked fish lands in water
G.SMART_FIXES[(95148, 0)] = _chain(_credit("Whitewater Carp", 73, (), 95148, "Fish Out of Water"), _leave("Whitewater Carp", 2500, 60))

# 39277: the sprayer hits every enemy in front of the player. Each drogbar counts once until it resets or returns; a kill of
# one that was not sprayed counts too, for everybody who cannot use the item
_BUGS = 190421
for _e, _name, _rows in (
        (_WORMHOOK, "Drogbar Wormhook", [
            _sr(8, 0, 11, "Drogbar Wormhook - In Combat - Cast 'Leech'", ep=(5000, 8000, 12000, 15000), ap=(194888,), tgt=2)]),
        (96124, "Drogbar Rivertroller", [
            _sr(8, 1, 11, "Drogbar Rivertroller - Out of Combat - Cast 217402", ep=(0, 10000, 7000, 16000), ap=(217402,)),
            _sr(9, 0, 11, "Drogbar Rivertroller - In Combat - Cast 'Razor Gills'", ep=(0, 0, 2500, 3000), ap=(195240, 64), tgt=2)])):
    _phase1 = dict(event_phase_mask=1)
    G.SMART_FIXES[(_e, 0)] = [
        _sr(0, 11, 22, "%s - On Respawn - Not sprayed yet (phase 1)" % _name, ap=(1,)),
        _sr(1, 25, 22, "%s - On Reset - Not sprayed yet (phase 1)" % _name, ap=(1,)),
        dict(_credit(_name, 8, (188465,), _SPRAYED, "Spray and Prey"), id=2, link=3, **_phase1),
        _sr(3, 61, 134, "%s - Linked - The bugs come (190421)" % _name, ap=(_BUGS,), tgt=7, link=4),
        _sr(4, 61, 134, "%s - Linked - The bugs come (190421)" % _name, ap=(_BUGS,), tgt=7, link=5),
        _sr(5, 61, 22, "%s - Linked - Sprayed (phase 2)" % _name, ap=(2,)),
        dict(_credit(_name, 6, (), _SPRAYED, "Spray and Prey", tgt=1), id=6, **_phase1),
        _sr(7, 6, 45, "%s - On Death - The grubs near it hear of it" % _name, ap=(1, 1), tgt=11, tp=(94688, 10))] + _rows
    COND.append([13, 1, 188465, 0, int(_e == 96124), 31, 0, 3, _e, 0, 0, 0, 0, "", "Bug Sprayer - only hits %s %d (DC)" % (_name, _e)])

# ---- Riverbend and Neltharion's Vault ------------------------------------------------------------------------------------
# 42104: Legion's extra button calls the villagers together; here one talks to them
G.SMART_FIXES[(100520, 0)] = _hello("Rivermane Tauren", 100520, "The Underking Comes", _say("Rivermane Tauren", 0),
                                    _leave("Rivermane Tauren", 3000, 25))
for _e in (100520,):
    G.TEMPLATE_FIXES[_e] = {"gossip_menu_id": (0, "the talk itself is the goal of 42104")}

# 39025: the rock hand is talked to (it was a seat); hostile, it would refuse the talk
G.TEMPLATE_FIXES[97648] = {"faction": (35, "Grasp of Dargrul: a hostile creature cannot be clicked"), "npcflag": (1, "39025: a click "
                           "breaks the hand"), "VehicleId": (0, "39025: nobody rides the hand")}

# 39027: Dargrul stands on a ledge above the chamber; Legion counts by an area trigger
G.SMART_FIXES[(94610, 0)] = _near("Dargrul", "Dargrul and the Hammer", 94610, 70) + [
    _sr(1, 10, 1, "Dargrul - On OOC LOS (a player within 75 yd) - Say Line 1", ep=(2, 75, 30000, 30000, 1), ap=(1, 6000), gate=39027),
    _sr(2, 52, 1, "Dargrul - On Text 1 Over - Say Line 0", ep=(1, 94610), ap=(0,)),
    _sr(3, 52, 1, "Dargrul - On Text 1 Over - Ularogg says line 3", ep=(1, 94610), ap=(3,), tgt=11, tp=(97827, 40))]
G.SMART_FIXES[(97827, 0)] = []
G.SMART_ADD[(93805, 0)] = [dict(quest=39027, cond=[(PROGRESS, 39027, 0, 1)], rows=[
    _los("Spiritwalker Ebonhorn", 25, 93805, "Dargrul and the Hammer")])]

# 39575: Legion's Ebonhorn walks ahead and the group jumps 150 yards down; the ramp behind him leads there as well
G.SMART_FIXES[(96273, 0)] = _near("Wrathion", "The Path of Huln", 96164, 45) + [
    dict(_near("Wrathion", "The Path of Huln", 96273, 45)[0], id=1)]
G.SMART_MORE[(96164, 0)] = [(39575, [_sr(0, 10, 75, "Spiritwalker Ebonhorn - On OOC LOS (a player within 12 yd) - Slow Fall for the "
                                         "jump", ep=(2, 12, 5000, 5000, 1), ap=(130,), tgt=7)])]

# 39487: at half health Dargrul turns Gelmogg into another creature number, which was friendly and gave no credit
G.TEMPLATE_FIXES[95882] = {"faction": (1711, "Gelmogg after his change is still an enemy"), "unit_flags": (ATTACKABLE, "as 95881"),
                           "KillCredit1": (95881, "39487 counts him"), "KillCredit2": (100261, "as 95881"),
                           "lootid": (95881, "as 95881")}

# ---- the Bloodtotem ------------------------------------------------------------------------------------------------------
# 39873: Navarrogg sits in his cage; the ender of the dump, the cage itself, stands nowhere
G.QUEST_ENDERS_EXTRA[39873] = ("c", 97667, "I Have a Bad Feeling About This: Navarrogg in the cage, who gives it")
G.TEMPLATE_FIXES[97667] = {"faction": (35, "Navarrogg in the cage gives a quest")}

# 39860: the click on Navarrogg brings Marakhan. A fixed Marakhan 38 yards beside him kept that click from working
_instead_of_spawn(Z, {97418: "Marakhan of 39860: the click on the bound Navarrogg brings him"})
G.SMART_FIXES[(97675, 0)] = _chain(
    _sr(0, 38, 11, "Invisible Man - On Data Set 0 1 - Cast 'Pit Lord Portal'", ep=(0, 1), ap=(192682,)),
    _sr(0, 61, 12, "Invisible Man - Linked - Summon Marakhan", ap=(97418, 4, 120000)))

# 39374: Oakin walks to Torok's tent in Legion; here he waits there as well, and the talk of the two counts from fifteen yards
_place(SPAWN, 95256, 7782, (5335.47, 4919.65, 691.97, 0.86), 39374, "Oakin at Torok's tent")
G.SMART_MORE[(98904, 0)] = [(None, _near("Bloodtotem Warmonger", "An Audience with Torok", 95256, 15))]

# 39860: the freed Navarrogg stands beside the place where he was bound as well; Legion summons him there. Who has not done the
# rite sees the bound one, who has done it the freed one
_place(SPAWN, 96286, 7807, (5128.0, 5042.0, 629.0, 3.5), 39860, "Navarrogg, freed")
_STATE, _DONE = 47, 2 | 64                      # condition: state of a quest; complete or rewarded
COND += [[30, 0, 96286, 0, 0, _STATE, 0, 39860, _DONE, 0, 0, 0, 0, "", "Navarrogg freed - only visible after the rite of 39860 (DC)"],
         [30, 0, 96286, 0, 0, REWARDED, 0, 39381, 0, 0, 1, 0, 0, "", "Navarrogg freed - not visible after 39381 (DC)"],
         [30, 0, 95259, 0, 0, _STATE, 0, 39860, _DONE, 0, 1, 0, 0, "", "Navarrogg bound - not visible after the rite of 39860 (DC)"]]

# 39381: the ride to the refuge
G.SMART_FIXES[(96286, 0)] = _option_rows("Stonedark Drogbar", 18673, 0, "Quest Credit 'Rock Troll in a Hard Place'", [
    (33, (96286,), 7, (), None), (62, (PC.MAP,), 7, (), (5435.1, 4497.7, 642.4, 3.467))])

# 39426 / 40229: the drogbar who fights beside the player ends the one and starts the other
G.QUEST_STARTERS_EXTRA[40229] = ("c", 96453, "Step into the Dark: the drogbar who came along to Torok; he ends the quest before it")

# 39456: his oath, at the gate
_VOWS = "%s waits at the foot of Thunder Totem"
for _e, _oath, _menu, _quest, _title, _name in ((98773, 99225, 18944, 39387, "The Skies of Highmountain", "Lasan Skyhorn"),
                                                (99619, 99624, 18971, 39456, "Unexpected Allies", "Navarrogg")):
    G.SMART_FIXES[(_e, 0)] = [_credit(_name, 64, (), _e, _title)] + _option_rows(_name, _menu, 0, "the oath", [
        (33, (_oath,), 7, (), None), (1, (0, 5000), 1, (), None)], base=1) + [
        _sr(4, 52, 1, "%s - On Text 0 Over - Say Line 1" % _name, ep=(0, _e), ap=(1, 7000)),
        _sr(5, 52, 1, "%s - On Text 1 Over - Say Line 2" % _name, ep=(1, _e), ap=(2,))]
    COND.append(_visible(0, _e, _quest, _name))
    COND.append(_shown_after(_oath, _quest, _name + " in the hall"))
    _option_if(_menu, 0, _name, (Q, _quest))

# ---- the Skyhorn ---------------------------------------------------------------------------------------------------------
# 39318: the totem's wind blows the fires out (189168); its bearer also does when he walks up to one
G.SMART_ADD[(95261, 0)] = [dict(quest=39318, cond=[(PROGRESS, 39318, 0, 1)], rows=[
    _los("Fire Stalker", 8, 95261, "Nursing the Wounds", 3000), _leave("Fire Stalker", 500, 20)])]

# 39387: Aviash carries the player from the Witchqueen's summit to the foot of Thunder Totem; here he sends them there at once
_AVIASH = 98777
G.TEMPLATE_FIXES[_AVIASH] = {"npcflag": (1, "39387: the talk takes the place of the flight"), "VehicleId": (0, "nobody rides him"),
                             "unit_flags": (_TALK | _IMMUNE, "Aviash is talked to")}
G.MENU_NEW[_AVIASH] = (_AVIASH, 68, [("Carry me to Thunder Totem.", 0, [(Q, 39387, 0, 0)])], "The Skies of Highmountain 39387: the way back")
G.SMART_FIXES[(_AVIASH, 0)] = _option_rows("Aviash", _AVIASH, 0, "Thunder Totem", [
    (62, (PC.MAP,), 7, (), (4226.4, 4421.4, 663.4, 3.56))])

# ---- Mucksnout Den -------------------------------------------------------------------------------------------------------
# 39773: Uriah's last words
G.TEMPLATE_FIXES[97095] = {"npcflag": (1, "Soulkeeper Uriah: the click is the goal of 39773")}
G.SMART_FIXES[(97095, 0)] = _hello("Soulkeeper Uriah", 97095, "The Soulkeeper's Fate", _say("Soulkeeper Uriah", 1, wait=4000)) + [
    _sr(3, 52, 1, "Soulkeeper Uriah - On Text 1 Over - Say Line 2", ep=(1, 97095), ap=(2, 9000)),
    _sr(4, 52, 1, "Soulkeeper Uriah - On Text 2 Over - Say Line 3", ep=(2, 97095), ap=(3, 6000))]

# ---- the battle of Snowblind Mesa ----------------------------------------------------------------------------------------
# 38915: a second Mayla stands exactly on the first
G.QUEST_STARTERS_EXTRA[38915] = ("c", 93826, "Battle of Snowblind Mesa: Mayla in Thunder Totem (Legion shows 108434 in her place)")
_instead_of_spawn(Z, {108434: "a second Mayla on the spot of 93826, for a phase of Legion"})
G.SMART_FIXES[(108434, 0)] = []
G.SMART_FIXES[(93846, 0)] = [
    _sr(0, 19, 1, "Mayla Highmountain - On Quest 39776 Accepted - Say Line 0", ep=(39776,), ap=(0,)),
    _sr(1, 19, 1, "Mayla Highmountain - On Quest 42512 Accepted - Say Line 1", ep=(42512,), ap=(1,))]

# 42088: the villagers answer only who has the quest, and once
for _slot, (_e, _menu, _name) in enumerate(((106115, 19560, "Red Skymane"), (106153, 19561, "Tarvim Daywalker"),
                                            (106191, 19565, "Old Nefu"))):
    _option_if(_menu, 0, _name, (Q, 42088), (PROGRESS, 42088, _slot, 0))

# 42512: a scene in Legion. Here Dargrul stands at the bridge to the breach while the quest runs
_place(SPAWN, 107704, 7828, (3864.0, 3888.0, 898.4, 0.62), 42512, "Dargrul at the bridge")
_summoned(Z, {107704: "Dargrul of 42512, hand-placed"})
COND.append(_visible(0, 107704, 42512, "Dargrul"))
G.SMART_FIXES[(107704, 0)] = _near("Dargrul", "Highmountain Stands", 107704, 40)

# 39780: Mayla at the way into the lair
G.SMART_FIXES[(97352, 0)] = _near("Mayla Highmountain", "The Underking", 97352, 20) + [
    _sr(1, 10, 1, "Mayla Highmountain - On OOC LOS (a player within 20 yd) - Say Line 3", ep=(2, 20, 60000, 60000, 1), ap=(3,),
        gate=39780)]

# ---- Hemet Nesingwary ----------------------------------------------------------------------------------------------------
# 40170: the amateurs could not be clicked; Legion lets some of them fight, here all of them give in
for _e in (96591, 98804):
    G.TEMPLATE_FIXES[_e] = {"unit_flags": (_TALK | _IMMUNE, "Amateur Hunter: the dump's 0x2008310 cannot be selected"),
                            "faction": (35, "Amateur Hunter is talked to (40170)")}
    G.SMART_FIXES[(_e, 0)] = _option_rows("Amateur Hunter", 18909, 0, "Quest Credit 'Amateur Hour'", [
        (33, (98947,), 7, (), None), (1, (0,), 1, (), None), (41, (4000, 60), 1, (), None)])
_option_if(18909, 0, "Amateur Hunter", (Q, 40170))

# 40216: Addie learns by chance from her own shots in Legion. Here she comes along and every kill of a kind is a lesson
_KILLS = ((97354, (94238, 98808, 94198)), (99935, (94151,)), (99936, (94149, 99481)))
for _credit_entry, _animals in _KILLS:
    for _e in _animals:
        G.TEMPLATE_FIXES[_e] = {"KillCredit2": (_credit_entry, "a lesson for Addie (40216)")}
_summoned(Z, {99034: "kill credit of 40216", 99039: "Addie on the hunt, 40216"})
_summoned(Z, {e: "kill credit of 40216" for e, _a in _KILLS})
G.SMART_FIXES[(94434, 0)] = _option_rows("Addie Fizzlebog", 18927, 0, "Quest Credit 'A Hunter at Heart'", [
    (33, (99034,), 7, (), None), (12, (99039, 3, 600000, 0, 0, 3), 7, (), (1.5, 1.5, 0.5, 0.0))])
_option_if(18927, 0, "Addie Fizzlebog", (NEAR, 99039, 30, 0, 1))
G.TEMPLATE_FIXES[99039] = {"name": ("Addie Fizzlebog", "she hunts beside the player; Legion calls her Pinerock Hunter"),
                           "npcflag": (0, "Addie on the hunt has nothing to say")}
G.SMART_FIXES[(99039, 0)] = [
    _sr(0, 60, 29, "Addie Fizzlebog - 1 s after her summon - Follow her player", ep=(1000, 1000, 20000, 20000), ap=(2, 90), tgt=23),
    dict(_sr(1, 38, 1, "Addie Fizzlebog - On Data Set 1 1 (a kill near her) - Say Line 1", ep=(1, 1, 8000, 8000), ap=(1,)),
         event_chance=40),
    _sr(2, 0, 11, "Addie Fizzlebog - In Combat - Cast 'Shoot'", ep=(1000, 2000, 3000, 3000), ap=(192568,), tgt=2)]

# 40228: the flare is only a light here; Irewing sits above the basin
G.TEMPLATE_FIXES[95762] = {"unit_flags": (ATTACKABLE, "Irewing: the dump's flags make it immune to players until the flare")}

# ---- Shipwreck Cove ------------------------------------------------------------------------------------------------------
# 40049: swim through the weed; Legion counts for the murloc the player plays
G.SMART_FIXES[(99173, 0)] = [dict(r, gate=40049) if n == 0 else r for n, r in enumerate(_chain(
    _los("Slimeweed", 4, 99173, "Slime Time", 500), _leave("Slimeweed", 300, 30)))]

# ---- the kobolds of the Candle -------------------------------------------------------------------------------------------
# 40339 / 40345: whoever sits down sees the kobolds of the goals still open, each player his own
_THRONE = "Throne of Ordering Around"
_KOBOLDS = ((40339, 1, 99745, "Snazzle Shinyfinder", (2.5, 4.0, 0.6, 4.2)), (40339, 2, 99746, "Trytooth Hardchisel", (-2.5, 4.0, 0.6, 5.2)),
            (40339, 3, 99747, "Kindle Candlecrafter", (0.0, 5.5, 0.6, 4.7)), (40345, 1, 99781, "Snazzle Shinyfinder", (2.5, 4.0, 0.6, 4.2)),
            (40345, 2, 99782, "Trytooth Hardchisel", (-2.5, 4.0, 0.6, 5.2)))
_MENUS = {99745: (18992, 2), 99746: (18995, 2), 99747: (18997, 2), 99781: (19002, 1), 99782: (19003, 2)}
G.SMART_ADD[(245340, 1)] = [dict(quest=q, cond=[(PROGRESS, q, slot, 0)], rows=[
    _sr(0, 70, 12, "%s - On Use - Summon %s for this player" % (_THRONE, name), ep=(2,), ap=(e, 3, 90000, 0, 0, 3), tgt=1, xyz=at)])
    for q, slot, e, name, at in _KOBOLDS]
_summoned(Z, {e: "a kobold of %d, brought by the throne" % q for q, _s, e, _n, _a in _KOBOLDS})
for _q, _s, _e, _name, _a in _KOBOLDS:
    _menu, _options = _MENUS[_e]
    _title = "Candle of Command" if _q == 40339 else "Burn the Candle at Both Ends"
    _rows = []
    for _o in range(_options):
        _rows += _option_rows(_name, _menu, _o, "Quest Credit '%s'" % _title, [(33, (_e,), 7, (), None)] + (
            [] if _e == 99747 else [(1, (3,), 1, (), None)]) + [(81, (0,), 1, (), None), (41, (3000,), 1, (), None)], base=len(_rows))
    G.SMART_FIXES[(_e, 0)] = _rows

# ---- Rockcrawler Chasm ---------------------------------------------------------------------------------------------------
# 42425: the rope. No way leads to the bottom, and none back: both ends are clicked
_ROPE, _OREN = 107415, 94068
G.TEMPLATE_FIXES[_ROPE] = {"npcflag": (1, "Oren's Rappel Point: a talk option takes the place of Legion's rappel script")}
_place(SPAWN, _ROPE, 7853, (5108.0, 4195.0, 437.5, 0.0), 42425, "the lower end of Oren's rope")
G.MENU_NEW[_ROPE] = (_ROPE, 68, [("<Climb down into the chasm.>", 0, [(NEAR, _OREN, 40, 0)]),
                                 ("<Climb up to the bridge.>", 0, [(NEAR, _OREN, 40, 0, 1)])],
                     "Going Down, Going Up 42425: Oren stands at the upper end")
G.SMART_FIXES[(_ROPE, 0)] = _option_rows("Oren's Rappel Point", _ROPE, 0, "down", [
    (62, (PC.MAP,), 7, (), (5110.0, 4199.0, 437.5, 1.2))]) + _option_rows("Oren's Rappel Point", _ROPE, 1, "up", [
        (62, (PC.MAP,), 7, (), (5111.5, 4197.0, 684.4, 5.4))], base=2)

# 39305: the nest lies on a ledge above the entrance; players climb it, Oren helps everybody else
G.GOSSIP_OPTIONS_EXTRA[18855] = [(0, 0, "Show me the way up to the empty nest.", 1, 1, (39305,), "Oren Windstrider: the nest of 39305")]
G.SMART_MORE[(_OREN, 0)] = [(None, _option_rows("Oren Windstrider", 18855, 0, "the nest", [
    (62, (PC.MAP,), 7, (), (5229.5, 4034.0, 823.3, 3.1))]))]

# ---- the roof of Thunder Totem -------------------------------------------------------------------------------------------
# 42596: Legion lets the player ride them home; here the talk sends them there
G.TEMPLATE_FIXES[107680] = {"unit_flags": (_TALK, "Frightened Mountainstrider: the dump's flags cannot be selected"),
                            "npcflag": (1, "42596: a click sends it home"), "VehicleId": (0, "42596: nobody rides it")}
G.SMART_FIXES[(107680, 0)] = _hello("Frightened Mountainstrider", 107680, "Mountainstrider Round-Up",
                                    _leave("Frightened Mountainstrider", 1500, 20))
G.SMART_FIXES[(97854, 0)] = []

# 42622: the small drum lay in a chest all players share
G.LOOT_EXTRA[Z] = [(108145, 138197, 100, 1, 1, 1, "Small Ceremonial Drum of 42622: the drumtaker drops it; the source's chest at his "
                                                  "feet serves one player")]
G.SMART_FIXES[(108145, 0)] = []

# 42630: the harpies circle 120 yards above the ground, in reach of Legion's launcher only. The launcher calls three down
_COVEN, _LAUNCHER = 108052, 107988
_instead_of_spawn(Z, {_COVEN: "Coven attackers of 42630: the bolas launcher brings them to the platform"})
G.TEMPLATE_FIXES[_LAUNCHER] = {"npcflag": (1, "42630: a click fires the launcher"), "faction": (35, "42630: a click fires it")}
G.TEMPLATE_FIXES[_COVEN] = {"unit_flags": (ATTACKABLE, "Coven Hag fights on the ground here")}
G.SMART_FIXES[(_COVEN, 0)] = []
G.SMART_ADD[(_LAUNCHER, 0)] = [dict(quest=42630, cond=[(NEAR, _COVEN, 40, 0, 1)], rows=_chain(
    _sr(0, 64, 72, "Bolas Launcher - On Gossip Hello - Close Gossip", tgt=7),
    *[_sr(0, 61, 12, "Bolas Launcher - Linked - A Coven attacker crashes onto the platform", ap=(_COVEN, 4, 60000, 1), tgt=7,
          xyz=(x, y, 0.5, 0.0)) for x, y in ((-6.0, -4.0), (-7.0, 3.0), (-2.0, -6.0))]))]

# ---- quests that wait for another part -----------------------------------------------------------------------------------
_HULN = (1515, "Huln's War is fought on a map of its own (scenario 1515), which is not built")
G.QUEST_HOLD.update({k: _HULN for k in (39983, 40112, 39988, 39990, 40388)})
G.QUEST_HOLD.update({39781: (1458, "Neltharion's Lair: its item drops from the last boss of the five-man"),
                     41094: (0, "Hatchlings of the Talon: a flying course on Legion's gliding aura, without an end in any "
                                         "source")})

# ---- merchants whose goods cost currencies this server does not have, or are in no source ----
for _e, _flags in ((98737, 3), (99208, 0), (103090, 0)):
    G.TEMPLATE_FIXES.setdefault(_e, {})["npcflag"] = (_flags, "a merchant without goods")

# ---- options of quests ---------------------------------------------------------------------------------------------------
G.SMART_FIXES[(97925, 0)] = []

# ---- Taurson, the boxer ---------------------------------------------------------------------------------------------------
_TAURSON = "Taurson"
G.SMART_FIXES[(97653, 0)] = [
    _sr(0, 62, 2, "Taurson - On Gossip Option 0 Selected - Fight", ep=(18804, 0), ap=(14,), link=1),
    _sr(1, 61, 72, "Taurson - Linked - Close Gossip", tgt=7, link=2),
    _sr(2, 61, 49, "Taurson - Linked - Attack the player", tgt=7, link=3),
    _sr(3, 61, 1, "Taurson - Linked - Say Line 0", ap=(0,)),
    _sr(4, 0, 11, "Taurson - In Combat - Cast 215349", ep=(0, 10000, 10000, 25000), ap=(215349,), tgt=2),
    _sr(5, 4, 42, "Taurson - On Aggro - He cannot be killed", ap=(1,)),
    _sr(6, 2, 1, "Taurson - At 80% HP - Say Line 1", ep=(0, 80), ap=(1,), flags=1),
    _sr(7, 2, 1, "Taurson - At 60% HP - Say Line 2", ep=(0, 60), ap=(2,), flags=1),
    _sr(8, 2, 1, "Taurson - At 40% HP - Say Line 3", ep=(0, 40), ap=(3,), flags=1),
    _sr(9, 2, 2, "Taurson - At 5% HP - He gives up", ep=(0, 5), ap=(35,), flags=1, link=10),
    _sr(10, 61, 1, "Taurson - Linked - Say Line 4", ap=(4,), link=11),
    _sr(11, 61, 11, "Taurson - Linked - Cast 68442 (kneel)", ap=(68442,), link=12),
    _sr(12, 61, 24, "Taurson - Linked - Leave the fight", link=13),
    _sr(13, 61, 41, "Taurson - Linked - Despawn, back after 300 s", ap=(6000, 300)),
    _sr(14, 7, 2, "Taurson - On Evade - Friendly again", ap=(35,))]

# ---- health --------------------------------------------------------------------------------------------------------------
# a quest enemy (or a named one on the way) for one player: about eight times his health at most, four for a named one of normal rank, times the zone's
# factor for levels above 230 (legion_band.health_factor)
_F = LB.health_factor(241)
_ELITE, _NAMED = round(2.94 * _F, 2), round(1.5 * _F, 2)
G.HEALTH_FIXES.update({e: (_ELITE, "%s: a quest enemy for one player; the dump's value is a group's" % n) for e, n in {
    97056: "Vision of Deathwing", 95707: "Torok Bloodtotem", 112419: "Kuglaroth", 98809: "Clawdayshus", 95762: "Irewing",
    97418: "Marakhan", 97266: "Wrath of Dargrul",
    107432: "Thornback Queen"}.items()})
