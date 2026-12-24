"""Val'sharah: hand-made repairs, in the order of the story. Each answers a quest a player could take but not finish, a chain that
broke, or a load fault. What the original did was read in LegionCore-7.3.5, ArgusCore and LegionCore-Reforged; the quest texts
decide where they disagree. Rows that are wrong in the sources themselves are in source_7558.py."""
from legion_fix_tools import *  # noqa: F401,F403

COND, SPAWN, GO_SPAWN, _place = tables(VALSHARAH)
DONE, REWARDED, NEAR, ZONE_IS = 28, 8, 29, 4        # condition types: goals done (not handed in), handed in, creature near, zone
NOT = 1
_PERSONAL = (0, 0, 3)                               # summon action: seen by its player only, owned by the player


def _chain_to(why, *quests, **cols):
    for q in quests:
        G.CHAIN_FIXES[q] = (dict(G.CHAIN_FIXES.get(q, ({},))[0], **cols), why)


def _see(kind, entry, guid, name, when, *groups):
    """The spawn (guid 0: every one of the entry) is only shown when one of the groups holds: (type, quest[, NOT]), ..."""
    for n, group in enumerate(groups):
        for c in group:
            COND.append([30, kind, entry, guid, n, c[0], 0, c[1], 0, 0, c[2] if len(c) > 2 else 0, 0, 0, "",
                         "%s - only visible %s (DC)" % (name, when)])


def _click(npc, spell, name, *quests):
    for n, q in enumerate(quests):
        COND.append([18, npc, spell, 0, n, Q, 0, q, 0, 0, 0, 0, 0, "", "%s - click only while quest %d is taken (DC)" % (name, q)])


def _option(menu, option, name, *quests):
    for n, q in enumerate(quests):
        COND.append([15, menu, option, 0, n, Q, 0, q, 0, 0, 0, 0, 0, "",
                     "%s - option %d only while quest %d is taken (DC)" % (name, option, q)])


def _ride(name, *more):
    """A mount that is summoned for one player: it seats the player at once and leaves when the player gets off."""
    rows = [_sr(0, 54, 134, "%s - On Just Summoned - The player casts 'Ride Vehicle' on it" % name, ap=(46598, 2)),
            _sr(1, 28, 41, "%s - On Passenger Removed - Despawn in 3 s" % name, ap=(3000,))]
    return rows + [dict(r, id=n + 2, link=r["link"] + n + 2 if r.get("link") else 0) for n, r in enumerate(more)]


