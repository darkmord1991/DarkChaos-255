"""Azsuna: hand-made repairs. Each answers one line of the credit audit (legion_credit.py): a quest a player could take but
not finish, because Legion ran it from C++, from an area trigger, a scene or a spell 3.3.5 has no effect for. What the
original did was read in LegionCore-7.3.5, ArgusCore and LegionCore-Reforged; the quest texts decide where they disagree."""
from legion_fix_tools import *  # noqa: F401,F403

COND, SPAWN, GO_SPAWN, _place = tables(AZSUNA)

# ---- Azsuna: Farondis ------------------------------------------------------------------------------------------------
# 37467 The Walk of Shame: accepting it starts the walk at once; his gossip option starts it again
G.SMART_MORE[(88867, 0)] = [(None, [_sr(0, 19, 85, "Prince Farondis - On Quest 37467 Accepted - Player casts 'Summon Farondis'",
                                        ep=(37467,), ap=(177816, 2), tgt=7)])]

# 37492 A Rather Long Walk: Legion's script sees the player at the fallen beam and shows him his own Aldryth
G.SMART_ADD[(88743, 0)] = [dict(quest=37492, rows=[_sr(
    0, 10, 12, "Find Elder Aldryth Credit - On OOC LOS (a player within 12 yd) - Summon Elder Aldryth for this player",
    ep=(2, 12, 10000, 10000, 1), ap=(89134, 3, 60000, 0, 0, 3), tgt=1)])]
_summoned(AZSUNA, {89134: "Elder Aldryth, summoned for the player of 37492; his own script credits it"})

# 37530 Save Yourself: Legion plays it as a vision (scene phase). Here Farondis takes the player to where it began and
# walks along: the academy, the terrace, then the two naga who hold the prisoner.
_VISION = (-62.06, 6252.16, 3.48, 0.367)            # target of Legion's teleport spell 178285
G.SMART_MORE[(89009, 0)] = [(None, _option_rows("Prince Farondis", 17377, 4, "Vision of 'Save Yourself'", [
    (33, (89325,), 7, (), None), (12, (89089, 3, 600000, 0, 0, 3), 8, (), _VISION), (62, (PC.MAP,), 7, (), _VISION)]))]
COND.append([15, 17377, 4, 0, 0, Q, 0, 37530, 0, 0, 0, 0, 0, "", "Prince Farondis - option 4 only while quest 37530 is taken (DC)"])
G.SMART_FIXES[(89089, 0)] = [
    _sr(0, 60, 29, "Prince Farondis - 3 s after his summon - Follow his player", ep=(3000, 3000, 20000, 20000), ap=(2, 90), tgt=23)]
_summoned(AZSUNA, {89089: "Prince Farondis of the vision, 37530"})
for _e, _name, _yd, _at in ((91395, "Save Yourself Academy Credit", 18, (8.0, 6284.0, 3.2, 0.0)),
                            (91396, "Save Yourself Pursuit Credit", 25, (7.0, 6150.0, 9.2, 0.0))):
    _place(SPAWN, _e, 7352, _at, 37530, _name)
    G.TEMPLATE_FIXES[_e] = {"flags_extra": (TRIGGER, "a marker of 37530: only its script counts")}
    G.SMART_FIXES[(_e, 0)] = _near(_name, "Save Yourself", _e, _yd)
for _e, _name, _at in ((89116, "Athissa", (15.3, 6149.94, 9.21, 1.44)), (89117, "Warlord Parjesh", (12.3, 6149.94, 9.21, 1.44))):
    _place(SPAWN, _e, 7352, _at, 37530, _name + ", an enemy of the vision", secs=60)
    G.TEMPLATE_FIXES[_e] = {"unit_flags": (ATTACKABLE, "%s fights here; in Legion only in the vision's phase" % _name),
                            "KillCredit1": (91397, "counts for 'Save Yourself Naga Credit' of 37530")}
    G.HEALTH_FIXES[_e] = (3.0, "%s: a quest enemy for one player; the dump's 28-30 is the five-man's" % _name)
_summoned(AZSUNA, {e: "marker or enemy of 37530, hand-placed" for e in (91395, 91396, 89116, 89117)})
G.SMART_MORE[(89116, 0)] = [(None, [_sr(0, 4, 1, "Athissa - On Aggro - Say Line 1", ap=(1,))]),
                            (None, [_sr(0, 6, 1, "Athissa - On Death - Say Line 4", ap=(4,))])]

# ---- Azsuna: Illidari Stand ------------------------------------------------------------------------------------------
# 38834 Into the Fray: "go and talk"; the special flag waits for a script that only exists for the class hall arrival
G.QUEST_ADDON_FIX[38834] = ({"SpecialFlags": 0}, "Into the Fray has no goal besides Kayn Sunfury, who ends it")

# 37660 The Scythe of Souls: Allari waits at the other side of the stand. Three gems, broken in order: two souls that talk
# and Arev'naal, who has to be beaten.
_SCYTHE, _ALLARI = 37660, (90401, 60)
_place(SPAWN, 90401, 7364, (-154.62, 6906.46, 13.2, 3.9), _SCYTHE, "Allari the Souleater at the soul gems")
_summoned(AZSUNA, {90401: "Allari the Souleater of 37660, hand-placed"})
COND.append(_visible(0, 90401, _SCYTHE, "Allari the Souleater"))
COND.append([15, 18199, 0, 0, 0, Q, 0, _SCYTHE, 0, 0, 0, 0, 0, "", "Allari the Souleater - option 0 only while quest 37660 is taken (DC)"])
G.SMART_FIXES[(89398, 0)] = [
    _sr(0, 19, 1, "Allari the Souleater - On Quest 37653 Accepted - Say Line 0", ep=(37653,), ap=(0,))]
G.SMART_FIXES[(90401, 0)] = _option_rows("Allari the Souleater", 18199, 0, "Quest Credit 'The Scythe of Souls'", [
    (33, (90403,), 7, (), None), (1, (1,), 7, (), None)]) + [
    _sr(3, 38, 1, "Allari the Souleater - On Data Set 0 1 - Say Line 3", ep=(0, 1), ap=(3,)),
    _sr(4, 38, 1, "Allari the Souleater - On Data Set 0 2 - Say Line 5", ep=(0, 2), ap=(5, 5000)),
    _sr(5, 52, 1, "Allari the Souleater - On Text 5 Over - Say Line 6", ep=(5, 90401), ap=(6, 6000)),
    _sr(6, 52, 1, "Allari the Souleater - On Text 6 Over - Say Line 7", ep=(6, 90401), ap=(7,))]
for _go, _slot, _soul, _line, _list in ((239338, 0, 90402, 2, 9040200), (239332, 1, 89276, 4, 8927600)):
    G.SMART_ADD[(_go, 1)] = [dict(quest=_SCYTHE, cond=[(PROGRESS, _SCYTHE, _slot, 1)], rows=_chain(
        _credit("Soul Gem", 70, (2,), _soul, "The Scythe of Souls"),
        _sr(0, 61, 1, "Soul Gem - Linked - Allari says line %d" % _line, ap=(_line,), tgt=19, tp=_ALLARI),
        _sr(0, 61, 80, "Soul Gem - Linked - The demon soul answers", ap=(_list, 2), tgt=19, tp=(_soul, 40))))]
G.SMART_ADD[(237017, 1)] = [dict(quest=_SCYTHE, cond=[(PROGRESS, _SCYTHE, 2, 1), (PROGRESS, _SCYTHE, 3, 0)], rows=[
    _sr(0, 70, 12, "Soul Gem - On Use - Summon Questioner Arev'naal, who attacks the player", ep=(2,),
        ap=(89673, 4, 120000, 1), tgt=8, xyz=(-161.6, 6903.1, 13.3, 0.48))])]
G.SMART_MORE[(89673, 0)] = [(None, [_sr(0, 4, 1, "Questioner Arev'naal - On Aggro - Say Line 3", ap=(3,))]),
                            (None, [_sr(0, 6, 1, "Questioner Arev'naal - On Death - Say Line 2", ap=(2,))])]