def _says(name, *lines):
    """One-time lines after a summon: (milliseconds, line)."""
    return [_sr(0, 60, 1, "%s - %d s after the summon - Say Line %d" % (name, ms // 1000, n), ep=(ms, ms), ap=(n,), flags=1)
            for ms, n in lines]


# ---- the chains ----------------------------------------------------------------------------------------------------------
# Legion opens a quest from C++ and from phases; the tables of the cores hold only pieces of it. The order is that of the quest
# texts and of Blizzard's quest lines. A negative group opens the next quest when all of its members are handed in.
G.BREADCRUMBS.update({39861: (40122, "Dalaran's lead-in; its giver is not in the zone"),
                      38643: (38644, "Bradensbrook's lead-in"), 39149: (38644, "Bradensbrook's lead-in")})
_chain_to("Nature's Call follows the talk with Malfurion", 38384, PrevQuestID=40122)
_chain_to("the three archdruids: all three open with Nature's Call", 38381, 38382, 38142, PrevQuestID=38384)
_chain_to("Thas'talah: both quests, then the way back", 38225, 38235, PrevQuestID=38381, ExclusiveGroup=-38225, NextQuestID=38322)
_chain_to("Steelclaw Vale: both quests of the furbolgs, then the barrow", 38455, PrevQuestID=38142, ExclusiveGroup=-38455, NextQuestID=38143)
_chain_to("Steelclaw Vale", 38922, PrevQuestID=38142, NextQuestID=0)
_chain_to("Steelclaw Vale: both quests of the furbolgs, then the barrow", 38246, PrevQuestID=38922, ExclusiveGroup=-38455, NextQuestID=38143)
_chain_to("the barrow: both quests, then Morphael", 38144, 38145, PrevQuestID=38143, ExclusiveGroup=-38144, NextQuestID=38147)
_chain_to("Moonclaw Vale", 39383, PrevQuestID=38382, NextQuestID=0)
_chain_to("Moonclaw Vale", 39384, PrevQuestID=39383, NextQuestID=0)
_chain_to("Moonclaw Vale", 40573, PrevQuestID=39384, NextQuestID=0)
_chain_to("Malfurion calls Ysera when all three archdruids are found ('With Thaon gone ...')", 38148, 38322, 38323,
          ExclusiveGroup=-38148, NextQuestID=38377)
_chain_to("the way back needs its own vale", 38148, PrevQuestID=38147)
_chain_to("the way back needs both quests of Thas'talah", 38322, PrevQuestID=0)
_chain_to("the way back needs its own vale", 38323, PrevQuestID=40573)
_chain_to("opened by the group of the three ways back", 38377, PrevQuestID=0)
for _q, _p in ((38641, 38377), (38662, 38641), (38663, 38662), (38595, 38663), (38582, 38595), (38753, 38582), (41054, 38753),
               (41056, 38753), (38675, 43576), (41724, 43576), (41749, 38675), (41893, 41724)):
    _chain_to("the hunt for Malfurion, in the order of the story", _q, PrevQuestID=_p)
_chain_to("the hunt for Malfurion", 41890, PrevQuestID=41054, NextQuestID=43576)
_chain_to("the hunt for Malfurion", 41708, PrevQuestID=41056, NextQuestID=43576)
_chain_to("Elothir gives it together with Given to Corruption", 38675, 41724, NextQuestID=38684)
_chain_to("needs both of Elothir's quests: the second one by condition, because each side has its own", 43702, PrevQuestID=38684)
for _n, _q in enumerate((41893, 41749)):
    COND.append([19, 0, 43702, 0, _n, REWARDED, 0, _q, 0, 0, 0, 0, 0, "", "Softening the Target - needs quest %d (DC)" % _q])
_chain_to("the hunt for Malfurion", 38687, 41763, PrevQuestID=43702, NextQuestID=38743)
_chain_to("Bradensbrook to Black Rook Hold", 38691, PrevQuestID=38644)
_chain_to("Bradensbrook to Black Rook Hold", 38718, PrevQuestID=38691)
_chain_to("Maiev's trail: both quests, then Jarod at the keys", 38714, 38715, PrevQuestID=38718, ExclusiveGroup=-38714, NextQuestID=38717)
_chain_to("Bradensbrook to Black Rook Hold", 38724, PrevQuestID=38717)
_chain_to("Bradensbrook to Black Rook Hold", 38721, PrevQuestID=38724)
# "Go and talk" quests: the special flag waits for an event only Legion's scripts send
for _q in (38142, 38381, 38382, 38384, 38225, 38235, 38147, 39384, 40122):
    G.QUEST_ADDON_FIX[_q] = ({"SpecialFlags": 0}, "its goals (or its ender) are all there is; no outside event comes here")
G.QUEST_HOLD.update({
    40567: (VALSHARAH, "Darkheart Thicket: its goal is the last boss of the five-man; to be offered when that opens"),
    40890: (VALSHARAH, "The Tears of Elune: its goal and its ender (object 246466) are Dalaran's teleporter and portrait room")})
G.QUEST_HOLD.update({k: (VALSHARAH, "a class hall's copy of a story quest: no class halls here") for k in (44106, 44457, 44278)})

# ---- Lorlathil: Malfurion carries the player to the Grove ---------------------------------------------------------------
_MALF = "Malfurion Stormrage"
G.SMART_FIXES[(91462, 0)] = _option_rows(_MALF, 18273, 0, "Quest Credit, his stag form comes for this player", [
    (33, (91461,), 7, (), None), (12, (91465, 3, 240000) + _PERSONAL, 1, (), None)])
_summoned(VALSHARAH, {91465: "Malfurion of 40122, summoned for the player who rides him"})
G.SMART_FIXES[(91465, 0)] = _ride(
    _MALF, _sr(0, 60, 53, "%s - 1.5 s after the summon - Start Path to the Grove" % _MALF, ep=(1500, 1500), ap=(1, 91465), flags=1),
    _sr(0, 40, 41, "%s - On Point 13 Reached - Despawn" % _MALF, ep=(13, 91465), ap=(500,)),
    *[_sr(0, 40, 1, "%s - On Point %d Reached - Say Line %d" % (_MALF, _p, _n), ep=(_p, 91465), ap=(_n,))
      for _p, _n in ((1, 0), (3, 1), (5, 2), (7, 3), (9, 4), (11, 5))])

# ---- Grove of Cenarius: who stands there when ---------------------------------------------------------------------------
# Legion shows one Malfurion and one Ysera at a time by phase. Here each spawn asks the player's quests.
_THREE, _DIE, _FURY = 38377, 38663, 38595           # The Emerald Queen, The Die is Cast, Malfurion's Fury
PC.SKIP_CREATURE_SPAWNS[21354] = "Malfurion 91109: a second spawn of the same scene, 70 yards away"
G.SMART_FIXES[(91109, 0)] = _option_rows(_MALF, 18250, 0, "Quest Credit 'The Emerald Queen'", [(33, (92742,), 7, (), None)])
_see(0, 91109, 0, _MALF, "until Ysera is called", [(DONE, _THREE, NOT), (REWARDED, _THREE, NOT)])
_see(0, 100387, 0, _MALF, "from Ysera's arrival until he storms off", [(DONE, _THREE)], [(REWARDED, _THREE), (REWARDED, _DIE, NOT)])
_see(0, 98584, 0, "Ysera", "from her arrival until 'The Die is Cast' is done", [(DONE, _THREE)],
     [(REWARDED, _THREE), (REWARDED, _DIE, NOT)])
_see(0, 92742, 0, "Ysera", "between 'The Die is Cast' and 'Malfurion's Fury'", [(REWARDED, _DIE), (REWARDED, _FURY, NOT)])
for _e in (92420, 92710):
    _see(0, _e, 0, "Ysera", "until the fate of Val'sharah is decided", [(REWARDED, 38743, NOT)])

# ---- Sleeper's Barrow -----------------------------------------------------------------------------------------------------
G.SMART_FIXES[(91223, 0)] = [
    _sr(0, 19, 1, "Koda Steelclaw - On Quest 38144 Accepted - Say Line 0", ep=(38144,), ap=(0,)),
    _sr(1, 20, 1, "Koda Steelclaw - On Quest 38147 Rewarded - Say Line 3", ep=(38147,), ap=(3,))]
_see(0, 91223, 5737995, "Koda Steelclaw", "once Morphael is beaten", [(DONE, 38147)], [(REWARDED, 38147)])
# 38147: opening the wall counts for everybody at it; so does Morphael's death, for those who came through an open wall
G.SMART_FIXES[(242279, 1)] = [_sr(0, 70, 33, "Bramble Wall - On Open - Quest Credit 'Entangled Dreams' to the players within 12 yd",
                                  ep=(2,), ap=(99032,), tgt=18, tp=(12,))]
G.GO_TEMPLATE_FIXES[242279] = {"Data2": (20000, "Bramble Wall: closes again after 20 s, for the next player"),
                               "Data3": (0, "Bramble Wall: with 1 it would be gone for two hours once it has closed")}
G.SMART_FIXES[(91045, 0)] = _chain(
    _credit("Morphael", 6, (), 99032, "Open the Bramble Wall"),
    _sr(0, 61, 1, "Morphael - On Death - Say Line 3", ap=(3,))) + [
    _sr(2, 4, 1, "Morphael - On Aggro - Say Line 2", ap=(2,)),
    _sr(3, 0, 11, "Morphael - In Combat - Cast 'Torment Dreams'", ep=(3000, 5000, 12000, 15000), ap=(194085,), tgt=2)]
_click(91043, 180935, "Druid of the Claw", 38145)

# ---- Thas'talah, Lunarwing Shallows ---------------------------------------------------------------------------------------
for _e, _name in ((93602, "Marnor Lorleaf"), (93640, "Erwind Mistfen"), (93644, "Del'thanar Sagewood")):
    _click(_e, 182117, _name, 38235)
_click(93489, 185071, "Trapped Lunarwing", 40221)

# ---- Moonclaw Vale --------------------------------------------------------------------------------------------------------
# 39384: his death would close the quest without the cavern (event row of the dump); the two goals are enough
G.SMART_FIXES[(95320, 0)] = [
    _sr(0, 4, 1, "Kagraxxis the Corruptor - On Aggro - Say Line 0", ap=(0,)),
    _sr(1, 0, 11, "Kagraxxis the Corruptor - In Combat - Cast 'Curse of Agony'", ep=(3000, 5000, 12000, 15000), ap=(14868,), tgt=2),
    _sr(2, 0, 11, "Kagraxxis the Corruptor - In Combat - Cast 'Shadow Swipe'", ep=(10000, 10000, 16000, 18000), ap=(183233,), tgt=2),
    _sr(3, 2, 11, "Kagraxxis the Corruptor - Below 40% Health - Cast 'Torment Dreams'", ep=(0, 40, 22000, 25000), ap=(194085, 2), tgt=2),
    _sr(4, 6, 1, "Kagraxxis the Corruptor - On Death - Say Line 1", ap=(1,))]
G.SMART_FIXES[(91650, 0)] = [_sr(0, 10, 1, "Evelle Nightwhisper - On OOC LOS (a player within 20 yd) - Say Line 3",
                                 ep=(2, 20, 60000, 60000, 1), ap=(3,))]

# ---- Moonrest: Ysera carries the player -----------------------------------------------------------------------------------
G.SMART_FIXES[(92742, 0)] = _option_rows("Ysera", 18402, 0, "Her dragon form comes for this player", [
    (12, (92748, 3, 300000) + _PERSONAL, 1, (), None)])
_summoned(VALSHARAH, {92748: "Ysera of 38595, summoned for the player who rides her"})
G.SMART_FIXES[(92748, 0)] = _ride(
    "Ysera", _sr(0, 60, 53, "Ysera - 1.5 s after the summon - Start Path to Moonrest", ep=(1500, 1500), ap=(1, 92748), flags=1),
    *(_says("Ysera", (6000, 0), (16000, 1)) + [
        _sr(0, 40, 33, "Ysera - On Point 7 Reached - Quest Credit 'Malfurion's Fury'", ep=(7, 92748), ap=(92748,), tgt=23, link=1),
        _sr(0, 61, 41, "Ysera - On Point 7 Reached - Despawn", ap=(1000,))]))
# whoever got off on the way or lost her walks to her
G.SMART_FIXES[(92420, 0)] = _near("Ysera", "Malfurion's Fury", 92748, 15)

# ---- Andu'talah, Starsong Refuge, Shadowfen -------------------------------------------------------------------------------
G.SMART_FIXES[(92804, 0)] = [_credit("Kill Credit: The Fall", 10, (2, 15, 3000, 3000, 1), 92804, "The Demon's Trail")]
_TYR = "Tyrande Whisperwind"
PC.SKIP_CREATURE_SPAWNS[19037] = "Tyrande 102938: a second spawn of the same scene on the ledge above"
G.SMART_FIXES[(102938, 0)] = [_sr(0, 20, 1, "%s - On Quest 38753 Rewarded - Say Line 0" % _TYR, ep=(38753,), ap=(0,))]
_see(0, 102938, 0, _TYR, "until she leaves for Starsong Refuge", [(DONE, 38753)],
     [(REWARDED, 38753), (REWARDED, 41054, NOT), (REWARDED, 41056, NOT)])

# 41708 / 41890 Dark Side of the Moon: one vigil at a time, open to everybody around it. The controller runs the waves and
# leaves by itself, so a lost fight can be started again at once.
_VIGIL = (41708, 41890)
PC.SKIP_CREATURE_SPAWNS[20471] = "Controller Bunny 104645: Tyrande's gossip brings it"
_place(SPAWN, 104739, 7666, (3123.44, 5918.23, 286.13, 2.74), 41708, "Tyrande at the Ancient Moonwell; in Legion only in a phase", secs=60)
_summoned(VALSHARAH, {104739: "Tyrande of 41708 and 41890, hand-placed", 104645: "the vigil's controller, summoned by her",
                      104643: "a wave of the vigil", 104644: "a wave of the vigil", 104646: "the last enemy of the vigil"})
_see(0, 104739, 0, _TYR, "while the vigil's quest is taken", *[[(Q, _q)] for _q in _VIGIL])
for _n in range(2):
    COND.append([15, 19405, 1, 0, _n, NEAR, 0, 104645, 60, 0, NOT, 0, 0, "", "%s - option 1 only when no vigil is running (DC)" % _TYR])
G.SMART_FIXES[(104739, 0)] = _option_rows(_TYR, 19405, 1, "The vigil begins", [
    (1, (0,), 7, (), None), (12, (104645, 3, 300000), 1, (), None)]) + [
    _credit(_TYR, 10, (2, 10, 3000, 3000, 1), 104645, "Meet Tyrande in Shadowfen"),
    _sr(4, 38, 1, "%s - On Data Set 0 1 - Say Line 7" % _TYR, ep=(0, 1), ap=(7, 6000)),
    _sr(5, 52, 1, "%s - On Text 7 Over - Say Line 8" % _TYR, ep=(7, 104739), ap=(8,))]
G.SMART_FIXES[(104739, 0)][3]["id"] = 3
_HER = dict(tgt=19, tp=(104739, 60))
_WEST, _SOUTH = (3107.34, 5929.39, 295.73, 5.6), (3104.34, 5928.39, 295.73, 5.6)
G.SMART_FIXES[(104645, 0)] = [
    _sr(0, 60, 12, "Vigil - after 6 s - Summon Wormtalon Huntress", ep=(6000, 6000), ap=(104643, 4, 60000), tgt=8, xyz=_WEST, flags=1),
    _sr(1, 60, 1, "Vigil - after 10 s - Tyrande says line 1", ep=(10000, 10000), ap=(1,), flags=1, **_HER),
    _sr(2, 60, 12, "Vigil - after 20 s - Summon Wormtalon Huntress", ep=(20000, 20000), ap=(104643, 4, 60000), tgt=8, xyz=_WEST,
        flags=1, link=3),
    _sr(3, 61, 12, "Vigil - Linked - Summon the second harpy", ap=(104644, 4, 60000), tgt=8, xyz=_SOUTH),
    _sr(4, 60, 1, "Vigil - after 25 s - Tyrande says line 2", ep=(25000, 25000), ap=(2,), flags=1, **_HER),
    _sr(5, 60, 12, "Vigil - after 38 s - Summon Wormtalon Matriarch", ep=(38000, 38000), ap=(104646, 4, 60000), tgt=8, xyz=_WEST, flags=1),
    _sr(6, 60, 1, "Vigil - after 42 s - Tyrande says line 6", ep=(42000, 42000), ap=(6,), flags=1, **_HER),
    _sr(7, 82, 45, "Vigil - The Matriarch dies - Set Data 0 1 on Tyrande", ep=(104646,), ap=(0, 1), link=8, **_HER),
    _sr(8, 61, 67, "Vigil - Linked - Create Timed Event 1 in 8 s", ap=(1, 8000, 8000)),
    _sr(9, 59, 33, "Vigil - On Timed Event 1 - Quest Credit 'Guard Tyrande During her Vigil' within 50 yd", ep=(1,), ap=(103022,),
        tgt=18, tp=(50,), link=10),
    _sr(10, 61, 41, "Vigil - Linked - Despawn", ap=(500,)),
    _sr(11, 35, 67, "Vigil - The Matriarch is gone - Create Timed Event 2 in 15 s", ep=(104646,), ap=(2, 15000, 15000)),
    _sr(12, 59, 41, "Vigil - On Timed Event 2 - Despawn", ep=(2,), ap=(500,))]
for _e, _name in ((104643, "Wormtalon Huntress"), (104644, "Wormtalon of the vigil")):
    G.SMART_MORE[(_e, 0)] = [(None, [_sr(0, 1, 49, "%s - Every 5 s out of combat - Attack the closest player within 60 yd" % _name,
                                         ep=(1000, 1000, 5000, 5000), tgt=21, tp=(60,))])]
G.SMART_MORE[(104646, 0)] = [(None, [_sr(0, 54, 49, "Wormtalon Matriarch - On Just Summoned - Attack the closest player within 60 yd",
                                         tgt=21, tp=(60,))])]
_see(0, 104885, 0, _TYR, "after the vigil, until 'Regroup at the Refuge' is done",
     *[g for _q in _VIGIL for g in ([(DONE, _q)], [(REWARDED, _q), (REWARDED, 43576, NOT)])])
G.SMART_FIXES[(104885, 0)] = [_sr(_n, 20, 1, "%s - On Quest %d Rewarded - Say Line 0" % (_TYR, _q), ep=(_q,), ap=(0,))
                              for _n, _q in enumerate(_VIGIL)]

# ---- Heart of the Nightmare (38675 / 41724): Tyrande leads through the vines ----------------------------------------------
_HEART = (41724, 38675)
G.SMART_FIXES[(103022, 0)] = [
    _sr(_n, 19, 12, "%s - On Quest %d Accepted - Summon the Tyrande who leads this player" % (_TYR, _q), ep=(_q,),
        ap=(103022, 3, 300000) + _PERSONAL) for _n, _q in enumerate(_HEART)] + [
    _sr(2, 54, 81, "%s - On Just Summoned - No gossip on the way" % _TYR, link=3),
    _sr(3, 61, 80, "%s - Linked - Lead the way" % _TYR, ap=(10302200, 2)),
    _sr(4, 40, 43, "%s - On Point 1 Reached - Mount Ash'alah" % _TYR, ep=(1, 103022), ap=(102937,)),
    _sr(5, 40, 33, "%s - On Point 6 Reached - Quest Credit 'Follow Malfurion's Trail'" % _TYR, ep=(6, 103022), ap=(103022,), tgt=23, link=6),
    _sr(6, 61, 1, "%s - Linked - Say Line 5" % _TYR, ap=(5,), link=7),
    _sr(7, 61, 41, "%s - Linked - Despawn" % _TYR, ap=(5000,))]
_summoned(VALSHARAH, {103022: "Tyrande of 38675 and 41724: also summoned"})
# at the end of the way she waits beside Elothir; who comes alone or late gets the credit from her there
_place(SPAWN, 104728, 7702, (3320.36, 5958.03, 249.2, 6.22), 38675, "Tyrande beside Elothir, the end of the way", secs=60)
_place(SPAWN, 92783, 7702, (3322.0, 5971.0, 245.7, 4.56), 41749, "Elothir in the Nightmare; in Legion only in a phase", secs=60)
_summoned(VALSHARAH, {92783: "Elothir of 38684, 41749 and 41893, hand-placed"})
G.SMART_ADD[(104728, 0)] = [dict(quest=_q, rows=[_credit(_TYR, 10, (2, 15, 3000, 3000, 1), 103022, "Follow Malfurion's Trail")]) for _q in _HEART]
_see(0, 104728, 0, _TYR, "until she is inside Shala'nir", [(REWARDED, 38687, NOT), (REWARDED, 41763, NOT)])

# ---- Shala'nir ------------------------------------------------------------------------------------------------------------
# 43702: the tethered bat gives the player one of his own to fly; Terrorfiend Discharge is its attack, kills on foot count too
_BAT = "Subdued Nightwing"
G.TEMPLATE_FIXES[111359] = {"npcflag": (1, "%s: the click is the gossip event" % _BAT)}
G.SMART_FIXES[(111359, 0)] = _chain(
    _sr(0, 64, 33, "%s - On Gossip Hello - Quest Credit 'Softening the Target'" % _BAT, ap=(111359,), tgt=7, gate=43702),
    _sr(0, 61, 72, "%s - Linked - Close Gossip" % _BAT, tgt=7),
    _sr(0, 61, 12, "%s - Linked - Summon the bat this player flies" % _BAT, ap=(109827, 3, 1800000) + _PERSONAL, tgt=7))
_summoned(VALSHARAH, {109827: "the Subdued Nightwing the player of 43702 flies"})
G.SMART_FIXES[(109827, 0)] = _ride(
    _BAT, _sr(0, 60, 86, "%s - Every 5 s - Outside Val'sharah: a parachute for the player" % _BAT, ep=(10000, 10000, 5000, 5000),
              ap=(45472, 2, 23), tgt=23, link=1),
    _sr(0, 61, 41, "%s - Linked - Despawn" % _BAT, ap=(1000,)))
COND.append([22, 3, 109827, 0, 0, ZONE_IS, 1, VALSHARAH, 0, 0, NOT, 0, 0, "", "%s - flies only in Val'sharah (DC)" % _BAT])
for _e, _points in {
    109926: ((3523.5, 6202.6, 182.6, 2.5), (3723.3, 6141.0, 186.1, 4.7), (3646.5, 6142.6, 185.0, 0.74)),
    109927: ((3549.8, 6141.9, 182.3, 0.71), (3573.3, 6169.6, 178.3, 1.4), (3530.5, 6235.5, 173.2, 0.8), (3534.4, 6293.7, 169.7, 1.22),
             (3529.3, 6331.3, 164.7, 1.22), (3580.2, 6374.3, 169.5, 0.3), (3640.0, 6327.9, 173.4, 5.6), (3733.1, 6302.7, 190.7, 3.27)),
    109928: ((3699.0, 6332.0, 178.3, 2.45), (3808.8, 6256.9, 186.9, 2.14), (3762.8, 6269.1, 187.6, 1.64), (3692.9, 6211.4, 183.8, 3.98)),
    109929: ((3560.5, 6238.1, 172.5, 3.86), (3680.8, 6165.4, 189.1, 0.1), (3634.2, 6194.7, 181.2, 1.79), (3616.7, 6254.7, 173.9, 0.33),
             (3669.3, 6304.7, 180.1, 3.14)),
        109930: ((3661.6, 6257.7, 185.6, 5.1), (3584.1, 6292.2, 171.9, 2.55))}.items():
    for _at in _points:
        _place(SPAWN, _e, 7665, _at, 43702, "a nightmare creature of Shala'nir, where LegionCore-Reforged has it in a phase", secs=90)

# 38687 / 41763: three false Malfurions. The dump's option asks for the quests of both sides at once and then gives every credit.
_TOUCH = (38687, 41763)
G.GOSSIP_OPTIONS_EXTRA[19419] = [(1, 0, "I am ready.", 1, 1, _TOUCH, "Tyrande at Shala'nir: one side's quest is enough")]
G.SMART_FIXES[(104728, 0)] = [
    _sr(_n, 19, 1, "%s - On Quest %d Accepted - Say Line 1" % (_TYR, _q), ep=(_q,), ap=(1,)) for _n, _q in enumerate(_TOUCH)
] + _option_rows(_TYR, 19419, 1, "Quest Credit 'Follow Tyrande into Shala'nir'", [
    (33, (104799,), 7, (), None), (1, (3,), 7, (), None)], base=2)
for _e, _spell, _horde in ((111258, 221373, 111203), (111260, 221466, 111198), (111259, 221375, 111204)):
    _click(_e, _spell, _MALF, *_TOUCH)
    G.SMART_FIXES[(_e, 0)] = _chain(_credit(_MALF, 73, (), _e, "Close Enough to Touch (Alliance)"),
                                    _credit(_MALF, 61, (), _horde, "Close Enough to Touch (Horde)"))

# ---- the Temple of Elune: Ysera -------------------------------------------------------------------------------------------
_FATE = 38743
G.SMART_FIXES[(104799, 0)] = _option_rows(_TYR, 19474, 0, "Quest Credit 'Speak to Tyrande'", [
    (33, (104799,), 7, (), None), (62, (PC.MAP,), 7, (), (2929.38, 6592.05, 215.4, 1.8))])
G.GOSSIP_OPTIONS_EXTRA[21755] = [(0, 0, "I am ready to face Ysera.", 1, 1, (_FATE,), "Tyrande at the temple: brings Ysera, again "
                                  "after a lost fight; the dump's option is a line of 7.2.5")]
COND += [[15, 21755, 0, 0, 0, PROGRESS, 0, _FATE, 1, 0, 0, 0, 0, "", "%s - option 0 only while Ysera is not beaten (DC)" % _TYR],
         [15, 21755, 0, 0, 0, NEAR, 0, 93065, 100, 0, NOT, 0, 0, "", "%s - option 0 only when Ysera is not there (DC)" % _TYR]]
G.SMART_FIXES[(104921, 0)] = _option_rows(_TYR, 21755, 0, "Ysera attacks", [
    (12, (93065, 4, 120000, 1), 8, (), (2921.0, 6618.0, 215.5, 4.9))])
_summoned(VALSHARAH, {93065: "Ysera of 38743, summoned by Tyrande's gossip"})
G.SMART_FIXES[(93065, 0)] = [
    _sr(0, 0, 11, "Ysera - In Combat - Cast 'Torment Dreams'", ep=(6000, 9000, 14000, 18000), ap=(194085,), tgt=2),
    _sr(1, 6, 1, "Ysera - On Death - Say Line 2", ap=(2,))]

# ---- Bradensbrook and Black Rook Hold -------------------------------------------------------------------------------------
_JAR, _MAI = "Commander Jarod Shadowsong", "Maiev Shadowsong"
_see(0, 92842, 5740014, _JAR, "until he goes on to the keep", [(REWARDED, 38718, NOT)])
_see(0, 92842, 5740080, _JAR, "once he is at the keep", [(REWARDED, 38718)])
_see(0, 92850, 5740026, _JAR, "at the open grave of Ravencrest", [(DONE, 38718)], [(REWARDED, 38718)])
_see(0, 92987, 0, _MAI, "until she has her armor back", [(REWARDED, 38724, NOT)])
_see(0, 93027, 0, _MAI, "until Stareye is beaten", [(REWARDED, 38724), (DONE, 38721, NOT), (REWARDED, 38721, NOT)])
_see(0, 93149, 0, _MAI, "once Stareye is beaten", [(DONE, 38721)], [(REWARDED, 38721)])
# 38714 Maiev's Trail: three clues. The chest of the glaive is a clue one can click (source_7558.py)
G.GO_TEMPLATE_FIXES[241638] = {"Data10": (0, "Stareye's Orders: spell 189153 does nothing on 3.3.5; the script credits the clue")}
for _go, _credited, _name in ((241638, 94910, "Stareye's Orders"), (241639, 94911, "Warden's Glaive")):
    G.SMART_ADD[(_go, 1)] = [dict(quest=38714, rows=[_credit(_name, 70, (2,), _credited, "Maiev's Trail")])]
_click(91859, 188183, "Bradensbrook Villager", 38714)

# ---- side quests ----------------------------------------------------------------------------------------------------------
# 39354 Wisp in the Willows: in Legion one flies as the wisp. Here a wisp follows the player to the pools; a tree is clicked.
_WISP, _TREE = "Wisp", "Budding Tree"
G.TEMPLATE_FIXES[110572] = {"npcflag": (1, "Wisp: talked to, not ridden")}
G.SMART_FIXES[(110572, 0)] = _chain(
    _sr(0, 54, 81, "Wisp - On Just Summoned - No gossip on the way"),
    _sr(0, 61, 29, "Wisp - Linked - Follow its player", ap=(2, 90), tgt=23),
    _sr(0, 61, 1, "Wisp - Linked - Say Line 3", ap=(3,), tgt=23))
G.SMART_ADD[(110572, 0)] = [dict(quest=39354, cond=[(PROGRESS, 39354, 0, 0)], rows=_chain(
    _credit("Wisp", 64, (), 110572, "Wisp in the Willows"),
    _sr(0, 61, 72, "Wisp - Linked - Close Gossip", tgt=7),
    _sr(0, 61, 12, "Wisp - Linked - Summon the wisp that comes along", ap=(110572, 3, 600000) + _PERSONAL, tgt=7)))]
G.TEMPLATE_FIXES[111876] = {"npcflag": (1, "Budding Tree: the click grows it"), "unit_flags": (0x300, "Budding Tree: can be clicked")}
G.SMART_FIXES[(111876, 0)] = _chain(
    _sr(0, 64, 33, "Budding Tree - On Gossip Hello - Quest Credit 'Wisp in the Willows'", ap=(111876,), tgt=7, gate=39354),
    _sr(0, 61, 72, "Budding Tree - Linked - Close Gossip", tgt=7),
    _sr(0, 61, 41, "Budding Tree - Linked - Despawn, back after 15 s", ap=(500, 15)))
# 42748 / 42751: the freed ones do not take a second click; Remulos stays for the next player
G.SMART_MORE[(108600, 0)] = [(None, [_sr(0, 8, 81, "Sister of the Moon - On Spellhit 188455 - No click while she leaves", ep=(188455,))])]
_option(19869, 0, "Keeper Remulos", 42751)
G.SMART_FIXES[(108642, 0)] = _option_rows("Keeper Remulos", 19869, 0, "Quest Credit 'Moon Reaver'", [
    (33, (108642,), 7, (), None), (1, (0,), 7, (), None)])

# ---- mailboxes: only Reforged has one (the Dreamgrove); an innkeeper or a flight master stands at each of the others ---------
for _area, _at, _where in ((7600, (2300.0, 6582.0, 141.7, 2.8), "Lorlathil"), (7642, (2819.0, 7275.0, 21.9, 3.9), "Bradensbrook"),
                           (8029, (3094.0, 5806.0, 300.6, 2.5), "Starsong Refuge"), (7667, (2841.0, 6484.0, 206.2, 2.1), "Garden of the Moon"),
                           (7846, (4121.6, 7431.4, 47.7, 0.0), "the Dreamgrove")):
    _place(GO_SPAWN, 255795, _area, _at, 0, "a mailbox for %s" % _where)

# ---- what stands where it should not --------------------------------------------------------------------------------------
PC.SKIP_CREATURE_SPAWNS.update({24773: "Jinikki the Puncturer 93686, a rare: the second spawn of one enemy",
                                19481: "Lyanis Moonfall 92680: a second spawn of the same scene in the temple",
                                19475: "Isoraen Nightstar: a second spawn of the same scene in the temple"})
PC.SKIP_SPAWN_ENTRIES_ZONE.setdefault(VALSHARAH, {}).update({
    103076: "Emerald Ring Credit: rings in the air of a world quest, each casts a spell every 5 s for ever",
    118183: "Jarod Shadowsong of the Legion invasion of 7.2"})

# ---- load messages --------------------------------------------------------------------------------------------------------
for _go, _name in ((243321, "Feral Stone"), (246963, "Lunarwing Lily")):
    G.GO_TEMPLATE_FIXES[_go] = dict({"Data%d" % n: (0, "%s: no source has its loot" % _name) for n in (0, 1, 3, 4, 5)},
                                    type=(5, "%s: a chest without loot is scenery" % _name))