_instead_of_spawn(AZSUNA, {89673: "Questioner Arev'naal of 37660: the third soul gem brings him"})

# ---- Azsuna: Nar'thalas Academy --------------------------------------------------------------------------------------
# 37736 Dressing With Class: the sleeping student holds the wand; its click spell creates an item through an item id
# that 3.3.5 reads elsewhere, so the script gives the wand when the player has none
G.SMART_ADD[(89669, 0)] = [dict(quest=37736, cond=[(ITEM, 120948, 1, 0, 1)], rows=[
    _sr(0, 73, 56, "Drowned Student - On Spell Click - Add Item 'Nar'thalas Academy Wand'", ap=(120948, 1), tgt=7)])]

# 37729 Pop Quiz: Advanced Rune Drawing: "use your feet to trace the runes". Legion traces a path of area triggers; here
# each rune lies on the floor in front of the instructor and counts when the player stands on it.
for _e, _go, _name, _x, _y in ((89655, 186746, "Rune Drawing Credit A", 193.5, 6455.0),
                               (89656, 181600, "Rune Drawing Credit B", 200.6, 6445.5),
                               (89657, 186747, "Rune Drawing Credit C", 207.5, 6455.0)):
    _place(SPAWN, _e, 7358, (_x, _y, -53.7, 0.0), 37729, _name)
    _guid = _place(GO_SPAWN, _go, 7358, (_x, _y, -53.75, 0.0), 37729, "the rune of '%s'" % _name)
    G.TEMPLATE_FIXES[_e] = {"flags_extra": (TRIGGER, "a marker of 37729: only its script counts")}
    G.SMART_FIXES[(_e, 0)] = _near(_name, "Pop Quiz: Advanced Rune Drawing", _e, 3)
    COND.append([30, 1, _go, _guid, 0, Q, 0, 37729, 0, 0, 0, 0, 0, "",
                 "%s - its rune is only visible while quest 37729 is taken (DC)" % _name])
_summoned(AZSUNA, {e: "marker of 37729, hand-placed" for e in (89655, 89656, 89657)})

# 42370 Wanding 101: Legion's wand is an extra button; here a click on a target is the shot
G.TEMPLATE_FIXES[107279] = {"npcflag": (1, "Wand Target: the click is the wand shot of 42370")}
G.SMART_ADD[(107279, 0)] = [dict(quest=42370, rows=_chain(
    _credit("Wand Target", 64, (), 107279, "Wanding 101"),
    _sr(0, 61, 72, "Wand Target - Linked - Close Gossip", tgt=7),
    _sr(0, 61, 41, "Wand Target - Linked - Despawn, back after 8 s", ap=(500, 8))))]

# 42371 Study Hall: Combat Research: every book holds a drawing that comes alive
_BOOKS = ((137423, 107301, "Kobold Drawing"), (137422, 107300, "Sea Skrog Drawing"), (137426, 107299, "Senegos Drawing"))
G.MENU_NEW[107334] = (107334, 68, [
    ("<Open the book at the %s.>" % name.lower().replace("senegos", "Senegos"), 0,
     [(Q, 42371), (ITEM, book, 1, 0), (PROGRESS, 42371, n, 0)]) for n, (book, _e, name) in enumerate(_BOOKS)],
    "Study Hall 42371: one option per book")
G.SMART_MORE[(107334, 0)] = [(None, _option_rows("Sythorne", 107334, n, "Summon %s, who attacks the player" % name, [
    (12, (e, 4, 60000, 1), 8, (), (213.8, 6464.1, -53.1, 3.8))])) for n, (_b, e, name) in enumerate(_BOOKS)]
_instead_of_spawn(AZSUNA, {e: "%s of 42371: Sythorne's book brings it" % name for _b, e, name in _BOOKS})

# ---- Azsuna: Challiane Vineyards -------------------------------------------------------------------------------------
G.TEMPLATE_FIXES[90541] = {"faction": (1692, "Vintner Shalrala drops a goal of 38203; no source has her real faction, this is "
                                             "Vintner Liastrin's")}

# ---- Azsuna: Azurewing Repose ----------------------------------------------------------------------------------------
# 37853 The Death of the Eldest: Legion throws the cores from an extra button
G.GOSSIP_OPTIONS_EXTRA[18171] = [(0, 0, "<Drop the Crackling Leyworm Cores into the pool.>", 1, 1, (37853,),
                                  "Senegos: the cores of 37853 go into his pool")]
COND.append([15, 18171, 0, 0, 0, ITEM, 0, 122095, 6, 0, 0, 0, 0, "", "Senegos - option 0 only with six Crackling Leyworm Cores (DC)"])
G.SMART_MORE[(89975, 0)] = [(None, _option_rows("Senegos", 18171, 0, "Quest Credit 'The Death of the Eldest'", [
    (33, (90315,), 7, (), None), (1, (0,), 7, (), None)]))]

# 37860 You Scratch My Back...: the whelplings are an extra button in Legion; here they fly at a collector once the player
# comes near it (the pylons stand on pillars nobody can climb)
for _e, _name in ((90263, "Mana Collector S"), (100383, "Mana Collector C"), (100384, "Mana Collector NW"),
                  (100385, "Mana Collector NE")):
    G.SMART_ADD[(_e, 0)] = [dict(quest=37860, rows=_chain(
        _credit(_name, 10, (2, 25, 4000, 4000, 1), _e, "You Scratch My Back..."),
        _sr(0, 61, 11, "%s - Linked - Cast 'Mana Collector Explosion'" % _name, ap=(180254, 2), tgt=1)))]

# 42756 Hunger's End: Orbyth and Ael'Yith attack the repose for this quest only; a fixed spawn would stand in the hub
_ORBYTH = (12, (91155, 4, 300000), 8, (), (610.1, 6657.1, 60.6, 0.72))
G.MENU_NEW[91131] = (91131, 68, [("I am ready for Ael'Yith and his construct.", 0, [(Q, 42756), (PROGRESS, 42756, 1, 0)])],
                     "Hunger's End 42756: brings the construct again after a lost fight")
G.SMART_FIXES[(91131, 0)] = [
    _sr(0, 11, 11, "Runas the Shamed - On Respawn - Cast 174127", ap=(174127, 2)),
    _sr(1, 10, 1, "Runas the Shamed - On OOC LOS (a player within 8 yd) - Say Line 0", ep=(2, 8, 120000, 120000, 1), ap=(0, 8000)),
    _sr(2, 52, 1, "Runas the Shamed - On Text 0 Over - Say Line 1", ep=(0, 91131), ap=(1,)),
    _sr(3, 19, 12, "Runas the Shamed - On Quest 42756 Accepted - Summon Orbyth", ep=(42756,), ap=_ORBYTH[1], tgt=8,
        xyz=_ORBYTH[4], link=4),
    _sr(4, 61, 1, "Runas the Shamed - Linked - Say Line 2", ap=(2, 6000)),
    _sr(5, 52, 1, "Runas the Shamed - On Text 2 Over - Say Line 3", ep=(2, 91131), ap=(3, 6000)),
    _sr(6, 52, 1, "Runas the Shamed - On Text 3 Over - Say Line 4", ep=(3, 91131), ap=(4,)),
] + _option_rows("Runas the Shamed", 91131, 0, "Summon Orbyth", [_ORBYTH], base=7)
G.TEMPLATE_FIXES[91155] = {"npcflag": (0, "Orbyth is an enemy; Legion's click seats Ael'Yith on him"),
                           "VehicleId": (0, "Orbyth is an enemy; nobody rides him here")}
G.SMART_MORE[(91155, 0)] = [(None, [_sr(0, 6, 12, "Orbyth - On Death - Summon Ael'Yith, who attacks the killer",
                                        ap=(108721, 4, 120000, 1), tgt=7, xyz=(3.0, 0.0, 0.0, 3.14))])]
_instead_of_spawn(AZSUNA, {91155: "Orbyth of 42756: Runas the Shamed 91131 brings him"})
_summoned(AZSUNA, {108721: "Ael'Yith of 42756, summoned by Orbyth's death"})

# ---- Azsuna: Felblaze Ingress ----------------------------------------------------------------------------------------
# 42375 Eye See You: Tehd's eye flies ahead in Legion under the player's control. Here it follows, and the three places
# count for whoever comes near them.
G.SMART_MORE[(107244, 0)] = [(None, [_sr(0, 19, 85, "Tehd Shoemaker - On Quest 42375 Accepted - Player casts 'Eye of Kilrogg'",
                                         ep=(42375,), ap=(212754, 2), tgt=7)])]
for _e, _name in ((107242, "Kill Credit: Felbat Portal"), (107243, "Kill Credit: Portal Ritual"), (107241, "Kill Credit: Commander")):
    G.SMART_MORE[(_e, 0)] = [(None, _near(_name, "Eye See You", _e, 15))]

# ---- load messages ---------------------------------------------------------------------------------------------------
_NO_SPELL = "no usable spell %d on 3.3.5; the server would report it at every start"
G.GO_TEMPLATE_FIXES.update({
    239455: {"Data10": (0, _NO_SPELL % 184813 + "; the Fel Lock credits its own entry")},
    243009: {"Data10": (0, _NO_SPELL % 186969)},
    250362: {"Data10": (0, _NO_SPELL % 212924)}})
G.TEMPLATE_FIXES[90623] = {"gossip_menu_id": (0, "Stellagosa's menu 5555 is a private server's teleport option, in French"),
                           "npcflag": (0x1000000, "Stellagosa: the click is the ride, there is nothing to read")}

# ---- quests of a later zone ------------------------------------------------------------------------------------------
G.QUEST_HOLD.update({k: (SURAMAR, "a step of the ley line story of Shal'Aran, whose earlier quests are Suramar's") for k in (44874, 44875)})

# ---- health -----------------------------------------------------------------------------------------------------------
G.HEALTH_FIXES.update({
    89086: (3.0, "Warlord Parjesh, met alone on the road: the dump's 28 is the five-man's"),
    107299: (3.0, "Senegos Drawing of 42371, a level 1 book fight in Legion: an elite's health, not 16 times a player's"),
    107300: (3.0, "Sea Skrog Drawing of 42371: as Senegos Drawing"),
    111434: (9.17, "Sea King Tidross: the dump's 55 is for a full group of a world quest; the health of the other rare elites"),
    111939: (9.17, "Lysanis Shadesoul: as Sea King Tidross")})

# ---- the Altar of End Times ------------------------------------------------------------------------------------------
# 43611 WANTED: Inquisitor Tivos: he and Commander Soraax stand on the Altar of End Times, 240 yd up, which nothing joins to the ground.
# Retail brings players there and back by the spells 212769 and 212770, whose objects are in no source. Two of Legion's own
# portal templates without a spawn stand in for them; a click teleports to the targets of those two spells.
for _go, _where, _area, _at, _to in (
        (243873, "up to the Altar of End Times", 8192, (-352.13, 8060.72, 90.84, 0.8435), (-468.67, 7975.24, 328.63, 0.728)),
        (244417, "down to the Pits of Despair", 8193, (-462.7, 7980.6, 329.25, 3.8696), (-346.81, 8066.69, 90.82, 0.8435))):
    _why = "43611: the portal %s" % _where
    PC.EXTRA_GO_TEMPLATES.setdefault(AZSUNA, {})[_go] = ("legion", _why)
    G.GO_TEMPLATE_FIXES[_go] = dict({"Data%d" % k: (0, _why) for k in range(24)}, type=(22, _why), size=(0.3, _why))
    G.SMART_FIXES[(_go, 1)] = [_sr(0, 64, 62, "Legion Portal - On Use - Teleport %s" % _where, ep=(1,), ap=(PC.MAP,), tgt=7, xyz=_to)]
    _place(GO_SPAWN, _go, _area, _at, 43611, "the portal %s" % _where)
